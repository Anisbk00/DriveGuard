import subprocess
from pathlib import Path
import os
import json
from datetime import datetime,timezone

#specifying paths
ROOT=Path(__file__).resolve().parent.parent
BUILD=ROOT/"build"
RELEASE=ROOT/"build-release"
SCENARIOS=ROOT/"scenarios"
REPORTS=ROOT/"reports"

#to select windows executable extension when appropriate
EXE=".exe" if os.name=="nt" else ""


#run command
def run_command(command):
    try:
        results=subprocess.run(
            command,
            capture_output=True,
            text=True,
            errors="replace",
            timeout=120,
            #with this the script works wherever you execute it from
            cwd=ROOT,
        )
        return {
            "success": results.returncode==0,
            "return_code": results.returncode,
            "stdout": results.stdout.strip(),
            "stderr": results.stderr.strip()
        }
    except(OSError,subprocess.TimeoutExpired) as error:
        return {
            "success": False,
            "return_code": None,
            "stdout": "",
            "stderr": str(error)
        }

#to build the project
def build_project():
    return run_command(["cmake","--build",str(BUILD)])

#to run tests
def run_tests():
    REPORTS.mkdir(parents=True,exist_ok=True)
    #to generate junit file readable by the machine
    junit_file=REPORTS/"test_results.xml"
    return run_command([
        "ctest",
        "--test-dir",
        str(BUILD),
        "--output-on-failure",
        "--timeout","15","--no-tests=error",
        "--output-junit",
        str(junit_file)
    ])

#to run scenarios or the csv files
def run_scenarios():
    executable=BUILD/f"driveguard{EXE}"
    results=[]
    for file in sorted(SCENARIOS.glob("*.csv")):
        result=run_command([
            str(executable),str(file)
        ])
        results.append({
            "scenario":file.name,
            **result
        })
    return results

#to run the benchmark exe
def run_benchmark():
    result=run_command([
        "cmake","--build",str(RELEASE)
    ])
    if not result["success"]:
        return result
    
    executable=RELEASE/f"driveguard_benchmark{EXE}"

    return run_command([
        str(executable)
    ])

#to create report dir if needed than create the json report file
def save_report(report):

    #to create the dir and the parents dir if needed and 
    # dont raise error if already exists
    REPORTS.mkdir(parents=True,exist_ok=True)

    #to create the json file
    with open(REPORTS/"validation_report.json","w",encoding="utf-8") as file:
        json.dump(report,file,indent=4)




def main():
    print("DriveGuard Validation Framework")
    print("===============================")
    report={
        #to initialize timestamp
        "timestamp":datetime.now(timezone.utc).isoformat(),
        "build" : None,
        "tests" : None,
        "scenarios":[],
        "benchmark":None,
        "success":False,
    }

    print("[1/4] Building DriveGuard...")
    report["build"]=build_project()
    if not report["build"]["success"]:
        print("Build failed")
        print(report["build"]["stdout"])
        print(report["build"]["stderr"])
        save_report(report)
        return 1

    print("[2/4] Executing automated tests...")
    report["tests"]=run_tests()

    print("[3/4] Executing CSV scenarios...")
    report["scenarios"]=run_scenarios()

    for scenario in report["scenarios"]:
        status=("ok" if scenario["success"] else "Failes")
        print(f"{scenario['scenario']}:{status}")

    print("[4/4] Running performance benchmark...")
    report["benchmark"]=run_benchmark()

    scenarios=report["scenarios"]

    scenarios_ok=(len(scenarios)>0 and all(s["success"] for s in scenarios))
    report["success"]=(
        report["build"]["success"]
        and report["tests"]["success"] 
        and scenarios_ok 
        and report["benchmark"]["success"]
        )

    save_report(report)

    print("\nValidation summary")
    print("==================")

    print("Build:",report["build"]["success"])
    print("Tests:",report["tests"]["success"])
    print("Scenarios executed:",len(scenarios))
    if report["success"]:
        print("Overall status: passed")
        return 0
    print("overall status: failed")
    return 1

if __name__=="__main__":
    raise SystemExit(main())
    
