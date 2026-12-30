"""DriveGuard | Read-only telemetry and validation dashboard."""
from pathlib import Path
from html import escape
import json
import math
import re

import pandas as pd
import plotly.graph_objects as go
import streamlit as st

# Edit this section to connect a different data source.
ROOT = Path(__file__).resolve().parents[1]
SOURCE = "simulation"  # simulation, csv or hardware
DEVICE = "DriveGuard"
HARDWARE_FILE = ROOT / "data/telemetry.csv"
COLUMN_MAP = {}  # e.g. {"sample": "tick", "motor_speed": "speedRpm"}
REPORTS = ROOT / "reports"
SCENARIOS = ROOT / "scenarios"


def load_hardware():
    """Return one snapshot with tick, speedRpm, currentA, temperatureC."""
    return pd.read_csv(HARDWARE_FILE).rename(columns=COLUMN_MAP)


st.set_page_config(page_title=DEVICE, layout="wide")
st.html("""
<style>
.stApp {background:#f5f6fa;color:#192132}
.block-container {max-width:1180px;padding:3.6rem 3rem 3rem}
[data-testid="stHeader"] {background:transparent}
.dg-head,.dg-cards,.dg-panel {font-family:-apple-system,BlinkMacSystemFont,"Segoe UI",sans-serif}
.dg-head {display:flex;align-items:center;gap:12px;margin:0}
.dg-head strong {font-size:30px;letter-spacing:-1.3px;font-weight:650}
.dg-head span {font-size:13px;color:#516179;background:#e6ebf3;padding:5px 12px;border-radius:20px}
.dg-cards {display:grid;grid-template-columns:repeat(var(--n),minmax(0,1fr));gap:14px}
.dg-card,.dg-panel,.st-key-plot {background:white;border:1px solid #e6e9ef;border-radius:19px;
box-shadow:0 3px 8px #18315204;padding:19px 22px;min-width:0}
.dg-card small,.dg-panel small {font-size:14px;color:#59667b}
.dg-card b {display:block;font-size:clamp(23px,2.4vw,32px);font-weight:600;letter-spacing:-1px;
margin-top:7px;line-height:1.28;overflow-wrap:anywhere;font-variant-numeric:tabular-nums}
.dg-card em {font-style:normal;font-size:15px;letter-spacing:0;color:#606c80;font-weight:400}
.dg-panel h3 {font-size:18px;padding:0 0 12px;letter-spacing:-.4px}
.dg-track {height:9px;background:#edf0f6;border-radius:8px;overflow:hidden;margin:12px 0}
.dg-track div {height:100%;border-radius:8px}
.dg-line {display:flex;justify-content:space-between;font-size:14px;margin-top:12px;gap:6px}
.st-key-plot {padding:16px 22px 10px}
@media(max-width:760px){
.block-container{padding:3.6rem 1rem 2rem}
.dg-cards{grid-template-columns:repeat(2,minmax(0,1fr));gap:9px}
.dg-card,.dg-panel,.st-key-plot{padding:13px}
.dg-head strong{font-size:25px}.dg-head span{font-size:12px}
.dg-card small{font-size:12px}.dg-card b{font-size:22px}
}
</style>
""")
INK, BLUE, GREEN, AMBER, RED = "#182234", "#086be8", "#087b56", "#ae5604", "#bf3046"
CHANNELS = {
    "Speed": ("speedRpm", "RPM", BLUE),
    "Current": ("currentA", "A", "#6355d9"),
    "Temperature": ("temperatureC", "°C", "#c85812"),
}


def read_report(name):
    path = REPORTS / name
    if not path.exists():
        return {}
    try:
        obj = json.loads(path.read_text(encoding="utf-8-sig"))
        if not isinstance(obj, dict):
            raise ValueError("Expected a JSON object")
        return obj
    except (OSError, ValueError) as error:
        st.warning(f"{name} — {error}")
        return {}


def cards(*items):
    body = ""
    for label, value, unit, color in items:
        body += (f'<div class="dg-card"><small>{escape(label)}</small>'
                 f'<b style="color:{color}">{escape(str(value))} '
                 f'<em>{escape(unit)}</em></b></div>')
    st.html(f'<div class="dg-cards" style="--n:{len(items)}">{body}</div>')


def faults(output):
    match = re.search(r"Recorded fault events:\s*(\d+)", output)
    return int(match[1]) if match else None


