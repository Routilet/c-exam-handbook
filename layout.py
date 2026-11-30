"""Body layout inherited from C Exam Kit v0.7.0, adapted for manual boards."""
import html
import json
import re
from pathlib import Path
from reportlab.lib import colors
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import ParagraphStyle
from reportlab.platypus import Paragraph, LongTable, TableStyle
from code_highlight import highlight_lines

DESIGN=json.loads((Path(__file__).parent/"design.json").read_text(encoding="utf-8"))
WIDTH=A4[0]-84
INK=colors.HexColor(DESIGN["codeColors"]["text"])
PALE=colors.HexColor("#edf3f7")
RULE=colors.HexColor("#d7e0e6")

def escape(s):
    return html.escape(str(s))

def code_markup(s, preserve_spaces=False):
    return "<font name='Code'>"+"<br/>".join(highlight_lines(s,DESIGN["codeColors"]))+"</font>"

def inline(s):
    # Only interpret math/markup outside literal code.
    parts=re.split(r"(\x60[^\x60]+\x60|\*\*[^*]+\*\*)",str(s))
    def plain(value):
        value=escape(value.replace(r"\pm","±").replace(r"\times","×").replace("$",""))
        return re.sub(r"\^\{([^}]+)\}",r"<super>\1</super>",value)
    return "".join(code_markup(part[1:-1]) if part.startswith("\x60") and part.endswith("\x60")
        else "<b>"+plain(part[2:-2])+"</b>" if part.startswith("**") and part.endswith("**")
        else plain(part) for part in parts).replace("\n","<br/>")

def style(name, size, leading, **kwargs):
    return ParagraphStyle(name, fontName=kwargs.pop("fontName","CJK"), fontSize=size, leading=leading,
        textColor=kwargs.pop("textColor",INK), wordWrap=kwargs.pop("wordWrap","CJK"), **kwargs)

def p(s, small=False):
    return Paragraph(inline(s),style("body",9 if small else 10.5,12.5 if small else 15,spaceAfter=4))

def code(s, terminal=False, compact=False):
    # One compact searchable code block per 12 lines; no orphaned short examples.
    lines=s.expandtabs(4).splitlines()
    highlighted=highlight_lines(s.expandtabs(4),DESIGN["codeColors"]) if not terminal else [escape(l).replace(" ","&#160;") for l in lines]
    result=[]
    for i in range(0,len(lines),12):
        markup="<br/>".join(line or "&#160;" for line in highlighted[i:i+12])
        result.append(Paragraph(markup,ParagraphStyle("code",fontName="Code",fontSize=8,
            leading=9.3 if compact else 10.7,textColor=colors.white if terminal else INK,backColor=colors.HexColor("#25313e") if terminal else PALE,borderPadding=4,leftIndent=4,
            rightIndent=4,spaceBefore=3,spaceAfter=4,splitLongWords=True,
            allowWidows=0,allowOrphans=0)))
    return result

TABLE_RATIOS={
    "integers":[.19,.13,.37,.31],"floating":[.19,.15,.43,.23],
    "formatted_io":[.48,.13,.39],"file_io":[.47,.13,.40],
    "math_common":[.41,.16,.43],"strings":[.48,.13,.39],
    "memory_ops":[.46,.13,.41],"allocation":[.43,.15,.42],
    "integer_abs":[.42,.23,.35],"literals":[.20,.35,.45],
    "format_basic":[.15,.10,.17,.15,.13,.14,.16],
    "format_variations":[.15,.24,.27,.34],
}
def table(data,key=None):
    rows=[]
    for i,row in enumerate([data["columns"],*data["rows"]]):
        cells=[]
        for v in row:
            markup=inline(v)
            # Code-only cells wrap at spaces rather than arbitrary characters.
            code_only=bool(re.fullmatch(r"\x60[^\x60]+\x60",v))
            cells.append(Paragraph(markup,style("cell",8,11,fontName="CJKBold" if i==0 else "CJK",
                wordWrap=None if code_only else "CJK",spaceAfter=0,splitLongWords=True)))
        rows.append(cells)
    n=len(rows[0])
    ratios=TABLE_RATIOS.get(key,{2:[.28,.72],3:[.43,.17,.40],4:[.16,.15,.34,.35]}.get(n,[1/n]*n))
    t=LongTable(rows,colWidths=[WIDTH*x for x in ratios],repeatRows=1,hAlign="LEFT")
    t.setStyle(TableStyle([("BACKGROUND",(0,0),(-1,0),PALE),("GRID",(0,0),(-1,-1),.3,RULE),
        ("ROWBACKGROUNDS",(0,1),(-1,-1),[colors.white,colors.HexColor("#f7f9fa")]),
        ("VALIGN",(0,0),(-1,-1),"TOP"),("LEFTPADDING",(0,0),(-1,-1),5),
        ("RIGHTPADDING",(0,0),(-1,-1),5),("TOPPADDING",(0,0),(-1,-1),3),
        ("BOTTOMPADDING",(0,0),(-1,-1),3)]))
    return t

