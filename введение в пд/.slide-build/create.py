from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
from xml.sax.saxutils import escape
import cairo
base=Path('.slide-build/base.py').read_text()
exec(base[base.index('P='):base.index('with ZipFile')])
O=Path('output'); B=Path('.slide-build')
items=[
(64,44,1450,65,48,'152337',True,'Проблема: Хаос в дедлайнах'),
(64,132,1460,95,29,'435067',False,'Студенты тратят время и нервы на ручное отслеживание сроков сдачи,\nно всё равно забывают о дедлайнах.'),
(64,270,640,44,29,'152337',True,'Почему это проблема'),
(64,342,640,38,27,'C4533C',True,'Нет единого источника'),
(64,389,640,74,25,'435067',False,'Информация разбросана по разным\nплатформам и чатам.'),
(64,500,640,38,27,'C4533C',True,'Высокая цена ошибки'),
(64,547,640,74,25,'435067',False,'Из-за путаницы легко пропустить\nсдачу работы.'),
(64,658,640,38,27,'C4533C',True,'Пустая трата времени'),
(64,705,640,108,25,'435067',False,'Вместо учёбы студенты занимаются\n«менеджментом» своих задач.'),
(770,270,740,44,29,'152337',True,'Ситуация студента'),
(1490,840,55,34,23,'8792A2',False,'02')]
rows=[('Сегмент','Студенты с высокой\nучебной нагрузкой',100),('Ситуация\n(Триггер)','Начало семестра или неделя\nсдачи нескольких работ',116),('Задача\n(Job)','«Когда у меня несколько предметов,\nя хочу видеть все дедлайны в одном\nместе, чтобы точно сдать всё вовремя\nи не тратить время на ручной сбор\nинформации».',205),('Текущая\nболь','Информация разрознена, высокая\nтревожность, риск пропустить\nсрок сдачи.',130)]
def tc(txt,bold):
 p=''.join(f'<a:p><a:pPr/><a:r><a:rPr lang="ru-RU" sz="1725" b="{int(bold)}"><a:solidFill><a:srgbClr val="{ "152337" if bold else "435067" }"/></a:solidFill><a:latin typeface="DejaVu Sans"/></a:rPr><a:t>{escape(t)}</a:t></a:r></a:p>' for t in txt.split('\n'))
 return f'<a:tc><a:txBody><a:bodyPr/><a:lstStyle/>{p}</a:txBody><a:tcPr marL="0" marR="114300" marT="114300" marB="76200"><a:solidFill><a:srgbClr val="F6F5F1"/></a:solidFill><a:lnB w="6350"><a:solidFill><a:srgbClr val="DADDE1"/></a:solidFill></a:lnB></a:tcPr></a:tc>'
table=f'<p:graphicFrame><p:nvGraphicFramePr><p:cNvPr id="30" name="Ситуация студента"/><p:cNvGraphicFramePr/><p:nvPr/></p:nvGraphicFramePr><p:xfrm><a:off x="{770*9525}" y="{330*9525}"/><a:ext cx="{766*9525}" cy="{551*9525}"/></p:xfrm><a:graphic><a:graphicData uri="http://schemas.openxmlformats.org/drawingml/2006/table"><a:tbl><a:tblPr/><a:tblGrid><a:gridCol w="{210*9525}"/><a:gridCol w="{556*9525}"/></a:tblGrid>'+''.join(f'<a:tr h="{h*9525}">{tc(l,True)}{tc(t,False)}</a:tr>' for l,t,h in rows)+'</a:tbl></a:graphicData></a:graphic></p:graphicFrame>'
files['ppt/slides/slide1.xml']=f'<p:sld xmlns:p="{P}" xmlns:a="{A}" xmlns:r="{R}"><p:cSld><p:bg><p:bgPr><a:solidFill><a:srgbClr val="F6F5F1"/></a:solidFill><a:effectLst/></p:bgPr></p:bg><p:spTree>{group}'+''.join(shape(i+2,q) for i,q in enumerate(items))+table+'</p:spTree></p:cSld><p:clrMapOvr><a:masterClrMapping/></p:clrMapOvr></p:sld>'
files['ppt/presentation.xml']=files['ppt/presentation.xml'].replace('12192000','15240000').replace('6858000','8572500')
with ZipFile(O/'Хаос в дедлайнах.pptx','w',ZIP_DEFLATED) as z:
 for n,t in files.items(): z.writestr(n,'<?xml version="1.0" encoding="UTF-8" standalone="yes"?>'+t)
s=cairo.ImageSurface(cairo.FORMAT_ARGB32,1600,900); c=cairo.Context(s); c.set_source_rgb(246/255,245/255,241/255); c.paint()
y=330
for l,t,h in rows:
 items.extend([(770,y+12,205,h-12,23,'152337',True,l),(980,y+12,556,h-12,23,'435067',False,t)]); y+=h
for x,y,w,h,size,col,bold,txt in items:
 c.select_font_face('DejaVu Sans',cairo.FONT_SLANT_NORMAL,cairo.FONT_WEIGHT_BOLD if bold else cairo.FONT_WEIGHT_NORMAL); c.set_font_size(size); c.set_source_rgb(*(int(col[i:i+2],16)/255 for i in [0,2,4]))
 for j,line in enumerate(txt.split('\n')):
  assert c.text_extents(line).width<w,(line,c.text_extents(line).width,w)
  c.move_to(x,y+size+j*size*1.15); c.show_text(line)
s.write_to_png(str(B/'preview.png'))
print((O/'Хаос в дедлайнах.pptx').resolve())
