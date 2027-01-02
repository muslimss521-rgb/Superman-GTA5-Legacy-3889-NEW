"""Read the RSC7 v46 single-sequence layouts used by the BlackWhite assets."""
from pathlib import Path
import math, struct, re, zlib, glob
roles="""
custom_anim — Отключён после посадки
Jump_Start — Исключён по выбору автора
Jump_air — Исключён по выбору автора
Landing_Fist LandingSoft/LandingHard/LandingSuperBoost Посадка с опорой на кулак по Ctrl, включая Boost и SuperBoost
Kneeling_Tired LandingSoft/LandingHard/LandingSuperBoost Падение после прыжка или посадка со старым V4 без Landing_Fist
Levitate_Entrance — Отключён при взлёте
Levitate_Idle TakeOff/HoverIdle/HoverUp/HoverDown/SoftDescent Взлёт, зависание и вертикальное движение, снижение по X
Levitate_Forward HoverForward/FlightNormal W
Levitate_Backward HoverBackward S
Levitate_Turn_Left HoverLeft/FlightTurnLeft A
Levitate_Turn_Right HoverRight/FlightTurnRight D
Levitate_Turn_Back Hover Разворот камеры в отрицательном направлении
Levitate_Turn_Forward Hover Разворот камеры в положительном направлении
Flying_Forward FlightAscend/FlightDescend/Boost Крутой подъём и пикирование с клавишей высоты
Flying_Accelerate BoostStart/Boost Разгон и полёт с W + Shift
Flying_Backward BoostExit/Brake Отпускание Shift и торможение
Flying_Turn_Left Boost Левый манёвр
Flying_Turn_Right Boost Правый манёвр
Flying_Turn_Back Boost Отрицательный разворот
Flying_Turn_Forward Boost Положительный разворот
Flying_Forward_Super SuperBoost Крутой подъём и пикирование с клавишей высоты
Flying_Accelerate_Super SuperBoostStart/SuperBoost W + двойной Shift
Flying_Backward_Super Brake Ручное торможение со сверхзвука по S
Flying_Turn_Left_Super SuperBoost Левый манёвр
Flying_Turn_Right_Super SuperBoost Правый манёвр
Flying_Turn_Back_Super SuperBoost Отрицательный разворот
Flying_Turn_Forward_Super SuperBoost Положительный разворот
charge Charge Нажатие пробела на земле
launch Jump Короткий пробел, суперпрыжок
takeoff TakeOff Удержание пробела до порога взлёта
hover HoverIdle Нет ввода в воздухе
hover_forward HoverForward W до перехода в полёт
hover_back HoverBackward S после торможения
hover_left HoverLeft A на малой скорости
hover_right HoverRight D на малой скорости
hover_up HoverUp Пробел в зависании
hover_down HoverDown Ctrl в зависании
hover_to_flight FlightStart Удержание W
flight FlightNormal Прямой полёт
flight_left FlightTurnLeft Поворот влево
flight_right FlightTurnRight Поворот вправо
flight_climb FlightAscend Подъём
flight_dive FlightDescend Пикирование
flight_brake Brake Торможение из полёта
boost Boost W + Shift
boost_left Boost Левый манёвр на ускорении
boost_right Boost Правый манёвр на ускорении
boost_climb Boost Подъём на ускорении
boost_dive Boost Пикирование на ускорении
boost_brake Brake Торможение из ускорения
superboost SuperBoost W + двойной Shift
superboost_left SuperBoost Левый манёвр на сверхзвуке
superboost_right SuperBoost Правый манёвр на сверхзвуке
superboost_climb SuperBoost Подъём на сверхзвуке
superboost_dive SuperBoost Пикирование на сверхзвуке
superboost_brake Brake Торможение со сверхзвука
boost_in BoostStart Начало ускорения
boost_out BoostExit Выход в полёт
superboost_in SuperBoostStart Вход в сверхзвук
superboost_out BoostExit Снижение до ускорения
land SoftTouchdown/LandingSoft/LandingHard Посадка на ноги по X, резервный клип для Ctrl
superboost_to_land LandingSuperBoost Контакт после сверхзвукового снижения
impact — Отключён для сохранения скорости
recover LandingRecovery/Recovery Подъём из низкой позы или восстановление после удара
hover_anim HoverIdle Резервный отдельный словарь
boost_anim Boost Резервный отдельный словарь
superboost_anim SuperBoost Резервный отдельный словарь
"""
mapping={x[0]:x[1:] for x in (line.split(' ',2) for line in roles.strip().splitlines())}
rows=['# Измерения YCD','',
 'Время в секундах из интервала клипа и скорости. Режим выбран по назначению и совпадению поз, а не по флагу движка. Движение персонажа задаёт скорость сущности. Во всех последовательностях число ссылок Root Motion равно нулю. В Levitate_Idle высота корня выровнена по первому кадру. Остальные дорожки сохранены.',
 '', 'Углы X/Y в градусах для начального и конечного кватернионов корня в порядке Y·X. Z в метрах. Размах — максимальное отклонение от первого кадра по позиции и вращению. Шов — наибольшее отличие первого и последнего кадров среди всех локальных дорожек. Кости 0 и 11816 проверены на каждом кадре. Проверка не учитывает пропорции игровой модели.',
 '', 'AirStop удерживает конец торможения, LandingPrepare задаёт заход по Ctrl до контакта. Grounded и Disabled освобождают слой. По Ctrl в V4 после Landing_Fist управление возвращается игре. Мягкая посадка по X использует land. Таблица старого словаря также показывает резервные назначения.']
