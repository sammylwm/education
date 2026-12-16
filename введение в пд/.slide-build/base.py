from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
from xml.sax.saxutils import escape
import cairo
O=Path('/home/sammy/it/vvpd_bot/output'); B=Path('/tmp/vvpd-slide-build')
P='http://schemas.openxmlformats.org/presentationml/2006/main'; A='http://schemas.openxmlformats.org/drawingml/2006/main'; R='http://schemas.openxmlformats.org/officeDocument/2006/relationships'
# A typography-only composition. All text remains editable in PowerPoint.
items=[
(60,38,1160,36,22,'78B8FF',False,'ПРЕДПОЛОЖИТЕЛЬНЫЙ ПРОДУКТОВЫЙ РЕЗУЛЬТАТ'),
(60,90,1160,66,45,'FFFFFF',True,'Учебный помощник в Telegram'),
(60,165,1140,58,25,'C8D3E5',False,'Расписание и общие дедлайны группы в одном чате'),
(60,258,330,40,27,'78B8FF',True,'01  Студент'),
(60,312,360,120,23,'FFFFFF',False,'Выбирает группу и пишет:\n«Сдать лабу по физике\nдо пятницы»'),
(455,258,345,40,27,'78B8FF',True,'02  ИИ'),
(455,312,355,150,23,'FFFFFF',False,'Выделяет предмет,\nзадание и срок. Учитывает\nрасписание, распознаёт\nповторные задания.'),
(870,258,350,40,27,'78B8FF',True,'03  Бот'),
(870,312,350,150,23,'FFFFFF',False,'Сохраняет дедлайн\nдля группы. Показывает\nпары и задания на день\nили неделю.'),
(455,478,755,62,19,'C8D3E5',False,'Если предмет неясен, бот уточняет его. Без указанной\nдаты ИИ выбирает ближайшее занятие по предмету.'),
(60,580,1140,34,25,'78B8FF',True,'Ожидаемый эффект'),
(60,626,1140,46,27,'FFFFFF',False,'Меньше поиска в переписках и меньше пропущенных сроков'),
]
def shape(i,q):
 x,y,w,h,size,col,bold,txt=q
 paras=''.join(f'<a:p><a:pPr><a:lnSpc><a:spcPct val="115000"/></a:lnSpc></a:pPr><a:r><a:rPr lang="ru-RU" sz="{size*75}" b="{int(bold)}"><a:solidFill><a:srgbClr val="{col}"/></a:solidFill><a:latin typeface="DejaVu Sans"/><a:cs typeface="DejaVu Sans"/></a:rPr><a:t>{escape(t)}</a:t></a:r><a:endParaRPr lang="ru-RU" sz="{size*75}"/></a:p>' for t in txt.split('\n'))
 return f'<p:sp><p:nvSpPr><p:cNvPr id="{i}" name="Text {i}"/><p:cNvSpPr txBox="1"/><p:nvPr/></p:nvSpPr><p:spPr><a:xfrm><a:off x="{x*9525}" y="{y*9525}"/><a:ext cx="{w*9525}" cy="{h*9525}"/></a:xfrm><a:prstGeom prst="rect"><a:avLst/></a:prstGeom><a:noFill/><a:ln><a:noFill/></a:ln></p:spPr><p:txBody><a:bodyPr wrap="none" lIns="0" rIns="0" tIns="0" bIns="0"/><a:lstStyle/>{paras}</p:txBody></p:sp>'
