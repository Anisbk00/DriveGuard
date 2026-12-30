import math 
import json
from pathlib import Path
import sys

#specifying paths
ROOT=Path(__file__).resolve().parent.parent
REPORTS=ROOT/"reports"
BASELINE=REPORTS/"baseline.json"
CURRENT=REPORTS/"validation_report.json"
COMPARISON=REPORTS/"comparison.json"


#recieving the output as a string from example report["benchmark"]["stdout"]
def parse_benchmark(output:str):
    metrics={}
    labels = {
    "Total cycles": "cycles",
    "Minimum duration": "min_us",
    "Maximum duration": "max_us",
    "Average duration": "avg_us",
    "Execution budget": "budget_us",
    "Budget overruns": "overruns"
    }
    #split the output into line to work on each line 
    for line in output.splitlines():
        #ignore lines without :
        if ":" not in line:
            continue
        key,value=line.split(":",1)
        key=key.strip()
        if key not in labels:
            continue
        key=labels[key]

        value=value.strip()
        #remove the unit and get the first value in position 0
        value=value.split()[0]
        if key=="cycles" or key=="overruns":
            value=int(value)
        else:
            value=float(value)

        if not math.isfinite(value) or value < 0:
            raise ValueError(f"Invalid value for {key}")
        
        metrics[key] = value

    if len(metrics) != len(labels):
        raise ValueError("err!!: Incomplete benchmark output")
    return metrics

def compare_performance(baseline,current):

    if baseline["cycles"] != current["cycles"]:
        raise ValueError("err!!: Different benchmark cycle counts")

    if baseline["cycles"] == 0:
        raise ValueError("err!!: No benchmark cycles recorded")

    if baseline["budget_us"] != current["budget_us"]:
        raise ValueError("err!!: Different execution budgets")

    if baseline["avg_us"] <= 0 or baseline["max_us"] <= 0:
        raise ValueError("Invalid baseline duration")

    avg_exec=((current["avg_us"]-baseline["avg_us"])/baseline["avg_us"])*100
    max_exec=((current["max_us"]-baseline["max_us"])/baseline["max_us"])*100
    overruns_diff=current["overruns"]-baseline["overruns"]

    warning=avg_exec > 20
    return {
        "average_change_percent": avg_exec,
        "maximum_change_percent": max_exec,
        "overrun_delta": overruns_diff,
        "performance_warning": warning
    }


def load_report(path):
    if not path.is_file():
        raise ValueError("err!!: No file exists")

    with open(path,"r",encoding="utf-8")as file:
        report=json.load(file)
    return report


def save_baseline():
    report=load_report(CURRENT)
    if not report["success"]:
        raise ValueError("err!!: baseline build failed")
    metrics=parse_benchmark(report["benchmark"]["stdout"])
    if len(metrics)!=6:
        raise ValueError("err!!: Missing benchmark measurements")

    if BASELINE.exists():
        raise FileExistsError("err!!: Baseline alreasy exists")

    # "x" and not "w" because we create a new file, but fails if it exists
    with open(BASELINE,"x",encoding="utf-8")as file:
        json.dump(report,file,indent=4)



    
#baseline = {
#    "tests": {"success": True},
#    "scenarios": [
#        {"name": "normal.csv", "success": True},
#        {"name": "overcurrent.csv", "success": True},
#        {"name": "overtemperature.csv", "success": True}
#    ]
#}
def compare_functional(baseline,current):
    baseline_scenarios={
        scenario["scenario"]:scenario["success"] for scenario in baseline["scenarios"]
    }

    current_scenarios={
        scenario["scenario"]:scenario["success"] for scenario in current["scenarios"]
    }

    previously_failes_scenarios=[]
    #if scenarios succeeded before but failed now we add it
    for name in baseline_scenarios:
        if name in current_scenarios and baseline_scenarios[name]==True and current_scenarios[name] != True:
            previously_failes_scenarios.append(name)

    missing_scenarios=[]
    for name in baseline_scenarios:
        if name not in current_scenarios:
            missing_scenarios.append(name)

    new_scenarios=[]
    for name in current_scenarios:
        if name not in baseline_scenarios:
            new_scenarios.append(name)

    #cheking google test succeeded before or not and adding it to tests_regression
    tests_regression=(baseline["tests"]["success"] and not current["tests"]["success"])

    return {
        "scenario_regressions": previously_failes_scenarios,
        "missing_scenarios": missing_scenarios,
        "added_scenarios": new_scenarios,
        "test_suite_regression": tests_regression
    }


def main():
    if "--save-baseline" in sys.argv:
        save_baseline()
        return 0
    else:
        current=load_report(CURRENT)
        baseline=load_report(BASELINE)
        if not current["build"]["success"]:
            raise ValueError("err!!: Current build failed")
        
        comparison={
            "baseline_timestamp":baseline["timestamp"],
            "current_timestamp": current["timestamp"],
            "functional":None,
            "performance":None,
            "status":"FAILED"
        }

        functional=compare_functional(baseline,current)
        comparison["functional"]=functional

        performance=None

        if baseline["benchmark"]["success"] and current["benchmark"]["success"]:
            baseline_metrics=parse_benchmark(baseline["benchmark"]["stdout"])
            current_metrics=parse_benchmark(current["benchmark"]["stdout"])

            performance=compare_performance(baseline_metrics,current_metrics)
            comparison["performance"]=performance

        if (current["success"] 
            and not functional["scenario_regressions"] 
            and not functional["missing_scenarios"] 
            and not functional["test_suite_regression"]):
            if performance is not None and performance["performance_warning"]:
                comparison["status"]="WARNING"
            else:
                comparison["status"]="PASSED"

        with open(COMPARISON,"w",encoding="utf-8")as file:
            json.dump(comparison,file,indent=4)

        print(json.dumps(comparison, indent=4))
        return 1 if comparison["status"]=="FAILED" else 0


if __name__=="__main__":
    raise SystemExit(main())

        
        


