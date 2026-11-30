"""Reference metadata is separate from copyable code; derive signatures from definitions."""
import json
import re
from pathlib import Path

ROOT=Path(__file__).resolve().parent
CATEGORIES=json.loads((ROOT/"categories.json").read_text(encoding="utf-8"))
GROUPS=json.loads((ROOT/"groups.json").read_text(encoding="utf-8"))
TEMPLATE=dict(id="template",title="初始模板",
              symbols=["read_int","print_int","print_text"],
              summary="七个常用头文件、整数读取、整数和文本输出及 main。其余 IO 按题目需要复制。",
              requirements="数值遵循 scanf 规则，输入须符合格式和 int 范围。end 为输出后缀，可为空字符串。",
              example='int n = read_int();\nprint_int(n, "\\n");')
def signature(source, name):
    pattern=r"(?m)^([A-Za-z_][^\n;{}]*?\b"+re.escape(name)+r"\s*\([^{};]*?\))\s*\{"
    m=re.search(pattern,source)
    if not m:
        raise ValueError("Missing definition: "+name)
    return re.sub(r"\s+"," ",m.group(1)).strip()+";"
def reference_entries(group):
    entries=group.get("entries")
    if not entries:
        entries=[dict(group,summary=group.get("summary",group.get("desc","")))]
    source=(ROOT/"code"/(group["id"]+".c")).read_text(encoding="utf-8")
    return [dict(entry,signatures=[signature(source,n) for n in entry["symbols"]]) for entry in entries]
def validate():
    assert [g["id"] for g in GROUPS]==[i for cat in CATEGORIES for i in cat["groups"]]
    for group in [TEMPLATE,*GROUPS]:
        entries=reference_entries(group)
        assert sorted(n for e in entries for n in e["symbols"])==sorted(group["symbols"]),group["id"]
validate()
