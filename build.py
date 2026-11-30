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
        chars += Path(__file__).read_text(encoding="utf-8") + str(QUICK_DATA) + "±×"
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
        for ident,tab in QUICK_DATA["tables"].items():
            title=QUICK_TITLES.get(ident,ident)
            if y<150:
                finish()
                text(M,H-48,"语言速查",19)
                link(W-96,H-44,"目录","toc")
                y=H-88
            text(M,y,title,14,BLUE);y-=23
            for row in tab["rows"]:
                s="  |  ".join(str(v).replace("\x60","").replace("$","").replace("\\pm","±").replace("\\times","×") for v in row if v)
                lines=list(wrap(s,W-2*M,9.8))
                if y-len(lines)*15<44:
                    finish()
                    text(M,H-48,"语言速查",19)
                    link(W-96,H-44,"目录","toc")
                    y=H-88
                for ln in lines:
                    text(M,y,ln,9.8);y-=15
                y-=5
            y-=12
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
        # Source pages: vector-only navigation icons and source text, no text headers/footers.
        # Left book icon returns to the matching reference; right list icon to TOC.
        for g in [{"id":"template","title":TEMPLATE_TITLE}]+GROUPS:
            ident=g["id"];raw=(ROOT/"code"/(ident+".c")).read_text(encoding="utf-8")
            lines=raw.rstrip("\n").splitlines()
            begin=page
            for start in range(0,len(lines),57):
                if start==0:
                    key="src_"+ident;c.bookmarkPage(key);c.addOutlineEntry(g["title"]+" · 源码",key,0,False)
                c.setStrokeColor(HexColor(BLUE));c.setLineWidth(1.2)
                x=M;y=H-26
                c.rect(x,y-10,9,12,stroke=1,fill=0);c.rect(x+9,y-10,9,12,stroke=1,fill=0)
                c.linkRect("","ref_"+ident,(x-4,y-15,x+23,y+7),relative=0,thickness=0)
                x=W-M-18
                for i in range(3):c.line(x,y-3*i,x+18,y-3*i)
                c.linkRect("","toc",(x-4,y-15,x+23,y+7),relative=0,thickness=0)
                c.setStrokeColor(HexColor("#d3dce2"));c.line(M,H-46,W-M,H-46)
                for i,line in enumerate(lines[start:start+57]):
                    code_line(line,H-66-i*12.5,9.2)
                finish()
            report[ident]=[begin,page]
        c.save()
        (DIST/"layout.json").write_text(json.dumps(report),encoding="utf-8")
if __name__=="__main__":
    build()