def load_data(report):
    count = None
    if SOURCE == "simulation":
        runs = {r["scenario"]: r for r in report.get("scenarios", [])}
        if not runs:
            raise ValueError("No recorded scenarios. Run python tools/validate.py")
        name = st.selectbox("Scenario", list(runs), width=340, label_visibility="collapsed")
        run = runs[name]
        if not run["success"]:
            raise ValueError(run.get("stderr") or "Scenario execution failed")
        output = run["stdout"]
        rows = []
        for line in output.splitlines():
            if line.strip().startswith("Tick:"):
                row = dict(part.strip().split(":", 1) for part in line.split("|"))
                rows.append([row[k].strip() for k in ("Tick", "RPM", "Current", "Temp")])
        data = pd.DataFrame(rows, columns=["tick","speedRpm","currentA","temperatureC"])
        count = faults(output)
    elif SOURCE == "csv":
        paths = sorted(SCENARIOS.glob("*.csv"))
        if not paths:
            raise ValueError("No CSV scenarios found.")
        path = st.selectbox("Scenario", paths, format_func=lambda f: f.name, width=340)
        name = path.name
        data = pd.read_csv(path)
        if "tick" not in data:
            data["tick"] = range(1, len(data)+1)
    elif SOURCE == "hardware":
        name = DEVICE
        data = load_hardware()
        st.caption("Read-only snapshot · Refresh to reload measurements")
    else:
        raise ValueError("Unknown SOURCE setting.")
    columns = ["tick", "speedRpm", "currentA", "temperatureC"]
    if data.empty:
        raise ValueError("No measurements in this recording.")
    if not set(columns).issubset(data.columns):
        raise ValueError("Required fields: " + ", ".join(columns))
    data = data[columns].apply(pd.to_numeric, errors="raise")
    if data.isna().any().any() or data.isin([math.inf, -math.inf]).any().any():
        raise ValueError("Missing or infinite measurement.")
    if data.tick.duplicated().any():
        raise ValueError("Each tick must be unique.")
    return name, data.sort_values("tick").reset_index(drop=True), count


def overview(report):
    name, data, count = load_data(report)
    slot = st.empty()
    with st.container(key="plot"):
        channel = st.segmented_control("Signal", list(CHANNELS), default="Speed",
                                       label_visibility="collapsed") or "Speed"
        field, unit, color = CHANNELS[channel]
        chart = st.empty()
        n = len(data)
        index = 0
        if n > 1:
            index = st.slider("Measurement", 1, n, n, key=f"{SOURCE}:{name}:{n}") - 1
        sample = data.iloc[index]
        with slot:
            cards(("Motor speed", f"{sample.speedRpm:,.0f}", "RPM", INK),
                  ("Current", f"{sample.currentA:.1f}", "A", INK),
                  ("Temperature", f"{sample.temperatureC:.1f}", "°C", INK),
                  ("Faults · full run", count if count is not None else "—", "",
                   AMBER if count else INK))
        y = data[field]
        fig = go.Figure(go.Scatter(
            x=data.tick, y=y, mode="lines+markers" if n < 60 else "lines",
            line=dict(width=3, color=color), marker=dict(size=7),
            hovertemplate="Tick %{x}<br>%{y:,.2f} " + unit + "<extra></extra>"))
        fig.add_vline(x=float(sample.tick), line_dash="dot", line_color="#98a5b8")
        fig.add_scatter(x=[sample.tick], y=[sample[field]], mode="markers",
                        marker=dict(size=15,color=color,line=dict(color="white",width=3)),
                        hoverinfo="skip")
        fig.update_layout(height=280, showlegend=False, template="plotly_white",
            margin=dict(l=12,r=20,t=18,b=12),font=dict(color="#53647b"),
            xaxis=dict(title="Tick",showgrid=False,automargin=True,
                       tickmode="array" if n <= 10 else "auto",
                       tickvals=data.tick.tolist() if n <= 10 else None),
            yaxis=dict(ticksuffix=" "+unit,gridcolor="#edf0f6",automargin=True,
                       zeroline=False,nticks=5))
        chart.plotly_chart(fig,width="stretch",theme=None,config={"displayModeBar":False})
        st.caption(f"Tick {sample.tick:g}   ·   Min {y.min():g}   ·   Mean {y.mean():.2f}   ·   Max {y.max():g} {unit}")
    with st.expander("Measurements and CSV export"):
        st.dataframe(data, hide_index=True, width="stretch")
        st.download_button("Export CSV",data.to_csv(index=False),"telemetry.csv","text/csv")


