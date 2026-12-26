#!/usr/bin/env python3
"""Course map drawings: the line of every map, fitted to the original picture, drawn as strokes of constant width.

The originals were drawn as strokes too, so a pixel's brightness depends only on its distance to the line. The line is moved
until that holds everywhere (Gauss-Newton), with a bending cost that grows only linearly in a corner, so corners stay sharp and
straights do not wobble. Start: the drawing that exists (course maps), or the licence's own road (license_User*.bin, .mpnt) with
the place in mapfits.tsv. Widths, colours and opacity (race_style, licence, course) were measured on the originals.
Usage: mapline.py --work DIR [--vol DIR] [--out DIR] NAME... | ALL
--work holds rows.tsv and orig/ (tools/hdart/extract.cpp, inventory.py), --vol the extracted GT.VOL. Needs numpy and Pillow."""
import argparse, math, os, re, struct, sys
from multiprocessing import Pool
from collections import deque
from pathlib import Path
import numpy as np
from PIL import Image
HERE=Path(__file__).resolve().parent
ap=argparse.ArgumentParser(); ap.add_argument('--work',type=Path,required=True); ap.add_argument('--vol',type=Path); ap.add_argument('--out',type=Path,default=HERE.parent.parent/'assets/hdart'); ap.add_argument('names',nargs='+')
OPT=ap.parse_args(); OUT=OPT.out
rows={}
for l in open(OPT.work/'rows.tsv'):
    p=l.rstrip('\n').split('\t')
    if 'course_map' in p[0] and p[0].startswith('piece_gt5m'): rows[p[0].split('/')[1]+'/'+Path(p[0]).stem]=OPT.work/'orig'/(p[5].split('/')[-1]+'.png')
