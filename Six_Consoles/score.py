# coding: utf-8
import subprocess,array,math,random
from pathlib import Path
# speech onset, copies, emitter interval, name, dialogue
events=[
(1.67,1,0,'STREAM DECK','直播控制台！'),
(2.94,1,0,'ANALYZER','分析仪！'),
(4.98,1,0,'STAND','还有显示器支架！'),
(6.41,1,0,'FILTER','声音滤波器！'),
(7.48,6,.171,'MONITORS','六台显示器！'),
(9.43,2,.18,'PEDALS','踏板！'),
(10.43,2,.19,'DRUMS','鼓！'),
(11.93,2,.26,'GUITARS','游戏吉他控制器！'),
(13.64,6,.158,'CONSOLES','六台游戏机！'),
(15.51,10,.108,'COMPUTERS','十台电脑！'),
(17.05,4,.21,'WIRES','一大堆乱七八糟的线！'),
(18.78,2,.23,'SOUND PADS','音效垫！'),
(19.87,2,.19,'SPEAKERS','音箱！'),
(20.88,1,0,'ANTENNA','天线！'),
(21.95,1,0,'SATELLITE','卫星天线！'),
(23.27,1,0,'DOG','狗！'),
(24.15,1,0,'DOG CAM','拍狗的摄像头！'),
(24.96,1,0,'CAT CAM','拍猫的摄像头！'),
(25.86,1,0,'CAT TREE','猫爬架！'),
(26.78,1,0,'CAT DISH','猫饭盆！'),
(27.66,3,.21,'MORE DOGS','还有一堆狗……')]
rate=48000
def samples(path):
 return array.array('h',subprocess.check_output(['ffmpeg','-loglevel','error','-i',path,'-ac','1','-ar',str(rate),'-f','s16le','-']))
src=samples('voice.m4a')
def rms(t):
 j=int(t*rate)
 a=src[max(0,j-970):j+970]
 return (sum(v*v for v in a)/max(1,len(a)))**.5
jaw=[min(1,max(0,(rms(f/30+.026)-280)/6600)**.74) for f in range(1007)]
Path('mouth.txt').write_text(''.join('%.5f\n'%(.18*jaw[max(0,i-1)]+.69*jaw[i]+.13*jaw[i+1]) for i in range(1006)))
print('jaw', [round(sum(jaw[i:i+30])/30,2) for i in range(0,990,30)])
rng=random.Random(123)
fx=[0.]*len(src)
def impact(t,id):
 # downward chirp, hollow impact and short clatter
 freq=85+id*6+rng.randint(-20,30)
 for j in range(-9600,12000):
  u=j/rate
  noise=rng.uniform(-1,1)
  if u<0:v=math.sin(6.283*(320-1200*u)*u)*.022*(1+5*u)
  else:
   v=(.23*math.sin(6.283*u*(freq*.51+95*math.exp(-45*u)))+.12*noise*math.exp(-64*u)) * math.exp(-18*u)
   v+=math.sin(u*freq*34)*.048*math.exp(-30*u)
   if id>=15:v+=.093*math.sin(u*(3300+2100*u))*math.exp(-12*u)
  fx[round(t*rate)+j]+=v
ass=Path('header.txt').read_text(encoding='utf-8-sig')
def stamp(t):return '0:00:%05.2f'%t
def line(a,b,txt):
 global ass
 ass+='Dialogue: 0,'+stamp(a)+','+stamp(b)+',Default,,0,0,0,,'+txt+'\n'
line(.22,1.32,'哥们，哥们……')
items=[]
for k,(a,n,dt,name,cn) in enumerate(events):
 end=events[k+1][0] if k+1<len(events) else 28.91
 line(a,end-.035,r'{\fad(0,55)\fscx120\fscy120\t(0,130,\fscx100\fscy100)}'+cn)
 for j in range(n):
  t=a+.45+j*dt
  items.append('{%.4ff,%d,%d}'%(t,k if k<20 else 15,j))
  impact(t,k)
  if n in (6,10):
   line(t,min(end,t+dt) if j+1<n else end+.04,r'{\an7\pos(57,52)\fnImpact\fs105\bord8\shad6\frz4\c&H39EFFF&}'+str(j+1).zfill(2)+' / '+str(n).zfill(2)+'  '+name)
 if n not in (6,10):
  line(a,end-.04,r'{\an7\pos(57,52)\fnImpact\fs99\bord8\shad6\frz4\c&H39EFFF&\fscx124\fscy124\t(0,155,\fscx100\fscy100)}'+name)
line(29.02,29.5,'对吧？')
line(29.57,31.54,'哥们，他们还得分析……')
line(31.56,33.5,'NASA 的着陆速度啊，哥们！')
Path('subs.ass').write_text(ass,encoding='utf8')
Path('events.h').write_text('static const Drop drops[]={'+',\n'.join(items)+'};\n')
print(len(items),'drops')
buf=array.array('h',(int(max(-32760,min(32760,x*32767))) for x in fx))
# Add the staged rocket landing and blast to the base sound effects.
blast_rng = random.Random(2026)
rumble = 0.0
for sample in range(round(31.28 * rate), len(buf)):
    time_since_impact = sample / rate - 32.02
    noise = blast_rng.uniform(-1, 1)
    rumble = 0.959 * rumble + 0.041 * noise
    t = time_since_impact
    if t < 0:
        extra = (1 + t / 0.74) * (0.09 * math.sin(math.tau * (218 * t - 469 * t * t)) + 0.18 * rumble)
    else:
        pitch = 42 * t + 2 * (1 - math.exp(-19 * t))
        burst = 0.38 * math.sin(math.tau * pitch) + 1.74 * rumble + 0.31 * noise * math.exp(-14 * t)
        extra = burst * math.exp(-4 * t)
        for echo in range(11):
            elapsed = t - 0.11 - echo * 0.068
            if elapsed > 0:
                extra += 0.046 * math.sin((3100 + 681 * echo) * elapsed) * math.exp(-27 * elapsed)
    buf[sample] = round(max(-32000, min(32000, buf[sample] + extra * 32767)))

subprocess.run(['ffmpeg','-y','-loglevel','error','-f','s16le','-ar','48000','-ac','1','-i','-','effects.wav'],input=buf.tobytes(),check=True)