group='<p:nvGrpSpPr><p:cNvPr id="1" name=""/><p:cNvGrpSpPr/><p:nvPr/></p:nvGrpSpPr><p:grpSpPr><a:xfrm><a:off x="0" y="0"/><a:ext cx="0" cy="0"/><a:chOff x="0" y="0"/><a:chExt cx="0" cy="0"/></a:xfrm></p:grpSpPr>'
def rels(entries): return '<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">'+''.join(f'<Relationship Id="rId{i}" Type="{R}/{t}" Target="{v}"/>' for i,t,v in entries)+'</Relationships>'
files={
'[Content_Types].xml':'<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types"><Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/><Default Extension="xml" ContentType="application/xml"/>'+''.join(f'<Override PartName="/{n}" ContentType="application/vnd.openxmlformats-officedocument.presentationml.{t}+xml"/>' for n,t in [('ppt/presentation.xml','presentation.main'),('ppt/slides/slide1.xml','slide'),('ppt/slideMasters/slideMaster1.xml','slideMaster'),('ppt/slideLayouts/slideLayout1.xml','slideLayout')])+'</Types>',
'_rels/.rels':rels([(1,'officeDocument','ppt/presentation.xml')]),
'ppt/presentation.xml':f'<p:presentation xmlns:p="{P}" xmlns:a="{A}" xmlns:r="{R}"><p:sldMasterIdLst><p:sldMasterId id="2147483648" r:id="rId2"/></p:sldMasterIdLst><p:sldIdLst><p:sldId id="256" r:id="rId1"/></p:sldIdLst><p:sldSz cx="12192000" cy="6858000"/><p:notesSz cx="6858000" cy="9144000"/></p:presentation>',
'ppt/_rels/presentation.xml.rels':rels([(1,'slide','slides/slide1.xml'),(2,'slideMaster','slideMasters/slideMaster1.xml')]),
'ppt/slides/slide1.xml':f'<p:sld xmlns:p="{P}" xmlns:a="{A}" xmlns:r="{R}"><p:cSld><p:bg><p:bgPr><a:solidFill><a:srgbClr val="101C30"/></a:solidFill><a:effectLst/></p:bgPr></p:bg><p:spTree>{group}'+''.join(shape(i+2,q) for i,q in enumerate(items))+'</p:spTree></p:cSld><p:clrMapOvr><a:masterClrMapping/></p:clrMapOvr></p:sld>',
'ppt/slides/_rels/slide1.xml.rels':rels([(1,'slideLayout','../slideLayouts/slideLayout1.xml')]),
'ppt/slideLayouts/slideLayout1.xml':f'<p:sldLayout xmlns:p="{P}" xmlns:a="{A}" xmlns:r="{R}" type="blank" preserve="1"><p:cSld name="Blank"><p:spTree>{group}</p:spTree></p:cSld><p:clrMapOvr><a:masterClrMapping/></p:clrMapOvr></p:sldLayout>',
'ppt/slideLayouts/_rels/slideLayout1.xml.rels':rels([(1,'slideMaster','../slideMasters/slideMaster1.xml')]),
'ppt/slideMasters/slideMaster1.xml':f'<p:sldMaster xmlns:p="{P}" xmlns:a="{A}" xmlns:r="{R}"><p:cSld><p:spTree>{group}</p:spTree></p:cSld><p:clrMap accent1="accent1" accent2="accent2" accent3="accent3" accent4="accent4" accent5="accent5" accent6="accent6" bg1="lt1" bg2="lt2" folHlink="folHlink" hlink="hlink" tx1="dk1" tx2="dk2"/><p:sldLayoutIdLst><p:sldLayoutId id="2147483649" r:id="rId1"/></p:sldLayoutIdLst><p:txStyles><p:titleStyle/><p:bodyStyle/><p:otherStyle/></p:txStyles></p:sldMaster>',
'ppt/slideMasters/_rels/slideMaster1.xml.rels':rels([(1,'slideLayout','../slideLayouts/slideLayout1.xml')])}
with ZipFile(O/'product_result.pptx','w',ZIP_DEFLATED) as z:
 for n,t in files.items(): z.writestr(n,'<?xml version="1.0" encoding="UTF-8" standalone="yes"?>'+t)
# Render the same native text layout for visual inspection and provide a PDF copy.
for fmt in ['png','pdf']:
 s=cairo.ImageSurface(cairo.FORMAT_ARGB32,1280,720) if fmt=='png' else cairo.PDFSurface(str(O/'product_result.pdf'),1280,720)
 c=cairo.Context(s); c.set_source_rgb(16/255,28/255,48/255); c.paint()
 for x,y,w,h,size,col,bold,txt in items:
  c.select_font_face('DejaVu Sans',cairo.FONT_SLANT_NORMAL,cairo.FONT_WEIGHT_BOLD if bold else cairo.FONT_WEIGHT_NORMAL); c.set_font_size(size)
  c.set_source_rgb(*(int(col[i:i+2],16)/255 for i in [0,2,4]))
  for j,line in enumerate(txt.split('\n')):
   assert c.text_extents(line).width < w,(line,c.text_extents(line).width,w)
   c.move_to(x,y+size+j*size*1.15); c.show_text(line)
 if fmt=='png': s.write_to_png(str(B/'preview.png'))
 else: c.show_page()
 s.finish()
print(O/'product_result.pptx')