F={}
for l in open(HERE/'mapfits.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0]=='license_course_map_menu': F[p[1]]=p
# ---- pictures and lines
def img(n):
    a=np.asarray(Image.open(rows[n]).convert('RGBA')).astype(float); return a[...,0]*a[...,3]/255,a[...,3]
def dpath(n):
    s=(OUT/(n+'.svg')).read_text(); d=re.search(r'<path d="([^"]+)"',s).group(1)
    v=[float(x) for x in re.findall(r'-?\d+\.?\d*(?:e-?\d+)?',d)]; z=np.array(v[0::2])+1j*np.array(v[1::2])
    out=[z[:1]]; t=np.linspace(0,1,5)[1:]
    for i in range(1,len(z)-2,3):
        a,b,c,e=z[i-1],z[i],z[i+1],z[i+2]; out.append((1-t)**3*a+3*(1-t)**2*t*b+3*(1-t)*t*t*c+t**3*e)
    return np.concatenate(out),d.rstrip().endswith('Z')
def resample(z,h,closed):
    q=np.concatenate([z,z[:1]]) if closed else z
    s=np.concatenate([[0],np.cumsum(abs(np.diff(q)))]); keep=np.concatenate([[True],np.diff(s)>1e-9]); s=s[keep]; q=q[keep]
    n=max(8,int(round(s[-1]/h))); t=np.linspace(0,s[-1],n+(0 if closed else 1),endpoint=not closed)
    return np.interp(t,s,q.real)+1j*np.interp(t,s,q.imag)
def profile(d,v,edges,lo):
    c=(edges[:-1]+edges[1:])/2; m=np.array([np.median(v[(d>=a)&(d<b)]) if ((d>=a)&(d<b)).sum()>4 else np.nan for a,b in zip(edges[:-1],edges[1:])])
    ok=~np.isnan(m); m=np.interp(c,c[ok],m[ok]); m=np.convolve(np.pad(m,1,'edge'),[.25,.5,.25],'valid'); return c,m
# ---- a line of one or more pieces, with the white (raced) part marked
class Cur:  # list of pieces: (z,white flag,closed)
    def __init__(s,ps): s.ps=ps; s.pack()
    def pack(s):
        s.z=np.concatenate([p[0] for p in s.ps]); s.w=np.concatenate([p[1] for p in s.ps]); nx=[]; pv=[]; o=0
        for z,w,c in s.ps:
            n=len(z); i=np.arange(n); a=i+1; b=i-1
            if c: a%=n; b%=n
            else: a[-1]=-1-o; b[0]=-1-o
            nx.append(a+o); pv.append(b+o); o+=n
        s.nx=np.concatenate(nx); s.pv=np.concatenate(pv)
    def resample(s,h):
        out=[]
        for z,w,c in s.ps:
            q=np.append(z,z[0]) if c else z; ww=np.append(w,w[0]) if c else w; t=np.concatenate([[0],np.cumsum(abs(np.diff(q)))]); k=np.concatenate([[True],np.diff(t)>1e-9]); q,ww,t=q[k],ww[k],t[k]
            n=max(4,int(round(t[-1]/h))); u=np.linspace(0,t[-1],n+(0 if c else 1),endpoint=not c); out.append((np.interp(u,t,q.real)+1j*np.interp(u,t,q.imag),np.interp(u,t,ww),c))
        s.ps=out; s.pack()
    def move(s,d):
        o=0; out=[]
        for z,w,c in s.ps: out.append((z+d[o:o+len(z)],w,c)); o+=len(z)
        s.ps=out; s.pack()
def nearc(P,C):
    i=np.where(C.nx>=0)[0]; j=C.nx[i]; a=C.z[i]; e=C.z[j]-a; l2=np.maximum(abs(e)**2,1e-12)
    best=np.full(len(P),1e9); K=np.zeros(len(P),int); T=np.zeros(len(P))
    for lo in range(0,len(P),4000):
        p=P[lo:lo+4000,None]; q=np.clip(((p-a)*np.conj(e)).real/l2,0,1); d=abs(p-(a+q*e)); k=d.argmin(1); r=np.arange(len(k)); best[lo:lo+4000]=d[r,k]; K[lo:lo+4000]=k; T[lo:lo+4000]=q[r,k]
    f=a[K]+T*e[K]; return best,i[K],j[K],T,f
def ramp(t): # border fade, distance to the picture edge (px)
    x=[0,.5,1.5,2.5,3.5,4.5,5.5,6.5,7.5,8.5,9.5,10.5,12]; y=[.05,.09,.18,.31,.45,.60,.73,.83,.90,.945,.975,.99,1]
    return np.interp(t,x,y)
def fitl(C,L,A,lam=.8,k0=.12,h=.7,iters=40,rmax=6.0):
    H_,W_=L.shape; mx=ramp(np.minimum(np.arange(W_)+.5,W_-np.arange(W_)-.5)); my=ramp(np.minimum(np.arange(H_)+.5,H_-np.arange(H_)-.5)); M_=np.outer(my,mx).ravel()
    P=((np.arange(W_)+.5)[None]+1j*(np.arange(H_)+.5)[:,None]).ravel(); k=M_>.4; P=P[k]; l=L.ravel()[k]/M_[k]; a=A.ravel()[k]/M_[k]; ed=np.arange(0,rmax+1.01,.2)
    for it in range(iters):
        C.resample(h); z=C.z; n=len(z); d,i,j,t,f=nearc(P,C); m=d<rmax; d,i,j,t,f=d[m],i[m],j[m],t[m],f[m]; p=P[m]; ll=l[m]; aa=a[m]
        wh=(C.w[i]*(1-t)+C.w[j]*t); W1=wh>.5; mix=(wh>.02)&(wh<.98)
        nr=(p-f)/np.maximum(d,1e-6); tg=np.where(C.nx>=0,z[C.nx],z)-np.where(C.pv>=0,z[C.pv],z); nz=1j*tg/np.maximum(abs(tg),1e-9)
        gi=-(nr*np.conj(nz[i])).real*(1-t); gj=-(nr*np.conj(nz[j])).real*t; M=np.zeros((n,n)); r=np.zeros(n); R=[]
        for v,w0,cl in ((ll,1.,(W1,~W1)),(aa,.5,(np.ones(len(d),bool),))):
            for g in cl:
                g=g&~mix
                if g.sum()<40: continue
                c,pr=profile(d[g],v[g],ed,0); dr=np.gradient(pr,c); res=np.interp(d[g],c,pr)-v[g]; s=np.interp(d[g],c,dr); w=w0/(1+(res/.25)**2); Ji=s*gi[g]; Jj=s*gj[g]; I,J=i[g],j[g]
                np.add.at(M,(I,I),w*Ji*Ji); np.add.at(M,(J,J),w*Jj*Jj); np.add.at(M,(I,J),w*Ji*Jj); np.add.at(M,(J,I),w*Ji*Jj); np.add.at(r,I,-w*Ji*res); np.add.at(r,J,-w*Jj*res)
                if w0==1.: R.append(res)
        D=np.zeros((n,n)); q=np.where((C.nx>=0)&(C.pv>=0))[0]; D[q,q]=-2; D[q,C.nx[q]]+=1; D[q,C.pv[q]]+=1
        dz=D@z; kap=abs(dz)/h**2; wk=lam/np.sqrt(1+(kap/k0)**2)/h**3; Dx=D*nz.real[None]; Dy=D*nz.imag[None]
        M+=Dx.T@(wk[:,None]*Dx)+Dy.T@(wk[:,None]*Dy); r-=Dx.T@(wk*dz.real)+Dy.T@(wk*dz.imag); M+=np.eye(n)*.02
        u=np.clip(np.linalg.solve(M,r),-.8,.8); C.move(u*nz); inside=(z.real>4)&(z.real<W_-4)&(z.imag>4)&(z.imag<H_-4)
        if it>15 and abs(u[inside]).max()<.01: break
    R=np.concatenate(R); return C,float(np.sqrt((R**2).mean())),float(np.percentile(abs(R),99))
def segs(z,closed):
    b=np.roll(z,-1)
    return (z,b,np.arange(len(z)),(np.arange(len(z))+1)%len(z)) if closed else (z[:-1],b[:-1],np.arange(len(z)-1),np.arange(1,len(z)))
def near(P,z,closed):
    a,b,i,j=segs(z,closed); e=b-a; l2=np.maximum(abs(e)**2,1e-12)
    q=np.clip(((P[:,None]-a)*np.conj(e)).real/l2,0,1); d=abs(P[:,None]-(a+q*e)); k=d.argmin(1); r=np.arange(len(P)); t=q[r,k]
    f=a[k]+t*e[k]; return d[r,k],i[k],j[k],t,f
def fit(z,closed,L,A,mask=None,level=None,lam=1.2,k0=.12,h=.7,iters=40,rmax=4.6,fixed=None,verbose=False,smooth0=1.):
    """L premultiplied brightness, A alpha (0..1). level(s-index array)->local core brightness for licence maps."""
    H_,W_=L.shape; X=(np.arange(W_)+.5)[None]+1j*(np.arange(H_)+.5)[:,None]; P=X.ravel(); l=L.ravel(); a=A.ravel()
    if mask is not None: keep=mask.ravel()>.35; P=P[keep]; l=l[keep]/mask.ravel()[keep]; a=a[keep]/mask.ravel()[keep]
    ed=np.arange(0,rmax+1.01,.2)
    for it in range(iters):
        z=resample(z,h,closed); n=len(z)
        d,i,j,t,f=near(P,z,closed); m=d<rmax; d=d[m]; i=i[m]; j=j[m]; t=t[m]; f=f[m]; p=P[m]; ll=l[m]; aa=a[m]
        g=np.ones(len(d)) if level is None else level(f)
        ln=np.minimum(ll/g,1.3)
        cl,pl=profile(d,ln,ed,0); ca,pa=profile(d,aa,ed,0)
        dl=np.gradient(pl,cl); da=np.gradient(pa,ca)
        nr=(p-f)/np.maximum(d,1e-6)             # d(dist)/d(point) = -nr
        tg=(np.roll(z,-1)-np.roll(z,1)) if closed else np.gradient(z); nz=1j*tg/np.maximum(abs(tg),1e-9)
        gi=-(nr*np.conj(nz[i])).real*(1-t); gj=-(nr*np.conj(nz[j])).real*t
        M=np.zeros((n,n)); r=np.zeros(n)
        for pr,dr,c,v,w0 in ((pl,dl,cl,ln,1.),(pa,da,ca,aa,.5)):
            res=np.interp(d,c,pr)-v; s=np.interp(d,c,dr); w=w0/(1+(res/.25)**2)
            Ji=s*gi; Jj=s*gj
            np.add.at(M,(i,i),w*Ji*Ji); np.add.at(M,(j,j),w*Jj*Jj); np.add.at(M,(i,j),w*Ji*Jj); np.add.at(M,(j,i),w*Ji*Jj)
            np.add.at(r,i,-w*Ji*res); np.add.at(r,j,-w*Jj*res)
        lm=lam*max(1.,smooth0*(1-it/(iters*.4)))
        D=np.roll(np.eye(n),-1,0)+np.roll(np.eye(n),1,0)-2*np.eye(n)
        if not closed: D[0]=0; D[-1]=0
        dz=D@z; kap=abs(dz)/h**2; wk=lm/np.sqrt(1+(kap/k0)**2)/h**4*h
        Dx=D*nz.real[None]; Dy=D*nz.imag[None]
        M+=Dx.T@(wk[:,None]*Dx)+Dy.T@(wk[:,None]*Dy); r-=Dx.T@(wk*dz.real)+Dy.T@(wk*dz.imag)
        M+=np.eye(n)*.02
        if fixed is not None:
            for q in fixed: M[q,q]+=1e6
        u=np.clip(np.linalg.solve(M,r),-.8,.8); z=z+u*nz
        if verbose: print(it,n,'%.3f'%np.sqrt(np.mean((np.interp(d,cl,pl)-ln)**2)),'%.3f'%abs(u).max())
        if it>iters*.5 and abs(u).max()<.01: break
    d,*_=near(P,z,closed); m=d<rmax
    e=(np.interp(d[m],cl,pl)-np.minimum(l[m]/(1 if level is None else level(near(P[m],z,closed)[4])),1.3))
    return z,(cl,pl,ca,pa),e,P[m]
# ---- licence maps: 160x104, the road around the raced part in grey
W_,H_=160,104
MX=ramp(np.minimum(np.arange(W_)+.5,W_-np.arange(W_)-.5)); MY=ramp(np.minimum(np.arange(H_)+.5,H_-np.arange(H_)-.5)); MK=np.outer(MY,MX)
def loop(name):
    LD=OPT.vol/'piece_gt5m/license_course_map_menu'; p=F[name]; d=open(LD/(name+'.mpnt'),'rb').read(); n=struct.unpack_from('<I',d,8)[0]; uv=np.frombuffer(d[12:12+8*n],'<f4').reshape(-1,2).astype(float)
    b=open(LD/(name+'.bin'),'rb').read(); off=struct.unpack_from('<I',b,0x30)[0]; q=np.frombuffer(b[off:off+16*255],'<f4').reshape(-1,4).astype(float); c=.5*(q[:,:2]+q[:,2:]); c=c[:,0]+1j*c[:,1]
    k=complex(float(p[5]),float(p[6])); o=complex(float(p[7]),float(p[8])); zr=k*(uv[:,0]*160+1j*uv[:,1]*104)+o
    i0,i1=int(p[12]),int(p[13]); m=len(c); j=i1+(m if i1<=i0 else 0); sub=c[[(i0+t)%m for t in range(j-i0+1)]]
    rs=lambda z,n:resample(z,abs(np.diff(z)).sum()/(n-1),False)[:n]
    a=rs(sub,81); bb=rs(zr,81); s=min(len(a),len(bb)); a=a[:s]; bb=bb[:s]; a0=a-a.mean(); b0=bb-bb.mean(); kt=np.vdot(a0,b0)/np.vdot(a0,a0).real; return kt*c+bb.mean()-kt*a.mean(),i0,j-i0,zr
def bil(F,z):
    x=np.clip(z.real-.5,0,W_-1.001); y=np.clip(z.imag-.5,0,H_-1.001); i=y.astype(int); j=x.astype(int); a=y-i; b=x-j; return F[i,j]*(1-a)*(1-b)+F[i,j+1]*(1-a)*b+F[i+1,j]*a*(1-b)+F[i+1,j+1]*a*b
def icp(name,L):
    """similarity of the loop that covers every bright pixel; the route's own fit keeps the white part"""
    z,i0,m,zr=loop(name); z=resample(z,.8,True); yy,xx=np.where((L*255/np.maximum(MK,.05)>105)&(MK>.45)); P=xx+.5+1j*(yy+.5); mid=zr[len(zr)//2]
    best=None
    for s in np.arange(.8,1.26,.02):
        for sh in (0,):
            q=mid+(z-mid)*s
            for it in range(25):
                D=abs(P[:,None]-q); k=D.argmin(1); d=D[np.arange(len(P)),k]; w=1/(1+(d/2.)**2); t=q[k]; mt=(w*t).sum()/w.sum(); mp=(w*P).sum()/w.sum(); r=(w*np.conj(t-mt)*(P-mp)).sum()/(w*abs(t-mt)**2).sum(); q=mp+r*(q-mt)
                if abs(r-1)<1e-5: break
            e=np.minimum(d,4).mean(); f=np.percentile(d,99); 
            if best is None or e<best[0]-1e-3: best=(e,s,q,f)
    return best,zr
def mk(q,zr):
    # white route in place of the loop's own points
    a=abs(q-zr[0]).argmin(); b=abs(q-zr[-1]).argmin(); n=len(q); mid=abs(q-zr[len(zr)//2]).argmin()
    f=lambda x:(x-a)%n
    if f(mid)>f(b): zr=zr[::-1]; a,b=b,a
    k=[(b+t)%n for t in range(3,(a-b)%n-2)]; g=q[k]
    return np.concatenate([zr,g]),np.concatenate([np.ones(len(zr)),np.zeros(len(g))]),True
def cut(ps,L,mg=13):
    """keep what the picture shows, and what lies outside or in the faded border next to it"""
    out=[]
    for z,w,c in ps:
        x=(z.real>1)&(z.real<W_-1)&(z.imag>1)&(z.imag<H_-1); mv=bil(MK,z); v=bil(L,z)*255/np.maximum(mv,.08); near_=(z.real>-mg)&(z.real<W_+mg)&(z.imag>-mg)&(z.imag<H_+mg); see=x&(mv>.3)
        ok=np.where(see,v>70,near_)  # unseen nodes are allowed only
        # a run counts when a seen, bright node is in it
        n=len(z)
        if c and ok.all(): out.append((z,w,c)); continue
        if c: s=np.where(~ok)[0][0]; o=(np.arange(n)+s)%n; z,w,ok,see=z[o],w[o],ok[o],see[o]
        a=None
        for k in range(n+1):
            if k<n and ok[k]:
                if a is None: a=k
            elif a is not None:
                if (see[a:k]).sum()>=4 and k-a>5: out.append((z[a:k],w[a:k],False))
                a=None
    return out
def grow(ps,L):
    ps=[p for p in ps]
    for _ in range(len(ps)*2+2):       # join pieces whose ends face each other over a short bright gap
        done=False
        for i in range(len(ps)):
            for j in range(len(ps)):
                if i==j or ps[i][2] or ps[j][2]: continue
                for a in (ps[i],(ps[i][0][::-1],ps[i][1][::-1],False)):
                    for b in (ps[j],(ps[j][0][::-1],ps[j][1][::-1],False)):
                        g=b[0][0]-a[0][-1]
                        if .01<abs(g)<14 and (g*np.conj(a[0][-1]-a[0][-4])).real>0.7*abs(g)*abs(a[0][-1]-a[0][-4]):
                            m=a[0][-1]+g*np.linspace(.1,.9,5); q=(m.real>1)&(m.real<W_-1)&(m.imag>1)&(m.imag<H_-1)
                            if q.any() and (bil(L,m[q])*255/np.maximum(bil(MK,m[q]),.08)).min()>70:
                                ps=[p for k,p in enumerate(ps) if k not in(i,j)]+[(np.concatenate([a[0],b[0]]),np.concatenate([a[1],b[1]]),False)]; done=True; break
                    if done: break
                if done: break
            if done: break
        if not done: break
    out=[]
    for z,w,c in ps:
        if not c:
            for r in (0,1):
                z=z[::-1]; w=w[::-1]; d=z[-1]-z[-5]; d/=abs(d); p=z[-1]; add=[]
                while len(add)<400 and -6<p.real<W_+6 and -6<p.imag<H_+6:
                    p=p+.7*d; one=np.array([p]); inn=1<p.real<W_-1 and 1<p.imag<H_-1
                    if inn and bil(MK,one)[0]>.3 and bil(L,one)[0]*255/bil(MK,one)[0]<80: break
                    add.append(p)
                if add: z=np.concatenate([z,add]); w=np.concatenate([w,np.full(len(add),w[-1]*0.)])
        out.append((z,w,c))
    return out
def licence_line(name):
    L,A=img('license_course_map_menu/'+name); L=L/255; A=A/255; (e,s,q,f),zr=icp(name,L); C=Cur([mk(q,zr)]); C.resample(.7); C=Cur(cut(C.ps,L)); C,r,p=fitl(C,L,A)
    C=Cur(grow(cut(C.ps,L),L)); C,r,p=fitl(C,L,A,iters=25); return dict(ps=grow(cut(C.ps,L),L)),r
# ---- drawing
NB = [(-1,-1), (0,-1), (1,-1), (1,0), (1,1), (0,1), (-1,1), (-1,0)]
f2=lambda v:('%.2f'%v).rstrip('0').rstrip('.')
WIDE={'20r60r_ps2','akasaka_ps2','apricot_ps2','autumn_ps2','assisi_ps2'}; HALF={'r_yosemite_dirt_mini_ps2','yosemite_dirt_mini_ps2','r_yosemite_ps2'}
THIN={'circle60_ps2','hongkong_ps2','paris_rally_ps2','route11_ps2','route5_ps2'}; NOBLACK={'suzuka_ps2','tahiti_maze_ps2','yosemite_dirt_short_ps2'}
def race_style(m):
    if m in THIN: return [('#000',.8,6),('#fff',.855,1.8)]
    if m in NOBLACK: return [('#282828',.6,6),('#fff',1,1.8)]
    if m in WIDE: return [('#282828',.6,9),('#000',1,5),('#fff',1,2)]
    return [('#282828',.5 if m in HALF else .6,8),('#000',1,4),('#fff',1,2)]
def thinout(z,closed,tol=.012):
    """fewer knots where the line is straight: keep a node when the Hermite curve without it misses by more than tol"""
    n=len(z); tg=(np.roll(z,-1)-np.roll(z,1)) if closed else np.gradient(z); tg=tg/np.maximum(abs(tg),1e-9); keep=[0]; i=0; T=np.linspace(0,1,9)[1:-1]
    end=n if closed else n-1
    while i<end:
        j=min(i+1,end)
        for k in range(i+2,min(i+14,end)+1):
            a,b=z[i],z[k%n]; l=abs(z[[q%n for q in range(i+1,k+1)]]-z[[q%n for q in range(i,k)]]).sum()/3; c,d=a+tg[i]*l,b-tg[k%n]*l
            m=[q%n for q in range(i+1,k)]; u=np.linspace(0,1,4*(k-i)+1); q=(1-u)**3*a+3*(1-u)**2*u*c+3*(1-u)*u*u*d+u**3*b
            if abs(z[m][:,None]-q).min(1).max()>tol*6: break
            j=k
        keep.append(j); i=j
    o=['M%s %s'%(f2(z[0].real),f2(z[0].imag))]; p=lambda q:f2(q.real)+' '+f2(q.imag)
    for i,j in zip(keep[:-1],keep[1:]):
        if closed and j==n: pass
        l=abs(z[[q%n for q in range(i+1,j+1)]]-z[[q%n for q in range(i,j)]]).sum()/3; a,b=z[i],z[j%n]; o.append('C%s %s %s'%(p(a+tg[i]*l),p(b-tg[j%n]*l),p(b)))
    return ''.join(o)+('Z' if closed else '')
def bilg(F, w, h, x, y, zero=False):
    fx = x-0.5; fy = y-0.5
    x0 = math.floor(fx); y0 = math.floor(fy); tx = fx-x0; ty = fy-y0
    def g(xx, yy):
        if xx < 0 or xx >= w or yy < 0 or yy >= h:
            return 0.0 if zero else F[max(0, min(h-1, yy))][max(0, min(w-1, xx))]
        return F[yy][xx]
    return (g(x0, y0)*(1-tx)*(1-ty) + g(x0+1, y0)*tx*(1-ty) +
            g(x0, y0+1)*(1-tx)*ty + g(x0+1, y0+1)*tx*ty)
def thin(mask):
    h = len(mask); w = len(mask[0]); img = [r[:] for r in mask]; changed = True
    while changed:
        changed = False
        for step in (0, 1):
            rem = []
            for y in range(1, h-1):
                for x in range(1, w-1):
                    if not img[y][x]: continue
                    p = [img[y-1][x], img[y-1][x+1], img[y][x+1], img[y+1][x+1], img[y+1][x], img[y+1][x-1], img[y][x-1], img[y-1][x-1]]
                    B = sum(p)
                    if B < 2 or B > 6: continue
                    A = sum(1 for i in range(8) if not p[i] and p[(i+1) & 7])
                    if A != 1: continue
                    if step == 0:
                        if p[0] and p[2] and p[4]: continue
                        if p[2] and p[4] and p[6]: continue
                    else:
                        if p[0] and p[2] and p[6]: continue
                        if p[0] and p[4] and p[6]: continue
                    rem.append((x, y))
            if rem:
                changed = True
                for x, y in rem: img[y][x] = False
    return img
def neigh(sk, w, h, x, y):
    return [(x+dx, y+dy) for dx, dy in NB if 0 <= x+dx < w and 0 <= y+dy < h and sk[y+dy][x+dx]]
def simple_cleanup(sk, w, h):
    changed = True
    while changed:
        changed = False
        for y in range(h):
            for x in range(w):
                if not sk[y][x]: continue
                ns = neigh(sk, w, h, x, y)
                if len(ns) < 2: continue
                s = set(ns); seen = set(); comps = 0
                for p in ns:
                    if p in seen: continue
                    comps += 1; q = deque([p]); seen.add(p)
                    while q:
                        a, b = q.popleft()
                        for c, d in list(s):
                            if (c, d) not in seen and abs(c-a) <= 1 and abs(d-b) <= 1:
                                seen.add((c, d)); q.append((c, d))
                if comps == 1:
                    sk[y][x] = False; changed = True
def find_bar(R, A, Rw, w, h):
    """Start bar: short gap between two ends of the white mask (0.34 peak) with a dark opaque midpoint.
    Length = gap along the track between the white crossings, width = white core width at the caps
    + 1.6 px (the bar's overhang into the dark bands), colour = median of the dark core pixels."""
    maxF = max(max(r) for r in R); maxA = max(max(r) for r in A); maxRw = max(max(r) for r in Rw)
    mask = [[R[y][x] > 0.34*maxF for x in range(w)] for y in range(h)]
    sk = thin(mask); simple_cleanup(sk, w, h)
    ends = [(x, y) for y in range(h) for x in range(w) if sk[y][x] and len(neigh(sk, w, h, x, y)) <= 1]
    best = None
    for i in range(len(ends)):
        for j in range(i+1, len(ends)):
            d = math.hypot(ends[i][0]-ends[j][0], ends[i][1]-ends[j][1])
            if d > 8.5: continue
            mx = (ends[i][0]+ends[j][0])/2.0; my = (ends[i][1]+ends[j][1])/2.0
            ix = int(mx); iy = int(my)
            rr = min(R[yy][xx] for yy in range(max(0, iy-1), min(h, iy+2)) for xx in range(max(0, ix-1), min(w, ix+2)))
            aa = max(A[yy][xx] for yy in range(max(0, iy-1), min(h, iy+2)) for xx in range(max(0, ix-1), min(w, ix+2)))
            if rr < 0.3*maxF and aa > 0.8*maxA:
                if best is None or d < best[0]: best = (d, ends[i], ends[j])
    if best is None: return None
    d, e1, e2 = best
    c = ((e1[0]+e2[0])/2.0 + 0.5, (e1[1]+e2[1])/2.0 + 0.5)
    vx, vy = (e2[0]-e1[0])/d, (e2[1]-e1[1])/d
    ux, uy = -vy, vx
    thr = 0.5*maxF
    def edge(dirx, diry):
        t = 0.0; prev = bilg(R, w, h, c[0], c[1])
        while t < 7.0:
            tn = t + 0.05
            val = bilg(R, w, h, c[0]+dirx*tn, c[1]+diry*tn)
            if val > thr and prev <= thr:
                return t + (thr-prev)/(val-prev)*0.05
            prev = val; t = tn
        return t
    fwd = edge(vx, vy); bwd = edge(-vx, -vy)
    L = fwd + bwd
    c2 = (c[0] + vx*(fwd-bwd)/2.0, c[1] + vy*(fwd-bwd)/2.0)
    def width_at(px, py):
        def side(sgn):
            t = 0.0
            while t < 5.0:
                if bilg(R, w, h, px+ux*sgn*t, py+uy*sgn*t) < thr:
                    lo = max(0.0, t-0.05)
                    a = bilg(R, w, h, px+ux*sgn*lo, py+uy*sgn*lo); b = bilg(R, w, h, px+ux*sgn*t, py+uy*sgn*t)
                    return lo + (thr-a)/(b-a)*0.05 if b != a else t
                t += 0.05
            return t
        return side(1)+side(-1)
    wa = width_at(c2[0]+vx*(L/2+0.6), c2[1]+vy*(L/2+0.6))
    wb_ = width_at(c2[0]-vx*(L/2+0.6), c2[1]-vy*(L/2+0.6))
    Ww = 0.5*(wa+wb_)
    if L > 5.5 or L < 0.5 or Ww < 1.2 or Ww > 4.5:
        return None
    W = min(6.5, Ww + 1.6)
    rs = []; as_ = []
    for yy in range(max(0, int(c2[1]-4)), min(h, int(c2[1]+5))):
        for xx in range(max(0, int(c2[0]-4)), min(w, int(c2[0]+5))):
            ds = (xx+0.5-c2[0])*vx + (yy+0.5-c2[1])*vy
            du = (xx+0.5-c2[0])*ux + (yy+0.5-c2[1])*uy
            if abs(ds) <= max(0.3, L/2-0.2) and abs(du) <= Ww/2+0.6 \
                    and A[yy][xx] > 0.75*maxA and Rw[yy][xx] < 0.5*maxRw:
                rs.append(Rw[yy][xx]); as_.append(A[yy][xx])
    if not rs: return None
    order = sorted(range(len(rs)), key=lambda k: rs[k])
    core = order[:max(1, len(order)//2)]
    grey = sorted(rs[k] for k in core)[len(core)//2]
    ac = sorted(as_[k] for k in core)
    alpha = ac[len(ac)//2]/255.0
    if alpha < 0.75 or grey > 60:
        return None
    return dict(cx=c2[0], cy=c2[1], vx=vx, vy=vy, L=L, W=W, grey=grey, alpha=alpha)
def bar(n):
    a=np.asarray(Image.open(rows[n]).convert('RGBA')).astype(float); h,w=a.shape[:2]; R=(a[...,0]*a[...,3]/255).tolist(); return find_bar(R,a[...,3].tolist(),a[...,0].tolist(),w,h)
def barsvg(b,z,closed,wid):
    # the black gap in the white line, square to the line at that place
    c=complex(b['cx'],b['cy']); k=abs(z-c).argmin(); n=len(z); t=z[(k+2)%n]-z[(k-2)%n]; t/=abs(t); u=1j*t; f=z[k]+((c-z[k])*np.conj(t)).real*t; L=b['L']/2; W=wid/2
    q=[f+t*L+u*W,f-t*L+u*W,f-t*L-u*W,f+t*L-u*W]; return '<path d="M%sZ" fill="#000"/>\n'%'L'.join('%s %s'%(f2(x.real),f2(x.imag)) for x in q)
def head(w,h): return '<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d">\n'%(w,h,w,h)
def course(n,c):
    f,m=n.split('/'); z=np.array([complex(*p) for p in c['pts']]); w,h=Image.open(rows[n]).size
    if not c['closed']:          # an open line ends where the picture's does: half brightness at the round cap's top
        L,_=img(n)
        for _ in (0,1):
            z=z[::-1]; t=z[-1]-z[-6]; t/=abs(t); q=z[-1]+t*np.arange(-2,5,.1); x=np.clip(q.real-.5,0,w-1.001); y=np.clip(q.imag-.5,0,h-1.001); i,j=y.astype(int),x.astype(int); a,b=y-i,x-j
            v=L[i,j]*(1-a)*(1-b)+L[i,j+1]*(1-a)*b+L[i+1,j]*a*(1-b)+L[i+1,j+1]*a*b; k=int(np.where(v>.5*L.max())[0][-1]); k=max(k-6,0); z=np.append(z[:-3],q[k]) if k<20 else np.append(z,q[k])
    d=thinout(z,c['closed']); s=head(w,h)
    if f=='course_map_race':
        st=race_style(m); s+='<g fill="none" stroke-linejoin="round" stroke-linecap="round">\n'+''.join('<path d="%s" stroke="%s"%s stroke-width="%g"/>\n'%(d,a,'' if o==1 else ' stroke-opacity="%g"'%o,v) for a,o,v in st)+'</g>\n'
        b=bar(n)
        if b: s+=barsvg(b,z,c['closed'],st[-1][2]+.6)
    else:
        S='_S' in f; s+='<defs><filter id="b" filterUnits="userSpaceOnUse" x="-10" y="-10" width="%d" height="%d"><feGaussianBlur stdDeviation="1.4"/></filter></defs>\n'%(w+20,h+20)
        s+='<g fill="none" stroke-linejoin="round" stroke-linecap="round">\n<g filter="url(#b)"><path d="%s" stroke="#000" stroke-opacity="%g" stroke-width="%g"/></g>\n<path d="%s" stroke="#fff" stroke-width="%g"/>\n</g>\n'%(d,.95,5.3,d,1.3 if not S else 1.2)
    return s+'</svg>\n'
def runs(z,W,c):
    n=len(z); out=[]
    if W.all(): return [(z,c)]
    if not W.any(): return []
    if c: s=np.where(~W)[0][0]; o=(np.arange(n)+s)%n; z,W=z[o],W[o]
    a=None
    for k in range(n+1):
        if k<n and W[k]:
            if a is None: a=k
        elif a is not None: out.append((z[a:k],False)); a=None
    return out
def border(ps,L):
    """one piece per stretch the original shows; every open end goes straight on until it is 8 px outside the picture"""
    out=[]
    for z,w,c in ps:
        if not c and abs(z[0]-z[-1])<8 and min(z[0].real,z[0].imag,W_-z[0].real,H_-z[0].imag)>4:   # cut open at the start bar
            g=np.linspace(0,1,10)[1:-1]; z=np.concatenate([z,z[-1]+(z[0]-z[-1])*g]); w=np.concatenate([w,np.ones(8)]); c=True
        i=(z.real>=0)&(z.real<=W_)&(z.imag>=0)&(z.imag<=H_); n=len(z)
        if c and i.all(): out.append((z,w,c)); continue
        if c: s=np.where(~i)[0][0]; o=(np.arange(n)+s)%n; z,w,i=z[o],w[o],i[o]
        a=None
        for k in range(n+1):
            if k<n and i[k]:
                if a is None: a=k
            elif a is not None:
                q,v=z[a:k],w[a:k]; a=None; l=bil(L,q)*255
                while len(q)>9 and l[-1]<45: q,v,l=q[:-1],v[:-1],l[:-1]
                while len(q)>9 and l[0]<45: q,v,l=q[1:],v[1:],l[1:]
                if len(q)<10 or np.median(l)<75: continue
                for _ in (0,1):
                    q,v=q[::-1],v[::-1]; d=q[-1]-q[-6]; d/=abs(d); e=[q[-1]+d*.7*t for t in range(1,400)]
                    e=[p for p in e if -8<p.real<W_+8 and -8<p.imag<H_+8]
                    if len(e)*.7>40: e=[]     # an end far inside: not a road leaving the picture
                    q=np.concatenate([q,e]) if e else q; v=np.concatenate([v,np.zeros(len(e))])
                out.append((q,v,False))
    return out
def licence(n,o):
    L,A=img(n); L=L/255; ps=[]
    for z,w,c in o['ps']:
        W=(np.array(w)>.5); ps.append((z,W.astype(float),c))
    ps=border(ps,L)
    # border between grey and white: where the brightness along the line steps; the cap is round, 1.5 px
    new=[]
    for z,w,c in ps:
        W=w>.5; m=len(z); v=bil(L,z)*255/np.maximum(bil(MK,z),.1); h=abs(np.diff(z)).mean(); V=W.copy()
        for k in range(m if c else m-1):
            q=(k+1)%m
            if W[k]!=W[q]:
                up=W[q]; best=None
                for sft in range(-9,10):
                    e=0
                    for t in range(-14,15):
                        y=k+t
                        if c: y%=m
                        elif not 0<=y<m: continue
                        e+=abs(v[y]-(255 if ((t>sft)==up) else 160))
                    if best is None or e<best[0]: best=(e,sft)
                cap=int(round(1.45/h)); st=k+best[1]+(cap if up else -cap)
                for t in range(-26,27):
                    y=k+t
                    if c: y%=m
                    elif not 0<=y<m: continue
                    V[y]=((k+t)>st)==up if abs(t)<=26 and (W[y]==((t>0)==up)) or abs(t)<12 else V[y]
        new.append((z,V,c))
    s=head(160,104); G=[]; M=[]
    for z,V,c in new:            # an open end fades over its last 12 px before it leaves the picture
        if c: continue
        for q in (z,z[::-1]):
            i=np.where((q.real>=0)&(q.real<=W_)&(q.imag>=0)&(q.imag<=H_))[0]
            if len(i)<3: continue
            q=q[:i[-1]+2][::-1]; t=np.concatenate([[0],np.cumsum(abs(np.diff(q)))]); k=int(np.searchsorted(t,12.)); k=min(max(k,2),len(q)-1); T=t[k]; e=q[0]+(q[0]-q[2])/abs(q[0]-q[2])*30; g=len(G)
            # gradient along the chord; stop positions from the arc length
            st=''.join('<stop offset="%s" stop-opacity="%s"/>'%(f2(1-u/T),f2(1-float(ramp(u)))) for u in [T]+[v for v in (10.5,9.5,8.5,7.5,6.5,5.5,4.5,3.5,2.5,1.5,.5) if v<T]+[0])
            G.append('<linearGradient id="g%d" gradientUnits="userSpaceOnUse" x1="%s" y1="%s" x2="%s" y2="%s">%s</linearGradient>'%(g,f2(q[k].real),f2(q[k].imag),f2(q[0].real),f2(q[0].imag),st))
            M.append('<path d="M%s" stroke="url(#g%d)"/>'%('L'.join(f2(p.real)+' '+f2(p.imag) for p in np.concatenate([q[k::-2],[q[0],e]])),g))
    s+='<defs>%s<mask id="m" maskUnits="userSpaceOnUse" x="0" y="0" width="160" height="104"><path d="M0 0H160V104H0Z" fill="#fff"/><g fill="none" stroke-width="11">%s</g></mask></defs>\n'%(''.join(G),''.join(M)) if G else ''
    D=''.join(thinout(z,c) for z,V,c in new); Wd=''.join(thinout(z,c) for z,V,c in new for z,c in runs(z,V,c) if len(z)>2)
    s+='<g%s fill="none" stroke-linejoin="round" stroke-linecap="round">\n<path d="%s" stroke="#282828" stroke-opacity=".5" stroke-width="10"/>\n<path d="%s" stroke="#000" stroke-width="6"/>\n'%(' mask="url(#m)"' if G else '',D,D)
    if not all(V.all() for _,V,_ in new): s+='<path d="%s" stroke="#a0a0a0" stroke-width="2"/>\n'%D
    s+='<path d="%s" stroke="#fff" stroke-width="3"/>\n'%Wd
    b=bar(n)
    if b: s+=barsvg(b,new[0][0],new[0][2],3.6)
    return s+'</g>\n</svg>\n'
f4=lambda v:('%.4f'%v).rstrip('0').rstrip('.')
f4=lambda v:('%.4f'%v).rstrip('0').rstrip('.')
def job(n):
    f,m=n.split('/')
    if f.startswith('license'): o,r=licence_line(m); t=licence(n,o)
    else:
        z,c=dpath(n); L,A=img(n); g=np.percentile(L[L>0],97); z,_,e,_=fit(z,c,L/g,A/A.max(),lam=.8 if f=='course_map_race' else .4); r=float(np.sqrt((e**2).mean())); t=course(n,dict(pts=[(q.real,q.imag) for q in z],closed=c))
    return n,t,r
if __name__=='__main__':
    N=[n for n in sorted(rows) if (OUT/(n+'.svg')).exists() and (OPT.names==['ALL'] or n in OPT.names or n.split('/')[1] in OPT.names)]
    with Pool(min(8,os.cpu_count())) as p:
        for n,t,r in p.imap_unordered(job,N): (OUT/(n+'.svg')).write_text(t); print('%-50s %5d bytes, brightness off by %.3f rms'%(n,len(t),r))
