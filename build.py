"""Build a PDF-only development preview. Source pages contain only C text."""
from pathlib import Path
import json
import tempfile
from reportlab.pdfgen import canvas
from reportlab.lib.pagesizes import A4
from reportlab.lib.colors import HexColor
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from pygments.lexers import CLexer
from pygments.token import Keyword, Name, Number, String, Comment
from fonts import embed_cjk
from fontTools.ttLib import TTFont as OutlineFont
from fontTools.pens.basePen import BasePen
import re

ROOT = Path(__file__).resolve().parent
GROUPS = json.loads((ROOT/"groups.json").read_text(encoding="utf-8"))
DIST = ROOT/"dist"
W,H = A4
M = 42
INK = "#203549"
BLUE = "#25668c"
BROWN = "#9a6138"
MUTED = "#596b7b"
PAPER = "#f2f5f7"
TEMPLATE_TITLE = "初始模板"
TITLE = "C 语言考试手册"
SUBTITLE = "开发预览 · 全量迁移"
INTRO = "仅供开发审查。复制初始模板，再将需要的板子放到 main 之前；重复定义自行去除。"
CONVENTIONS = [
    "C99；下标从 0 开始，n 为有效元素数量，capacity 为元素容量（字符串含 NUL）。",
    "常用标准库已包含在模板中。断言不得包含必须执行的操作；NDEBUG 会禁用断言。",
    "输入函数统一使用；混用 scanf、getchar、fgets 时，整行读取状态需要自行处理。输出可使用 printf。",
    "数组、指针均显式传入容量。调用者负责保证有效内存、数值范围与使用条件。",
    "源码按功能组组织，可自由选择复制范围；同组辅助函数先于调用者。",
    "改编自 Annouimo《C语言考试工具包》v0.7.0；已修改。正文 CC BY 4.0，代码 MIT-0。"
]
TEMPLATE_SIGS = [
    "int read_int(void);", "long long read_ll(void);", "double read_double(void);",
    "void read_ints(int *a, int n, size_t capacity);",
    "void read_lls(long long *a, int n, size_t capacity);",
    "void read_doubles(double *a, int n, size_t capacity);",
    "char read_char(void);", "void read_word(char *s, size_t capacity);",
    "void print_ints(const int *a, int n, const char *separator, const char *end);",
    "void print_lls(const long long *a, int n, const char *separator, const char *end);",
    "void print_doubles(const double *a, int n, int digits, const char *separator, const char *end);"
]
QUICK_DATA=json.loads((ROOT/"quick.json").read_text(encoding="utf-8"))
QUICK_TITLES = dict(integers="整数类型", floating="浮点类型", literals="常量与字面量", io_objects="常用对象与标记", formatted_io="格式化输入输出", format_basic="基础格式速查", format_variations="常用格式变化", math_common="常用数学函数", integer_abs="整数绝对值", strings="字符串函数", file_io="文件操作", file_modes="文件打开模式", allocation="分配与释放", memory_ops="内存操作")
QUICK = [
    ("格式控制符", "%d int    %lld long long    %lf scanf double    %f printf double"),
    ("字符串", "strlen(s)    strcmp(a,b)    strcpy(dest,src)    strstr(s,sub)"),
    ("内存", "memcpy(dest,src,n)    memmove(dest,src,n)    memset(p,0,n)"),
    ("数学", "sqrt(x)    fabs(x)    pow(x,y)    ceil(x)    floor(x)"),
    ("断言", "assert(n >= 0);  不在断言中执行有副作用的必要操作。")
]
def build():
    DIST.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        chars = TITLE+SUBTITLE+INTRO+"".join(CONVENTIONS)+str(QUICK)+str(GROUPS)+"目录初始模板语言速查函数参考源码返回模板用法开发预览第一阶段仅示意尚未覆盖全部条目常用标准库高频输入输出完整签名示例数组容量精度分隔符结束符阅读源文件源码页仅代码图标左返回参考右返回目录页版"
        chars += Path(__file__).read_text(encoding="utf-8") + str(QUICK_DATA) + "±×⁰¹²³⁴⁵⁶⁷⁸⁹⁻⁺续返回参考目录板子源码"
        fontpath=Path(tmp)/"cjk.ttf"
        embed_cjk("/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",fontpath,chars)
        pdfmetrics.registerFont(TTFont("CJK",str(fontpath)))
        pdfmetrics.registerFont(TTFont("Mono","/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"))
        c=canvas.Canvas(str(DIST/"handbook-preview.pdf"),pagesize=A4)
        c.setTitle(TITLE+" - "+SUBTITLE)
        c.setAuthor("Annouimo / Routilet")
        report={}
        page=0
        def text(x,y,s,size=11,color=INK,font="CJK"):
            c.setFillColor(HexColor(color));c.setFont(font,size);c.drawString(x,y,s)
        def wrap(s,maxwidth,size=10.5,font="CJK"):
            line=""
            for ch in s:
                if pdfmetrics.stringWidth(line+ch,font,size)>maxwidth and line:
                    yield line;line=""
                line+=ch
            if line:yield line
        def para(s,y,size=10.5,color=INK):
            for line in wrap(s,W-2*M,size):
                text(M,y,line,size,color);y-=size*1.65
            return y
        def link(x,y,label,target,color=BLUE):
            text(x,y,label,10,color)
            c.linkRect("",target,(x,y-4,x+pdfmetrics.stringWidth(label,"CJK",10)+3,y+13),relative=0,thickness=0)
        def finish():
            nonlocal page
            c.showPage();page+=1
        def top(title,key,src=None):
            c.bookmarkPage(key);c.addOutlineEntry(title,key,0,False)
            text(M,H-48,title,19)
            link(W-96,H-44,"目录","toc")
            if src:link(W-164,H-44,"源码",src,BROWN)
            c.setStrokeColor(HexColor("#d3dce2"));c.line(M,H-62,W-M,H-62)
        def code_line(line,y,size=9.2):
            if pdfmetrics.stringWidth(line,"Mono",size)>W-2*M:
                raise ValueError("Code line too wide: "+line)
            x=M
            for _,tok,s in CLexer().get_tokens_unprocessed(line):
                color=INK
                if tok in Keyword:color="#7954a2"
                elif tok in String:color="#9b4f31"
                elif tok in Number:color="#287b63"
                elif tok in Name.Function:color=BLUE
                text(x,y,s,size,color,"Mono");x+=pdfmetrics.stringWidth(s,"Mono",size)
        def code_ref(lines,y):
            for ln in lines:
                for part in wrap(ln,W-2*M,8.7,"Mono"):
                    text(M,y,part,8.7,INK,"Mono");y-=13
            return y
        c.bookmarkPage("toc");c.addOutlineEntry("目录","toc",0,False)
        text(M,H-52,TITLE,24);text(M,H-80,SUBTITLE,12,MUTED)
        y=para(INTRO,H-108,10)-10
        text(M,y,"目录",16);y-=24
        items=[{"id":"template","title":TEMPLATE_TITLE}]+GROUPS
        half=(len(items)+1)//2
        col=(W-2*M-16)/2
        y0=y
        for i,g in enumerate(items):
            x=M+(col+16)*(i//half); yy=y0-23*(i%half)
            text(x,yy,g["title"],9.1)
            link(x+col-66,yy,"参考","ref_"+g["id"])
            link(x+col-32,yy,"源码","src_"+g["id"],BROWN)
        y=y0-23*half-4
        link(M,y,"语言速查","quick")
        y-=28
        for s in CONVENTIONS:
            y=para(s,y,8.9,MUTED)-3
        if y<30:raise ValueError("TOC overflow")
        finish()
        top("语言速查","quick")
        y=H-88
        superscript=str.maketrans("0123456789-+","⁰¹²³⁴⁵⁶⁷⁸⁹⁻⁺")
        def format_cell(v):
            s=str(v).replace("\x60","").replace("$","").replace("\\pm","±").replace("\\times","×")
            return re.sub(r"\^\{([-+0-9]+)\}",lambda m:m.group(1).translate(superscript),s)
        def next_quick():
            finish()
            text(M,H-48,"语言速查",19)
            link(W-96,H-44,"目录","toc")
            c.setStrokeColor(HexColor("#d3dce2"));c.line(M,H-62,W-M,H-62)
            return H-88
        for ident,tab in QUICK_DATA["tables"].items():
            title=QUICK_TITLES.get(ident,ident)
            cols=tab["columns"]; n=len(cols)
            fractions={2:[.32,.68],3:[.41,.18,.41],4:[.20,.17,.34,.29]}.get(n,[1/n]*n)
            widths=[(W-2*M)*v for v in fractions]
            def cells(row):
                return [list(wrap(format_cell(v),w-12,9.0)) or [""] for v,w in zip(row,widths)]
            def row_height(ls):
                return 13*max(map(len,ls))+10
            def draw_row(ls,yy,header=False,alternate=False):
                h=row_height(ls);x=M
                if header or alternate:
                    c.setFillColor(HexColor("#e4edf3" if header else "#f4f6f8"))
                    c.rect(M,yy-h,W-2*M,h,stroke=0,fill=1)
                for cell,w in zip(ls,widths):
                    for k,line in enumerate(cell):
                        text(x+6,yy-14-k*13,line,9.0,BLUE if header else INK)
                    x+=w
                c.setStrokeColor(HexColor("#d3dce2"));c.setLineWidth(.4)
                c.line(M,yy-h,W-M,yy-h)
                return yy-h
            head=cells(cols)
            rows=[cells(row) for row in tab["rows"]]
            if y-24-row_height(head)-row_height(rows[0])<45:
                y=next_quick()
            text(M,y,title,13,BLUE);y-=18
            y=draw_row(head,y,header=True)
            for idx,ls in enumerate(rows):
                if y-row_height(ls)<45:
                    y=next_quick()
                    text(M,y,title+"（续）",13,BLUE);y-=18
                    y=draw_row(head,y,header=True)
                y=draw_row(ls,y,alternate=idx%2==1)
            y-=25
        finish()
        top(TEMPLATE_TITLE+" · 参考","ref_template","src_template")
        y=para("常用标准库与高频 IO；其他 IO 功能从后续源码页按需复制。",H-90)-12
        y=code_ref(TEMPLATE_SIGS,y)-14
        y=para("数值读取直接使用 scanf，须保证数值可表示且格式符合题意；读取失败时终止。容量显式传入；digits 为非负小数位数。",y)-10
        y=code_ref(["int n = read_int();","int a[1000];","read_ints(a, n, 1000);",'print_ints(a, n, " ", "\\n");'],y)
        finish()
        y=0
        for g in GROUPS:
            # Keep each reference group together, with precise section destinations.
            needed=90+sum(1 for _ in wrap(g["desc"],W-2*M,10.5))*17.4
            needed+=sum(sum(1 for _ in wrap(ln,W-2*M,8.7,"Mono"))*13 for ln in g["sigs"]+g["example"].splitlines())
            if y-needed<44:
                if y:finish()
                text(M,H-48,"函数参考",19)
                link(W-96,H-44,"目录","toc")
                c.setStrokeColor(HexColor("#d3dce2"));c.line(M,H-62,W-M,H-62)
                y=H-88
            key="ref_"+g["id"]
            c.bookmarkHorizontalAbsolute(key,y+20);c.addOutlineEntry(g["title"]+" · 参考",key,0,False)
            text(M,y,g["title"],14,BLUE)
            link(W-96,y,"源码","src_"+g["id"],BROWN)
            y-=24
            y=para(g["desc"],y)-8
            y=code_ref(g["sigs"],y)-8
            text(M,y,"示例",10,BLUE);y-=17
            y=code_ref(g["example"].splitlines(),y)-12
            c.setStrokeColor(HexColor("#e0e6ea"));c.line(M,y,W-M,y)
            y-=24
        finish()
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
        for g in [{"id":"template","title":TEMPLATE_TITLE}]+GROUPS:
            ident=g["id"];raw=(ROOT/"code"/(ident+".c")).read_text(encoding="utf-8")
            lines=raw.rstrip("\n").splitlines();pos=0;report[ident]=[]
            while pos<len(lines):
                available=int((y-32-44)/12.5)+1
                remaining=len(lines)-pos
                if available<8 or (pos==0 and remaining<=56 and remaining>available) or (pos==0 and remaining>available and available<20):
                    finish();y=source_page();available=int((y-32-44)/12.5)+1
                if pos==0:
                    key="src_"+ident;c.bookmarkHorizontalAbsolute(key,y+14)
                    c.addOutlineEntry(g["title"]+" · 源码",key,0,False)
                label=g["title"]+("（续）" if pos else "")
                vector_label(M,y,label,12,BROWN)
                vector_label(W-M-52,y,"返回参考",10,BLUE)
                c.linkRect("","ref_"+ident,(W-M-55,y-4,W-M,y+12),relative=0,thickness=0)
                c.setStrokeColor(HexColor("#e0e6ea"));c.line(M,y-7,W-M,y-7)
                y-=25
                count=min(remaining,int((y-44)/12.5)+1)
                if count<remaining:
                    # Prefer blank-line/function boundaries and avoid one-line tails.
                    if remaining-count<8: count-=8-(remaining-count)
                    candidates=[k for k in range(max(8,count-9),count+1)
                                if pos+k<len(lines) and not lines[pos+k].strip()]
                    if candidates:count=candidates[-1]
                first=y
                for i,line in enumerate(lines[pos:pos+count]):
                    code_line(line,y-i*12.5,9.2)
                last=y-(count-1)*12.5
                report[ident].append([page,H-first-11,H-last+4])
                pos+=count;y=last-32
                if pos<len(lines):
                    finish();y=source_page()
        finish()
        outline.close()
        c.save()
        (DIST/"layout.json").write_text(json.dumps(report),encoding="utf-8")
if __name__=="__main__":
    build()
