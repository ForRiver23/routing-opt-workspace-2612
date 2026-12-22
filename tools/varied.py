"""Out-of-distribution checks. No dependency on gen_realistic_25 or the solver."""
from math import sqrt
from random import Random

# 4/6 sets use correlated data, plus iid controls and deliberately tied scores.
FAMILIES = ("independent","latent","tiered","metric","funnels","quantized")
# n, arcs/n, availability radius, pin probability, slack, alignment of the witness with a cost sort
CONFIGS = [
    (154,0.7,0.60,0.005,1.30,0.55),
    (285,1.4,0.38,0.040,1.17,0.2),
    (417,3.6,0.26,0.090,1.05,0.25),
    (500,0.1,1.10,0,1.60,0.25),
    (494,1.0,0.42,0.015,1.15,0.85),
    (500,1.9,0.27,0.025,1.07,0.40),
    (443,2.8,0.70,0.006,1.16,0.65),
    (500,4.5,0.15,0.075,1.12,0.25),
    (254,0.0,0.98,0.000,1.40,0.0),
    (320,2.1,0.33,0.030,1.08,0.5),
    (474,0.5,0.55,0.007,1.55,0.0),
    (500,1.8,0.38,0.040,1.03,0.85),
    (180,1.4,0.45,0.010,1.14,0.55),
    (400,2.5,0.27,0.055,1.07,0.0),
    (500,0.5,1.10,0,1.50,0.90),
    (500,1.0,0.75,0.020,1.22,0.0),
    (380,0.3,0.85,0.015,1.60,0.20),
    (411,2.9,0.38,0.016,1.08,0.85),
    (499,1.7,0.27,0.060,1.02,0.65),
    (500,0.2,1.10,0,1.35,0.35),
    (176,1.7,0.35,0.050,1.13,0.35),
    (309,3.0,0.32,0.028,1.14,0.65),
    (457,2.2,0.44,0.020,1.30,0.5),
    (500,0.6,0.58,0.012,1.15,0.10),
]

def decimal(v):
    if v%1000==0: return str(v//1000)
    return f"{v//1000}.{v%1000:03d}"

def generate_case(folder, batch, index):
    n,arcs,rad,fixed,slack,aligned=CONFIGS[index]
    fam=FAMILIES[index//4]
    rng=Random(1212094377+batch*41111+index*71)
    l0=rng.randint(1,200000)
    nodes=list(range(n))
    rows=[]
    for i in nodes:
        p=rng.randint(1,10000)
        o=rng.randint(0,50000)
        if index%4==3:
            p=(p//2500+1)*2300
            o=(o//11000)*11000
        elif index%4==2:
            o=int((1-p/10000.)**1.45*36000+rng.random()*6500)
        rows.append((rng.randint(0,100000),o,p,rng.randint(1,10000)))
    key=sorted(nodes,key=lambda x: rows[x][1]/rows[x][2])
    rank={v:i for i,v in enumerate(key)}
    order=sorted(nodes,key=lambda x: aligned*rank[x]+(1-aligned)*rng.random()*n)
    position={v:i for i,v in enumerate(order,1)}
    edges=set()
    while len(edges)<int(arcs*n):
        if rng.random()<0.56:
            a=rng.randrange(n-1)
            b=rng.randint(a+1,min(n-1,a+n//5))
        else:
            a,b=sorted(rng.sample(nodes,2))
        edges.add((order[a]+1,order[b]+1))
    windows=[]
    for i in nodes:
        k=position[i]
        width=int(rad*n)
        if rng.random()<fixed: windows.append((k,k))
        elif rad>=1: windows.append((1,n))
        else: windows.append((max(1,k-rng.randint(0,width)),min(n,k+rng.randint(0,width))))
    length=l0
    cost=0
    for v in order:
        _,o,p,q=rows[v]
        cost+=length*p+o*q
        length+=o
    budget=int(slack*cost)+1
    assert cost<=budget<=10**15
    features=[(rng.randrange(10),rng.randrange(10),rng.random(),rng.random(),rng.random()) for _ in nodes]
    hot=[set(rng.sample(nodes,rng.randint(4,15))) for _ in nodes]
    g,r=[],[]
    for i in nodes:
        gain,risk=[],[]
        c0,c1,x,y,z=features[i]
        for j in nodes:
            a,b,w,u,v=features[j]
            p,q=rng.random(),rng.random()
            if fam=="independent": s,e=p,q
            elif fam=="latent":
                s=.25*p+.75*(1-abs(z-w))
                e=.45*q+.55*abs(y-u)
            elif fam=="tiered":
                s=.5*p+.5*(c1==a or c0==b)
                e=.45*q+.40*(a!=c0)+.15*abs(x-v)
            elif fam=="metric":
                s=.05*p+.95*(1-sqrt(((x-w)**2+(y-u)**2)*.5))
                e=.12*q+.35*abs(z-v)+.53*abs(x-w)
            elif fam=="funnels":
                s,e=(.70+.30*p,.05*q) if j in hot[i] else (.65*p,.14+.86*q)
            else:
                s,e=(round(3*p)/3,round(4*q)/4)
            if i==j: s=e=0
            gain.append(decimal(round(100000*s)))
            risk.append(decimal(round(1000*e)))
        g.append(" ".join(gain)); r.append(" ".join(risk))
    path=folder/f"alt{batch:02d}_{index+1:02d}_n{n}_{fam}.in"
    with path.open("w",encoding="ascii",newline="\n") as f:
        print(n,l0,budget,file=f)
        for q,o,p,w in rows: print(decimal(q),o,p,w,file=f)
        for line in g+r: print(line,file=f)
        print(len(edges),file=f)
        for e in sorted(edges): print(*e,file=f)
        for lr in windows: print(*lr,file=f)
    return path

def varied(folder,selection):
    first,_,last=selection[3:].partition("-")
    folder.mkdir(exist_ok=True)
    return [generate_case(folder,batch,i) for batch in range(int(first),int(last or first)+1) for i in range(len(CONFIGS))]
