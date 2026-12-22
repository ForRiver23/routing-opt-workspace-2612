#include <algorithm>
#include <array>
#include <bit>
#include <chrono>
#include <ctime>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>
#if defined(__GNUC__) && !defined(__clang__) && (defined(__x86_64__) || defined(_M_X64))
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt,fma")
#endif
#if defined(__GNUC__)&&!defined(__clang__)
#define n_ __attribute__((noinline))
#define h_ __attribute__((noinline,optimize("O3")))
#else
#define n_
#define h_
#endif
#define O for
#define R return
#define F false
#define C const
#define B bool
#define T true
#define V void
#define E else
#define Q if
#define X_ constexpr
#define I_ inline
#define S_ static
#define N_ continue
#define K_ break
#define W_ while
#define A_ auto
#define U_ struct
#define Q_ sizeof
#define pb push_back
#define ne nth_element
#define Z_ __builtin_ctzll
#define z_ __builtin_ctz
#define P_ __builtin_popcountll
#define p_ __builtin_popcount
#define m_ memcpy
#define s_ memset
#define v_ vector
#define Y_ min
#define H_ max
#define c_ clamp
#define a_ abs
#define o_ nullptr
#define w_ swap
#define t_ sort
#define f_ fill_n
#define q_ partial_sort
#define r_ sqrt
#define l_ log
#define e_ exp
#define x_ pow
#define L_(i,n) for(I i=0;i<(n);++i)
#define M_(i,a,b) for(I i=(a);i<=(b);++i)
#define G_(i,a,b) for(I i=(a);i<(b);++i)
#define D_(i,a,b) for(I i=(a);i>=(b);--i)
#define bL a.i[
#define bM cH.cG()
#define bN M_(b,1,g)
#define bO [o]{}
#define bP [b]
#define bQ i1(dd);L=fs(dd);Q(dY)*dY=fH(dd)
#define bR =cu.cR
#define bS .size
#define bT ]*cs[
#define bU R F;
#define bV =(n<<6)+Z_(cw)
#define bW [c]=
#define bX M_(c,1,g)
#define bY =bL h+1];Q(cV bP.cM(d)||h+1>v bP||h<y[d])N_;Z w=cv[d]*cs bP-cv bP
#define bZ a.cr+=L;a.cS+=K;a.z=(a.r<=cF)
#define b0 cu.dq()&
#define b1 =0;
#define b2 &&bM<c6
#define b3 bL e
#define b4 chrono::steady_clock::
#define b5 1./H_(1000.,D(eL)+65000.*(g-1))
#define b6 C t&
#define b7 [(b<<9)|d
#define b8 bL cq
#define b9 M_(h,1,g)
#define b_ =(cx(cL,d)+cx(d,b)+cx(b,cB))-(cx(cL,b)+cx(b,d)+cx(d,cB))
#define ca d0=dD(a.cr);Q(a.z)eq(a)
#define cb [b8+1]]<v[b8+1]]&&cZ(cO,b8],b8+1])>=gc
#define cc cw=cV bP.n[n];W_(cw)
#define cd cv bP*cs[d]
#define ce cs bP
#define cf =bL f
#define cg .empty()
#define ch bL h]
#define ci I b=
#define cj S_ X_ I
#define ck =(cA(cL,d)+cA(d,b)+cA(b,cB))-(cA(cL,b)+cA(b,d)+cA(d,cB))
#define cl a.H[
#define cm M_(cD,cy,g){fw+=fn[cD];Q(fw>cD-cy+1)bU Q(fw==cD-cy+1){gb=cD;K_;}}
#define cn .clear();
#define co [d]
#define ja [c].second
#define jb .cW[
#define jc .cX[
#define jd =[&]
#define je alignas(64)
#define jf v bP
#define jg =0.;
#define jh =dc(a.cr,a.cS,a.r);
#define ji cu.ee()
#define jj G_(m,c4[p],c4[p+1])
#define jk =aR(aG+L,aE+K,aC+w)+(a0+ad)*aU-(ab(c9)-ab(bc))
#define jl [o];
#define jm [c]
#define jn a jc
#define jo a jb
#define jp ct.z
#define jq S;Q(cI<-1e-9)M.pb(-cI)
#define jr cw&=cw-1;
#define js cl eg[m]]
#define jt U=bL q+1];B P=(cY[W]>0)&&(ds[U]==0||(b0 1));Q(!P&&ds[U]==0)
#define ju t_(cT.begin(),cT.end(),[](b6 e,b6 f){R e.r<f.r;})
#define jv M_(k,P[f],dy[f])
#define jw =dD(a.cr)
#define jx <=g&&
#define jy .reserve
#define jz -1e30;
#define jA *Q_(I)
#define jB D cI=ak(L,K,w)
#define jC y bP
#define jD .115*(fx bP+fu co)-.75*(hi bP+hh co)
#define jE cv co
#define jF I d cf];cp=H_(cp,q+1+y co-f);G_(l,cU co,cU[d+1])
#define jG cJ.ez()
#define jH M_(d,1,g)
#define jI cY bP
#define jJ >=1&&
#define jK +A-1
#define jL L_(m,eY)
#define jM cl ef[m]]
#define jN cv bP
#define jO ==0&&
#define jP D S jg Q(e jx cD jx cV[cD].cM(e))
#define jQ 1ULL<<
#define jR bR(1,g-1);
#define jS bS()
#define jT [c+1]
#define jU I d bV;Q(d jJ d<=g)
#define jV a.H bP
#define jW I_ V
#define jX ++]=
#define jY ]{};
#define jZ bW eb jm>0?c_(ad/eb jm,1./c5,c5)
#define j0 bL j
#define j1 cs co
#define j2 bL k]
#define j3 Q(c9>cF)cI=Y_(-1e-12,cI+(1.-.15)*ab(c9));D d8
#define j4 +1];
#define j5 .begin()
#define j6 ah[k]=T;aa[S jX k
#define j7 uz c b1 c<Y_<uz>(3,cT jS)&&!jp;
#define j8 I h jR ci ch
#define j9 ;K_;
#define j_ +1e-13
#define ka cV bP.
#define kb g>=300
#define kc .r<=cF
#define kd L_(n,8)
#define ke Q(jI==0)N_;I d=dA bP[cu.cR(0,Y_(5,jI)-1)
#define kf q=e9();
#define kg G_(m,c4[df],c4[df+1])--ed[eg[m]
#define kh s=cl d];
#define ki H_<Z>
#define kj a.ek.
#define kk .r>cF
#define kl cV co.cM(b)
#define km j4 m<c5;++m
#define kn ;Z L b_;Z K ck;
#define ko fj=ea?0.:cO;D fk=ea?0.:2e-6
#define kp b1 D
#define kq ];Q(dX==0)K_;I aG bR(0,Y_(3,dX-1));B an=
#define kr s>M&&y[bL s]]>M+1&&v[bL M]]<s
#define ks a.el.
#define kt jd(I b,I d)
#define ku b6 a
#define kv [l]
#define kw .i[h]
#define kx q!=0&&(unsigned char)(q)<=
#define ky I k=
#define kz =P?cY[W]:ds[U]
#define kA ;dE=w;aa=L;Y=K
#define kB i1 gB jl L_(j,A)gB[j]=b3+
#define kC ;Q(x.G>=3||(x.G>0&&j<x.e2[x.G-1]+3))R x;
#define kD I f=q+1;f<=Y_(g,q+dW)&&cp<=q;++
#define kE D cI=dc(a.cr+L,a.cS+K,a.r+w)
#define kF I fG=c<<9;M_(l,1,g)fq[fG|
#define kG N_;
#define kH cZ(cO,b,d)
#define kI =(c<G)?
#define kJ I ed bO;B eU bO;I fn bO;
#define kK ax=ao;m_(ay,X,dg jA);d6=
#define kL b1 M_
#define kM I cp=
#define kN b1 Z
#define kO ky cl ef kv];Q(k<=q)cp=H_(cp,k+1);
#define kP -1]
#define kQ a.r+=fo;bZ;
#define kR O(I h=1;h<=g;)
#define kS L_(c,dg)
#define kT R T;
#define kU -fk*cA
#define kV =g5(M)?Y_(S,gk*1.15):S
#define kW I c b1 c<
#define kX -dR[e*da+
#define kY G_(h,1,g)
#define kZ [c1]
#define k0 .pb(a);Q(a.z)dM(a)
#define k1 bL s kP
#define k2 cq<g&&(cq-h+1)<
#define k3 h kP
#define k4 I ew b1 ew<2&&df==-1;++ew
#define k5 I fI=(cY[1]>0||cY[g]>0)?
#define k6 dH=dc(c8.cr,c8.cS,c8.r)
#define k7 -dR[q*da+
#define k8 L_(l,x.G)
#define k9 I p=
#define k_ ]=i1
#define la =c7?
#define lb .dT-dp*D(fY);Q(M.fv>0)cJ+=c7?cZ
#define lc dA bP[cu.cR(0,Y_(6,jI)-1)]
#define ld &&al(N,a.r+dE)
#define le O(I cy b1 cy<6&&S<W;++cy)
#define lf dh=cI;dw=S+1;aT=c9;aH=
#define lg dG bP
#define lh =T j9
#define li dL*.5
#define lj dk*j.
#define lk c9=a.r+w;Q(c9>bd||(!aJ&&c9>ap))
#define ll H_(jC,y co-1)
#define lm gM=dI(a,e,e jK);Z f3=dC
#define ln ;aq=c8;d6=T;
#define lo Q((b0 7)==0)
#define lp Y_(jf,v co-1)
#define lq ;Q(q jx f jx cV[f].cM(q))S+=
#define lr Q(ib(q.d2,q.af,q.gV,q.aj,a))
#define ls D W=dL;u1 ah b1 Q(am>li)
#define lt D cI jk;Q(cI>dh&&c9<=ap)
#define lu Q(w<=0||ji<e_(-D(w)/eB))
#define lv Q(M[q]==ad)kG I cD=cB[q
#define lw Q(M[e]!=ad)kG I f=cB[e
#define lx Q(bM>=c6)
namespace{using namespace std;using I=int;using D=double;using Z=int64_t;using i3=int32_t;using i1=int16_t;using u6=uint64_t;using u3=uint32_t;using u1=uint8_t;using uz=size_t;
X_ I o=512;X_ D c6=4.68;U_ h4{b4 time_point f0;D ic;S_ D id(){timespec M{};Q(clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&M)==0)R D(M.tv_sec)+D(M.tv_nsec)*1e-9;R chrono::duration<D>(b4 now().time_since_epoch()).count();}h4():f0(b4 now()),ic(id()){}I_ D cG()C{D M=id()-ic;D N=chrono::duration<D>(b4 now()-f0).count();R H_(M,N*.6);}};U_ gO{u6 u;explicit gO(u6 ir=0x9e3779b97f4a7c15ULL):u(ir?ir:1ULL){}I_ u6 hJ(){u6 p=u;p^=p<<13;p^=p>>7;p^=p<<17;u=p;R p;}I_ u3 dq(){R u3(hJ()>>32);}I_ I cR(I cp,I cE){
R(cE<=cp)?cp:(cp+I((u6(dq())*u3(cE-cp+1))>>32));}I_ D ee(){R D(hJ()>>11)*(1./9007199254740992.);}};U_ je fl{u6 n[8 jY jW clear(){s_(n,0,Q_(n));}jW ia(I cp,I cE){I e=cp>>6,f=cE>>6;u6 N=(jQ(cp&63))-1,M=(~0ULL)<<(cE&63);Q(e==f)n[e]&=N|M;E{n[e]&=N;G_(c,e+1,f)n bW 0;n[f]&=M;}}jW eh(I cQ){n[cQ>>6]|=(jQ(cQ&63));}jW e1(I cQ,B ho){u6 G=jQ(cQ&63);Q(ho)n[cQ>>6]|=G;E n[cQ>>6]&=~G;}I_ B cM(I cQ)C{R(n[cQ>>6]>>(cQ&63))&1ULL;}jW operator|=(C fl&fQ){L_(c,8)n jm|=fQ.n jm;}I_ B ij(C fl&fQ)C{u6 e0 b1
L_(c,8)e0|=(n jm&fQ.n jm);
R e0!=0;}I_ I count()C{I q b1 L_(c,8)q+=P_(n jm);R q;}I_ I fP(I cp,I cE)C{Q(cp>cE)R cE+1;I M=cp>>6;u6 G=n[M]&(~0ULL<<(cp&63));W_(!G){Q(++M>=8||(M<<6)>cE)R cE+1;G=n[M];}ky(M<<6)+Z_(G);R(k<=cE)?k:(cE+1);}};I_ Z hl(Z e,Z f){X_ Z h0=(1LL<<61);R e>=h0-f?h0:e+f;}U_ iv{S_ X_ uz hZ=1<<16;char eC[hZ];uz cQ=0,c3 b1 I_ char e9(){Q(cQ>=c3){c3=fread(eC,1,hZ,stdin);cQ b1 Q(c3==0)R 0;}R eC[cQ++];}I_ Z ez(){char kf W_(kx' ')kf Z d b1 W_(q>='0'&&q<='9'){d=d*10+(q-'0');kf}R d;}I_ i3 hQ(){char kf
W_(kx' ')kf
i3 P b1 W_(q>='0'&&q<='9'){P=P*10+(q-'0');kf}i3 N=0,M b1 Q(q=='.'){kf W_(q>='0'&&q<='9'){Q(M<3){N=N*10+(q-'0');++M;}kf}}W_(M<3){N*=10;++M;}R P*1000+N;}};U_ iy{cj gJ=520;cj gI=140000;I et[gJ],eu[gJ],in[gJ],cq[gJ];I dK[gI],cB[gI];D dW[gI];I eF=0,cK b1 V iJ(I eR){cK=eR;eF b1 s_(et,-1,cK jA);}jW hu(I b,I d,D q){Q(eF+2>=gI)R;dK[eF]=d;dW[eF]=q;cB[eF]=et bP;et bP=eF++;dK[eF]=b;dW[eF]jg cB[eF]=et co;et co=eF++;}B h7(I u,I j){s_(eu,-1,cK jA);I N=0,M b1 eu[u]b1 cq[M jX u;W_(N<M){ci cq[N++];
O(I m=et bP;m!=-1;m=cB[m]){
Q(dW[m]>1e-9&&eu[dK[m]]==-1){
eu[dK[m]]=eu bP+1;cq[M jX dK[m];}}}R eu[j]!=-1;}D ie(I b,I j,D gs){Q(gs<=1e-9||b==j)R gs;O(I&m=in bP;m!=-1;m=cB[m]){I d=dK[m];Q(dW[m]<=1e-9||eu co!=eu bP+1)kG D dm=ie(d,j,Y_(gs,dW[m]));Q(dm<=1e-9)kG dW[m]-=dm;dW[m^1]+=dm;R dm;}R 0.;}D iO(I u,I j){D g2 jg W_(h7(u,j)){m_(in,et,cK jA);W_(D gs=ie(u,j,1e30))g2+=gs;}R g2;}};U_ ix{h4 cH;gO cu{202612182291ULL};I g=0,eY kN gH=0,cF kN fC=0,gG=0,hr kN eL kp h3=0.,ht=0.,c0 jg i3 h2 bO;Z cv bO,cs bO,hM bO;je i3 eZ bO,fS bO;I g6 bO,hj bO;I y bO
,v bO;I fa[5005]{},fb[5005 jY je u6 fq[o*o jY fl cV[o],eM[o],gW jl I hv bO,h5 bO;D hw jg i1 ef[o*o]{},eg[o*o jY i3 cU[o+1]{},c4[o+1 jY I fg bO,fh=0,i9 bO;D ff bO,f2 bO;I gE bO;Z hq bO,gF bO,hY bO;je D hp[o*o jY I hU bO;B ii=F;iy fp;B dU=F;B iN=F;I ha kp g_ jg D f9 jg cj da=505;D dR[da*da jY D gi[da]{},gj[da jY I e7[da]{},hH[da jY I fB bO,hN bO;B fM=F;D gh jg Z g7 kN hc kp gk=0.00035;cj fD=18;I dA[o][fD]{},cY bO;I eD[o][fD]{},ds bO;D hh bO,hi bO;U_ iz{I b,d;D fN;};iz hL[2*o*fD jY
D hV bO;D fu bO;D gv bO,fx bO;pair<D,I>e6[o]jl D hb[65536 jY u3 iM b1 u3 i7 b1 cj iw=504;cj gK=504*504;D ej[2][gK];u1 gA[2][gK];I d7 bO,en bO;U_ gN{i1 c,l;i1 fv;i3 iU;Z gZ;D dT;};v_<gN>fc jl u3 hg[gK jY i3 hK[2][gK jY u3 gq=1;cj c1=13;D e5[1<<c1]kZ;Z gd[1<<c1]kZ;u1 hF[1<<c1]kZ;Z g4[1<<c1];I g3[1<<c1];U_ t{i1 i bO;i1 H bO;je i3 cW bO;je i3 cX bO;fl ek,el;Z r kN cr kN cS b1 B z=F;};t ct;t g8;D gU=-1e100;cj h1=6;v_<t>dv;S_ I_ i3 fs(u6 eX){R i3(((eX+32768)>>16)<<12)>>12;}S_ I_ I fH(u6 eX){
R int8_t((eX+(jQ 35)+32768)>>36);}jW iZ(I b,I d,I J){A_&eX=fq b7];eX=(eX&~(255ULL<<36))|(u6(J)<<36);}I_ u6 cz(I b,I d)C{R fq b7];}I_ i3 cx(I b,I d)C{R i3((cz(b,d)>>16)&131071);}I_ i3 cA(I b,I d)C{R i3(cz(b,d)&65535);}I_ D cZ(D gP,I b,I d)C{R gP*cx(b,d)-2e-6*cA(b,d);}I_ D dD(Z cr)C{Q(ht<=0.)R 0.;Z fJ=eL+cr;R(fJ>0)?(1./D(fJ)):1.;}I_ D dc(Z cr,Z cS,Z r)C{D N jg Q(ht>0.){Z M=eL+cr;Q(M<=0)R-1e90-D(r)*c0;N=l_(D(M));}R N-D(r)*c0-2e-6*D(cS);}I_ Z dC(ku,I gg,I ep)C{R(gg>ep)?0:Z(jo ep]-jo gg kP);
}I_ Z dI(ku,I gg,I ep)C{R(gg>ep)?0:Z(jn ep]-jn gg kP);}V iK(){L_(c,65536){D b=(D(c)+.5)/65536.;hb bW l_(b);}O(I c=65535;c>0;--c){I l bR(0,c);w_(hb jm,hb kv);}}n_ V iW(){iv cJ;g=I(jG);gH=jG;cF=jG;fC b1 eL b1 bX{h2 bW cJ.hQ();cv bW jG;cs bW jG;hM bW jG;eZ bW i3(cv jm);fS bW i3(cs jm);eL+=h2 jm;fC+=gH*cs jm+cv jm*hM jm;f2 bW D(cv jm)/D(cs jm);}gG=cF-fC;h3=D(eL)*.001;ht=h3+100.*(g-1);c0=1./D(cF);bX{kF l]=u6(cJ.hQ())<<16;}bX{kF l]|=cJ.hQ();}eY=I(jG);jL{ci I(jG);I d=I(jG);fa[m]=b;fb[m]=d;
ka eh(d);}bX{g6 bW y bW I(jG);hj bW v bW I(jG);}}n_ V hS(){I N bO;bN{kd{u6 cc{jU++N co;jr}}}fh b1 bX{Q(N jm==0)fg[fh jX c;}L_(M,fh){ci fg[M];i9 bP=M;kd{u6 cc{I d bV;Q(d jJ d jx--N co==0)fg[fh jX d;jr}}}D_(cQ,fh-1,0){ci fg[cQ];kd{u6 cc{jU cV bP|=cV co;jr}}}bX eM jm cn bN{kd{u6 cc{jU eM co.eh(b);jr}}}}I_ Z im(I b,I d)C{Q(ka cM(d))R cd;Q(kl)R jE*ce;Z e=cd,f=jE*ce;R(e<f)?e:f;}I_ Z d_(I b,I d)C{R cd-im(b,d);}n_ B is(){B eN=F;I c2 jl bN{s_(c2,0,(g+2)jA);kd{u6 cw=eM bP.n[n];W_(cw){I e bV;
Q(e jJ e<=g)++c2[y[e]];
jr}}I W=0,M=jC;D_(P,g,1){W+=c2[P];Q(W>0&&P+W>M)M=P+W;}Q(M>jC&&M<=jf){jC=M;eN=T;}s_(c2,0,(g+2)jA);kd{u6 cc{I cD bV;Q(cD jJ cD<=g)++c2[v[cD]];jr}}I U=0,N=jf;M_(S,1,g){U+=c2[S];Q(U>0&&S-U<N)N=S-U;}Q(N<jf&&N>=jC){jf=N;eN=T;}}R eN;}n_ V i8(){hS();I N[o],ab jl L_(em,12){Q(em>0&&bM>.22)K_;B eN=is();M_(e,1,g){s_(N+e,-1,(g-e+1)jA);bX{Q(y jm>=e){ab bW N[v jm];N[v jm]=c;}}I X b1 fl aj;M_(f,e,g){O(ci N[f];b!=-1;b=ab bP){++X;aj.eh(b);}Q(X==f-e+1&&X<g){M_(l,1,g){Q(aj.cM(l))kG Q(y kv>=e&&y kv<=f&&f+1<=v kv){
y kv=f+1;eN=T;}Q(v kv<=f&&v kv>=e&&e-1>=y kv){v kv=e-1;eN=T;}}}}}B ah=F;bN{I aq=jf;jH{Q(b!=d&&aq<=y co&&!ka cM(d)&&!kl){ka eh(d);ah=T;}}}Q(ah){hS();eN=T;}Z P b1 bN{M_(d,b+1,g)P=hl(P,im(b,d));}hr=P;Z eV=gG-P;Q(eV>=0){B U=F;bN{M_(d,b+1,g){Q(ka cM(d)||kl)kG Z am=cd;Z an=jE*ce;Q(am-an>eV){cV co.eh(b);U=T;}E Q(an-am>eV){ka eh(d);U=T;}}}Q(U){hS();eN=T;}}I ag b1 bX{Q(y jm==v jm)++ag;}Q(ag==g||!eN)K_;}is();Z M=gG-hr;B W=(M>=0&&M<ki(1,hr/3));I Y b1 c4[1]b1 bN{gW bP cn hv bP b1 h5 bP b1
}i1 ak bO;bN{Q(W&&(b&7)jO bM>.24)W=F;c4 bP=Y;jH{Q(b==d)kG B ai=ka ij(eM co);Q(ka cM(d)&&!ai){eg[Y jX i1(d);++ak co;}I eI=ll;I eH=lp;Q(!kl&&!ai&&eI<=eH){B eS=T;Q(W){Z S=d_(b,d);Q(S>M){eS=F;}E{M_(n,1,g){Q(n==b||n==d)kG B ac=!ka cM(n)&&!cV co.cM(n)&&(y[n]<=eH-1);B ad=!eM bP.cM(n)&&!eM co.cM(n)&&(v[n]>=eI+2);Q(!ac&&!ad){eS=F j9}X_ Z aa=(1LL<<61);Z ao=ac?hl(d_(n,b),d_(n,d)):aa;Z ap=ad?hl(d_(b,n),d_(d,n)):aa;S=hl(S,Y_(ao,ap));Q(S>M){eS=F j9}}}}Q(eS){gW bP.eh(d);++hv bP;++h5 co;}}}}c4[g+1]=Y;
cU[1]b1 jH cU[d+1]=cU co+ak co;i3 af jl m_(af,cU,(g+1)*Q_(i3));bN{G_(m,c4 bP,c4[b+1]){I d=eg[m];ef[af co jX i1(b);}}ha kN ae kN al b1 bX{Q(y jm==v jm)++ha;ae+=cV jm.count();al+=hv jm;}g_=D(ha)/H_(1,g);f9=(g>1)?(2.*D(ae)/(D(g)*(g-1))):1.;hw=D(al)/H_(1,g);iN=(f9<.48&&g_<.06);iL();}I_ Z ih(Z N,Z P)C{kM 1,cE=g,M b1 W_(cp<=cE){I fO=(cp+cE)>>1;I n=gE[fO];Q(cv[n]*P<=N*cs[n]){M=fO;cp=fO+1;}E{cE=fO-1;}}R P*hq[M]+N*(gF[g]-gF[M]);}n_ V iL(){bX gE bW c;t_(gE+1,gE+g+1,[&](I e,I f){Z M=cv[e bT f],N=cv[f bT e];R(M!=N)?(M<N):(e<f);});
hq[0]b1 gF[0]b1 bX{I n=gE jm;hq bW hq[c kP+cv[n];gF bW gF[c kP+cs[n];}bN{hY bP=ih(jN,ce);}bN{hp[(b<<9)|b]jg M_(d,b+1,g){Z cD=ih(jN+jE,ce+j1)-hY bP-hY co;D ho=(cD>0)?(D(cD)*c0):0.;hp b7]=ho;hp[(d<<9)|b]=ho;}}}I_ D iI(I b,I d)C{R hp b7];}I_ Z il(ku,I b,I d)C{I eI=H_(1,ll);I eH=Y_(g-1,lp);Q(eI>eH)R(1LL<<60);I cN=jV,kh I e=(cN<s)?cN:s;I f=(cN<s)?s:cN;Z Y=jn g];Z ac=ce*jo cN kP+jN*(Y-jn cN])+j1*jo s kP+jE*(Y-jn s])-((cN<s)?(cd):(jE*ce));Z ad=Y-ce-j1;Z hm=jN+jE,fZ=ce+j1,ae=cd;A_ S jd(I h)->Z{
I ep=h-1;Z W=0,X b1 Q(e<=ep){++ep;I aa=b3];W-=cv[aa];X-=cs[aa];}Q(f<=ep){++ep;I ab cf];W-=cv[ab];X-=cs[ab];}W+=jo ep];X+=jn ep];R(fZ*W+ae+hm*(ad-X))-ac;};I M=c_((cN<s)?cN:(cN-1),eI,eH);I N=c_((cN<s)?(s-1):s,eI,eH);I P=(M+N)>>1;I U=(fZ>0)?c_(I((ce*M+j1*N)/fZ),eI,eH):P;Z dz=S(M);Q(N!=M)dz=Y_(dz,S(N));Q(P!=M&&P!=N)dz=Y_(dz,S(P));Q(U!=M&&U!=N&&U!=P)dz=Y_(dz,S(U));R dz;}n_ V iD(){Q(g<=1){ff[1]jg R;}B U bO;bX U bW T;I eA=g,ah b1 I eR[o],N[o],ae jl W_(eA>0){I G kN hm=0,fZ b1 L_(Y,fh){
ci fg[Y];Q(U bP){eR[G jX b;hm+=jN;fZ+=ce;}}D X=D(hm)/D(ki(1,fZ));
I aa=G;I W jl m_(W,eR,G jA);L_(ab,5){I P=G,S=G+1;fp.iJ(G+2);s_(N,-1,(g+1)jA);L_(c,G)N[eR jm]=c;D ag jg L_(c,G){ci eR jm;D n=X*D(ce)-D(jN);Q(n>0.){fp.hu(P,c,n);ag+=n;}E Q(n<0.){fp.hu(c,S,-n);}G_(m,cU bP,cU[b+1]){ky ef[m];Q(N[k]!=-1)fp.hu(c,N[k],1e18);}}D g2=fp.iO(P,S);Q(ag-g2<=1e-6)K_;fp.h7(P,S);I M kN ac=0,ad b1 L_(c,G){Q(fp.eu jm!=-1){ae[M jX eR jm;ac+=cv[eR jm];ad+=cs[eR jm];}}Q(M==0||M==G)K_;D af=D(ac)/D(ki(1,ad));Q(af<X-1e-9){X=af;aa=M;m_(W,ae,M jA);}E{K_;}}L_(c,aa){ci W jm;
ff bP=D(ah++)+1e-4*atan(f2 bP);U bP=F;--eA;}}}B eE(ku)C{bX{Q(cl c]<g6 jm||cl c]>hj jm)bU}jL{Q(cl fa[m]]>=cl fb[m]])bU}kT}V dP(t&a)C{jo 0]b1 jn 0]b1 bL 0]b1 bL g+1]b1 a.ek cn a.el cn Z M=gH,r b1 b9{ci ch;jV=i1(h);jo h]=jo k3+eZ bP;jn h]=jn k3+fS bP;Q(jC==h)kj eh(h);Q(jf==h)ks eh(h);r+=ce*M+hM bP*jN;M+=jN;}a.r=r;Z P=0,N b1 kY{ci ch,d=bL h j4 P+=cx(b,d);N+=cA(b,d);}a.cr=P;a.cS=N;a.z=(a kc)&&eE(a);}jW gz(t&a,I cp,I cE)C{Q(cp>cE)R;kj ia(cp,cE+1);ks ia(cp,cE+1);M_(k,cp,cE){k9 j2;cl p k_(k);
jo k]=jo k kP+eZ[p];jn k]=jn k kP+fS[p];Q(y[p]==k)kj eh(k);Q(v[p]==k)ks eh(k);}}V eq(ku){Q(a kk)R;D dH jh Q(!jp||dH>gU j_){Q(!eE(a))R;ct=a;jp=T;gU=dH;Q(hT)h9(a,T);g8=ct;}}I hD(b6 e,b6 f)C{I M bO;kY M[e kw]=e.i[h j4 I N b1 kY{Q(M[f kw]==f.i[h+1])++N;}R N;}V dM(ku){Q(!a.z||a kk)R;eq(a);D dH jh I U=H_(1,I((g-1)*.9));O(A_&M:dv){Q(hD(M,a)>=U){Q(dH>dc(M.cr,M.cS,M.r)j_)M=a;R;}}Q(I(dv jS)<h1){dv.pb(a);}E{I S kp N=dc(dv[0].cr,dv[0].cS,dv[0].r);G_(c,1,h1){D P=dc(dv jm.cr,dv jm.cS,dv jm.r);
Q(P<N){
N=P;S=c;}}Q(dH>N j_)dv[S]=a;}}n_ V i2(I dx){M_(l,0,dx){gi kv jg gj kv jg e7 kv b1 hH kv b1}D N[da];u1 fi[da];M_(c,1,dx){e7[0]=c;I M kL(l,0,dx){N kv=1e30;fi kv b1}do{fi[M]=1;I U=e7[M],S kp P=1e30;C D*fT=dR+U*da;D W=gi[U];M_(l,1,dx){Q(!fi kv){D cP=fT kv-W-gj kv;Q(cP<N kv){N kv=cP;hH kv=M;}Q(N kv<P){P=N kv;S=l;}}}M_(l,0,dx){Q(fi kv){gi[e7 kv]+=P;gj kv-=P;}E{N kv-=P;}}M=S;}W_(e7[M]!=0);do{I S=hH[M];e7[M]=e7[S];M=S;}W_(M);}}n_ B iV(C i1*P,D M,t&dl){I ab bO;I S bO;b9{ci P[h];Q(b jJ b<=g){
ab bP=h;Q(h<g&&P[h+1]jJ P[h+1]<=g)S bP=P[h j4}}kJ Z fd bO;bN{ed bP=cU[b+1]-cU bP;++fn[jf];Q(M>0.){Z e0 kL(cC,1,g){Q(b!=cC)e0+=d_(b,cC);}fd bP=e0;}}D gQ=gh>0.?gh:(b5);D ac=1./H_(1,g);M_(cy,1,g){I gb=g;I fw b1 cm I cL=(cy>1)?dl.i[cy kP:0;I Y=(cL>0)?S[cL]:0;I aa=(cL>0&&fM)?fB[cL]:0;I df=-1;D W=1e100;O(k4){I hA=(ew==0)?gb:g;bN{Q(eU bP||ed bP!=0||jC>cy||jf>hA)kG D fr=(cL>0)?(cZ(gQ,cL,b)):0.;D N jg D X=(M<=.25)?.22:.045;Q(b==Y&&Y>0)N+=X;Q(b==aa&&aa>0)N+=X*.75;I U=S bP?S bP:(fM?fB bP:0);
Q(U jJ U jx!eU[U])N+=.004;
D ad=.012*D(ab bP)*ac;D ae=(M>0.)?(M*D(fd bP)*c0):0.;D cJ=ad+ae-fr-N+1e-6*(jf-cy);Q(cJ<W){W=cJ;df=b;}}}Q(df==-1)bU dl.i[cy k_(df);eU[df]=T;--fn[v[df]];Q(M>0.){M_(p,1,g){Q(!eU[p])fd[p]-=d_(p,df);}}kg];}dP(dl);R eE(dl);}n_ B iX(t&a){b9 cl ch k_(h);A_ M jd(I dQ,I dK){Q(dQ==dK)R;i1 b=bL dQ];Q(dQ<dK){G_(k,dQ,dK){j2=bL k j4 cl j2 k_(k);}}E{O(ky dQ;k>dK;--k){j2=bL k kP;cl j2 k_(k);}}bL dK]=b;jV=i1(dK);};I ab=g*3+40;L_(X,ab){I P=-1,S=g+5;jL{I cN=cl fa[m]],s=cl fb[m]];Q(cN>=s){I gy=cN-s;
Q(gy<S){
S=gy;P=m;}}}Q(P!=-1){ci fa[P],d=fb[P];I cN=jV,kh B U=(s>=jC&&s<=jf);B W=(cN>=y co&&cN<=v co);Q(U&&W){D gP=gh>0.?gh:(b5);D Y=gP*(cx(bL cN kP,b)+(cN<g?cx(b,bL cN+1]):0))-2e-6*(cA(bL cN kP,b)+(cN<g?cA(b,bL cN+1]):0));D aa=gP*((s>1?cx(k1,d):0)+cx(d,bL s+1]))-2e-6*((s>1?cA(k1,d):0)+cA(d,bL s+1]));Q(Y<=aa)M(cN,s);E M(s,cN);}E Q(U){M(cN,s);}E Q(W){M(s,cN);}E{I fO=c_((cN+s)/2,jC,Y_(jf,g-1));M(cN,fO);Q(cl d]<=jV){I ac=c_(jV+1,y co,v co);M(cl d],ac);}}kG}I N=-1;bN{ky jV;Q(k<jC||k>jf){N=b j9
}}Q(N==-1){dP(a);R eE(a);}ky cl N];I ei=(k<y[N])?y[N]:v[N];M(k,ei);}dP(a);R eE(a);}n_ B iq(Z hs,D ao,D W,D ag,D av,C t*eJ,t&N,t*am=o_,B*ac=o_){Q(ac)*ac=F;Q(g<2)bU C I P=g+1;C I dx=g+1;S_ X_ D U=1e6;D cO=dD(hs);gh=cO;A_ ax kt->D{Q(b==P&&d==P)R-U;Q(b==P){R(y co==1&&cU co==cU[d+1])?0.:-U;}Q(d==P){R(jf==g&&c4 bP==c4[b+1])?0.:-U;}Q(!gW bP.cM(d))R-U;D aj=D(d_(b,d))*c0;D af=(W>0.||ag>0.)?iI(b,d):0.;D al jg Q(eJ!=o_&&ag>0.){D ae=D(il(*eJ,b,d))*c0;Q(ae>=0.){al=H_(0.,ae-(aj+af))+.25*ae;
}E{al=H_(-.0012,.2*ae);}}E Q(ii&&W>0.){I eI=ll,eH=lp;I cN=hU bP,ay=hU co;I aw=(cN<eI)?(eI-cN):((cN>eH)?(cN-eH):0);D au=8e-5*W*D(aw);Q(f9>=.12){au+=1e-5*W*D(a_(ay-(cN+1)));}R kH-ao*aj-W*af-au;}R kH-ao*aj-W*af-ag*al;};M_(b,1,dx){D*fT=dR+b*da;fT[0]jg M_(d,1,dx)fT co=-ax(b,d);}i2(dx);I cB[da]{},X[da jY M_(l,1,dx){ci e7 kv;Q(b jJ b<=dx){cB bP=l;X kv=b;}}Z an b1 bN{fB bP=(cB bP jJ cB bP<=g)?cB bP:0;hN bP=(X bP jJ X bP<=g)?X bP:0;Q(fB bP>0)an+=cx(b,fB bP);}g7=H_(g7,an);fM=T;I M[da];W_(T){
s_(M,0,(dx+1)jA);I ah kL(u,1,dx){Q(M[u]!=0)kG++ah;I cP=u,ar b1 W_(M[cP]jO ar<=dx+2){M[cP]=ah;cP=cB[cP];++ar;}}Q(ah<=1)K_;I ad=M[P];D ab=jz I dV=-1,Y=-1;M_(e,1,dx){lw];D az=kX f];M_(q,1,dx){lv];D as=kX cD];D at=k7 f];Q(as<=-U*.5||at<=-U*.5)kG D aA=k7 cD];jP S+=.05 lq.05;D aa=as+at-az-aA-S;Q(aa>ab){ab=aa;dV=e;Y=q;}}}Q(dV==-1){M_(e,1,dx){lw];M_(q,1,dx){lv];jP S+=2. lq 2.;D aa=(kX cD])+(k7 f])-(kX f])-(k7 cD])-S;Q(aa>ab){ab=aa;dV=e;Y=q;}}}}Q(dV==-1)bU I f=cB[dV],cD=cB[Y];cB[dV]=cD;
X[cD]=dV;cB[Y]=f;X[f]=Y;}I cP=cB[P];B fX bO;b9{Q(cP<1||cP>g||fX[cP])bU fX[cP]=T;N kw=i1(cP);cP=cB[cP];}Q(cP!=P)bU dP(N);Q(eE(N))kT t ak=N;B aq=iX(ak);t ai;B ap=iV(N.i,av,ai);Q(aq&&ap){N=ak;Q(am&&ac){*am=ai;*ac=T;}kT}Q(aq){N=ak;kT}Q(ap){N=ai;kT}bU}jW io(I b,I d,D d0){D hP=cZ(d0,b,d)-jD-.65*hI b7];u6&eX=fq b7];Z ec=Z(c_(hP,-.249,.249)*2097152.);eX=(eX&((jQ 44)-1))|(u6(ec)<<44);}n_ V gt(Z hs,C t*eJ=o_){D cO=dD(hs);B ac=hk==0.;D hG=dU?.65:.15;U_ W{D P;I d;};W eC jl D U[o],M jl I aa bO
;I first[o],db jl Q(eJ!=o_){bN{first bP=jC;db bP=jf;G_(l,cU bP,cU[b+1])first bP=H_(first bP,eJ->H[ef kv]+1);G_(l,c4 bP,c4[b+1])db bP=Y_(db bP,eJ->H[eg kv]-1);}}bN{I c2 b1 kd{u6 cw=gW bP.n[n];W_(cw){I d bV;jr Q(d<1||d>g)kG D eP=kH;D P=eP;Q(eJ){I cN=eJ->H bP,s=eJ->H co;I J=c_(cN,first co-1,db co-1);I n=c_(s-1,first bP,db bP);I cD=Y_(a_(J-cN),a_(n-s+1));D du=D(il(*eJ,b,d))*c0;P=eP-(.9+gx*.5)*H_(du,-0.00065)-1.2e-06*a_(cN-s)-0.00065*cD/(cD+9.);}dR[b*da+d]=-P;eC[c2]={P,d};Q(ac)U[c2]=eP-hG*D(d_(b,d))*c0;
M[c2]=eP;++c2;}}Q(c2==0){jI b1 hV bP jg gv bP jg fx bP jg kG}Q(ac){ne(U,U+c2/2,U+c2);D af=U[c2/2];hV bP=af;}ne(M,M+c2/2,M+c2);D ae=M[c2/2];I ab=H_(c2/2,c2-1-Y_(3,(c2-1)/8));ne(M+c2/2,M+ab,M+c2);gv bP=ae;fx bP=M[ab];I h=Y_(c2,fD);q_(eC,eC+h,eC+c2,[](C W&e,C W&f){R e.P>f.P;});L_(j,h)dA bP[j]=eC[j].d;jI=h;L_(c,c2){I d=eC jm.d;e6 co[aa co jX{-eC jm.P,b};}}jH{I c2=aa co;I h=Y_(c2,fD);Q(c2>h)q_(e6 co,e6 co+h,e6 co+c2);E t_(e6 co,e6 co+c2);ds co=h;fu co jg I dw=Y_(h,4);L_(c,dw)fu co+=cZ(cO,e6 co ja,d);
Q(dw)fu co/=dw;
L_(c,h)eD co bW e6 co ja;
}D fW=9e-05;I X b1 A_ Y kt{D J=(-dR[b*da+d]-.5*(fx bP+fu co))/fW;hL[X jX{b,d,e_(c_(J,-50.,50.))};};bX{L_(cq,cY jm)Y(c,dA jm[cq]);L_(cq,ds jm){ci eD jm[cq];Q(find(dA bP,dA bP+jI,c)!=dA bP+jI)kG Y(b,c);}}C D c5=e_(Y_(45.,.0016/fW));C D ad=e_(1.);D dl bO,ft bO,eb jl bX dl bW ft bW 1.;L_(cy,8){f_(eb,o,0.);L_(m,X){A_&N=hL[m];eb[N.b]+=N.fN*ft[N.d];}bX dl jZ:1.;f_(eb,o,0.);L_(m,X){A_&N=hL[m];eb[N.d]+=N.fN*dl[N.b];}bX ft jZ:1.;}bX{hh bW.5*fu jm-fW*l_(ft jm);hi bW.5*fx jm-fW*l_(dl jm);
}bX{L_(j,2){A_ d8 jd(I p){R j?dR[c*da+p]+.95*hh[p]:dR[p*da+c]+.95*hi[p];};I*S=j?dA jm:eD jm,cK=j?cY jm:ds jm;G_(l,1,cK){k9 S kv,h=l;W_(h>0&&d8(p)<d8(S[k3)){S[h]=S[k3;--h;}S[h]=p;}}}bX{ds bW Y_(ds jm,16);cY bW Y_(cY jm,16);}M_(p,1,g)M_(cC,1,g)io(p,cC,cO);}n_ B ib(I d2,B c7,D gV,D W,t&dl){kJ bN{ed bP la(c4[b+1]-c4 bP):(cU[b+1]-cU bP);I X la(g+1-jC):jf;++fn[X];}Z fd bO;Q(d2>=3){bN{Z e0 kL(cC,1,g){Q(b!=cC)e0+=c7?d_(cC,b):d_(b,cC);}fd bP=e0;}}D gQ=b5;M_(cy,1,g){I gb=g;I fw b1 cm I df=-1;
D S=1e100;I M=(cy>1)?(c7?dl.i[g+2-cy]:dl.i[cy kP):0;I U b1 Q(fM&&M>0){U la hN[M]:fB[M];}O(k4){I hA=(ew==0)?gb:g;bN{Q(eU bP||ed bP!=0)kG I ac la(g+1-jf):jC;I N la(g+1-jC):jf;Q(ac>cy||N>hA)kG D cJ jg Q(d2==0){cJ la(-ff bP+1e-3*N):(ff bP+1e-3*N);}E Q(d2==1){cJ=N*1000.+(c7?-ff bP:ff bP);}E Q(d2==2){cJ=(c7?-f2 bP:f2 bP)+.03*(c7?-ff bP:ff bP);}E Q(d2==4){cJ=D(fd bP)*c0+1e-5*N;}E{D fr jg Q(M>0){fr la(cZ(gQ,b,M)):(cZ(gQ,M,b));}Q(d2==5&&fM){Q(b==U)fr+=.003;Q(M>0){D ad la(dR[b*da+M]-gi bP-gj[M]):(dR[M*da+b]-gi[M]-gj bP);
fr-=.45*H_(0.,ad);}I P la hN bP:fB bP;Q(P jJ P jx!eU[P])fr+=0.0008;}D ab=D(fd bP)*c0;cJ=-fr+gV*ab+1e-5*(N-cy);
}Q(W>0.)cJ+=W*(ji-.5);Q(cJ<S){S=cJ;df=b;}}}Q(df==-1)bU I aa la(g+1-cy):cy;dl.i[aa k_(df);eU[df]=T;I Y la(g+1-y[df]):v[df];--fn[Y];Q(d2>=3){M_(p,1,g){Q(!eU[p]){fd[p]-=(c7?d_(df,p):d_(p,df));}}}Q(c7){G_(m,cU[df],cU[df+1])--ed[ef[m]];}E{kg];}}dP(dl);R eE(dl);}I_ B hz(ku,I b,I f)C{Q(f<jC||f>jf)bU O(I m=c4 bP,c5=c4[b km){Q(js<=f)bU}kT}I_ B hy(ku,I b,I f)C{Q(f<jC||f>jf)bU O(I m=cU bP,c5=cU[b km){Q(jM>=f)bU}kT}I_ B gX(ku,I e,I f)C{ci b3],d cf];R hz(a,b,f)&&hy(a,d,e);}jW g1(ku,I e,I A,I f,Z&w,Z&L,Z&K,I*dY=o_)C{
C Z gn=jo e kP,eo=jn e kP;Z M=jo e jK]-gn,x=jn e jK]-eo;w=x*(jo f]-gn)-M*(jn f]-eo);I cL=b3 kP,gC=b3],gD=b3 jK];I gl=b3+A],e8 cf],cB cf j4 u6 dd=(cz(cL,gl)+cz(e8,gC)+cz(gD,cB))-(cz(cL,gC)+cz(gD,gl)+cz(e8,cB));K=bQ;}jW hC(ku,I e,I A,I f,Z&w,Z&L,Z&K)C{Z gL=dC(a,e,e jK),lm(a,f,e-1),f4=dI(a,f,e-1);w=gL*f4-gM*f3;I cL cf kP,gl cf],e8=b3 kP;I gC=b3],gD=b3 jK],cB=b3+A];u6 dd=(cz(cL,gC)+cz(gD,gl)+cz(e8,cB))-(cz(cL,gl)+cz(e8,gC)+cz(gD,cB));K=i1(dd);L=fs(dd);}jW g0(ku,I e,I f,Z&w,Z&L,Z&K,I*dY=o_)C{
ci b3],d cf];Z f3=dC(a,e+1,f-1),f4=dI(a,e+1,f-1);w=(jE-jN)*f4+f3*(ce-j1)+(jE*ce-cd);I eo=b3 kP,M=b3+1],ey cf kP,de cf j4 u6 dd=(cz(eo,d)+cz(d,M)+cz(ey,b)+cz(b,de))-(cz(eo,b)+cz(b,M)+cz(ey,d)+cz(d,de));K=bQ;}jW gR(t&a,I h){ci ch,d=bL h j4 I cL=bL k3,cB=bL h+2];Z w=jE*ce-cd kn ch=i1(d);bL h+1 k_(b);cl d k_(h);jV=i1(h+1);jo h]=jo k3+eZ co;jn h]=jn k3+fS co;kj e1(h,y co==h);ks e1(h,v co==h);kj e1(h+1,jC==h+1);ks e1(h+1,jf==h+1);a.r+=w;bZ;}jW fF(t&a,I e,I A,I f,Z fo,Z L,Z K){kB j];
M_(k,e,f-A)j2=bL k+A];
L_(j,A)bL f-A+1+j]=gB[j];
gz(a,e,f);kQ}jW gS(t&a,I e,I A,I f,Z fo,Z L,Z K){kB j];D_(k,e jK,f+A)j2=bL k-A];L_(j,A)bL f+j]=gB[j];gz(a,f,e jK);kQ}jW gT(t&a,I e,I f,Z fo,Z L,Z K){i1 b=b3],d cf];b3]=d;bL f]=b;cl d k_(e);jV=i1(f);i3 M=eZ co-eZ bP;i3 N=fS co-fS bP;G_(k,e,f){jo k]+=M;jn k]+=N;}kj e1(e,y co==e);ks e1(e,v co==e);kj e1(f,jC==f);ks e1(f,jf==f);kQ}U_ fE{B eS=F;B dn=T;I e=0,f=0,G b1 I e2[3 jY Z w=0,L=0,K b1};fE ig(ku,I e,I f)C{fE x;Q(e==f||f<1||f>g)R x;ci b3];Q(f>e){Q(!hz(a,b,f))R x;Q(kj cM(f))R x;I cP=e+1;
W_(cP<=f-1){
I j=kj fP(cP,f-1);Q(j>f-1)K_ kC I n=j0],J=j0 j4 Q(y[J]>j-1||cV[n].cM(J))R x;x.e2[x.G jX j;cP=j+1;}g1(a,e,1,f,x.w,x.L,x.K);k8{I j=x.e2 kv;I n=j0],J=j0 j4 I M=(j==e+1)?b3 kP:j0 kP;I N=(j==f-1)?b:j0+2];x.w+=cv[J bT n]-cv[n bT J];x.L+=(cx(M,J)+cx(J,n)+cx(n,N))-(cx(M,n)+cx(n,J)+cx(J,N));x.K+=(cA(M,J)+cA(J,n)+cA(n,N))-(cA(M,n)+cA(n,J)+cA(J,N));}x.eS=T;x.dn=T;x.e=e;x.f=f;R x;}E{Q(!hy(a,b,f))R x;Q(ks cM(f))R x;I cP=f+1;W_(cP<=e-1){I j=ks fP(cP,e-1);Q(j>e-1)K_ kC I J=j0 kP,n=j0];Q(v[J]<j+1||cV[J].cM(n))R x;
x.e2[x.G jX j;cP=j+1;}hC(a,e,1,f,x.w,x.L,x.K);k8{I j=x.e2 kv;I J=j0 kP,n=j0];I M=(j==f+1)?b:j0-2];I N=(j==e-1)?b3+1]:j0 j4 x.w+=cv[n bT J]-cv[J bT n];x.L+=(cx(M,n)+cx(n,J)+cx(J,N))-(cx(M,J)+cx(J,n)+cx(n,N));x.K+=(cA(M,n)+cA(n,J)+cA(J,N))-(cA(M,J)+cA(J,n)+cA(n,N));}x.eS=T;x.dn=F;x.e=e;x.f=f;R x;}}jW iB(t&a,C fE&x){Q(x.G==0){Q(x.dn)fF(a,x.e,1,x.f,x.w,x.L,x.K);E gS(a,x.e,1,x.f,x.w,x.L,x.K);R;}Z M,P,N;Q(x.dn){g1(a,x.e,1,x.f,M,P,N);fF(a,x.e,1,x.f,M,P,N);k8 gR(a,x.e2 kv-1);}E{hC(a,x.e,1,x.f,M,P,N);
gS(a,x.e,1,x.f,M,P,N);k8 gR(a,x.e2 kv);}}I_ B hx(ku,I e,I f,I A)C{Q(A<1||e<1||e+A>f||f jK>g)bU I N=f jK;L_(j,A){k9 b3+j];I cC cf+j];Q(f+j>v[p]||e+j<y[cC])bU O(I m=c4[p],c5=c4[p km){I s=js;Q(s>=e+A&&s<=N)bU}O(I m=cU[cC],c5=cU[cC km){I M=jM;Q(M>=e&&M<=f-1)bU}}kT}jW hB(ku,I e,I f,I A,Z&w,Z&L,Z&K,I*dY=o_)C{Z gL=dC(a,e,e jK),lm(a,e+A,f-1),f4=dI(a,e+A,f-1);Z W=dC(a,f,f jK),X=dI(a,f,f jK);w=(W*gM-gL*X)+(W-gL)*f4+f3*(gM-X);I U=b3 kP,M=b3],N=b3 jK];I P cf],dy cf jK],S cf+A];Q(f==e+A){u6 dd=(cz(U,P)+cz(dy,M)+cz(N,S))-(cz(U,M)+cz(N,P)+cz(dy,S));
K=bQ;}E{I Y=b3+A],e8 cf kP;u6 dd=(cz(U,P)+cz(dy,Y)+cz(e8,M)+cz(N,S))-(cz(U,M)+cz(N,Y)+cz(e8,P)+cz(dy,S));K=bQ;}}jW f6(t&a,I e,I f,I A,Z fo,Z L,Z K){i3 M=(jo f jK]-jo f kP)-(jo e jK]-jo e kP);i3 N=(jn f jK]-jn f kP)-(jn e jK]-jn e kP);L_(j,A)w_(b3+j],bL f+j]);gz(a,e,e jK);G_(k,e+A,f){jo k]+=M;jn k]+=N;}gz(a,f,f jK);kQ}I_ B iS(ku,I m,I u,I j,I h)C{A_ N jd(I k){Q(k>=m&&k<m+h)R k+u-m;Q(k>=u&&k<u+h)R k+j-u;Q(k>=j&&k<m)R k+h;Q(k>=m+h&&k<j+h)R k-h;R k;};O(I e:{u,m}){I M=e==u?j:u;L_(c,h){
k9 b3+c],cq=M+c;Q(cq<y[p]||cq>v[p])bU Q(e>M){G_(l,cU[p],cU[p+1])Q(N(cl ef kv])>=cq)bU}E{G_(l,c4[p],c4[p+1])Q(N(cl eg kv])<=cq)bU}}}kT}template<class iu>jW iR(ku,I m,I u,I j,I h,Z&du,Z&d4,Z&es,C iu&U,I*dY=o_)C{I e=Y_(u,m),f=H_(u,m);Z go=dC(a,e,e+h-1),N=dI(a,e,e+h-1);Z S=dC(a,f,f+h-1),P=dI(a,f,f+h-1);du=(S*N-go*P)+(S-go)*dI(a,e+h,f-1)+dC(a,e+h,f-1)*(N-P);I c=j<m?j:m+h,l=j<m?m-1:j+h-1;du+=(j<m?1:-1)*(dC(a,u,u+h-1)*dI(a,c,l)-dI(a,u,u+h-1)*dC(a,c,l));ci bL m],d=bL m+k3,p=bL u],cC=bL u+k3;
u6 dd b1 A_ M jd(I n,I J){dd+=cz(n,J);U(n,J);};M(bL u kP,b);M(d,bL u+h]);dd-=cz(bL u kP,p)+cz(cC,bL u+h])+cz(bL m kP,b)+cz(d,bL m+h]);Q(j<m){M(j0 kP,p);M(cC,j0]);M(bL m kP,bL m+h]);dd-=cz(j0 kP,j0]);}E{M(bL m kP,bL m+h]);M(j0+k3,p);M(cC,j0+h]);dd-=cz(j0+k3,j0+h]);}es=i1(dd);d4=fs(dd);Q(dY)*dY=fH(dd);}jW iA(t&a,I m,I u,I j,I h,I dk,Z du,Z d4,Z es){A_ M jd(I dQ,I dK){Q(dQ>dK)gS(a,dQ,h,dK,0,0,0);E fF(a,dQ,h,dK+h-1,0,0,0);};Q(dk<0)M(j,m);f6(a,Y_(m,u),H_(m,u),h,dk*du,dk*d4,dk*es);Q(dk>0)M(m,j);
}I_ D gc(I b,D hE=.24)C{R gv bP+hE*H_(0.,fx bP-gv bP)+1e-9;}h_ B fR(t&a,I ab,B ea){Q(g<4||bM>=c6)bU D cO jw;u1 M bO;Q(ab==0){b9 M[h]=u1(b0 1);}E Q(ab==1){b9 M[h]=u1(h&1);}E Q(ab==2){D az[o],ao jl kY{az[h]=cZ(cO,ch,bL h+1]);ao[k3=az[h];}ne(ao,ao+(g-1)/3,ao+(g-1));D a2=ao[(g-1)/3];u1 aR=u1(b0 1);b9{M[h]=aR;Q(h<g&&az[h]<=a2&&(b0 3)!=0)aR^=1;}}E Q(ab==3){L_(eK,g/3+4){j8;ke];I kh Q(s==h+1)kG M[h]b1 M[s]=1;kM Y_(h,s)+1,cE=H_(h,s)-1;M_(k,cp,cE){Q(M[k]jO(b0 1))M[k]=1;}}b9{lo M[h]^=1;}
}E Q(ab==4){pair<D,I>ag jl b9{D a4=(h>1)?cZ(cO,bL k3,ch):0.;D bd=(h<g)?cZ(cO,ch,bL h+1]):0.;ag[k3={a4+bd+1e-4*ji,h};}I gp=c_(g/4,2,g-2);ne(ag,ag+gp,ag+g);L_(c,gp)M[ag ja]=1;}E Q(ab==5){D al jl b9 al[k3=f2[ch];ne(al,al+g/2,al+g);D aD=al[g/2];b9{u1 q=(f2[ch]>aD)?1:0;lo q^=1;M[h]=q;}}E Q(ab==6){I P[o],dy jl I de b1 kR{Q(y[ch]==v[ch]){++h;kG}I cq=h;W_(k2 5&&y cb(b8],.25)){++cq;}P[de]=h;dy[de]=cq;++de;h=cq+1;}B bh=((b0 1)!=0);I as=0,aC=0,aX=-4;B aY bO;I bg=(de>4)?cu.cR(0,Y_(4,de-1)):0;
G_(f,bg,de){
Q(P[f]<=aX+3)kG
B aV=F;jv Q(aY[k]){aV lh}Q(aV)kG I ac=g+5;Q(!bh){ci bL dy[f]];I c5=Y_(4,jI);L_(X,c5){I s=cl dA bP[X]];Q((s<P[f]||s>dy[f]+1)&&M[s]jO s>aC+2&&s<ac)ac=s;}}E{I n=bL P[f]];I c5=Y_(4,ds[n]);L_(X,c5){I dr=cl eD[n][X]];Q((dr<P[f]-1||dr>dy[f])&&M[dr]jO dr>aC+2&&dr<ac)ac=dr;}}Q(ac<=g){jv M[k]=1;aY[ac]=T;aC=ac;aX=dy[f];++as;}}Q(as<2&&de>=2){pair<D,I>au jl L_(f,de){I aE=P[f],aF=dy[f];D be=(aE>1)?cZ(cO,bL aE kP,bL aE]):0.;D bf=(aF<g)?cZ(cO,bL aF],bL aF+1]):0.;au[f]={be+bf+5e-4*ji,f};}t_(au,au+de);
I aZ=H_(4,g/18);I bi=c_(g/22,2,18);O(kW de&&as<bi;++c){I f=au ja;B f8=F;M_(k,H_(1,P[f]-aZ),Y_(g,dy[f]+aZ)){Q(M[k]==1){f8 lh}}Q(!f8){jv M[k]=1;++as;}}}}E Q(ab==7){I P[o],dy jl D f7[o],ap jl I de kp hE=.36*ji;kR{I cq=h;Q(y[ch]<v[ch]){W_(k2 18&&y cb(b8],hE)){++cq;}}P[de]=h;dy[de]=cq;f7[de]=D(dC(a,h,cq))/D(ki(1,dI(a,h,cq)));ap[de]=f7[de];++de;h=cq+1;}ne(ap,ap+de/2,ap+de);D aD=ap[de/2];L_(f,de){u1 q=(f7[f]>aD)?1:0;lo q^=1;jv M[k]=q;}}E{I fm bO,aO bO,aQ bO;I c9 b1 kR{I cq=h;W_(k2 7&&y[b8]]<v[b8]]&&y cb(b8],.24)){
++cq;}M_(k,h,cq)fm[k]=c9;aO[c9]=ch;aQ[c9]=b8];++c9;h=cq+1;}I N jl f_(N,c9,-1);L_(dm,c9/2+6){I f bR(0,c9-1);I aa=f;Q((dm&1)==0){ci aQ[f];ke];aa=fm[cl d]];}E{I n=aO[f];Q(ds[n]==0)kG k9 eD[n][cu.cR(0,Y_(5,ds[n])-1)];aa=fm[cl p]];}Q(aa==f)kG Q(N[f]<0&&N[aa]<0){N[f]=I(b0 1);N[aa]=N[f]^1;}E Q(N[f]<0){N[f]=N[aa]^1;}E Q(N[aa]<0){N[aa]=N[f]^1;}}L_(f,c9){Q(N[f]<0){N[f]=(f>0&&(b0 3)!=0)?(N[f kP^1):I(b0 1);}}b9 M[h]=u1(N[fm[h]]);}I S[o],U jl I G=0,cK b1 b9{Q(M[h]==0)S[++G]=ch;E U[++cK]=ch;
}Q(G==0||cK==0)bU Z aG bO,aH bO;M_(c,1,G)aG bW aG[c kP+cv[S jm];M_(l,1,cK)aH kv=aH[l kP+cv[U kv];I ak bO,aj bO;M_(c,1,G){ci S jm;D_(l,cK,1){Q(eM bP.cM(U kv)){ak bW l j9}}}M_(l,1,cK){I d=U kv;D_(c,G,1){Q(eM co.cM(S jm)){aj kv=c j9}}}I aJ kL(c,0,G){Q(c>0&&ak jm>aJ)aJ=ak jm;kM aJ;Q(c>0&&y[S jm]-c>cp)cp=y[S jm]-c;Q(c>0&&d7[c kP>cp)cp=d7[c kP;d7 bW cp;en bW(c<G)?Y_(cK,v[S jT]-c-1):cK;}I aI kL(l,1,cK){Q(aj kv>aI)aI=aj kv;I bb=H_(aI,y[U kv]-l);O(kW bb&&c<=G;++c){Q(l-1<en jm)en bW l-1;
}Q(l<=cK){
I a5=v[U kv]-l;M_(c,H_(0,a5+1),G){Q(l>d7 jm)d7 bW l;}}}M_(c,1,G)d7 bW H_(d7 jm,d7[c kP);D_(c,G-1,0)en bW Y_(en jm,en jT);C I Y=cK+1;S_ X_ D dL=jz Q(!ea&&a kk)ea=T;C D a1[]={1.,3.2,14.,65.,320.};D ar jh Z aM=a.r;B d6=F;t aq;A_ aK jd(D dp,t&aL)->B{D ko;M_(c,0,G){kM d7 jm,cE=en jm;Q(cp<=cE){I fG=c*Y+cp;I c3=cE-cp+1;f_(ej[0]+fG,c3,dL);f_(ej[1]+fG,c3,dL);}}Q(0>=d7[1]&&0<=en[1]&&ak[1]jO y[S[1]]<=1&&1<=v[S[1]]){ej[0][1*Y+0]jg gA[0][1*Y+0]b1}Q(1>=d7[0]&&1<=en[0]&&aj[1]jO y[U[1]]<=1&&1<=v[U[1]]){
ej[1][0*Y+1]jg gA[1][0*Y+1]=1;}M_(c,0,G){I aW=d7 jm,aB=en jm;Q(aW>aB)kG I fT=c*Y;I a6=(c+1)*Y;I av=(c>0)?S jm:0;I ad kI S jT:0;I de kI ak jT:0;I a3 kI y[ad]:0;I bc kI v[ad]:0;I a8 kI d7 jT:(cK+1);I a7 kI en jT:-1;Z a9=aG jm;M_(l,aW,aB){Q(c jO l==0)kG I er=fT+l;D am=ej[0][er];D an=ej[1][er];Q(am<=li&&an<=li)kG I j=c+l+1;Z gY=a9+aH kv;I aw=(l>0)?U kv:0;Q(c<G&&l>=de&&l>=a8&&l<=a7&&a3<=j&&j<=bc){D ai=dp*D(cs[ad]*gY);ls{W=am+fj*cx(av,ad)kU(av,ad)-ai;}Q(an>li){D dN=an+fj*cx(aw,ad)kU(aw,ad)-ai;
Q(dN>W){
W=dN;ah=1;}}I dF=a6+l;Q(W>ej[0][dF]){ej[0][dF]=W;gA[0][dF]=ah;}}Q(l<cK&&l+1<=aB){I ae=U[l j4 Q(c>=aj[l+1]&&y[ae]<=j&&j<=v[ae]){D ai=dp*D(cs[ae]*gY);ls{W=am+fj*cx(av,ae)kU(av,ae)-ai;}Q(an>li){D dN=an+fj*cx(aw,ae)kU(aw,ae)-ai;Q(dN>W){W=dN;ah=1;}}I dF=er+1;Q(W>ej[1][dF]){ej[1][dF]=W;gA[1][dF]=ah;}}}}}Q(cK<d7[G]||cK>en[G])bU I ay=G*Y+cK;I aS=(ej[1][ay]>ej[0][ay])?1:0;Q(ej[aS][ay]<=li)bU I X=G,aP=cK,ax=aS;D_(at,g,1){I er=X*Y+aP;u1 ba=gA[ax][er];Q(ax==0)aL.i[at k_(S[X--]);E aL.i[at k_(U[aP--]);
ax=ba;}dP(aL);kT};Q(ea){t c8;Q(aK(1.,c8)&&eE(c8)&&c8.r<aM){aM=c8.r ln}}E{D e4=c0;L_(d5,5){lx K_;D dp=c0*a1[d5];t c8;Q(!aK(dp,c8))K_;Q(c8.z){D k6;Q(dH>ar j_){ar=dH ln}Q(d5>0 b2){D aU=e4,aT=dp;O(I aN b1 aN<2 b2;++aN){D aA=r_(aU*aT);t af;Q(!aK(aA,af))K_;Q(af.z){D a0=dc(af.cr,af.cS,af.r);Q(a0>ar j_){ar=a0;aq=af;d6=T;}aT=aA;}E{aU=aA;}}}K_;}e4=dp;}}Q(d6){a=aq;Q(a.z)eq(a);}R d6;}n_ B hf(b6 W,b6 X,t&aq,B c7=F){Q(g<4||bM>=c6)bU Q(hD(W,X)>=g-2)bU i1 aa[o],ab jl I am[o],an jl b9{aa[h]la W.i[g+1-h]:W kw;
ab[h]la X.i[g+1-h]:X kw;am[aa[h]]=h;an[ab[h]]=h;}D cO=dD(H_(W.cr,X.cr));C D aw[]={1.,4.,22.,140.};cj ah=512;D at=H_(dc(W.cr,W.cS,W.r),dc(X.cr,X.cS,X.r));B d6=F;A_ au jd(D dp,B&ar)->B{ar=F;M_(j,0,g)fc[j]cn++gq;Q(gq==0){s_(hg,0,Q_(hg));gq=1;}fc[0].pb({0,0,0,-1,0,0.});B ap=F;L_(j,g){A_&dO=fc[j];Q(dO cg){ap lh}Q(I(dO jS)>ah){ne(dO j5,dO j5+ah,dO.end(),[](C gN&e,C gN&f){R e.dT>f.dT;});dO.resize(ah);}A_&ae=fc[j j4 I af la(g-j):(j+1);A_ as jd(I aj,I ak,I f7,I b,i3 U,Z Y,D al){I er=aj*iw+ak;
Q(hg[er]!=gq){
hg[er]=gq;hK[0][er]=-1;hK[1][er]=-1;}i3&ag=hK[f7][er];Q(ag==-1){ag=i3(ae jS);ae.pb({i1(aj),i1(ak),i1(b),U,Y,al});}E Q(al>ae[ag].dT){ae[ag]={i1(aj),i1(ak),i1(b),U,Y,al};}};L_(U,I(dO jS)){C gN M=dO[U];I c=M.c,l=M.l;I S=c+1;W_(S jx an[aa[S]]<=l)++S;Q(S<=g){ci aa[S];Q(jC<=af&&af<=jf){I N=l;W_(N>0&&am[ab[N]]<=S)--N;Z fY=(c7?jN:ce)*M.gZ;Z Y=M.gZ+(c7?ce:jN);D cJ=M lb(cO,b,M.fv):cZ(cO,M.fv,b);as(S,N,0,b,U,Y,cJ);}}I N=l+1;W_(N jx am[ab[N]]<=c)++N;Q(N<=g){I d=ab[N];Q(d!=(S<=g?aa[S]:-1)&&y co<=af&&af<=v co){
I ad=c;W_(ad>0&&an[aa[ad]]<=N)--ad;Z fY=(c7?jE:j1)*M.gZ;Z Y=M.gZ+(c7?j1:jE);D cJ=M lb(cO,d,M.fv):cZ(cO,M.fv,d);as(ad,N,1,d,U,Y,cJ);}}}}Q(ap||fc[g]cg)bU C A_&ac=fc[g];I ai b1 G_(P,1,I(ac jS)){Q(ac[P].dT>ac[ai].dT)ai=P;}L_(P,I(ac jS)){t c8;I cP=P;D_(u,g,1){I av la(g+1-u):u;c8.i[av]=fc[u][cP].fv;cP=fc[u][cP].iU;}dP(c8);Q(c8.z){Q(P==ai)ar=T;D k6;Q(dH>at j_){at=dH ln}}}kT};D e4=c0;O(I d5 b1 d5<4 b2;++d5){D dp=c0*aw[d5];B ao=F;Q(!au(dp,ao))K_;Q(ao){Q(d5>0 b2){B ga=F;au(r_(e4*dp),ga);
}K_;}e4=dp;}Q(d6)dM(aq);R d6;}n_ B eT(t&a,I M,I N,I ak,I ad,B ea){lx bU M=H_(1,M);N=Y_(g,N);I am=N-M+1;ak=Y_({ak,c1,am});Q(ak<3)bU D cO jw;I W=ak-1;Q(N-M<W)bU I aa[32];I S b1 B ah bO;A_ av jd(I k)->B{Q(k>=M&&k<N&&!ah[k]&&S<W){j6;kT}bU};Q(!ea&&(ad==3||ad==4)){O(I a2 b1 a2<3&&S<W-1;++a2){I aj bR(M,N-1);D a5=cZ(cO,bL aj],bL aj+1]);L_(dm,3){I aD bR(M,N-1);D a6=cZ(cO,bL aD],bL aD+1]);Q(a6<a5){a5=a6;aj=aD;}}av(aj);Q(ad==3){I aF=bL aj];le{I dX=cY[aF kq F;L_(j,Y_(6,dX)){I d=dA[aF][(aG+j)%dX];
I kh Q(s>M&&s<=N&&av(s-1)){aF=k1;an lh}}Q(!an)K_;}}E{I aE=bL aj j4 le{I dX=ds[aE kq F;L_(j,Y_(6,dX)){k9 eD[aE][(aG+j)%dX];I dr=cl p];Q(dr>=M&&dr<N&&av(dr)){aE=bL dr j4 an lh}}Q(!an)K_;}}}}Q(S<W){pair<D,I>Y jl I ai b1 I aO=c_(am/14,2,18);G_(k,M,N){Q(ah[k])kG ci j2,d=bL k j4 D eP=kH;D cJ=eP;Q(ad==1){I aP=H_(M,k-aO+1),aX=Y_(N,k+aO);Z a7=dC(a,aP,k),a9=dI(a,aP,k);Z a8=dC(a,k+1,aX),ba=dI(a,k+1,aX);D be=D(ki(0,a7*ba-a8*a9))*c0;D bj=D(ki(0,cd-jE*ce))*c0;cJ=eP-1.35*be-2.*bj+0.0004*ji;}
E Q(ad==2){
B bh=(jC==jf)||(y co==v co);cJ=eP-(bh?.05:0.)+.0025*ji;}E{cJ=eP+0.0004*ji;}Y[ai jX{cJ,k};}I aI=W-S;Q(ai<aI)bU Q(ad==1&&am>=40){t_(Y,Y+ai);I bf=H_(3,am/(ak*2));O(kW ai&&S<W;++c){ky Y ja;B f8=F;L_(l,S){Q(a_(aa kv-k)<bf){f8 lh}}Q(!f8){j6;}}O(kW ai&&S<W;++c){ky Y ja;Q(!ah[k]){j6;}}}E{ne(Y,Y+aI,Y+ai);L_(c,aI)aa[S jX Y ja;}}t_(aa,aa+W);I a0 kZ,a1 kZ,ar kZ,P kZ,U kZ;I aB kZ,aA kZ;Z aC kZ,ap kZ;fl aN kZ,aM kZ;I dg=ak;I dO=M;kS{I ac=(c<W)?aa jm:N;a0 bW dO;a1 bW ac;ar bW ac-dO+1;P bW bL dO];
U bW bL ac];aC bW dC(a,dO,ac);ap bW dI(a,dO,ac);kM M,cE=N-ar jm+1;L_(j,ar jm){ci bL dO+j];Q(jC-j>cp)cp=jC-j;Q(jf-j<cE)cE=jf-j;aN jm.eh(b);aM jm|=cV bP;}Q(cp>cE)bU aB bW cp;aA bW cE;dO=ac+1;}u3 au[c1 jY kS{L_(l,dg){Q(c!=l&&aM kv.ij(aN jm)){au jm|=(1U<<l);}}}C Z aw=gH+dC(a,1,M-1);C I ae=bL M kP;C I ag=bL N j4 Z aH=0,aY=aw;Z aT=cx(ae,P[0])+cx(U[dg kP,ag);Z aS=cA(ae,P[0])+cA(U[dg kP,ag);kS{aH+=ap jm*aY;aY+=aC jm;Q(c+1<dg){aT+=cx(U jm,P jT);aS+=cA(U jm,P jT);}}C u3 ab=(1U<<dg);g4[0]b1
g3[0]b1 O(u3 G=1;G<ab;++G){I f=z_(G);u3 cL=G^(1U<<f);g4[G]=g4[cL]+aC[f];g3[G]=g3[cL]+ar[f];}Q(!ea&&a kk)ea=T;C D bg[]={1.,3.2,14.,65.,300.};S_ X_ D dL=jz B d6=F;I ay[c1 jY D aK jh Z ax=a.r;A_ aJ jd(D dp,B&bi)->B{D ko;O(u3 G b1 G<ab;++G){kS e5[G]bW dL;}kS{Q(au jm!=0||M<aB jm||M>aA jm)kG Z aZ=ap jm*aw;D cJ=-dp*D(aZ)+fj*cx(ae,P jm)kU(ae,P jm);e5[1U<<c]bW cJ;gd[1U<<c]bW aZ;hF[1U<<c]bW 255;}O(u3 cw=1;cw<ab-1U;++cw){I aV=M+g3[cw];Z gY=aw+g4[cw];u3 al b1 u3 eA=(ab-1U)^cw;W_(eA){I cB=z_(eA);
eA&=eA-1;Q((au[cB]&cw)==au[cB]&&aB[cB]<=aV&&aV<=aA[cB]){al|=(1U<<cB);}}Q(!al)kG B bd=((cw|(al&-al))==ab-1U)&&(p_(cw)==dg-1);u3 as=cw;W_(as){I db=z_(as);as&=as-1;D aW=e5[cw][db];Q(aW<=li)kG Z bb=gd[cw][db];I a3=U[db];u3 c8=al;W_(c8){I cB=z_(c8);c8&=c8-1;Z fY=ap[cB]*gY;D cJ=aW-dp*D(fY)+fj*cx(a3,P[cB])kU(a3,P[cB]);Q(bd){cJ+=fj*cx(U[cB],ag)kU(U[cB],ag);}u3 at=cw|(1U<<cB);Q(cJ>e5[at][cB]){e5[at][cB]=cJ;gd[at][cB]=bb+fY;hF[at][cB]=u1(db);}}}}u3 af=ab-1U;I az=-1;D aL=dL;L_(db,dg){Q(e5[af][db]>aL){
aL=e5[af][db];az=db;}}Q(az==-1)bU bi=(a.r-aH+gd[af][az])<=cF;L_(db,dg){Q(e5[af][db]<=li)kG Z ao=a.r-aH+gd[af][db];Q(!ea&&ao>cF)kG I X kZ;u3 fI=af;I aq=db;D_(u,dg-1,0){X[u]=aq;u1 x=hF[fI][aq];fI^=(1U<<aq);aq=x;}Z aR=cx(ae,P[X[0]])+cx(U[X[dg kP],ag);Z aQ=cA(ae,P[X[0]])+cA(U[X[dg kP],ag);O(I u b1 u+1<dg;++u){aR+=cx(U[X[u]],P[X[u+1]]);aQ+=cA(U[X[u]],P[X[u+1]]);}Q(ea){Q(ao<ax){kK T;}}E{D dH=dc(a.cr-aT+aR,a.cS-aS+aQ,ao);Q(dH>aK j_){aK=dH;kK T;}}}kT};Q(ea){B bc=F;aJ(1.,bc);}E{D e4=c0;
O(I d5 b1 d5<5 b2;++d5){
D dp=c0*bg[d5];B a4=F;Q(!aJ(dp,a4))K_;Q(a4){Q(d5>0 b2){B ga=F;aJ(r_(e4*dp),ga);}K_;}e4=dp;}}Q(d6){i1 aU jl m_(aU+M,a.i+M,am*Q_(i1));I bk=M;L_(u,dg){I fm=ay[u];M_(k,a0[fm],a1[fm]){bL bk jX aU[k];}}dP(a);Q(a.z)eq(a);}R d6;}n_ V ip(t&a,D N){Q(a kc)R;O(I M b1 M<16&&a kk&&bM<N;++M){eT(a,1,g,c1,M%3,T);Q(a kc)K_;fR(a,M%6,T);}Q(a kc)R;D fW=H_(1.,D(a.r-fC)/H_(1,g));D eB=fW*.22;I em b1 W_(a kk){Q((++em&1023)==0){Q(bM>=N)K_;Q((em&8191)==0){fR(a,(em>>13)%6,T);Q(a kc)K_;Q(g>=4){I dg=Y_(g,c1);
I A bR(1,g-dg+1);eT(a,A,A+dg-1,dg,0,T);Q(a kc)K_;}}}I go bR(0,2);Q(go jO g>=2){j8,d bY*j1;lu{gR(a,h);}}E Q(go==1&&g>=2){I e bR(1,g);ci b3];I d3=e;Z dE kL(f,e+1,jf){Q(!hz(a,b,f)||kj cM(f))K_;Z w=ce*dC(a,e+1,f)-jN*dI(a,e+1,f);Q(w<dE){dE=w;d3=f;}}D_(f,e-1,jC){Q(!hy(a,b,f)||ks cM(f))K_;Z w=jN*dI(a,f,e-1)-ce*dC(a,f,e-1);Q(w<dE){dE=w;d3=f;}}Q(d3>e){Z w,L,K;g1(a,e,1,d3,w,L,K);fF(a,e,1,d3,w,L,K);}E Q(d3<e){Z w,L,K;hC(a,e,1,d3,w,L,K);gS(a,e,1,d3,w,L,K);}}E Q(g>=3){I e bR(1,g-2);I f bR(e+2,g);
Q(!gX(a,e,f))kG
Z w,L,K;g0(a,e,f,w,L,K);lu{gT(a,e,f,w,L,K);}}eB=H_(1.,eB*.99985);}dP(a);}n_ v_<t>iC(){v_<t>cT;cT jy(28);
U_ ae{I d2;B af;D gV;D aj;};C ae am[]={{0,F,0.,0.},{0,T,0.,0.},{4,F,0.,0.},{4,T,0.,0.},{2,F,0.,0.},{1,F,0.,0.},{3,F,.15,0.},{3,T,.15,0.},{3,F,.8,0.},{3,T,.8,0.},{3,F,2.5,0.},{3,F,.03,0.},};Z M=numeric_limits<Z>::H_();Z ab kN N=Z(65000)*H_(1,g-1);t ac;B aa=F;D az=bM;O(C A_&q:am){Q(bM-az>.14&&!cT cg)K_;t a;lr{Q(a.r<M){M=a.r;ac=a;aa=T;bN hU bP=jV;ii=T;}ab=H_(ab,a.r);Q(a.z)N=H_(N,a.cr);cT k0;}}Q(!cT cg){hc=M;D aB=D(ki(0,M-fC));D aA=D(ki(1,gG));dU=(M>cF||aB/aA>.82||D(cF-M)<.04*D(ki(1,ab-M)));
}Q(g<=500&&bM<.85){A_ ai jd(t&u){Q(!u.z&&u kk){O(I W b1 W<6&&u kk;++W){eT(u,1,g,c1,W%3,T);Q(u kc)K_;fR(u,W%6,T);}}cT.pb(u);Q(u.z){dM(u);N=H_(N,u.cr);t P=u;fU(P,4,5);fV(P,10);cT.pb(P);dM(P);N=H_(N,P.cr);}};Z aw=jp?ct.r:M;B X=(!dU&&D(aw)*c0<.45);Q(bM<.55){C t*ax=(!X&&aa)?&ac:o_;D ar=dU?1.25:(X?.38:.42);D ap=dU?.52:(X?.18:.22);D at=dU?.28:(X?0.:.09);D an=dU?1.1:.18;t ak,S;B ag=F;Q(iq(jp?ct.cr:N,ar,ap,at,an,ax,ak,&S,&ag)){ai(ak);Q(ag){cT.pb(S);Q(S.z)dM(S);}}}C t*ad=jp?&ct:(aa?&ac:o_);
Z ay=(ad!=o_)?ad->r:M;B Y=(!dU&&D(ay)*c0<.45);D as=dU?.85:(Y?.18:.22);D aq=dU?.26:(Y?0.:.09);D au=dU?.16:(Y?0.:.05);D ao=dU?.9:.12;t al,U;B ah=F;Q(iq(jp?ct.cr:N,as,aq,au,ao,Y?o_:ad,al,&U,&ah)){ai(al);Q(ah){cT.pb(U);Q(U.z)dM(U);}}C ae av[]={{5,F,.15,0.},{5,T,.15,0.},{5,F,.75,0.},{5,T,.75,0.},{5,F,2.2,0.},{5,F,.25,0.0005},{5,T,.25,0.0005},{3,F,.4,0.0006},};O(C A_&q:av){Q(bM>.68&&!cT cg)K_;t a;lr{M=Y_(M,a.r);hc=M;cT k0;}}}Q(!jp&&!cT cg){ju;O(j7++c){ip(cT jm,1.5);Q(cT jm.z)dM(cT jm);
}}R cT;}n_ D h8(ku){D cO jw;D hG=dU?.65:.15;v_<D>N;N jy(g);bN{Q(jI==0)kG I W=dA bP[0];D df=cZ(cO,b,W)-hG*D(d_(b,W))*c0;D fL=df-hV bP;Q(fL>1e-7)N.pb(fL);}D P=0.00035;Q(!N cg){ne(N j5,N j5+N jS/2,N.end());D Y=N[N jS/2];D X=l_(H_(3.5,hw/2.8));P=Y/X;}D S jh v_<D>M;M jy(512);O(I eK b1 eK<1400&&M jS<400;++eK){j8;Q((eK&1)==0||jI==0){I d bY*j1;Q(a.r+w>cF)kG I cL=bL k3,cB=bL h+2]kn kE-jq;}E{I d=lc;I kh Q(s==h+1)kG I ei=(s<h)?h:(h+1);fE x=ig(a,s,ei);Q(x.eS&&a.r+x.w<=cF){D cI=dc(a.cr+x.L,a.cS+x.K,a.r+x.w)-jq;
}E Q(h+1 jx a_(s-(h+1))>=2){I e=Y_(s,h+1),f=H_(s,h+1);Q(gX(a,e,f)){Z w,L,K;g0(a,e,f,w,L,K);Q(a.r+w<=cF){kE-jq;}}}}}gk=c_(P*1.15,8e-5,0.00085);D U=P;Q(M jS>=16){uz cQ=M jS/5;ne(M j5,M j5+cQ,M.end());U=M[cQ]/(-l_(.32));}R c_(.55*P+.45*U,6e-5,.0042);}I_ B g5(b6 u)C{R fM&&g7>0&&u.z&&f9<.24&&D(u.cr)>=.9*D(g7)&&D(ki(0,u.r-hc))*c0<=.016;}template<class N>jW iH(ku,I e,I dZ,I dW,N f1)C{Z du=0,d4=0,es=0,M=0,gy b1 I ev=0,dh=Y_(dW-1,dZ>0?g-e:e-1);M_(c,0,dh){I f=e+c*dZ,d cf];ev=H_(ev,c+dZ*((dZ>0?y co:v co)-e));
dh=Y_(dh,c+dZ*((dZ>0?v co:y co)-e));Q(ev>dh||c>dh)K_;Q(dZ>0){G_(m,cU co,cU[d+1])Q(jM>=e)R;}E{G_(m,c4 co,c4[d+1])Q(js<=e)R;}du+=dZ*(jE*gy-j1*M);M+=jE;gy+=j1;Q(c==0)kG I k cf-dZ];d4+=dZ*(cx(d,k)-cx(k,d));es+=dZ*(cA(d,k)-cA(k,d));Q(c<ev)kG k9 Y_(e,f),cC=H_(e,f),b=bL p],n=bL cC],cL=bL p kP,d9=bL cC j4 f1(p,cC,du,d4+cx(cL,n)+cx(b,d9)-cx(cL,b)-cx(n,d9),es+cA(cL,n)+cA(b,d9)-cA(cL,b)-cA(n,d9));}}jW iG(t&a,I e,I f,Z du,Z d4,Z es){reverse(a.i+e,a.i+f+1);gz(a,e,f);a.cr+=d4;a.cS+=es;a.r+=du;
a.z=a kc;}float hI[o*o jY D hk jg D gx b1 unsigned it[o*o jY n_ B iP(b6 e,b6 f,t&dt,D hO,B reverse)C{I dJ[o],S[o],ac[o],cK b1 b6 p=reverse?f:e;b6 cC=reverse?e:f;M_(k,1,g){I J=cC.H[p.i[k]];I n=I(lower_bound(dJ+1,dJ+1+cK,J)-dJ);ac[k]=n==1?0:S[n kP;dJ[n]=J;S[n]=k;cK+=n>cK;}Q(cK==g)bU I b bO,d bO,M[o],eG jl b[cK+1]=d[cK+1]=g+1;O(I n=cK,j=S[cK];n;--n,j=ac[j]){I ab=p.i[j];b[n]=e.H[ab];d[n]=f.H[ab];}M_(c,0,cK){M bW c;G_(k,b jm+1,b jT)eG[e.i[k]]=c;}A_ find jd(I j){W_(M[j]!=j){M[j]=M[M[j]];
j=M[j];}R j;};M_(c,0,cK)G_(j,d jm+1,d jT){ky find(c),cq=find(eG[f.i[j]]);Q(k!=cq)M[k]=cq;}U_ ag{Z du=0,d4=0,X=0,W kp P b1};ag eQ jl I af[o],ae[o],count b1 B U bO;M_(c,0,cK){I l=af bW find(c);Q(b jm+1==b jT&&d jm+1==d jT)kG A_&cD=eQ kv;Q(!U kv){U kv=T;ae[count jX l;}Z dl=0,ft b1 A_ f5 jd(b6 fe,I gf,I ad,I dk){M_(j,gf+1,ad){I cL=fe.i[j kP,cP=fe.i[j];cD.d4+=dk*cx(cL,cP);cD.X+=dk*cA(cL,cP);Q(j==ad)K_;cD.du+=dk*cs[cP]*(fe jb j kP-fe jb gf]);dl+=dk*cv[cP];ft+=dk*cs[cP];}};f5(e,b jm,b jT,-1);
f5(f,d jm,d jT,1);cD.du+=(e jb b jm]+cD.W)*ft+dl*(e jc g]-e jc b jT kP);cD.W+=dl;}D cO=dD(e.cr),dz=dc(e.cr,e.cS,e.r);B aa=F,dw bO;I N[o],size b1 L_(j,count){I l=ae[j];A_&cD=eQ kv;cD.P=cO*cD.d4-2.e-6*cD.X-hO*cD.du;Q(cD.P<=1.e-13)kG ky size++;W_(k&&eQ[N[k kP].P<cD.P){N[k]=N[k kP;--k;}N[k]=l;dw kv=T;}Q(!size)bU A_ Y jd(){t cM;I k kL(c,0,cK){B gp=dw[af jm];C I*n=gp?d:b;C A_&fA=gp?f:e;G_(j,n jm+1,n jT)cM.i[++k]=fA.i[j];Q(c<cK)cM.i[++k]=e.i[b jT];}Q(k!=g)bU dP(cM);Q(!cM.z||!eE(cM))bU
D dH=dc(cM.cr,cM.cS,cM.r);Q(dH<=dz+1.e-13)bU dz=dH;dt=cM;aa=T;kT};Q(!Y()&&size>1){f_(dw,cK+1,F);L_(c,Y_(size,12)){I l=N jm;dw kv=T;Q(!Y())dw kv=F;}}R aa;}cj d1=2048;i1 h6[o][d1];n_ B iQ(b6 U,C i1**ex,I count,t&dt,D hP,D hn){u6 dj[d1]{},W bO;gO X(982231451);bN W bP=X.hJ();fl e3[d1];D cO=dD(U.cr);D dT[d1]{},d9[d1];I S[2*d1],P[d1],eG[d1],M[d1],eW[d1];I gr[d1 jY ex[0]=U.i;M_(k,1,g){Q(!(k&15)&&bM>=hn)bU s_(S,-1,Q_(S));L_(e,count){I d8=I(dj[e]&(2*d1-1));I di=S[d8];O(;di>=0;di=P[di]){
Q(dj[di]!=dj[e])kG
I cq b1 W_(cq<8&&e3[di].n[cq]==e3[e].n[cq])++cq;Q(cq==8)K_;}Q(di<0){di=e;M[e]=-1;P[e]=S[d8];S[d8]=e;}eG[e]=di;I l=M[di];W_(l>=0&&ex[eW kv][k kP!=ex[e][k kP)l=l==di?-1:P kv;Q(l<0){Q(e==di){M[e]=e;}E{P[e]=M[di];M[di]=e;}eW[e]=e;}E Q(dT[e]>dT[eW kv])eW kv=e;}L_(e,count){I di=eG[e],b=ex[e][k],dQ kp dh=-1.e90;O(I l=M[di];;l=P kv){I J=eW kv;D ec=dT[J]+cZ(cO,ex[J][k kP,b);Q(ec>dh){dh=ec;dQ=J;}Q(l==di)K_;}h6[k][e k_(dQ);d9[e]=dh-hP*gr[e]*ce;gr[e]+=eZ bP;e3[e].eh(b);dj[e]^=W bP;}m_(dT,d9,count*Q_(D));
}I N b1 G_(e,1,count)Q(dT[e]>dT[N])N=e;O(ky g;k;--k){dt.i[k]=ex[N][k];N=h6[k][N];}dP(dt);R dt.z&&dc(dt.cr,dt.cS,dt.r)>dc(U.cr,U.cS,U.r)+1.e-13;}cj ge=256;cj ik=d1-1-ge;i1 hX[d1]jl I hR=0,g9=0,hd b1 B hT=F;gO iY{42590419};n_ V h9(b6 u,B N){I M;Q(N){M=hR++%ge;}E{I l=hd<ik?hd:iY.cR(0,hd);++hd;Q(l>=ik)R;g9=H_(g9,l+1);M=ge+l;}m_(hX[M],u.i,(g+2)*Q_(i1));}n_ V iF(){Q(!jp||hR+g9<2)R;C i1*fe[d1];I cK=1;L_(l,Y_(hR,ge))fe[cK jX hX kv;L_(l,g9)fe[cK jX hX[l+ge];D hn=c6-.012;O(I l b1 l<3&&bM<hn;++l){
t j;D hO=l?(l==1?1.12:1.55)*c0:c0;Q(iQ(ct,fe,cK,j,hO,hn))eq(j);Q(j kc)K_;}}h_ V gw(t&a,D aQ,D a1,D bI,B ah){Q(g<=1)R;D d0 jw;D ba=0,bj b1 bN L_(c,Y_(5,jI)){I d=dA bP jm;D m=cZ(d0,b,d);ba+=a_(m-cZ(d0,d,b));bj+=H_(0.,m-gv bP);}D av=dU?3.5:12.;Z aW=ki(1,cF/125);A_ ab jd(Z q)->D{R(q<=cF)?0.:(av*D(q-cF)*c0);};D f0=bM;D ax=H_(1e-4,aQ-f0);D eB=a1;D bG=bI/H_(1e-12,a1);I aP kp aX=1.,ei=.085;I aF=0,ay kp aU jg I aL kp bf=f0;u6 em b1 A_ aR jd(Z L,Z K,Z w)->D{D aO jg{D p=D(L)*d0;Q(p>-.02&&p<.02)aO=p*(1.-.5*p);
E Q(1.+p>1e-12)aO=l_(1.+p);
E R jz
}R aO-D(w)*(1.+gx)*c0-2e-6*D(K);};A_ ak jd(Z L,Z K,Z w)->D{Z c9=a.r+w;Q(!ah&&c9>cF)R jz Q(ah&&c9>cF+aW)R jz R aR(L,K,w)-(ab(c9)-ab(a.r));};A_ al jd(D cI,Z bB)->B{Q(cI<=-1e20)bU++ay;Q(bB<=cF)++aF;B bu=(cI>=0.)||(cI>eB*hb[(iM++)&65535]);aP+=bu&&cI<-1e-12;R bu;};A_ bH kt{R cZ(d0,b,d)-jD;};A_ ao kt{R D(Z(cz(b,d))>>44)*(1./2097152.);};A_ aI jd()->I{I dN jR lo R dN;D bt=ao(bL dN],bL dN+1]);L_(dm,5){I aN jR D bb=ao(bL aN],bL aN+1]);Q(bb<bt){bt=bb;dN=aN;}}R dN;};W_(T){Q(ay>=1024){D by=a.r*c0-.9992;
gx=c_(gx+.12*c_(by*600.,-1.,1.),0.,3.);Q(ah){D bm=D(aF)/D(ay);Q(bm<.4)av=Y_(300.,av*1.35);E Q(bm>.85)av=H_(1.2,av*.85);Q(aF jO jp){a=ct;d0 jw;}}Q(ax>1.){D bF=(ay*ei+2.)/(aP+2.);aX=c_(aX*x_(bF,.095),.165,2.1);}aP b1 ay b1 aF b1}Q((++em&255)==0){D now=bM;Q(now>=aQ||now>=c6)K_;D ag=(now-f0)/ax;eB=a1*x_(bG,ag);Q(ax>1.){ei=.11*x_(.05,ag);eB*=aX;Q(ag>=.18){hT=T;h9(a,F);}hk=eB;aU=(ag>.1&&ag<.96)?eB*(.4)/24.:0.;Q((em&1023)==0){C i1*i=a.i;++aL;G_(k,1,g)++it[(i[k]<<9)|i[k+1]];}}Q(ag>.85)ah=F;
Q(!ah&&a kk&&jp){
a=ct;d0 jw;}Q(ax>1.&&(em&2047)jO ag>=.26&&jp){t dt;Q(iP(ct,a,dt,c0*(1.+gx),B((em/2048)&1))){eq(dt);}}Q(now-bf>=.25&&now+.045<aQ){C t*bl=(!a.z&&jp)?&ct:&a;Q(ax>1.&&aL>0){D v=24./aL;bN jH{A_&count=it b7];I eu=I(v*count+.5);iZ(b,d,eu);count b1}aL b1}gt(bl->cr,bl);bf=now;}}Q(ba<.7*bj&&(b0 127)<45U){I q jR I e=0,f kN du=0,d4=0,es kp dz=jz A_ f1 jd(I p,I cC,Z r,Z eQ,Z gu){D d=ak(eQ,gu,r);Q(d>dz){e=p;f=cC;du=r;d4=eQ;es=gu;dz=d;}};iH(a,q,1,14,f1);Q(e&&al(dz,a.r+du)){iG(a,e,f,du,d4,es);
ca;}kG}u3 aK=b0 127;Q(aK<6){j8,d bY*j1;I cL=bL k3,cB=bL h+2]kn jB;Q(al(cI,a.r+w)){gR(a,h);
ca;}}E Q(aK<23){I q=aI();I W=bL q],jt kG I aB kp N=jz fE a5;I a6=0,a7 kN dE=0,aa=0,Y b1 I dX kz;I bK=Y_(dX,5);u3 a3 b1 L_(j,bK){I cQ;Q(j<2&&j<dX&&(b0 3)!=0){cQ=j;}E{D aw=ji;cQ=Y_(dX-1,I(aw*aw*dX));}Q(a3&(1U<<cQ)){cQ=j%dX;Q(a3&(1U<<cQ))kG}a3|=(1U<<cQ);I p,cC;Q(P){p=W;cC=dA[W][cQ];}E{p=eD[U][cQ];cC=U;}I dr=cl p],ae=cl cC];Q(ae==dr+1)kG A_ bs jd(I bA,I bJ){fE x=ig(a,bA,bJ);Q(x.eS){D cI=ak(x.L,x.K,x.w);Q(cI>N){N=cI;aB=1;a5=x;dE=x.w;}}};A_ br jd(I eo,I ey){Q(ey jJ ey jx a_(eo-ey)>=2){
I fy=Y_(eo,ey),fz=H_(eo,ey);Q(gX(a,fy,fz)){Z w,L,K;g0(a,fy,fz,w,L,K);jB;Q(cI>N){N=cI;aB=2;a6=fy;a7=fz kA;}}}};bs(ae,(ae<dr)?dr:(dr+1));bs(dr,(dr<ae)?(ae-1):ae);br(ae,dr+1);br(dr,ae-1);}Q(aB!=0 ld){Q(aB==1)iB(a,a5);E gT(a,a6,a7,dE,aa,Y);ca;}}E Q(aK<112){U_ aA{I e,c3,f;Z di,m,q;I j=0,dY b1};X_ I aD=19;aA ex[aD],aH{};I a0 kp bi b1 I am=0,dw kN aG=0,aE=0,aC=0,bc=a.r,aT=a.r;D dh=jz C Z ap=cF+(ah?aW:0);C Z bd=ap+aW;I an=0,bo kp bn=1.;I q=aI();B aZ=((b0 255)<85U);A_ aY jd(C aA&j,I dk){
Q(j.j)iA(a,j.e,j.f,j.j,-j.c3,dk,j.q,j.di,j.m);
E Q(j.c3==-1&&j.f>j.e+1)gT(a,j.e,j.f,lj q,lj di,lj m);
E Q(j.c3<0)f6(a,j.e,j.f,-j.c3,lj q,lj di,lj m);
E fF(a,j.e,dk<0?j.f+1-j.e-j.c3:j.c3,j.f,lj q,lj di,lj m);
};L_(S,aD){aA cy{};D N=-1e30,ai=jz C B aJ=aZ&&S+1<aD;A_ aj jd(I e,I c3,I f)__attribute__((always_inline)){Z w;u6 as,at,au,aS=0,eb;Q(c3>0||e-c3==f){ky e-1,cq=k+a_(c3),end=c3>0?f:f-c3-1;Z fQ=jo k],n=jn k];w=(jn cq]-n)*(jo end]-fQ)-(jo cq]-fQ)*(jn end]-n);ci j2,d=b8],J=bL end];k9 b3],cC=b8+1],dj=bL end j4 as=cz(b,cC);at=cz(d,dj);au=cz(J,p);eb=as+at+au-cz(b,p)-cz(d,cC)-cz(J,dj);}E{ky e-1,cq=k-c3,v=f-1,j=v-c3;Z gn=jo cq]-jo k],eo=jn cq]-jn k];Z bg=jo j]-jo v],ey=jn j]-jn v];Z bC=jo v]-jo cq],bD=jn v]-jn cq];
w=bg*eo-gn*ey+(bg-gn)*bD+bC*(eo-ey);ci j2,d=b8],n=bL v],J=j0];k9 b3],cC=b8+1],dj cf],gf=j0 j4 as=cz(b,dj);at=cz(d,gf);au=cz(n,p);aS=cz(J,cC);eb=as+at+au+aS-cz(b,p)-cz(d,cC)-cz(n,dj)-cz(J,gf);}Z L=fs(eb),K=i1(eb);I ad=fH(eb);Q(S){C aA&cL=ex[S kP;Q(!(aG+L||aE+K||aC+w)||!(cL.di+L||cL.m+K||cL.q+w))R;}Z lk R;lt{lf{e,c3,f,L,K,w,0,ad};}j3=cI;Q(aJ&&cI<0&&cI>-.005){k9 I(Z(as)>>44),cC=I(Z(at)>>44);I J=I(Z(au)>>44),n=I(Z(aS)>>44);I a4=Y_(p,cC),a9=Y_(J,n);I bw=Y_(0,Y_(a4,a9));I ga=Y_(0,Y_(H_(a4,a9),Y_(H_(p,cC),H_(J,n))));
D ar=bw/2097152.,bx=ga/2097152.;d8-=ar*.8+bx*.24;}Q(cI>=0)d8+=10;Q(d8>ai){ai=d8;N=cI;cy={e,c3,f,L,K,w,0,ad};}};A_ bh jd(I u,I j,I h,I dZ){Q(u<1||j<1||H_(u,j)+h>g+1||a_(j-u)<=h)R;k9 bL u];Q(j<y[p]||j>v[p])R;M_(cD,1,8){I m=j+cD*dZ;Q(m<1||m+h>g+1||a_(m-u)<=h)K_;I G=dZ>0?m-1:m+h;Q(dZ>0?G+h>v[bL G]]:G-h<y[bL G]])K_;Q(!iS(a,m,u,j,h))kG Z w,L,K;I ad kp ar b1 iR(a,m,u,j,h,w,L,K,[&](I b,I d){Q(aJ&&b&&d)ar=Y_(ar,ao(b,d));},&ad);Z lk kG lt{lf{m,-h,u,L,K,w,j,ad};}j3=cI+(cI>=0?10.:-.8*ar);
Q(d8>ai){
ai=d8;N=cI;cy={m,-h,u,L,K,w,j,ad};}}};I W=bL q],jt K_;I ac kz;static_assert(fD<=32);u6 a2 b1 L_(dm,(S?10:2)){Q(!S&&(dm>=ac||cy.c3))K_;Q(S&&dm){Q(cY[W]&&ds[U])P=!P;ac kz;}Q(S)ac=Y_(ac,10);D aw=ji;I cQ=Y_(ac-1,I(aw*aw*ac));Q(!S&&(b0 255)<240U){A_ bk jd(I J){I M=P?q:cl eD[U][J]];I s=P?cl dA[W][J]]:q+1;Q(s==M+1||(kr-1))R-1e6;k9 bL M],cC=bL s],e=k1,f=bL M j4 D dT=-.6*(P?ao(e,cC):ao(p,f))-4e-05*J;Q((a2>>(J+32*I(P)))&1)R-1e6;R dT;};D bp=bk(cQ);G_(c,1,2){I J=Y_(ac-1,I(ji*ji*ac));Q(J==cQ)kG
D ec=bk(J);Q(ec>bp){cQ=J;bp=ec;}}}u6 a8=1ull<<(cQ+32*I(P));Q(a2&a8){kG}a2|=a8;I M=P?q:cl eD[U][cQ]];I s=P?cl dA[W][cQ]]:(q+1);Q(s==M+1)kG __builtin_prefetch(&fq[(bL M]<<9)|bL s]],0,1);__builtin_prefetch(&fq[(k1<<9)|bL M+1]],0,1);Q(kr-1)kG{kM Y_(M+1,s),cE=H_(M+1,s);I c5=Y_(cE-cp-I(s<=M),4);I dn=1,dS=1;O(I h=1;h<=c5&&(dS<=c5||dn<=c5);++h){Q(dn<=c5){I e=cp+h-1,f=cE+h-1;Q(f>g||f>v[b3]]||e<y[bL f]])dn=c5+1;E{I cC cf],p=b3];G_(m,cU[cC],cU[cC+1]){I J=jM;Q(J>=cp&&J<cE){dn=c5+1 j9}}jj{
I J=js;Q(J<cE)dn=H_(dn,J-cp+1);}Q(h>=dn)aj(cp,-h,cE);}}Q(dS<=c5){I e=cp-h,f=cE-h;Q(e<1||f>v[b3]]||e<y[bL f]])dS=c5+1;E{I cC cf],p=b3];jj{I J=js;Q(J>=cp&&J<cE){dS=c5+1 j9}}G_(m,cU[cC],cU[cC+1]){I J=jM;Q(J>=cp)dS=H_(dS,cE-J);}Q(h>=dS)aj(e,-h,f);}}}}Q(aZ&&!S){I h bR(1,3);bh(s,M+1,h,1);bh(M+1-h,s-h,h,-1);}Q(s>M+1){I fL=s-1-M;I dn=(y[bL s]]<=M+1)?Y_(g-s+1,36):0;I dS=(v[bL M]]>=s-1)?Y_(M,36):0;Q(dn&&ks fP(M+1,s-1)<s)dn b1 Q(dS&&kj fP(M+1,s-1)<s)dS b1 Q(!(dn|dS))kG G_(k,M+1,s){k9 j2;
dn=Y_(dn,v[p]-k);dS=Y_(dS,k-y[p]);}G_(f,s,s+dn){I p cf];Q(y[p]>f-fL)K_;B aq=F;G_(m,cU[p],cU[p+1]){ky jM;Q(k>M&&k<s){aq lh}}Q(aq)K_;aj(M+1,fL,f);}O(I e=M;e>M-dS;--e){k9 b3];Q(v[p]<e+fL)K_;B aq=F;jj{ky js;Q(k>M&&k<s){aq lh}}Q(aq)K_;aj(e,M-e+1,s-1);}}E{kM H_(s,s+M-v[bL s]]);I cE=Y_(M-1,s+M-1-y[bL M]]);cE=ks fP(s,cE)-1;Q(cp>cE||kj fP(cE+1,M)<=M)kG I eV jl eV[M+1]=g;O(ky M;k>cp;--k){eV[k]=Y_(eV[k+1],k-y[j2]);Q(eV[k]<=cp-s){cp=k j9}}O(I f=s;f<=cE&&cp<=cE;++f){I p cf];cp=H_(cp,f+M-v[p]);
jj{
ky js;Q(k<=M)cp=H_(cp,k);}I c3=f-s+1;Q(f>=cp&&c3<=eV[f+1])aj(s,c3,M);}}}Q(S){I dW=7;kM H_(q+1-dW,1);O(kD f){jF{kO}D_(e,q,cp){Q(v[b3]]<e+f-q){cp=e+1 j9}aj(e,q+1-e,f);}}}Q(S>0){ci bL q],d=bL q j4 D bE=H_(0.,-bH(b,d));D bv=c_(N-bi+(N<0?.5*(ai-N):0.),0.,.004);D fK=(bv-bE-hI b7])*.15;hI b7]+=float(fK);io(b,d,d0);}bi=N;Q(!cy.c3)K_;ex[am jX cy;a0+=cy.dY;aG+=cy.di;aE+=cy.m;aC+=cy.q;B bz=am<aD&&am-dw<5&&dh<0&&N>-.003&&aZ&&ai>dh-0.00068;Q(!bz){--am j9}aY(cy,1);I X kp af=1.;D az=1e30;I h=cy.c3;
O(I k:{cy.j?cy.j-1:cy.e-1,cy.j?cy.j-h-1:(h<0?cy.e-h-1:cy.f-h),h<0?cy.f-1:cy.f,h<0?cy.f-h-1:0,cy.j?(cy.j<cy.e?cy.e-h-1:cy.e-1):0}){
Q(k<1||k>=g)kG
D n=ao(j2,bL k+1]);Q(n<az){af=az;X=q;az=n;q=k;}E Q(n<af){af=n;X=k;}}Q(an&&cl an]+1==cl bo]){D d=bn+8e-05;Q(d<az-2e-05){af=az;X=q;q=cl an];}E Q(d<af){af=d;X=cl an];}}bn=af;an b1 Q(X>0&&X<g&&X!=q&&af<-0.0002){an=bL X];bo=bL X j4}}D fN jg L_(c,dw){C A_&p=c+1==dw?aH:ex jm;fN+=p.j?5:p.c3<0&&p.f>p.e-p.c3?4:3;}fN*=.25;B be=dw&&al(dh<0?dh+eB*(.56)*Y_(5.,fN):dh,aT);dw=be?dw-1:0;W_(am>dw){aY(ex[--am],-1);}Q(be){aY(aH,1);ca;}}E Q(aK<115&&g>=6){I dN=aI();ci bL dN],n=bL dN j4 I dV=0,d3=0,aM kN dE=0,aa=0,Y kp N=jz
A_ bq jd(I p,I cC,B aV){kM Y_(p,cC),cE=H_(p,cC);I c5=Y_(cE-cp-I(aV?cC>p:cC<p),9);c5=Y_(c5,aV?cp:g+1-cE);M_(A,2,c5){I he=aV?1-A:0;I e=cp+he,f=cE+he;Q(!hx(a,e,f,A))kG Z w,L,K;hB(a,e,f,A,w,L,K);jB;Q(cI>N){N=cI;dV=e;d3=f;aM=A kA;}}};Q(jI)bq(dN+1,cl lc],F);Q(ds[n])bq(dN,cl eD[n][cu.cR(0,Y_(6,ds[n])-1)]],T);Q(aM!=0 ld){f6(a,dV,d3,aM,dE,aa,Y);ca;}}E Q(g>=5){I q=aI();I dW=(g_>.02||f9>.05)?12:5;kM H_(q+1-dW,1);I dV=0,d3 kN dE=0,aa=0,Y kp N=jz O(kD f){jF{kO}D_(e,q,cp){Q(v[b3]]<e+f-q){cp=e+1 j9
}Z w,L,K;g1(a,e,q+1-e,f,w,L,K);jB;Q(cI>N){N=cI;dV=e;d3=f kA;}}}Q(dV ld){fF(a,dV,q+1-dV,d3,dE,aa,Y);ca;}}}}V fV(t&a,I P){C I N[]={2,7,3,5,6,2,7,8,4,5,0,1};B S=(!dU&&D(a.r)*c0<.4);O(I q b1 q<P b2;++q){I M=N[(i7++)%12];Q(S&&M==5)M=7;fR(a,M,F);}}V fU(t&a,I P,I S){Q(g<4)R;C I N[]={3,4,0,1,3,2,4,0};O(I q b1 q<P b2;++q){k5 N[q&7]:(q%3);eT(a,1,g,c1,fI,F);}Q(g>28){C I U[]={46,78,128,56};O(I n b1 n<S b2;++n){I M=Y_(g,U[n&3]);I A bR(1,g-M+1);k5 N[(n+1)&7]:(n%3);eT(a,A,A+M-1,c1,fI,F);}}}n_ V iT(t&a,I X){
Q(g<=5)R;
D cO jw;Z P=cF+ki(1,cF/200);I M=H_(8,g/4);I e3 b1 O(I eK b1 eK<X*30&&e3<X;++eK){I e bR(2,g-2);L_(dm,2){I N bR(2,g-2);Q(cZ(cO,bL N kP,bL N])<cZ(cO,b3 kP,b3]))e=N;}I U=Y_(6,g-e);I W=eK&3;Q(W==0){I A=1;W_(A<U&&y[b3+A]]<v[b3+A]]&&cZ(cO,b3 jK],b3+A])>=gc(b3 jK],.25)){++A;}I S=b3 kP;Q(cY[S]>0){I d=dA[S][cu.cR(0,Y_(6,cY[S])-1)];I kh Q(s>=e+A&&s<=e+M&&s jK jx cZ(cO,k1,d)<gc(k1,.45)&&hx(a,e,s,A)){Z w,L,K;hB(a,e,s,A,w,L,K);Q(a.r+w<=P&&K<=25000){f6(a,e,s,A,w,L,K);++e3;kG}}}}Q(W<=2){I A bR(1,U);
Q(e+2*A<=g){
I f bR(e+A,Y_(g-A+1,e+M));Q(hx(a,e,f,A)){Z w,L,K;hB(a,e,f,A,w,L,K);Q(a.r+w<=P){f6(a,e,f,A,w,L,K);++e3;kG}}}}I f bR(H_(1,e-M),Y_(g,e+M));Q(a_(e-f)>=2){I fy=Y_(e,f),fz=H_(e,f);Q(gX(a,fy,fz)){Z w,L,K;g0(a,fy,fz,w,L,K);Q(a.r+w<=P){gT(a,fy,fz,w,L,K);++e3;}}}}}n_ V hW(t&dB,I,B){lx R;fU(dB,kb?3:5,kb?8:16);fV(dB,kb?28:16);Q(bM<c6)fU(dB,kb?2:4,2);Q(bM<c6)fV(dB,kb?12:8);Q(dB.z)dM(dB);Q(jp&&dB.z b2){t dt;Q(hf(ct,dB,dt,F))dB=dt;Q(hf(ct,dB,dt,T))dB=dt;}Q(dv jS>=2&&dB.z b2){O(uz eO b1 eO<dv jS b2;++eO){
t dt;Q(hf(dB,dv[eO],dt,(eO&1)!=0))dB=dt;}}Q(dB.z)dM(dB);}I_ I i_(b6 u,I k)C{R u.i[k];}n_ B i5()C{I gm[11]{},M[11]{},i[11]{},dz[11 jY jL gm[fb[m]]|=1<<fa[m];bX M_(l,g6 jm,hj jm)M kv|=1<<c;D ec=-1e100;A_ f1 jd(A_&&N,I j,I fi,Z dl,Z r,Z eQ,Z gu)->V{Q(r>cF)R;
Q(j>g){
D J=dc(eQ,gu,r);Q(J>ec){ec=J;bX dz bW i jm;}R;}I db=i[j kP;O(I cw=M[j]&~fi;cw;cw&=cw-1){k9 z_(cw);Q(gm[p]&~fi)kG i[j]=p;N(N,j+1,fi|(1<<p),dl+cv[p],r+dl*cs[p],eQ+cx(db,p),gu+cA(db,p));}};f1(f1,1,0,0,fC,0,0);Q(!dz[1])bU bX printf("%d%c",dz jm,c==g?'\n':' ');kT}n_ V iE(t&aa)C{I P[o],N jl bN{P bP=g6 bP;N bP=hj bP;}L_(c,fh){I dS=fg jm,dn=fg[fh-c kP;jL{ci fa[m],d=fb[m];Q(b==dS)P co=H_(P co,P bP+1);Q(d==dn)N bP=Y_(N bP,N co-1);}}L_(d2,4){B M=d2&1,Y=d2>=2;I ed bO,U[o],dG[o],W bO;jL++ed[M?fa[m]:fb[m]];
bN{
U bP=M?g+1-N bP:P bP;lg=M?g+1-P bP:N bP;Q(U bP>lg||U bP<1||lg>g)R;++W[lg];}t S;bX{I X=g;Q(!Y){I count kL(l,c,g){count+=W kv;Q(count==l-c+1){X=l j9}}}I p b1 bN Q(!ed bP&&U bP<=c&&c<=lg&&lg<=X){Q(!p){p=b;kG}Z fK=jN*cs[p]-cv[p]*ce;Q(M)fK=-fK;Q((Y&&lg!=dG[p])?lg<dG[p]:fK<0||(fK jO lg<dG[p]))p=b;}Q(!p)K_;S.i[M?g+1-c:c k_(p);--W[dG[p]];ed[p]=-1;jL{ci fa[m],d=fb[m];Q(M?p==d:p==b)--ed[M?b:d];}Q(c==g){dP(S);Q(S.z){aa=S;R;}}}}}n_ B i4(){using P=__int128_t;U_ ae{u6 cw;I gr,et;};U_ ai{P ec;
I aj,db;};X_ I ad=1<<18;X_ I ac=110000,ab=940000,ag=8350000;v_<ae>fA,dF;v_<ai>dJ,d9;v_<I>X(ad);v_<u3>N;fA jy(ac);dF jy(ac);dJ jy(ab);d9 jy(ab);N jy(ag);Z ei=65000LL*(g-1);v_<P>ah((g+1)*(g+1));Z ev=0,S=100000LL*(g-1);L_(ew,9){Z fJ=eL+ei;Q(!fJ||bM>1.95)bU bN jH ah[b*(g+1)+d]=P(cF)*(500000LL*cx(d,b)-fJ*cA(d,b));fA cn dJ cn N cn fA.pb({0,0,0});dJ.pb({0,-1,0});N.pb(0);I aa[64 jY u6 U kL(H,1,g){Q(bM>2.25)bU u6 af=0,dG=0,gm[64 jY bN{Q(jC!=H)kG Q(!~U)bU I f=Z_(~U);aa[f]=b;af|=jQ f;U|=jQ f;
}O(u6 G=U;G;G&=G-1){I f=Z_(G),b=aa[f];Q(jf==H)dG|=jQ f;O(u6 dj=U;dj;dj&=dj-1){I J=Z_(dj);Q(eM bP.cM(aa[J]))gm[f]|=jQ J;}}U&=~dG;dF cn d9 cn I W=(ew*o+H)*ad;I he=I(N jS-dJ jS);O(C A_&eG:fA){u6 cw=eG.cw|af;u6 Y=cw&dG;Q(Y&(Y-1))kG O(u6 G=Y?Y:cw;G;G&=G-1){I f=Z_(G);Q(cw&gm[f])kG ci aa[f];u6 eA=cw^(jQ f);I dj=I((eA*11400714819323198485ULL)>>46);W_(X[dj]>=W&&dF[X[dj]-W].cw!=eA)dj=(dj+1)&(ad-1);Q(X[dj]<W){Q(I(dF jS)>=ac)bU X[dj]=W+I(dF jS);dF.pb({eA,eG.gr+eZ bP,-1});}P dh b1 I dQ=-1;
O(I h=eG.et;h>=0;h=dJ[h].aj){
I d=dJ[h].db;P J=dJ[h].ec+ah[b*(g+1)+d];Q(dQ<0||J>dh){dh=J;dQ=h;}}Q(I(d9 jS)>=ab||I(N jS)>=ag)bU dh-=P(fJ)*500000*eG.gr*ce;ae&f5=dF[X[dj]-W];d9.pb({dh,f5.et,b});f5.et=I(d9 jS)-1;N.pb((u3(he+dQ)<<9)|u3(b));}}Q(dF cg)bU fA.w_(dF);dJ.w_(d9);}I eW b1 G_(h,1,I(dJ jS))Q(dJ[h].ec>dJ[eW].ec)eW=h;t M;I j=I(N jS-dJ jS)+eW;O(I H=g;H;--H){M.i[H k_(N[j]&511);j=I(N[j]>>9);}dP(M);Q(!M.z)bU eq(M);Q(M.cr==ei){ct=M;kT}Q(M.cr>ei){ev=ei+1;S=Y_(S,M.cr);}E{S=ei-1;ev=H_(ev,M.cr);}Q(ev>S)K_;ei=M.cr<ev||M.cr>S?(ev+S)/2:M.cr;
}bU}n_ V i0(){iK();iW();Q(g==1){printf("1\n");R;}Q(g<=10&&i5())R;i8();Q(ha==g){t ah;bX ah.i[y jm k_(c);b9{Q(h>1)putchar(' ');printf("%d",ah kw);}putchar('\n');R;}Q(hw<=54.&&bM<1.95&&i4()){bX printf("%d%c",ct.i jm,c==g?'\n':' ');R;}iD();A_ cT=iC();Q(cT cg){t a;b9 ch=i1(fg[k3);dP(a);cT k0;}Q(!jp){ju;O(j7++c){D as=Y_(c6-.15,bM+1.8);ip(cT jm,as);Q(cT jm.z)dM(cT jm);}}b6 am=jp?ct:cT[0];gt(am.cr,&am);Q(g<=c1&&jp){t ae=ct;eT(ae,1,g,g,0,F);D aq=h8(ct);gw(ae,Y_(1.8,c6),aq*1.4,aq*.02,T);
Q(jp){
t dB=ct;eT(dB,1,g,g,0,F);}}E{t_(cT j5,cT.end(),[&](b6 e,b6 f){Q(e.z!=f.z)R e.z>f.z;Q(!e.z)R e.r<f.r;R dc(e.cr,e.cS,e.r)>dc(f.cr,f.cS,f.r);});B aa=(kb&&g_<.02&&(dU||D(jp?ct.r:hc)*c0>=.45));v_<t>P;uz aw=aa?2:3;I aD=H_(1,I((g-1)*.86));O(C A_&c8:cT){B af=F;O(C A_&u:P){Q(hD(c8,u)>=aD){af lh}}Q(!af)P.pb(c8);Q(P jS>=aw)K_;}Q(P cg)P.pb(cT[0]);O(A_&u:P){Q(u.z){fU(u,4,2);fV(u,8);dM(u);}}D S=h8(jp?ct:P[0]);D ag=.13;D now=bM;Q(now<ag&&P jS>1){D az=(ag-now)/D(P jS);O(uz Y b1 Y<P jS;++Y){A_&u=P[Y];
B ac=(Y jO g5(u));D aF=ac?Y_(S*.88,gk*.95):(S*(aa?.9:1.));D aG=ac?Y_(S*.28,gk*.3):(S*(aa?.32:.34));gw(u,bM+az,aF,aG,T);Q(!u.z&&u kk){eT(u,1,g,c1,1,T);fR(u,2,T);}Q(u.z){fU(u,3,6);fV(u,8);dM(u);}}Q(dv jS>=2&&jp){t cP=ct;O(uz eO b1 eO<dv jS;++eO){t ai;Q(hf(cP,dv[eO],ai,(eO&1)!=0))cP=ai;}}}t M=jp?ct:P[0];gt(M.cr,&M);D ap kV;D aj=4.36;D ao=4.6;Q(bM<aj){gw(M,aj,ap*.58,ap*.16,T);Q(jp)M=ct;fU(M,4,12);fV(M,12);Q(M.z)dM(M);gt(M.cr,&M);}Q(bM<ao){Q(jp&&dc(ct.cr,ct.cS,ct.r)>dc(M.cr,M.cS,M.r)j_){
M=ct;}D aE kV;D an=hk>0.?hk:aE*.16;gw(M,ao,an,an*.18,T);Q(!M.z&&jp)M=ct;Q(M.z)dM(M);}hT=F;Q(jp b2){iF();t at=ct;hW(at,0,T);Q(jp&&bM+.045<c6)gt(ct.cr,&ct);}I W=1;I ab b1 I ak=H_(3,g/55);I au=H_(7,g/22);I av=H_(8,g/14+3);I X=ak;W_(jp b2-.018){D aA=gU;t U=(W%3 jO dv jS>=2)?dv[cu.cR(0,I(dv jS)-1)]:ct;iT(U,X);D ar=Y_(c6,bM+(kb?.22:.15));gw(U,ar,S*(kb?.42:.28),S*.015,T);Q(!U.z&&U kk b2){C I aB[]={5,7,2,0,7,5};eT(U,1,g,c1,W%3,T);Q(U kk)fR(U,aB[W%6],T);}lx K_;Q(eE(U)){hW(U,W,(W&1)==1);
}++W;Q(gU>aA j_){X=ak;ab b1 t aC=ct;hW(aC,W++,F);}E{++ab;B ad=(kb&&ab>=2&&!g5(ct)&&D(ct.r)*c0>=.48);X=Y_(ad?av:au,X+(ad?2:1));}}}t N=jp?ct:g8;dP(N);Q(!N.z&&g8.z){N=g8;dP(N);}Q(!N.z&&!cT cg)N=cT[0];Q(!N.z)iE(N);{B fX bO;I al jl I ay b1 b9{I d=N kw;Q(d jJ d jx!fX co)fX co=T;E N kw b1}jH Q(!fX co)al[ay jX d;O(I h=1,ax b1 h<=g;++h){Q(N kw==0)N kw=i1(al[ax++]);}}b9{Q(h>1)putchar(' ');printf("%d",N kw);}putchar('\n');fflush(stdout);}};}
int main(){static ix i6;i6.i0();return 0;}
