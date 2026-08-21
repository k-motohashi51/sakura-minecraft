#!/usr/bin/env python3
from __future__ import annotations

import json
import math
from pathlib import Path
from html import escape

ROOT = Path(__file__).resolve().parent
DATA_PATH = ROOT / "performance_data.json"
MD_PATH = ROOT / "performance_log.md"
HTML_PATH = ROOT / "performance_dashboard.html"


def load_data():
    with DATA_PATH.open("r", encoding="utf-8") as f:
        return json.load(f)


def pct_reduction(old, new):
    return (old - new) / old * 100.0


def speedup(old, new):
    return old / new


def fps(ms):
    return 1000.0 / ms


def fmt(v):
    return "-" if v is None else str(v)


def md_table(headers, rows):
    out = ["| " + " | ".join(headers) + " |", "| " + " | ".join(["---"] * len(headers)) + " |"]
    for row in rows:
        out.append("| " + " | ".join(str(x).replace("|", "\\|") for x in row) + " |")
    return "\n".join(out)


def ascii_bar(value, max_value, width=28, char="█"):
    n = max(1, int(round(value / max_value * width))) if value > 0 else 0
    return char * n


def generate_markdown(data):
    lcd = data["lcd"]
    renderer = data["renderer"]
    current_lcd = lcd[-1]["ms"]
    current = next(r for r in reversed(renderer) if r.get("status") == "採用")

    full_theoretical = (
        320 * 240 * 16
        / 24_000_000
        * 1000
    )

    transfer_ratio = lcd[-1].get(
        "transfer_ratio",
        1.0
    )

    current_theoretical = (
        full_theoretical
        * transfer_ratio
    )

    first_lcd = lcd[0]["ms"]
    reliable_first = next(r for r in renderer if r.get("rd1") is not None and r.get("rd2") is not None)

    md = []
    md.append("# GR-SAKURA Minecraft パフォーマンス記録")
    md.append("")
    md.append("> このファイルは `performance_data.json` から自動生成されます。測定結果を追加するときは JSON を編集して `python3 generate_performance_docs.py` を実行してください。")
    md.append("")
    md.append(f"- 対象: **{data['platform']}**")
    md.append(f"- フレームバッファ: **{data['framebuffer']}**")
    md.append(f"- 最新 LCD 転送: **{current_lcd} ms**")
    md.append(f"- 最新採用 Renderer: **RD0 {current['rd0']} / RD1 {current['rd1']} / RD2 {current['rd2']} ms**")
    md.append(f"- 最新採用 RD1 回転時: **{current['rotate_min']}-{current['rotate_max']} ms**")
    md.append("")

    md.append("## サマリー")
    md.append("")
    md.append(f"- LCD: **{first_lcd} -> {current_lcd} ms**（{pct_reduction(first_lcd, current_lcd):.1f}%削減、約{speedup(first_lcd, current_lcd):.2f}倍）")
    md.append(f"- Renderer RD1: **{reliable_first['rd1']} -> {current['rd1']} ms**（{pct_reduction(reliable_first['rd1'], current['rd1']):.1f}%削減）")
    md.append(f"- Renderer RD2: **{reliable_first['rd2']} -> {current['rd2']} ms**（{pct_reduction(reliable_first['rd2'], current['rd2']):.1f}%削減）")
    md.append(f"- RD1回転時: **{reliable_first['rotate_min']}-{reliable_first['rotate_max']} -> {current['rotate_min']}-{current['rotate_max']} ms**")
    md.append(f"- 現在の概算 R+L: RD0 **{current_lcd + current['rd0']} ms ({fps(current_lcd + current['rd0']):.1f} fps)** / RD1 **{current_lcd + current['rd1']} ms ({fps(current_lcd + current['rd1']):.1f} fps)** / RD2 **{current_lcd + current['rd2']} ms ({fps(current_lcd + current['rd2']):.1f} fps)**")
    md.append("")

    md.append("## LCD転送")
    md.append("")
    md.append(md_table(
        ["段階", "L [ms]", "状態"],
        [[x["stage"], x["ms"], x["status"]] for x in lcd]
    ))
    md.append("")
    max_lcd = max(x["ms"] for x in lcd)
    md.append("```text")
    for x in lcd:
        md.append(f"{x['ms']:>3} ms  {ascii_bar(x['ms'], max_lcd)}  {x['stage']}")
    md.append("```")
    md.append("")

    full_theoretical = (
        320 * 240 * 16
        / 24_000_000
        * 1000
    )

    transfer_ratio = lcd[-1].get(
        "transfer_ratio",
        1.0
    )

    current_theoretical = (
        full_theoretical
        * transfer_ratio
    )

    md.append(
        f"24MHz・320x240・RGB565 の全画面ビット転送時間は約 "
        f"**{full_theoretical:.1f} ms**。"
        f"現在は全画面の **{transfer_ratio * 100:.0f}%** を転送するため、"
        f"理論転送時間は約 **{current_theoretical:.1f} ms**。"
        f"実測 {current_lcd} ms はその約 "
        f"**{current_theoretical/current_lcd*100:.1f}%** の線速度相当です。"
    )
    md.append("")

    md.append("## 3D Renderer")
    md.append("")
    md.append(md_table(
        ["段階", "RD0", "RD1", "RD2", "RD1回転", "状態", "メモ"],
        [[
            x["stage"], fmt(x.get("rd0")), fmt(x.get("rd1")), fmt(x.get("rd2")),
            f"{fmt(x.get('rotate_min'))}-{fmt(x.get('rotate_max'))} ms",
            x["status"], x.get("note", "")
        ] for x in renderer]
    ))
    md.append("")

    max_r = max(v for x in renderer for v in [x.get("rd1"), x.get("rd2")] if v is not None)
    md.append("### RD1 / RD2 の推移（簡易可視化）")
    md.append("")
    md.append("```text")
    for x in renderer:
        if x.get("rd1") is None or x.get("rd2") is None:
            continue
        md.append(f"{x['stage']}")
        md.append(f"  RD1 {x['rd1']:>2} ms  {ascii_bar(x['rd1'], max_r, 24)}")
        md.append(f"  RD2 {x['rd2']:>2} ms  {ascii_bar(x['rd2'], max_r, 24)}")
    md.append("```")
    md.append("")

    md.append("## 試した最適化一覧")
    md.append("")
    md.append(md_table(
        ["最適化", "結果", "判断"],
        [[x["name"], x["result"], x["decision"]] for x in data["attempts"]]
    ))
    md.append("")

    md.append("## 補助計測")
    md.append("")
    md.append(md_table(
        ["項目", "値", "判断", "メモ"],
        [[x["name"], x["value"], x["decision"], x["note"]] for x in data["micro_measurements"]]
    ))
    md.append("")

    md.append("## 測定値を追加する方法")
    md.append("")
    md.append("1. `performance_data.json` の `lcd` または `renderer` 配列へ1行追加する。")
    md.append("2. `python3 generate_performance_docs.py` を実行する。")
    md.append("3. 更新された `performance_log.md` と `performance_dashboard.html` を確認する。")
    md.append("4. JSON・Markdown・HTMLをまとめてコミットする。")
    md.append("")
    md.append("Rendererの追加例:")
    md.append("")
    md.append("```json")
    md.append('{")'.replace('")',''))
    md[-1] = '{'
    md.append('  "stage": "Visible block list",')
    md.append('  "rd0": 4,')
    md.append('  "rd1": 11,')
    md.append('  "rd2": 17,')
    md.append('  "rotate_min": 5,')
    md.append('  "rotate_max": 14,')
    md.append('  "status": "採用",')
    md.append('  "note": "visibleFaces != 0 のブロックだけ走査"')
    md.append('}')
    md.append("```")
    md.append("")

    md.append("## 注記")
    md.append("")
    for note in data["notes"]:
        md.append(f"- {note}")

    MD_PATH.write_text("\n".join(md) + "\n", encoding="utf-8")


