"""Compile the actual text extracted from PDF, not just repository files."""
from pathlib import Path
import json, subprocess, tempfile, re
import pymupdf
from reference import CATEGORIES, GROUPS, TEMPLATE, reference_entries
ROOT=Path(__file__).resolve().parent
groups=json.loads((ROOT/"groups.json").read_text())
doc=pymupdf.open(ROOT/"dist/handbook-preview.pdf")
layout=json.loads((ROOT/"dist/layout.json").read_text())
def norm(s):
    return "\n".join(l for l in s.splitlines() if l.strip())
outlines={title:p-1 for _,title,p in doc.get_toc()}
titles={"template":"初始模板",**{g["id"]:g["title"] for g in groups}}
def extract(ident):
    pieces=[]
    for page,top,bottom in layout[ident]:
        p=doc[page]
        links=p.get_links()
        assert any(l["kind"]==pymupdf.LINK_GOTO and l["page"]==0 for l in links)
        assert any(l["kind"]==pymupdf.LINK_GOTO and l["page"]==outlines[titles[ident]+" · 参考"] for l in links)
        pieces.append(p.get_text(clip=pymupdf.Rect(0,top,p.rect.width,bottom)))
    out="\n".join(pieces)
    original=(ROOT/"code"/(ident+".c")).read_text()
    assert norm(out)==norm(original), (ident,norm(out),norm(original))
    return out
template=extract("template")
assert len(layout["template"])==1, "Template must fit one source page"
assert len(norm(template).splitlines()) == 18
assert "\n    // TODO\n    return 0;" in template
assert "\n    int x;\n    if (scanf" in template, "Missing indentation"
# All source-page text must be accounted for by extracted code regions.
for page in {v[0] for regions in layout.values() for v in regions}:
    p=doc[page]
    regions=sorted([v for rr in layout.values() for v in rr if v[0]==page],key=lambda v:v[1])
    parts=[p.get_text(clip=pymupdf.Rect(0,a,p.rect.width,b)) for _,a,b in regions]
    assert norm(p.get_text())==norm("\n".join(parts)), "Non-code selectable text on source page"
    # Independent extraction engines and reading orders must agree on
    # complete source lines; PyMuPDF alone missed a real reader defect.
    for mode in ("-raw","-layout",None):
        r=subprocess.run(["pdftotext",*([mode] if mode else []),"-f",str(page+1),"-l",str(page+1),
                          str(ROOT/"dist/handbook-preview.pdf"),"-"],
                         capture_output=True,text=True,check=True)
        assert norm(r.stdout)==norm("\n".join(parts)), (mode,page+1,r.stdout)
    spans=[l["spans"] for b in p.get_text("dict")["blocks"]
           if "lines" in b for l in b["lines"]]
    assert all(len(v)==1 for v in spans), ("Fragmented source line",page+1)

base=template[:template.index("int main(void)")]
for p in doc:
    s=p.get_text()
    assert "\ufffd" not in s and "\x00" not in s, ("Missing glyph",p.number+1,repr(s))
toc=doc.get_toc()
assert toc[0][1]=="目录" and max(row[0] for row in toc)>=4
assert len(doc[0].get_links())>=2*(len(groups)+1)+len(CATEGORIES)+14
for g in [TEMPLATE,*GROUPS]:
    assert g["title"]+" · 参考" in outlines and g["title"]+" · 源码" in outlines
    assert any(l["kind"]==pymupdf.LINK_GOTO and l["page"]==outlines[g["title"]+" · 参考"] for l in doc[0].get_links())
    assert any(l["kind"]==pymupdf.LINK_GOTO and l["page"]==outlines[g["title"]+" · 源码"] for l in doc[0].get_links())
assert any("三角函数" in p.get_text() for p in doc)
# Check that signatures and quick-reference cells retain the shared syntax palette.
def page_colors(p):
    return {s["color"] for b in p.get_text("dict")["blocks"] if "lines" in b for l in b["lines"] for s in l["spans"]}
