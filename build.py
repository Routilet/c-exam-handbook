"""Manual handbook preview: inherited body typography, categorized references, copyable source."""
from pathlib import Path
import json
import tempfile
from reportlab.pdfgen import canvas
from reportlab.lib.pagesizes import A4
from reportlab.lib.colors import HexColor
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from fonts import embed_cjk
from fontTools.ttLib import TTFont as OutlineFont
from fontTools.pens.basePen import BasePen
from code_highlight import token_runs
from layout import DESIGN, p, code, table
from reference import GROUPS, CATEGORIES, TEMPLATE, reference_entries
import re

ROOT=Path(__file__).resolve().parent
DIST=ROOT/"dist"
W,H=A4
M=42
WIDTH=W-2*M
INK=DESIGN["codeColors"]["text"]
BLUE=DESIGN["headingColors"]["entry"]
CHAPTER=DESIGN["headingColors"]["chapter"]
CATEGORY=DESIGN["headingColors"]["category"]
BROWN="#9a6138"
MUTED="#596b7b"
TEMPLATE_TITLE=TEMPLATE["title"]
TITLE="C 语言考试手册"
SUBTITLE="v1.0.1 · 手动板子"
INTRO="面向熟悉 C 语言的使用者。以初始模板开始答题，按需复制板子；所有程序设计、测试和提交由使用者完成。"
CONVENTIONS=[
    "C99；下标从 0 开始，n 为有效元素数量，capacity 为元素容量（字符串含 NUL）。",
    "初始模板仅包含常用头文件、整数输入及整数和文本输出；其他 IO 按需复制。额外头文件随板子提供。重复引入标准库头文件通常无碍。",
    "数值读取遵循 scanf 规则，调用者保证输入可表示且符合题意。read_line 跳过前导空白；精确保留当前行内容请用 read_rest。",
    "断言检查调用条件，NDEBUG 会禁用断言。不得在断言中执行必须完成的操作；输入失败、内存分配失败与必要容量保护使用显式判断。",
    "板子放在 main 之前，先定义后调用。可自由选择复制范围，辅助函数需一起复制；若复制多个板子出现重复定义，自行保留一份。",
    "部分 PDF 阅读器复制时会丢失行首缩进，可在编辑器中重新格式化；复制后请检查源码。",
    "改编自 Annouimo《C语言考试工具包》v0.7.0；已修改。正文 CC BY 4.0，代码 MIT-0。"
]
QUICK_DATA=json.loads((ROOT/"quick.json").read_text(encoding="utf-8"))
QUICK=[
    ("数据类型与常量","types",["integers","floating","literals"]),
    ("格式化输入输出","io",["io_objects","formatted_io","format_basic","format_variations"]),
    ("数学函数","math",["math_common","integer_abs"]),
    ("字符串操作","strings",["strings"]),
    ("文件与内存","other",["file_io","file_modes","allocation","memory_ops"])
]
QUICK_TITLES=dict(integers="整数类型",floating="浮点类型",literals="常量与字面量",
    io_objects="常用对象与标记",formatted_io="格式化输入输出函数",
    format_basic="基础格式速查",format_variations="常用格式变化",
    math_common="常用数学函数",integer_abs="整数绝对值",strings="字符串函数",
    file_io="文件操作",file_modes="文件打开模式",allocation="分配与释放",memory_ops="内存操作")