def validation(report, comparison):
    runs = report.get("scenarios", [])
    items = []
    for key, label in [("build","Build"),("tests","GoogleTest"),("benchmark","Benchmark")]:
        result = report.get(key)
        status = "Skipped" if not result else "Passed" if result["success"] else "Failed"
        items.append((label,status,"",{"Skipped":INK,"Passed":GREEN,"Failed":RED}[status]))
    passed = sum(bool(r["success"]) for r in runs)
    cards(*items, ("Scenarios",f"{passed}/{len(runs)}","",INK))
    if runs:
        st.dataframe(pd.DataFrame([{
            "Scenario": r["scenario"], "Execution": "Passed" if r["success"] else "Failed",
            "Fault events": faults(r.get("stdout","")), "Exit code":r.get("return_code")
        } for r in runs]),hide_index=True,width="stretch")
    result = comparison.get("functional")
    if result:
        st.subheader("Baseline comparison")
        for key,label in [("scenario_regressions","Regressions"),("missing_scenarios","Missing"),
                          ("added_scenarios","Added")]:
            st.write(label, " · ", ", ".join(result[key]) or "None")
        if result["test_suite_regression"]:
            st.error("GoogleTest passed previously and now fails.")
    else:
        st.caption("No comparison for this run. Run python tools/compare.py")
    with st.expander("Execution logs"):
        for key in ("build","tests","benchmark"):
            item = report.get(key) or {}
            st.write(key.title())
            st.code((item.get("stdout","")+"\n"+item.get("stderr","")).strip() or "No output")


def performance(report, comparison):
    bench = report.get("benchmark") or {}
    if not bench.get("success"):
        st.info("No successful benchmark for this validation run.")
        return
    fields = dict(line.split(":",1) for line in bench["stdout"].splitlines() if ":" in line)
    def number(key, kind=float):
        value = kind(fields[key].split()[0])
        if not math.isfinite(value) or value < 0:
            raise ValueError("Invalid benchmark value for "+key)
        return value
    low, avg, high = [number(k+" duration") for k in ("Minimum","Average","Maximum")]
    budget = number("Execution budget")
    cycles, overruns = number("Total cycles",int), number("Budget overruns",int)
    if not 0 <= low <= avg <= high or budget <= 0 or cycles == 0 or overruns > cycles:
        raise ValueError("Inconsistent benchmark measurements.")
    cards(("Average",f"{avg:.3f}","µs",INK),("Maximum",f"{high:.3f}","µs",INK),
          ("Budget",f"{budget:g}","µs",INK),("Overruns",f"{overruns:,}",f"/ {cycles:,}",RED if overruns else GREEN))
    def bar(label, value, ratio, color):
        return (f'<div class="dg-line"><span>{label}</span><strong>{value}</strong></div>'
                f'<div class="dg-track"><div style="width:{min(100,ratio*100)}%;background:{color}"></div></div>')
    bars = "".join(bar(label,f"{v:.3f} µs", v/high if high else 0, BLUE)
                   for label,v in [("Minimum",low),("Average",avg),("Maximum",high)])
    st.html('<div class="dg-panel"><h3>Cycle duration</h3>'+bars+
            '<small>Bars scaled to the longest recorded cycle</small></div>')
    ratio = high / budget
    st.html('<div class="dg-panel">'+bar("Peak budget usage",f"{ratio:.2%}",ratio,
            RED if ratio>1 else GREEN)+f'<small>{abs(budget-high):.3f} µs '
            +('over budget' if ratio>1 else 'remaining at peak')+'</small></div>')
    diff = comparison.get("performance")
    if diff:
        st.subheader("Change from baseline")
        cards(("Average",f"{diff['average_change_percent']:+.2f}","%",INK),
              ("Maximum",f"{diff['maximum_change_percent']:+.2f}","%",INK),
              ("Overruns",f"{diff['overrun_delta']:+d}","",INK))
        if diff["performance_warning"]:
            st.warning("Average duration increased by more than 20%.")
    else:
        st.caption("No matching performance comparison. Run python tools/compare.py")


report = read_report("validation_report.json")
comparison = read_report("comparison.json")
if not report.get("timestamp") or comparison.get("current_timestamp") != report["timestamp"]:
    comparison = {}
source_name = {"simulation":"Simulation","hardware":"Hardware snapshot","csv":"CSV replay"}
with st.container(horizontal=True, vertical_alignment="center"):
    st.html(f'<div class="dg-head"><strong>{escape(DEVICE)}</strong><span>{source_name.get(SOURCE,"Unknown")}</span></div>')
    st.button("Refresh")
page = st.segmented_control("View", ["Overview","Validation","Performance"],
                            default="Overview",label_visibility="collapsed") or "Overview"
try:
    if page == "Overview":
        overview(report)
    elif not report:
        st.info("Run python tools/validate.py to generate the software validation report.")
    else:
        stamp = pd.to_datetime(report["timestamp"],utc=True).strftime("%d %b %Y · %H:%M UTC")
        status = "Passed" if report["success"] else "Failed"
        st.caption(f"DriveGuard software validation · {status} · {stamp}")
        if page == "Validation":
            validation(report,comparison)
        else:
            performance(report,comparison)
except (ValueError, KeyError, TypeError, IndexError, OSError, AttributeError) as error:
    st.error(f"Cannot display this data — {error}")
