"""Simulare electrica (ngspice din KiCad) a etajului de iesire: LED (D5) si buzzer + BC547 (D6).
Ipoteze: GPIO ideal 3.3 V, alimentare 5 V, buzzer activ aproximat cu o rezistenta, modele generice BC547B si LED rosu."""
import ctypes as C, os, json
K=r"C:\Program Files\KiCad\10.0"; os.add_dll_directory(K+r"\bin"); os.environ['PATH']=K+r"\bin;"+os.environ['PATH']
ng=C.CDLL(K+r"\bin\ngspice.dll")
class Vec(C.Structure): _fields_=[('name',C.c_char_p),('type',C.c_int),('flags',C.c_short),('re',C.POINTER(C.c_double)),('im',C.c_void_p),('n',C.c_int)]
LOG=[]
S=C.CFUNCTYPE(C.c_int,C.c_char_p,C.c_int,C.c_void_p); X=C.CFUNCTYPE(C.c_int,C.c_int,C.c_bool,C.c_bool,C.c_int,C.c_void_p)
snd=S(lambda s,i,u:(LOG.append(s.decode(errors='replace')),0)[1]); st=S(lambda s,i,u:0); ex=X(lambda *a:0)
ng.ngGet_Vec_Info.restype=C.POINTER(Vec); ng.ngSpice_Init(snd,st,ex,None,None,None,None)
def cmd(c): ng.ngSpice_Command(c.encode())
def vec(n):
    p=ng.ngGet_Vec_Info(n.encode())
    if not p: raise RuntimeError('lipsa '+n+'\n'+'\n'.join(LOG[-15:]))
    v=p.contents; return [v.re[i] for i in range(v.n)]
def run(net,an):
    L=[l.encode() for l in net.strip().split('\n')]+[b'.end',None]; ng.ngSpice_Circ((C.c_char_p*len(L))(*L)); cmd(an)
def net(d5,d6,ibz=30):
    return f"""Alarma PIR
V5 vcc 0 5
VD5 d5 0 {d5}
VD6 d6 0 {d6}
R2 d5 la 220
D1 la 0 LEDR
R1 d6 b 1k
R3 b 0 10k
Vc cb c 0
RBZ vcc cb {5000/ibz}
Q1 c b 0 BC547B
.model BC547B NPN(IS=1.8E-14 ISE=5.0E-14 NF=.9955 NE=1.46 BF=400 BR=35.5 IKF=.14 IKR=.03 ISC=1.72E-13 NC=1.27 NR=1.005 RB=.56 RE=.6 RC=.25 VAF=80 VAR=12.5 CJE=13E-12 TF=.64E-9 CJC=4E-12 TR=50.72E-9)
.model LEDR D(IS=1E-22 N=1.5 RS=6)"""
def op(a,b,i=30):
    run(net(a,b,i),'op'); ic=vec('i(vc)')[0]
    return dict(I_LED_mA=-vec('i(vd5)')[0]*1e3, I_D6_mA=-vec('i(vd6)')[0]*1e3, VBE=vec('b')[0], VCE=vec('c')[0], IC_mA=ic*1e3, V_buzzer=5-vec('c')[0], P_Q1_mW=vec('c')[0]*ic*1e3)
if __name__=='__main__':
    R={'pornit':op(3.3,3.3),'oprit':op(0,0),'sarcina':{i:op(3.3,3.3,i) for i in(10,20,30,40,60,80,100)}}
    run(net('PULSE(0 3.3 10u 10n 10n 40u 100u)','PULSE(0 3.3 10u 10n 10n 40u 100u)'),'tran 20n 80u')
    R['tran']={'t_us':[x*1e6 for x in vec('time')],'d6':vec('d6'),'vce':vec('c'),'ic':[x*1e3 for x in vec('i(vc)')]}
    json.dump(R,open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'rezultate_spice.json'),'w'))
    for k in('pornit','oprit'): print(k,{a:round(b,3) for a,b in R[k].items()})
    for i,r in R['sarcina'].items(): print(i,'mA:',round(r['VCE'],3),'V')
    print('puncte',len(R['tran']['t_us']))
