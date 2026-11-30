"""Reference metadata is separate from copyable code; derive signatures from definitions."""
import json
import re
from pathlib import Path

ROOT=Path(__file__).resolve().parent
CATEGORIES=json.loads((ROOT/"categories.json").read_text(encoding="utf-8"))
GROUPS=json.loads((ROOT/"groups.json").read_text(encoding="utf-8"))
TEMPLATE=dict(id="template",title="初始模板",
              symbols=["read_int","read_ll","read_double","read_char","read_word","read_line"],
              summary="常用头文件、基础输入函数和 main。数组输入输出按需复制。",
              requirements="数值按 scanf 规则读取，调用者保证格式与类型范围；字符串容量含 NUL，read_line 跳过所有前导空白（含空行及行首缩进），保留非空白内容之后的同行字符。",
              example='int n = read_int();\nchar s[100];\nread_line(s, 100);')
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