palette={int(v[1:],16) for v in json.loads((ROOT/"design.json").read_text())["codeColors"].values()}
assert len(page_colors(doc[outlines["初始模板 · 参考"]]) & palette)>=4
assert len(page_colors(doc[outlines["格式化输入输出函数"]]) & palette)>=4
def run(code,body="",input="",expected=None,fail=False):
    with tempfile.TemporaryDirectory() as td:
        c=Path(td)/"main.c"; exe=Path(td)/"main"
        c.write_text(code+"\nint main(void) {\n"+body+"\nreturn 0;\n}\n")
        subprocess.run(["gcc","-std=c99","-Wall","-Wextra","-Werror","-pedantic",str(c),"-lm","-o",str(exe)],check=True)
        r=subprocess.run([str(exe)],input=input,text=True,capture_output=True,timeout=3)
        assert (r.returncode!=0 if fail else r.returncode==0),r
        if expected is not None:assert r.stdout==expected,r
run(base)
run(base,'int x=read_int(); print_int(x," "); print_text("ok","\\n");',"8","8 ok\n")
run(base+extract("read_arrays")+extract("double_io")+extract("print_arrays"),'int a[3]; read_ints(a,3,3); print_ints(a,3," ","\\n");',"1 2 3\n","1 2 3\n")
run(base+extract("ll_io")+extract("double_io")+extract("string_io")+extract("char_io"),'long long a=read_ll(); double b=read_double(); char s[20]; read_word(s,20); char c=read_char(); assert(a==9223372036854775807LL && b==1.5 && !strcmp(s,"abc") && c==\'Z\');',"9223372036854775807 1.5 abc Z")
run(base+extract("read_arrays"),"int a[2]; read_ints(a,3,2);","1 2 3",fail=True)
run(base,"read_int();","abc",fail=True)
run(base,"read_int();","",fail=True)
run(base+extract("double_io"),"read_double();","x",fail=True)
run(base+extract("char_io"),'int x=read_int(); char c=read_char(); assert(x==12 && c==\'x\');',"12x")
run(base+extract("read_arrays")+'\n#include <limits.h>\n','int a[2]; read_ints(a,2,2); assert(a[0]==INT_MIN && a[1]==INT_MAX);',"-2147483648 2147483647")
run(base+extract("read_arrays")+'\n#include <limits.h>\n','long long a[2]; double b[2]; read_lls(a,2,2); read_doubles(b,2,2); assert(a[0]==LLONG_MIN && a[1]==LLONG_MAX && b[0]==1.5 && b[1]==-2.25);',"-9223372036854775808 9223372036854775807 1.5 -2.25")
run(base+extract("string_io"),"char s[2]; read_word(s,2);","abc",fail=True)
run(base+extract("eof")+extract("line")+extract("string_io"),'int x; assert(try_read_int(&x) && x==3); char s[20]; read_line(s,20); assert(!strcmp(s,"rest")); read_line(s,20); assert(!strcmp(s,"hello")); assert(!try_read_int(&x));',"3 rest\r\nhello\n  ")
run(base+extract("string_io"),'char s[20]; int n=read_int(); assert(n==3); read_line(s,20); assert(!strcmp(s,"hello world")); read_line(s,20); assert(!strcmp(s,"next"));',"3 \r\n \n  hello world\r\n next")
run(base+extract("string_io"),"char s[2]; read_line(s,2);","abc",fail=True)
def board(g):
    return "".join(extract(i) for i in g.get("requires",[]))+extract(g["id"])
for g in groups:
    run(base+board(g)+g.get("prelude",""),g["test"],g.get("input",""),g.get("output"))
run(base+"".join(extract(g["id"]) for g in groups if g["id"] not in ("dfs","bfs","records")))
run(base+extract("records"))
# The displayed examples are complete snippets, compiled with the exact extracted board.
def compile_example(g,e):
    source="" if g["id"]=="template" else board(g)
    src=base+source+"\n"+e.get("prelude","")+"\nint main(void) {\n"+e["example"]+"\nreturn 0;\n}\n"
    with tempfile.TemporaryDirectory() as td:
        path=Path(td)/"example.c";path.write_text(src)
        r=subprocess.run(["gcc","-std=c99","-pedantic-errors","-fsyntax-only",str(path)],capture_output=True,text=True)
        assert r.returncode==0,(g["id"],e["id"],r.stderr,src)
for g in [TEMPLATE,*GROUPS]:
    for e in reference_entries(g):compile_example(g,e)
print("PDF extraction, links, highlighting, all displayed examples and board regressions passed.")