def chart_svg(values, width=760, height=320, left=68, right=20, top=28, bottom=90, multi=False):
    # values: [(label, [(series_name, value), ...])]
    all_vals = [v for _, series in values for _, v in series if v is not None]
    ymax = max(all_vals) if all_vals else 1
    ymax = math.ceil(ymax / 10.0) * 10
    plot_w = width - left - right
    plot_h = height - top - bottom

    out = [f'<svg class="chart" viewBox="0 0 {width} {height}" role="img">']
    # grid
    for i in range(5):
        yv = ymax * i / 4
        y = top + plot_h - plot_h * i / 4
        out.append(f'<line x1="{left}" x2="{width-right}" y1="{y:.1f}" y2="{y:.1f}" class="grid"/>')
        out.append(f'<text x="{left-10}" y="{y+4:.1f}" text-anchor="end" class="axis">{yv:.0f}</text>')

    n = len(values)
    step = plot_w / max(1, n)
    series_names = []
    for _, ss in values:
        for name, _ in ss:
            if name not in series_names:
                series_names.append(name)

    # lines per series
    for sidx, sname in enumerate(series_names):
        pts = []
        for i, (_, ss) in enumerate(values):
            lookup = dict(ss)
            v = lookup.get(sname)
            if v is None:
                continue
            x = left + step * (i + 0.5)
            y = top + plot_h - (v / ymax) * plot_h
            pts.append((x, y, v))
        if len(pts) >= 2:
            cls = f"series-{sidx+1}"
            out.append(f'<polyline points="{" ".join(f"{x:.1f},{y:.1f}" for x,y,_ in pts)}" class="line {cls}"/>')
        for x, y, v in pts:
            cls = f"series-{sidx+1}"
            out.append(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="4" class="dot {cls}"/>')
            out.append(f'<text x="{x:.1f}" y="{y-9:.1f}" text-anchor="middle" class="value">{v}</text>')

    # labels
    for i, (label, _) in enumerate(values):
        x = left + step * (i + 0.5)
        safe = escape(label)
        # two-line label if long
        if len(label) > 14:
            mid = len(label)//2
            cut = max(label.rfind(" ", 0, mid), label.rfind("/", 0, mid))
            if cut <= 0:
                cut = mid
            a, b = label[:cut+1].strip(), label[cut+1:].strip()
            out.append(f'<text x="{x:.1f}" y="{height-bottom+26}" text-anchor="middle" class="label"><tspan x="{x:.1f}">{escape(a)}</tspan><tspan x="{x:.1f}" dy="16">{escape(b)}</tspan></text>')
        else:
            out.append(f'<text x="{x:.1f}" y="{height-bottom+26}" text-anchor="middle" class="label">{safe}</text>')

    # legend
    lx = left
    ly = 18
    for sidx, sname in enumerate(series_names):
        cls = f"series-{sidx+1}"
        out.append(f'<line x1="{lx}" x2="{lx+20}" y1="{ly-4}" y2="{ly-4}" class="line {cls}"/>')
        out.append(f'<text x="{lx+26}" y="{ly}" class="legend">{escape(sname)}</text>')
        lx += 110
    out.append('</svg>')
    return "".join(out)


def generate_html(data):
    lcd = data["lcd"]
    renderer = data["renderer"]
    current_lcd = lcd[-1]["ms"]
    current = next(r for r in reversed(renderer) if r.get("status") == "採用")
    first_lcd = lcd[0]["ms"]
    reliable_first = next(
        r for r in renderer
        if r.get("rd1") is not None
        and r.get("rd2") is not None
    )

    full_theoretical = (
        320 * 240 * 16
        / 24_000_000
        * 1000
    )

    transfer_ratio = lcd[-1].get(
        "transfer_ratio",
        1.0
    )

    current_theoretical = (
        full_theoretical
        * transfer_ratio
    )

    lcd_svg = chart_svg([(x["stage"], [("L [ms]", x["ms"])]) for x in lcd], height=330)
    renderer_svg = chart_svg([
        (x["stage"], [("RD0", x.get("rd0")), ("RD1", x.get("rd1")), ("RD2", x.get("rd2"))])
        for x in renderer
    ], height=390, bottom=120)

    rows_renderer = "".join(
        f"<tr><td>{escape(x['stage'])}</td><td>{fmt(x.get('rd0'))}</td><td>{fmt(x.get('rd1'))}</td><td>{fmt(x.get('rd2'))}</td>"
        f"<td>{fmt(x.get('rotate_min'))}-{fmt(x.get('rotate_max'))}</td><td><span class='badge {('ok' if x['status']=='採用' else 'bad' if x['status']=='不採用' else 'neutral')}'>{escape(x['status'])}</span></td><td>{escape(x.get('note',''))}</td></tr>"
        for x in renderer
    )
    rows_lcd = "".join(
        f"<tr><td>{escape(x['stage'])}</td><td>{x['ms']}</td><td>{escape(x['status'])}</td></tr>" for x in lcd
    )
    rows_attempts = "".join(
        f"<tr><td>{escape(x['name'])}</td><td>{escape(x['result'])}</td><td><span class='badge {('ok' if x['decision']=='採用' else 'bad' if x['decision']=='不採用' else 'neutral')}'>{escape(x['decision'])}</span></td></tr>"
        for x in data["attempts"]
    )
    rows_micro = "".join(
        f"<tr><td>{escape(x['name'])}</td><td>{escape(x['value'])}</td><td>{escape(x['decision'])}</td><td>{escape(x['note'])}</td></tr>"
        for x in data["micro_measurements"]
    )

    html = f'''<!doctype html>
<html lang="ja">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>GR-SAKURA Minecraft パフォーマンス記録</title>
<style>
:root {{ color-scheme: light dark; --bg:#f7f7f8; --panel:#fff; --text:#171717; --muted:#666; --border:#ddd; --a:#2563eb; --b:#059669; --c:#dc2626; --ok:#166534; --okbg:#dcfce7; --bad:#991b1b; --badbg:#fee2e2; --neutral:#444; --neutralbg:#eee; }}
@media (prefers-color-scheme: dark) {{ :root {{ --bg:#111; --panel:#191919; --text:#eee; --muted:#aaa; --border:#333; --ok:#86efac; --okbg:#15331f; --bad:#fca5a5; --badbg:#3b1717; --neutral:#ccc; --neutralbg:#2b2b2b; }} }}
* {{ box-sizing:border-box; }} body {{ margin:0; font-family:-apple-system,BlinkMacSystemFont,"Segoe UI","Hiragino Sans","Yu Gothic",sans-serif; background:var(--bg); color:var(--text); }}
main {{ max-width:1180px; margin:0 auto; padding:32px 20px 64px; }} h1 {{ margin:0 0 8px; font-size:28px; }} h2 {{ margin-top:40px; border-bottom:1px solid var(--border); padding-bottom:8px; }} p,li {{ line-height:1.65; }} .muted {{ color:var(--muted); }}
.metrics {{ display:grid; grid-template-columns:repeat(auto-fit,minmax(210px,1fr)); gap:12px; margin:24px 0; }} .metric {{ background:var(--panel); border:1px solid var(--border); border-radius:12px; padding:16px; }} .metric strong {{ display:block; font-size:24px; margin-top:4px; }}
.chart-wrap {{ background:var(--panel); border:1px solid var(--border); border-radius:12px; padding:12px; overflow:hidden; }} .chart {{ width:100%; height:auto; }} .grid {{ stroke:var(--border); stroke-width:1; }} .axis,.label,.legend,.value {{ fill:var(--text); font-size:11px; }} .value {{ font-weight:600; }} .line {{ fill:none; stroke-width:2.5; }} .dot {{ stroke:none; }} .series-1 {{ stroke:var(--a); fill:var(--a); }} .series-2 {{ stroke:var(--b); fill:var(--b); }} .series-3 {{ stroke:var(--c); fill:var(--c); }}
.table-wrap {{ overflow-x:auto; border:1px solid var(--border); border-radius:12px; background:var(--panel); }} table {{ width:100%; border-collapse:collapse; min-width:760px; }} th,td {{ padding:10px 12px; border-bottom:1px solid var(--border); text-align:left; vertical-align:top; }} th {{ position:sticky; top:0; background:var(--panel); }} tr:last-child td {{ border-bottom:0; }} .badge {{ display:inline-block; padding:2px 8px; border-radius:999px; white-space:nowrap; }} .badge.ok {{ color:var(--ok); background:var(--okbg); }} .badge.bad {{ color:var(--bad); background:var(--badbg); }} .badge.neutral {{ color:var(--neutral); background:var(--neutralbg); }} code {{ background:var(--neutralbg); padding:2px 5px; border-radius:4px; }} pre {{ background:var(--panel); border:1px solid var(--border); border-radius:10px; padding:14px; overflow:auto; }} .callout {{ border-left:4px solid var(--a); padding:10px 14px; background:var(--panel); }}
</style>
</head>
<body>
<main>
<h1>GR-SAKURA Minecraft パフォーマンス記録</h1>
<p class="muted">{escape(data['platform'])} / {escape(data['framebuffer'])}</p>
<div class="metrics">
  <div class="metric"><span>LCD</span><strong>{first_lcd} → {current_lcd} ms</strong><small>{pct_reduction(first_lcd,current_lcd):.1f}%削減 / 約{speedup(first_lcd,current_lcd):.2f}倍</small></div>
  <div class="metric"><span>Renderer RD1</span><strong>{reliable_first['rd1']} → {current['rd1']} ms</strong><small>{pct_reduction(reliable_first['rd1'],current['rd1']):.1f}%削減</small></div>
  <div class="metric"><span>Renderer RD2</span><strong>{reliable_first['rd2']} → {current['rd2']} ms</strong><small>{pct_reduction(reliable_first['rd2'],current['rd2']):.1f}%削減</small></div>
  <div class="metric"><span>現状 RD1 概算</span><strong>{current_lcd+current['rd1']} ms</strong><small>R+L ≒ {fps(current_lcd+current['rd1']):.1f} fps</small></div>
</div>
<div class="callout">現在の概算 R+L: RD0 {current_lcd+current['rd0']} ms ({fps(current_lcd+current['rd0']):.1f} fps) / RD1 {current_lcd+current['rd1']} ms ({fps(current_lcd+current['rd1']):.1f} fps) / RD2 {current_lcd+current['rd2']} ms ({fps(current_lcd+current['rd2']):.1f} fps)。厳密なFRAME値ではなく、RとLの単純合算です。</div>

<h2>LCD転送</h2>
<div class="chart-wrap">{lcd_svg}</div>
<div class="table-wrap"><table><thead><tr><th>段階</th><th>L [ms]</th><th>状態</th></tr></thead><tbody>{rows_lcd}</tbody></table></div>
<p>
24MHz・320×240・RGB565の全画面ビット転送時間は約
<strong>{full_theoretical:.1f} ms</strong>。
現在は全画面の <strong>{transfer_ratio * 100:.0f}%</strong> を転送するため、
理論転送時間は約 <strong>{current_theoretical:.1f} ms</strong>。
実測 {current_lcd} ms はその約
<strong>{current_theoretical/current_lcd*100:.1f}%</strong>
の線速度相当です。
</p>
<h2>3D Renderer</h2>
<div class="chart-wrap">{renderer_svg}</div>
<div class="table-wrap"><table><thead><tr><th>段階</th><th>RD0</th><th>RD1</th><th>RD2</th><th>RD1回転</th><th>状態</th><th>メモ</th></tr></thead><tbody>{rows_renderer}</tbody></table></div>

<h2>試した最適化一覧</h2>
<div class="table-wrap"><table><thead><tr><th>最適化</th><th>結果</th><th>判断</th></tr></thead><tbody>{rows_attempts}</tbody></table></div>

<h2>補助計測</h2>
<div class="table-wrap"><table><thead><tr><th>項目</th><th>値</th><th>判断</th><th>メモ</th></tr></thead><tbody>{rows_micro}</tbody></table></div>

<h2>結果を追加する方法</h2>
<ol>
<li><code>performance_data.json</code> の <code>lcd</code> または <code>renderer</code> 配列に測定値を追加。</li>
<li><code>python3 generate_performance_docs.py</code> を実行。</li>
<li><code>performance_log.md</code> と <code>performance_dashboard.html</code> が再生成されるので確認。</li>
<li>4ファイルをまとめてコミット。</li>
</ol>
<pre><code>{{
  "stage": "Visible block list",
  "rd0": 4,
  "rd1": 11,
  "rd2": 17,
  "rotate_min": 5,
  "rotate_max": 14,
  "status": "採用",
  "note": "visibleFaces != 0 のブロックだけ走査"
}}</code></pre>

<h2>注記</h2>
<ul>{''.join(f'<li>{escape(n)}</li>' for n in data['notes'])}</ul>
</main>
</body>
</html>'''
    HTML_PATH.write_text(html, encoding="utf-8")


def main():
    data = load_data()
    generate_markdown(data)
    generate_html(data)
    print(f"generated: {MD_PATH.name}, {HTML_PATH.name}")


if __name__ == "__main__":
    main()
