"""Compile the actual text extracted from PDF, not just repository files."""
from pathlib import Path
import json, subprocess, tempfile, re
import pymupdf
ROOT=Path(__file__).resolve().parent
groups=json.loads((ROOT/"groups.json").read_text())
doc=pymupdf.open(ROOT/"dist/handbook-preview.pdf")
layout=json.loads((ROOT/"dist/layout.json").read_text())
def norm(s):
    return "\n".join(l.strip() for l in s.splitlines() if l.strip())
def extract(ident):
    first,last=layout[ident]
    pages=[doc[i] for i in range(first,last)]
    for p in pages:
        assert len(p.get_links())==2 and all(l["kind"]==pymupdf.LINK_GOTO for l in p.get_links())
    out="\n".join(p.get_text() for p in pages)
    original=(ROOT/"code"/(ident+".c")).read_text()
    assert norm(out)==norm(original), (ident,norm(out),norm(original))
    return out
template=extract("template")
base=template[:template.index("int main(void)")]
assert all("\ufffd" not in p.get_text() and "\x00" not in p.get_text() for p in doc), "Missing glyph"
assert len(doc[0].get_links())==2*(len(groups)+1)+1
assert len(doc.get_toc())==2*(len(groups)+1)+2
def run(code,body="",input="",expected=None,fail=False):
    with tempfile.TemporaryDirectory() as td:
        c=Path(td)/"main.c"; exe=Path(td)/"main"
        c.write_text(code+"\nint main(void) {\n"+body+"\nreturn 0;\n}\n")
        subprocess.run(["gcc","-std=c99","-Wall","-Wextra","-Werror","-pedantic",str(c),"-lm","-o",str(exe)],check=True)
        r=subprocess.run([str(exe)],input=input,text=True,capture_output=True,timeout=3)
        assert (r.returncode!=0 if fail else r.returncode==0),r
        if expected is not None:assert r.stdout==expected,r
run(base)
run(base,'int a[3]; read_ints(a,3,3); print_ints(a,3," ","\\n");',"1 2 3\n","1 2 3\n")
run(base,'long long a=read_ll(); double b=read_double(); char s[20]; read_word(s,20); char c=read_char(); assert(a==9223372036854775807LL && b==1.5 && !strcmp(s,"abc") && c==\'Z\');',"9223372036854775807 1.5 abc Z")
run(base,"int a[2]; read_ints(a,3,2);","1 2 3",fail=True)
run(base,"read_int();","abc",fail=True)
run(base,"read_int();","",fail=True)
run(base,"read_double();","x",fail=True)
run(base,'int x=read_int(); char c=read_char(); assert(x==12 && c==\'x\');',"12x")
run(base,'int a[2]; read_ints(a,2,2); assert(a[0]==INT_MIN && a[1]==INT_MAX);',"-2147483648 2147483647")
run(base,'long long a[2]; double b[2]; read_lls(a,2,2); read_doubles(b,2,2); assert(a[0]==LLONG_MIN && a[1]==LLONG_MAX && b[0]==1.5 && b[1]==-2.25);',"-9223372036854775808 9223372036854775807 1.5 -2.25")
run(base,"char s[2]; read_word(s,2);","abc",fail=True)
run(base+extract("eof")+extract("line"),'int x; assert(try_read_int(&x) && x==3); char s[20]; read_line(s,20); assert(!strcmp(s,"hello")); assert(!try_read_int(&x));',"3 rest\r\nhello\n  ")
for g in groups:
    run(base+extract(g["id"])+g.get("prelude",""),g["test"],g.get("input",""),g.get("output"))
run(base+"".join(extract(g["id"]) for g in groups if g["id"] not in ("dfs","bfs","records")))
run(base+extract("records"))
print("PDF extraction, links, all selected groups and IO regression checks passed.")