seen=set()
timing=["// Generated from RSC7 clip intervals by buildtools/audit.py"]
for f in sorted(glob.glob('anims/*')):
 d=zlib.decompress(open(f,'rb').read()[16:],-15)
 rows.extend(["", "## "+Path(f).stem,"","|Клип|Состояние|Условие|Сек / кадры|Режим|X/Y начало → конец|Z начало → конец|Размах Root м/°|Размах Pelvis м/°|Шов м/°|","|---|---|---|---|---|---|---|---|---|---|"])
 def u(fmt,i):return struct.unpack_from('<'+fmt,d,i)
 def ptr(i):return u('Q',i)[0]-0x50000000
 for m in re.finditer(rb'pack:/([a-zA-Z_]+)\.clip',d):
  name=m[1].decode()
  c=d.index(struct.pack('<Q',0x50000000+m.start()))-24
  a=ptr(c+80)
  start,end,rate=u('fff',c+88)
  frames,limit,duration=u('HHf',a+20)
  seq=ptr(ptr(a+64));bones=ptr(a+80);n=u('H',a+88)[0]
  size=u('I',seq+12)[0];nf,stride=u('HH',seq+22)
  data=seq+32;meta=data+size+stride*nf
  types=u('9H',meta)
  assert nf==frames and not d[seq+31] and u('H',a+72)[0]==1
  assert abs((end-start)/rate-duration)<.001 and not sum(types[5:7]+types[8:])
  tracks=[u('HBB',bones+4*i)[:2] for i in range(n)]
  assert all(t in (0,1) for _,t in tracks)
  offsets=meta+18
  pos=data
  poses=[{} for _ in range(nf)]
  packed=[int.from_bytes(d[k:k+stride],'little') for k in range(data+size,meta,stride)] if stride else []
  bit=0
  def missing(v):return math.sqrt(max(0,1-sum(x*x for x in v)))
  for typ,num in enumerate(types):
   for j in range(num):
    i,k=divmod(u('H',offsets+2*j)[0],4)
    track=tracks[i]
    if typ<2:
     q=list(u('3f',pos));pos+=12
     if typ==0:q.append(missing(q))
     for pose in poses:pose[track]=q
    elif typ in (3,4):
     if typ==4:
      bits,scale,base=u('Iff',pos);pos+=12
     else:bits=32
     for pose,raw in zip(poses,packed):
      v=(raw>>bit)&((1<<bits)-1)
      x=base+scale*v if typ==4 else struct.unpack('<f',struct.pack('<I',v))[0]
      pose.setdefault(track,[0.]*(3 if typ==4 else 3+track[1]))[k]=x
     bit+=bits
    elif typ==7:
     for pose in poses:
      q=pose[track];q.insert(k,missing(q))
    else:raise ValueError(typ)
   offsets+=((num+3)//4)*8
  assert bit<=stride*8 and pos==data+size
  def delta(a,b):
   if len(a)==3:return math.dist(a,b)
   return math.degrees(2*math.acos(min(1,abs(sum(x*y for x,y in zip(a,b)))/math.sqrt(sum(x*x for x in a)*sum(y*y for y in b)))))
  def span(key):return max(delta(poses[0][key],p[key]) for p in poses)
  def seam(t):return max(delta(poses[0][k],poses[-1][k]) for k in tracks if k[1]==t)
  def fmt(v):return ','.join('%0.3f'%x for x in v)
  def tilt(p):
   x,y,z,w=p[0,1]
   return round(math.degrees(2*math.atan2(x,w)),2),round(math.degrees(2*math.atan2(y,w)),2)
  assert all(len(p)==n and all(math.isfinite(x) for q in p.values() for x in q)
             and all(abs(sum(x*x for x in q)-1)<.002 for (_,t),q in p.items() if t==1) for p in poses)
  if name=='Levitate_Idle':
   assert len({pose[0,0][2] for pose in poses})==1, 'Idle height varies across frames'
   assert any(span(k)>.001 for k in tracks if k[0]!=0 and k[1]==1), 'Idle body animation is static'
  assert name not in seen
  seen.add(name)
  timing.append('{"%s",%d},'%(name,round(1000*(end-start)/rate)))
  state,role=mapping[name]
  mode='цикл' if seam(0)<.001 and seam(1)<.05 else 'один раз'
  if name=='impact':mode='выключен'
  if Path(f).stem=='gtaxdev@flight_v4':
   mode='цикл'
   if name.startswith('Jump') or name in ('custom_anim','Levitate_Entrance'):mode='выключен'
   elif state in ('Brake','BoostExit/Brake','TakeOff','LandingRecovery','LandingSoft/LandingHard/LandingSuperBoost') or '_Turn_Back' in name or '_Turn_Forward' in name:mode='один раз'
  first,last=poses[0],poses[-1]
  rows.append(f'|{name}|{state}|{role}|{duration:.3f} / {frames}|{mode}|{tilt(first)} → {tilt(last)}|'
              f'{first[0,0][2]:.3f} → {last[0,0][2]:.3f}|'
              f'{fmt([span((0,t)) for t in (0,1)])}|{fmt([span((11816,t)) for t in (0,1)])}|{fmt([seam(0),seam(1)])}|')
assert seen==mapping.keys()
Path('docs/YCD.md').write_text('\n'.join(rows)+'\n',encoding='utf-8')
Path('tests/durations.inc').write_text('\n'.join(timing)+'\n',encoding='utf-8')