GROUP_BY_ID={g["id"]:g for g in GROUPS}
CAT_BY_ID={i:cat for cat in CATEGORIES for i in cat["groups"]}
FIELDS=[("description",""),("parameters","参数"),("returns","返回值"),("requirements","使用条件"),("errors","错误"),("complexity","复杂度")]
def build():
    DIST.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        chars="".join([Path(__file__).read_text(encoding="utf-8"),str(GROUPS),str(CATEGORIES),str(TEMPLATE),str(QUICK_DATA),str(QUICK),str(QUICK_TITLES),
            "±×−·（）–前言使用约定目录返回参考源码板子续类型同法示例参数返回值使用条件错误复杂度函数参考语言速查初始模板页"])
        fontpath=Path(tmp)/"cjk.ttf"
        bold=Path(tmp)/"bold.ttf"
        embed_cjk("/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",fontpath,chars,font_number=2)
        embed_cjk("/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc",bold,chars,bold=True,font_number=2)
        pdfmetrics.registerFont(TTFont("CJK",str(fontpath)))
        pdfmetrics.registerFont(TTFont("CJKBold",str(bold)))
        pdfmetrics.registerFontFamily("CJK",normal="CJK",bold="CJKBold",italic="CJK",boldItalic="CJKBold")
        mono="/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"
        pdfmetrics.registerFont(TTFont("Code",mono))
        c=canvas.Canvas(str(DIST/"handbook-preview.pdf"),pagesize=A4)
        c.setTitle(TITLE+" - "+SUBTITLE)
        c.setAuthor("Annouimo / Routilet")
        report={}
        page=0
        body=False
        section=""
        y=H-M
        def text(x,y,s,size=11,color=INK,font="CJK"):
            c.setFillColor(HexColor(color));c.setFont(font,size);c.drawString(x,y,s)
        def link(x,y,label,target,color=BLUE,size=9,font="CJK"):
            text(x,y,label,size,color,font)
            w=pdfmetrics.stringWidth(label,font,size)
            c.linkRect("",target,(x,y-3,x+w+2,y+size+3),relative=0,thickness=0)
            return w
        def finish():
            nonlocal page
            if body:
                link(M,20,"返回目录","toc",MUTED,8)
                c.setFillColor(HexColor(MUTED));c.setFont("CJK",8)
                c.drawRightString(W-M,20,str(page+1))
            c.showPage();page+=1
        def new_body(title):
            nonlocal y,body,section
            body=True;section=title
            text(M,H-38,title,18,CHAPTER,"CJKBold")
            c.setStrokeColor(HexColor("#d7e0e6"));c.line(M,H-49,W-M,H-49)
            y=H-66
        def next_body():
            finish();new_body(section)
        def ensure(height):
            if y-height<40:next_body()
        def flow(obj,gap=4):
            nonlocal y
            avail=y-40
            w,h=obj.wrapOn(c,WIDTH,avail)
            if h<=avail:
                obj.drawOn(c,M,y-h)
                y-=h+gap
                return
            pieces=obj.splitOn(c,WIDTH,avail)
            if pieces and pieces[0] is not obj:
                for piece in pieces:flow(piece,gap)
                return
            if y>=H-67:raise ValueError("Oversized flowable")
            next_body();flow(obj,gap)
        identifiers={n for g in [TEMPLATE,*GROUPS] for n in g["symbols"]}
        identifiers.update("int long long long double char bool void size_t NUL EOF NULL NDEBUG BigInt Complex Date Time Student Point EXAM_BIGINT_CAP EXAM_ENUM_CAP scanf getchar fgets printf fputs qsort assert main capacity separator digits sign len out key end".split())
        identifiers.update(["long long","unsigned long long","long double"])
        inline_pattern=re.compile(r"(?<![A-Za-z0-9_])(?:"+"|".join(re.escape(x) for x in sorted(identifiers,key=lambda x:(-len(x),x)))+r")(?![A-Za-z0-9_])")
        def mark_code(s):
            parts=re.split(r"(\x60[^\x60]+\x60|\*\*[^*]+\*\*|\$[^$]+\$)",s)
            return "".join(part if i%2 else inline_pattern.sub(lambda m:"\x60"+m.group()+"\x60",part) for i,part in enumerate(parts))
        def paragraph(s,small=False,gap=4):
            flow(p(mark_code(s),small),gap)
        def code_block(s):
            for obj in code(s,compact=True):flow(obj,4)
        def anchor(key,label,level):
            c.bookmarkHorizontalAbsolute(key,y+5)
            c.addOutlineEntry(label,key,level,False)
        def heading(label,key=None,level=1,src=None,space=8):
            nonlocal y
            ensure(60)
            if key:anchor(key,label,level)
            size=13 if level<=1 else 11
            color=CATEGORY if level<=1 else BLUE
            y-=size
            text(M,y,label,size,color,"CJKBold")
            if src:link(W-M-52,y,"查看源码",src,BROWN,9)
            y-=space
        def source_block(lines,y,leading,size=9.2):
            # Draw one continuous text object, not independently positioned
            # syntax tokens. Selection order must match source order.
            obj=c.beginText(M,y)
            obj.setFont("Code",size)
            obj.setFillColor(HexColor(INK))
            obj.setLeading(leading)
            for line in lines:
                if pdfmetrics.stringWidth(line,"Code",size)>WIDTH:
                    raise ValueError("Code line too wide: "+line)
                if line:
                    # ActualText is the literal Unicode source line, including
                    # leading ASCII spaces. Keep one span per line for selection.
                    actual="FEFF"+line.encode("utf-16-be").hex().upper()
                    obj._code.append("/Span << /ActualText <"+actual+"> >> BDC")
                    obj.textLine(line)
                    obj._code.append("EMC")
                else:
                    obj.textLine(line)
            c.drawText(obj)

        # One-page directory: quick-reference categories and grouped reference/source links.
        c.bookmarkPage("toc");c.addOutlineEntry("目录","toc",0,False)
        text(M,H-45,TITLE,23,CHAPTER,"CJKBold")
        text(M,H-65,SUBTITLE,10,MUTED)
        y=H-88
        text(M,y,"开始使用",12,CHAPTER,"CJKBold")
        y-=19
        x=M
        for label,key in [("初始模板","ref_template"),("模板源码","src_template"),("使用约定","conventions")]:
            x+=link(x,y,label,key,size=10)+22
        y-=25
        text(M,y,"语言速查",12,CHAPTER,"CJKBold")
        y-=18
        for label,key,ids in QUICK:
            x=M
            x+=link(x,y,label,"quick_"+key,CATEGORY,9,"CJKBold")+12
            for k in ids:
                w=pdfmetrics.stringWidth(QUICK_TITLES[k],"CJK",8.5)
                if x+w>W-M:x=M+12;y-=13
                x+=link(x,y,QUICK_TITLES[k],"table_"+k,size=8.5)+12
            y-=15
        y-=9
        text(M,y,"函数参考与板子源码",12,CHAPTER,"CJKBold")
        y-=15
        col=(WIDTH-18)/2
        # Preserve whole categories when balancing two columns.
        split=min(range(1,len(CATEGORIES)),key=lambda k:abs(sum(len(v["groups"])+1.5 for v in CATEGORIES[:k])-sum(len(v["groups"])+1.5 for v in CATEGORIES[k:])))
        bottoms=[]
        for colindex,cats in enumerate([CATEGORIES[:split],CATEGORIES[split:]]):
            xx=M+colindex*(col+18);yy=y
            for cat in cats:
                link(xx,yy,cat["title"],"ref_cat_"+cat["id"],CATEGORY,10,"CJKBold")
                yy-=14
                for ident in cat["groups"]:
                    label=GROUP_BY_ID[ident]["title"].replace("算法框架：","")
                    size=9
                    while pdfmetrics.stringWidth(label,"CJK",size)>col-57 and size>7:size-=.25
                    link(xx+5,yy,label,"ref_"+ident,BLUE,size)
                    link(xx+col-37,yy,"源码","src_"+ident,BROWN,8.5)
                    yy-=13
                yy-=4
            bottoms.append(yy)
        y=min(bottoms)
        if y<40:raise ValueError("TOC overflow")
        text(M,24,"点击名称查参考 · 点击源码复制 · Ctrl+F 搜索全文",8,MUTED)
        finish()
        new_body("使用约定")
        anchor("conventions","使用约定",0)
        paragraph(INTRO)
        for s in CONVENTIONS:paragraph(s)
        y-=16
        ensure(170)
        anchor("ref_template","初始模板 · 参考",0)
        heading("初始模板",level=1,src="src_template")
        for e in reference_entries(TEMPLATE):
            paragraph(e["summary"])
            code_block("\n".join(e["signatures"]))
            paragraph("**使用条件**："+e["requirements"],True)
            paragraph("**示例**",True)
            code_block(e["example"])
        finish()
        new_body("语言速查")
        anchor("quick","语言速查",0)
        for label,key,ids in QUICK:
            heading(label,"quick_"+key,1)
            for ident in ids:
                ensure(95)
                heading(QUICK_TITLES[ident],"table_"+ident,2,space=5)
                flow(table(QUICK_DATA["tables"][ident],ident),10)
            if key=="types":
                paragraph("存储大小与范围为常见实现，并非 C99 统一规定；char 的符号和 long double 的表示依平台而定。",True)
            if key=="math":
                for row in QUICK_DATA["indexes"]["math_other"]:
                    paragraph("**"+row["label"]+"**："+row["text"],True)
        finish()
        new_body("函数参考")
        anchor("reference","函数参考",0)
        def entry_blocks(e):
            blocks=[p(mark_code(e["summary"])),*code("\n".join(e["signatures"]),compact=True)]
            for key,label in FIELDS:
                if e.get(key):
                    blocks.append(p(mark_code(("**"+label+"**：" if label else "")+e[key]),True))
            if e.get("prelude"):
                blocks.extend([p("**先定义函数**",True),*code(e["prelude"],compact=True)])
            blocks.extend([p("**示例**",True),*code(e["example"],compact=True)])
            if e.get("variantNote"):blocks.append(p(mark_code(e["variantNote"]),True))
            return blocks
        def height(blocks):
            return sum(obj.wrapOn(c,WIDTH,H)[1]+4 for obj in blocks)
        def reserve(amount):
            ensure(min(amount,H-110))
        def render_entry(e):
            for block in entry_blocks(e):flow(block,4)
        def group_lead(g):
            entries=reference_entries(g)
            return height(entry_blocks(entries[0]))+35+(20 if len(entries)>1 else 0)
        for cat in CATEGORIES:
            reserve(group_lead(GROUP_BY_ID[cat["groups"][0]])+25)
            heading(cat["title"],"ref_cat_"+cat["id"],1)
            for ident in cat["groups"]:
                g=GROUP_BY_ID[ident];entries=reference_entries(g)
                reserve(group_lead(g))
                anchor("ref_"+ident,g["title"]+" · 参考",2)
                heading(g["title"],level=2,src="src_"+ident)
                for e in entries:
                    if len(entries)>1:
                        reserve(height(entry_blocks(e))+24)
                        heading(e["title"],"entry_"+e["id"],3,src="src_"+ident,space=5)
                    render_entry(e)
                    y-=4
                c.setStrokeColor(HexColor("#d7e0e6"));c.line(M,y,W-M,y);y-=13
        finish()
        body=False
        # Vector outlines ensure labels and navigation are visible but not selectable.
        class CanvasPen(BasePen):
            def __init__(self, gs, path):
                super().__init__(gs);self.path=path
            def _moveTo(self,p):self.path.moveTo(*p)
            def _lineTo(self,p):self.path.lineTo(*p)
            def _curveToOne(self,a,b,d):self.path.curveTo(*a,*b,*d)
            def _closePath(self):self.path.close()
        outline=OutlineFont(str(fontpath))
        cmap=outline.getBestCmap(); gs=outline.getGlyphSet()
        units=outline["head"].unitsPerEm
        def vector_label(x,y,s,size,color=BLUE):
            c.saveState();c.setFillColor(HexColor(color));c.translate(x,y);c.scale(size/units,size/units)
            for ch in s:
                name=cmap[ord(ch)];glyph=gs[name];path=c.beginPath()
                glyph.draw(CanvasPen(gs,path));c.drawPath(path,stroke=0,fill=1)
                c.translate(glyph.width,0)
            c.restoreState()
        def source_page():
            vector_label(M,H-29,"板子源码",12,INK)
            vector_label(W-M-50,H-29,"返回目录",10,BLUE)
            c.linkRect("","toc",(W-M-53,H-35,W-M,H-17),relative=0,thickness=0)
            c.setStrokeColor(HexColor("#d3dce2"));c.line(M,H-42,W-M,H-42)
            return H-61
        y=source_page()
        c.bookmarkPage("source")
        c.addOutlineEntry("板子源码","source",0,False)
        for g in [{"id":"template","title":TEMPLATE_TITLE}]+GROUPS:
            ident=g["id"];raw=(ROOT/"code"/(ident+".c")).read_text(encoding="utf-8")
            lines=raw.rstrip("\n").splitlines();pos=0;report[ident]=[]
            leading=11.1 if ident=="template" else 12.5
            while pos<len(lines):
                available=int((y-25-44)/leading)+1
                remaining=len(lines)-pos
                if available<8 or (pos==0 and remaining<=56 and remaining>available) or (pos==0 and remaining>available and available<20):
                    finish();y=source_page();available=int((y-32-44)/leading)+1
                if pos==0:
                    key="src_"+ident;c.bookmarkHorizontalAbsolute(key,y+14)
                    if ident=="template":
                        c.addOutlineEntry(g["title"]+" · 源码",key,1,False)
                    else:
                        cat=CAT_BY_ID[ident]
                        if ident==cat["groups"][0]:
                            ck="src_cat_"+cat["id"]
                            c.bookmarkHorizontalAbsolute(ck,y+14)
                            c.addOutlineEntry(cat["title"],ck,1,False)
                        c.addOutlineEntry(g["title"]+" · 源码",key,2,False)
                label=((CAT_BY_ID[ident]["title"]+" · ") if ident!="template" else "")+g["title"]+("（续）" if pos else "")
                vector_label(M,y,label,12,BROWN)
                vector_label(W-M-52,y,"返回参考",10,BLUE)
                c.linkRect("","ref_"+ident,(W-M-55,y-4,W-M,y+12),relative=0,thickness=0)
                c.setStrokeColor(HexColor("#e0e6ea"));c.line(M,y-7,W-M,y-7)
                y-=25
                count=min(remaining,int((y-44)/leading)+1)
                if count<remaining:
                    # Prefer blank-line/function boundaries and avoid one-line tails.
                    if remaining-count<8: count-=8-(remaining-count)
                    candidates=[k for k in range(max(8,count-9),count+1)
                                if pos+k<len(lines) and not lines[pos+k].strip()]
                    if candidates:count=candidates[-1]
                first=y
                source_block(lines[pos:pos+count],y,leading,9.2)
                last=y-(count-1)*leading
                report[ident].append([page,H-first-11,H-last+4])
                pos+=count;y=last-32
                if pos<len(lines):
                    finish();y=source_page()
            if ident=="template":
                finish();y=source_page()
        finish()
        outline.close()
        c.save()
        (DIST/"layout.json").write_text(json.dumps(report),encoding="utf-8")
if __name__=="__main__":
    build()
