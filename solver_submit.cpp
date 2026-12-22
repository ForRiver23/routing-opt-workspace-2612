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
#define bQ i1(db);L=fu(db);Q(d1)*d1=fJ(db)
#define bR =cu.cR
#define bS .size
#define bT R F;
#define bU ]*cs[
#define bV =(n<<6)+Z_(cx)
#define bW [c]=
#define bX M_(c,1,g)
#define bY =bL h+1];Q(cU bP.cM(d)||h+1>v bP||h<x[d])N_;Z w=cw[d]*cs bP-cw bP
#define bZ a.cr+=L;a.cS+=J;a.z=(a.r<=cF)
#define b0 cu.dn()&
#define b1 =0;
#define b2 &&bM<c4
#define b3 bL e
#define b4 chrono::steady_clock::
#define b5 1./H_(1000.,D(eN)+65000.*(g-1))
#define b6 C s&
#define b7 bL cq
#define b8 I b=
#define b9 M_(h,1,g)
#define b_ =(cy(cL,d)+cy(d,b)+cy(b,cB))-(cy(cL,b)+cy(b,d)+cy(d,cB))
#define ca d3=dE(a.cr);Q(a.z)et(a)
#define cb [b7+1]]<v[b7+1]]&&cY(cO,b7],b7+1])>=gd
#define cc cx=cU bP.n[n];W_(cx)
#define cd cw bP*cs[d]
#define ce cs bP
#define cf =bL f
#define cg .empty()
#define ch bL h]
#define ci S_ X_ I
#define cj [c]
#define ck =(cA(cL,d)+cA(d,b)+cA(b,cB))-(cA(cL,b)+cA(b,d)+cA(d,cB))
#define cl a.cW[
#define cm M_(cD,cz,g){fz+=fq[cD];Q(fz>cD-cz+1)bT Q(fz==cD-cz+1){gc=cD;K_;}}
#define cn .clear();
#define co [d]
#define jd .cV[
#define je =[&]
#define jf v bP
#define jg alignas(64)
#define jh =0.;
#define ji ct.z
#define jj cj.second
#define jk =da(a.cr,a.cS,a.r);
#define jl cu.ek()
#define jm G_(m,dF[p],dF[p+1])
#define jn [m]];Q(unsigned(k-M-1)<unsigned(e7)){ar=T;K_;}
#define jo a jd
#define jp M_(d,1,g)
#define jq <=g&&
#define jr .reserve
#define js -1e30;
#define jt *Q_(I)
#define ju [(b<<9)|d]
#define jv x bP
#define jw =aT(aG+L,aE+J,aC+w)+(a2+ad)*aW-(ac(c7)-ac(bc));Q(cI>df&&c7<=aq)
#define jx a.H[
#define jy t_(cT.begin(),cT.end(),[](b6 e,b6 f){R e.r<f.r;})
#define jz [o];
#define jA M_(k,P[f],dy[f])
#define jB +1]
#define jC cx&=cx-1;
#define jD D cO=dE
#define jE 1ULL<<
#define jF cw co
#define jG cX bP
#define jH >=1&&
#define jI bR(1,g-1);
#define jJ cJ.eB()
#define jK D cI=da(a.cr+L,a.cS+J,a.r+w)-S;Q(cI<-1e-9)M.
#define jL [c jB
#define jM ==0&&
#define jN ++]=
#define jO L_(m,e0)
#define jP jx d7[m]]
#define jQ cw bP
#define jR I_ V
#define jS bW eh cj>0?c_(ad/eh cj,1./c3,c3)
#define jT bL j
#define jU bS()
#define jV Q(c7>cF)cI=Y_(-1e-12,cI+(1.-.15)*ac(c7));D ed
#define jW -1]
#define jX a.H co
#define jY .115*(fA bP+fw co)-.75*(hj bP+hi co)
#define jZ G_(m,dD[dd],dD[dd jB)--ej[d7[m]];
#define j0 ah[k]=T;aa[S jN k
#define j1 ]{};
#define j2 cs co
#define j3 I h jI b8 ch
#define j4 +1e-13
#define j5 cU bP.
#define j6 bL q jB;B P=(cX[W]>0)&&(dr[U]==0||(b0 1))
#define j7 ;cp=H_(cp,q+1+x co-f);G_(l,dq co,dq[d jB)
#define j8 D cI=ak(L,J,w)
#define j9 I d bV;Q(d jH d<=g)
#define j_ .begin()
#define ka a.H bP
#define kb bL k]
#define kc g>=300
#define kd .r<=cF
#define ke bL t jW
#define kf L_(n,8)
#define kg [b jB
#define kh I d cf]j7{I k=jx d6[l]];Q(k<=q)cp=H_(cp,k+1);}D_
#define ki uz c b1 c<Y_<uz>(3,cT jU)&&!ji;
#define kj >=3||(y.G>0&&j<y.e4[y.G jW+3)
#define kk +A jW
#define kl H_<Z>
#define km a.eo.
#define kn .r>cF
#define ko dA bP[cu.cR
#define kp cU co.cM(b)
#define kq ;Z L b_;Z J ck;
#define kr ;dG=w;ab=L;aa=J
#define ks fm=eg?0.:cO;D fn=eg?0.:2e-6
#define kt ];Q(d0==0)K_;I aG bR(0,Y_(3,d0-1));B an=
#define ku t>M&&x[bL t]]>M+1&&v[bL M]]<t
#define kv a.ep.
#define kw je(I b,I d)
#define kx b1 D
#define ky b6 a
#define kz N_;
#define kA .i[h]
#define kB q=fc()
#define kC q!=0&&(unsigned char)(q)<=
#define kD [l]
#define kE h jW
#define kF ];D S jh Q(e jq cD jq cU[cD].cM(e))S+=
#define kG I f=q+1;f<=Y_(g,q+dZ)&&cp<=q;++
#define kH jx d6[m]]
#define kI a.r+=fr;bZ;
#define kJ ;K_;
#define kK =P?cX[W]:dr[U]
#define kL i1 gC jz L_(j,A)gC[j]=b3+
#define kM cY(cO,b,d)
#define kN M_(c,0,cK)
#define kO I ej bO;B eW bO;I fq bO;
#define kP ax=ao;m_(ay,X,de jt);ea=
#define kQ b1 M_
#define kR .pb(a);Q(a.z)dP(a)
#define kS cq<g&&(cq-h+1)<
#define kT O(I h=1;h<=g;)
#define kU =(c<G)?
#define kV I cp=
#define kW dJ=da(c6.cr,c6.cS,c6.r)
#define kX b1 Z
#define kY I k=
#define kZ I d=
#define k0 R T;
#define k1 -fn*cA
#define k2 -dU[e*c8+
#define k3 Q(unsigned(K-cp)<unsigned(cE-cp))
#define k4 &&al(N,a.r+dG)
#define k5 I dK b1 dK<2&&dd==-1;++dK
#define k6 L_(c,de)
#define k7 I fK=(cX[1]>0||cX[g]>0)?
#define k8 I c b1 c<
#define k9 -dU[q*c8+
#define k_ ;I t=jX;Q
#define la G_(h,1,g)
#define lb [c0]
#define lc I p=
#define ld =c5?
#define le ;Q(jG==0)kz kZ ko(0,Y_(5,jG)-1)]
#define lf O(I cz b1 cz<6&&S<W;++cz)
#define lg df=cI;dw=S+1;aV=c7;aH=
#define lh jD(a.cr);
#define li L_(l,y.G)
#define lj dI bP
#define lk dO*.5
#define ll di*j.
#define lm .dW-dm*D(fZ);Q(M.fx>0)cJ+=c5?cY
#define ln H_(jv,x co-1)
#define lo ;m<c3;++m
#define lp a.r+w
#define lq Q((b0 7)==0)
#define lr gN=dL(a,e,e+A-1);Z f4=dC
#define ls =g6(M)?Y_(S,gl*1.15):S
#define lt ;Q(q jq f jq cU[f].cM(q))S+=
#define lu Y_(jf,v co-1)
#define lv d3=dE(a.cr);
#define lw c7=lp;Q(c7>bd||(!aJ&&c7>aq))
#define lx Q(id(q.d5,q.af,q.gW,q.aj,a))
#define ly D W=dO;u1 ah b1 Q(am>lk)
#define lz Q(w<=0||jl<e_(-D(w)/eD))
#define lA Q(M[q]==ad)kz I cD=cB[q
#define lB Q(M[e]!=ad)kz I f=cB[e
#define lC Q(bM>=c4)
namespace{using namespace std;using I=int;using D=double;using Z=int64_t;using i3=int32_t;using i1=int16_t;using u6=uint64_t;using u3=uint32_t;using u1=uint8_t;using uz=size_t;
X_ I o=512;X_ D c4=4.68;U_ h6{b4 time_point f1;D ie;S_ D ig(){timespec M{};Q(clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&M)==0)R D(M.tv_sec)+D(M.tv_nsec)*1e-9;R chrono::duration<D>(b4 now().time_since_epoch()).count();}h6():f1(b4 now()),ie(ig()){}I_ D cG()C{D M=ig()-ie;D N=chrono::duration<D>(b4 now()-f1).count();R H_(M,N*.6);}};U_ gP{u6 u;explicit gP(u6 iu=0x9e3779b97f4a7c15ULL):u(iu?iu:1ULL){}I_ u6 hM(){u6 p=u;p^=p<<13;p^=p>>7;p^=p<<17;u=p;R p;}I_ u3 dn(){R u3(hM()>>32);}I_ I cR(I cp,I cE){
R(cE<=cp)?cp:(cp+I((u6(dn())*u3(cE-cp+1))>>32));}I_ D ek(){R D(hM()>>11)*(1./9007199254740992.);}};U_ jg fo{u6 n[8 j1 jR clear(){s_(n,0,Q_(n));}jR ic(I cp,I cE){I e=cp>>6,f=cE>>6;u6 N=(jE(cp&63))-1,M=(~0ULL)<<(cE&63);Q(e==f)n[e]&=N|M;E{n[e]&=N;G_(c,e+1,f)n bW 0;n[f]&=M;}}jR el(I cP){n[cP>>6]|=(jE(cP&63));}jR e3(I cP,B hq){u6 G=jE(cP&63);Q(hq)n[cP>>6]|=G;E n[cP>>6]&=~G;}I_ B cM(I cP)C{R(n[cP>>6]>>(cP&63))&1ULL;}jR operator|=(C fo&fR){L_(c,8)n cj|=fR.n cj;}I_ B im(C fo&fR)C{u6 e2 b1
L_(c,8)e2|=(n cj&fR.n cj);
R e2!=0;}I_ I count()C{I q b1 L_(c,8)q+=P_(n cj);R q;}I_ I fQ(I cp,I cE)C{Q(cp>cE)R cE+1;I M=cp>>6;u6 G=n[M]&(~0ULL<<(cp&63));W_(!G){Q(++M>=8||(M<<6)>cE)R cE+1;G=n[M];}kY(M<<6)+Z_(G);R(k<=cE)?k:(cE+1);}};I_ Z hn(Z e,Z f){X_ Z h2=(1LL<<61);R e>=h2-f?h2:e+f;}U_ iy{S_ X_ uz h1=1<<16;char eE[h1];uz cP=0,c2 b1 I_ char fc(){Q(cP>=c2){c2=fread(eE,1,h1,stdin);cP b1 Q(c2==0)R 0;}R eE[cP++];}I_ Z eB(){char kB;W_(kC' ')kB;Z d b1 W_(q>='0'&&q<='9'){d=d*10+(q-'0');kB;}R d;}I_ i3 hT(){char kB;
W_(kC' ')kB;
i3 P b1 W_(q>='0'&&q<='9'){P=P*10+(q-'0');kB;}i3 N=0,M b1 Q(q=='.'){kB;W_(q>='0'&&q<='9'){Q(M<3){N=N*10+(q-'0');++M;}kB;}}W_(M<3){N*=10;++M;}R P*1000+N;}};U_ iB{ci gK=520;ci gJ=140000;I ew[gK],ex[gK],iq[gK],cq[gK];I dN[gJ],cB[gJ];D dZ[gJ];I eH=0,cK b1 V iM(I eT){cK=eT;eH b1 s_(ew,-1,cK jt);}jR hw(I b,I d,D q){Q(eH+2>=gJ)R;dN[eH]=d;dZ[eH]=q;cB[eH]=ew bP;ew bP=eH++;dN[eH]=b;dZ[eH]jh cB[eH]=ew co;ew co=eH++;}B h9(I u,I j){s_(ex,-1,cK jt);I N=0,M b1 ex[u]b1 cq[M jN u;W_(N<M){b8 cq[N++];
O(I m=ew bP;m!=-1;m=cB[m]){
Q(dZ[m]>1e-9&&ex[dN[m]]==-1){
ex[dN[m]]=ex bP+1;cq[M jN dN[m];}}}R ex[j]!=-1;}D ih(I b,I j,D gt){Q(gt<=1e-9||b==j)R gt;O(I&m=iq bP;m!=-1;m=cB[m]){kZ dN[m];Q(dZ[m]<=1e-9||ex co!=ex bP+1)kz D dk=ih(d,j,Y_(gt,dZ[m]));Q(dk<=1e-9)kz dZ[m]-=dk;dZ[m^1]+=dk;R dk;}R 0.;}D iR(I u,I j){D g3 jh W_(h9(u,j)){m_(iq,ew,cK jt);W_(D gt=ih(u,j,1e30))g3+=gt;}R g3;}};U_ iA{h6 cH;gP cu{202612182291ULL};I g=0,e0 kX gI=0,cF kX fF=0,gH=0,ht kX eN kx h5=0.,hv=0.,cZ jh i3 h4 bO;Z cw bO,cs bO,hP bO;jg i3 e1 bO,fT bO;I g7 bO,hk bO;I x bO
,v bO;I fd[5005]{},fe[5005 j1 jg u6 ii[o*o j1 I hG b1 fo cU[o],eO[o],gX jz I hx bO,h7 bO;D hy jh i1 d6[o*o]{},d7[o*o j1 i3 dv[o jB{},dD[o jB{};i3 dq[o jB{},dF[o jB{};I fj bO,fk=0,jb bO;D fi bO,f3 bO;I gF bO;Z hs bO,gG bO,h0 bO;jg D hr[o*o j1 I hW bO;B il=F;iB fs;B dX=F;B iQ=F;I hb kx ha jh D ga jh ci c8=505;D dU[c8*c8 j1 D gj[c8]{},gk[c8 j1 I fa[c8]{},hK[c8 j1 I fE bO,hQ bO;B fN=F;D gi jh Z g8 kX hd kx gl=0.00035;ci fG=18;I dA[o][fG]{},cX bO;I eF[o][fG]{},dr bO;D hi bO,hj bO;U_ iC{
I b,d;D fO;};iC hO[2*o*fG j1 D hX bO;D fw bO;D gw bO,fA bO;pair<D,I>e9[o]jz D hc[65536 j1 u3 iP b1 u3 i_ b1 ci iz=504;ci gL=504*504;D en[2][gL];u1 gB[2][gL];I ec bO,eq bO;U_ gO{i1 c,l;i1 fx;i3 iX;Z g0;D dW;};v_<gO>ff jz u3 hh[gL j1 i3 hN[2][gL j1 u3 gr=1;ci c0=13;D e8[1<<c0]lb;Z ge[1<<c0]lb;u1 hI[1<<c0]lb;Z g5[1<<c0];I g4[1<<c0];U_ s{i1 i bO;i1 H bO;jg i3 cV bO;jg i3 cW bO;fo eo,ep;Z r kX cr kX cS b1 B z=F;};s ct;s g9;D gV=-1e100;ci h3=6;v_<s>du;S_ I_ i3 fu(u6 eZ){R i3(((eZ+32768)>>16)<<12)>>12;
}S_ I_ I fJ(u6 eZ){R int8_t((eZ+(jE 35)+32768)>>36);}jR i4(I b,I d,I K){A_&eZ=cv(b,d);eZ=(eZ&~(255ULL<<36))|(u6(K)<<36);}I_ u6&cv(I b,I d){R ii[b*hG+d];}I_ u6 cv(I b,I d)C{R ii[b*hG+d];}I_ i3 cy(I b,I d)C{R i3((cv(b,d)>>16)&131071);}I_ i3 cA(I b,I d)C{R i3(cv(b,d)&65535);}I_ D cY(D gQ,I b,I d)C{R gQ*cy(b,d)-2e-6*cA(b,d);}I_ D dE(Z cr)C{Q(hv<=0.)R 0.;Z fL=eN+cr;R(fL>0)?(1./D(fL)):1.;}I_ D da(Z cr,Z cS,Z r)C{D N jh Q(hv>0.){Z M=eN+cr;Q(M<=0)R-1e90-D(r)*cZ;N=l_(D(M));}R N-D(r)*cZ-2e-6*D(cS);
}I_ Z dC(ky,I gh,I es)C{R(gh>es)?0:Z(jo es]-jo gh jW);}I_ Z dL(ky,I gh,I es)C{R(gh>es)?0:Z(cl es]-cl gh jW);}V iN(){L_(c,65536){D b=(D(c)+.5)/65536.;hc bW l_(b);}O(I c=65535;c>0;--c){I l bR(0,c);w_(hc cj,hc kD);}}n_ V iZ(){iy cJ;g=I(jJ);hG=((g+8)&~15)+8;gI=jJ;cF=jJ;fF b1 eN b1 bX{h4 bW cJ.hT();cw bW jJ;cs bW jJ;hP bW jJ;e1 bW i3(cw cj);fT bW i3(cs cj);eN+=h4 cj;fF+=gI*cs cj+cw cj*hP cj;f3 bW D(cw cj)/D(cs cj);}gH=cF-fF;h5=D(eN)*.001;hv=h5+100.*(g-1);cZ=1./D(cF);bX{M_(l,1,g)cv(c,l)=u6(cJ.hT())<<16;
}bX{M_(l,1,g)cv(c,l)|=cJ.hT();}e0=I(jJ);jO{b8 I(jJ);kZ I(jJ);fd[m]=b;fe[m]=d;j5 el(d);}bX{g7 bW x bW I(jJ);hk bW v bW I(jJ);}}n_ V hV(){I N bO;bN{kf{u6 cc{j9++N co;jC}}}fk b1 bX{Q(N cj==0)fj[fk jN c;}L_(M,fk){b8 fj[M];jb bP=M;kf{u6 cc{I d bV;Q(d jH d jq--N co==0)fj[fk jN d;jC}}}D_(cP,fk-1,0){b8 fj[cP];kf{u6 cc{j9 cU bP|=cU co;jC}}}bX eO cj cn bN{kf{u6 cc{j9 eO co.el(b);jC}}}}I_ Z ip(I b,I d)C{Q(j5 cM(d))R cd;Q(kp)R jF*ce;Z e=cd,f=jF*ce;R(e<f)?e:f;}I_ Z ef(I b,I d)C{R cd-ip(b,d);
}n_ B iv(){B eP=F;I c1 jz bN{s_(c1,0,(g+2)jt);kf{u6 cx=eO bP.n[n];W_(cx){I e bV;Q(e jH e<=g)++c1[x[e]];jC}}I W=0,M=jv;D_(P,g,1){W+=c1[P];Q(W>0&&P+W>M)M=P+W;}Q(M>jv&&M<=jf){jv=M;eP=T;}s_(c1,0,(g+2)jt);kf{u6 cc{I cD bV;Q(cD jH cD<=g)++c1[v[cD]];jC}}I U=0,N=jf;M_(S,1,g){U+=c1[S];Q(U>0&&S-U<N)N=S-U;}Q(N<jf&&N>=jv){jf=N;eP=T;}}R eP;}n_ V ja(){hV();I N[o],ac jz L_(eb,12){Q(eb>0&&bM>.22)K_;B eP=iv();M_(e,1,g){s_(N+e,-1,(g-e+1)jt);bX{Q(x cj>=e){ac bW N[v cj];N[v cj]=c;}}I X b1 fo ak;M_(f,e,g){
O(b8 N[f];b!=-1;b=ac bP){
++X;ak.el(b);}Q(X==f-e+1&&X<g){M_(l,1,g){Q(ak.cM(l))kz Q(x kD>=e&&x kD<=f&&f+1<=v kD){x kD=f+1;eP=T;}Q(v kD<=f&&v kD>=e&&e-1>=x kD){v kD=e-1;eP=T;}}}}}B ai=F;bN{I ar=jf;jp{Q(b!=d&&ar<=x co&&!j5 cM(d)&&!kp){j5 el(d);ai=T;}}}Q(ai){hV();eP=T;}Z P b1 bN{M_(d,b+1,g)P=hn(P,ip(b,d));}ht=P;Z eX=gH-P;Q(eX>=0){B U=F;bN{M_(d,b+1,g){Q(j5 cM(d)||kp)kz Z an=cd;Z ao=jF*ce;Q(an-ao>eX){cU co.el(b);U=T;}E Q(ao-an>eX){j5 el(d);U=T;}}}Q(U){hV();eP=T;}}I ah b1 bX{Q(x cj==v cj)++ah;}Q(ah==g||!eP)K_;
}iv();Z M=gH-ht;B W=(M>=0&&M<kl(1,ht/3));I aa b1 dD[1]b1 bN{gX bP cn hx bP b1 h7 bP b1}i1 al bO;bN{Q(W&&(b&7)jM bM>.24)W=F;dD bP=aa;jp{Q(b==d)kz B aj=j5 im(eO co);Q(j5 cM(d)&&!aj){d7[aa jN i1(d);++al co;}I eK=ln;I eJ=lu;Q(!kp&&!aj&&eK<=eJ){B eU=T;Q(W){Z S=ef(b,d);Q(S>M){eU=F;}E{M_(n,1,g){Q(n==b||n==d)kz B ad=!j5 cM(n)&&!cU co.cM(n)&&(x[n]<=eJ-1);B ae=!eO bP.cM(n)&&!eO co.cM(n)&&(v[n]>=eK+2);Q(!ad&&!ae){eU=F kJ}X_ Z ab=(1LL<<61);Z ap=ad?hn(ef(n,b),ef(n,d)):ab;Z aq=ae?hn(ef(b,n),ef(d,n)):ab;
S=hn(S,Y_(ap,aq));Q(S>M){eU=F kJ}}}}Q(eU){gX bP.el(d);++hx bP;++h7 co;}}}}dD[g jB=aa;dv[1]b1 jp dv[d jB=dv co+al co;i3 ag jz m_(ag,dv,(g+1)*Q_(i3));bN{G_(m,dD bP,dD kg){kZ d7[m];d6[ag co jN i1(b);}}I fy=dv[g jB,Y=dD[g jB;bN{dq bP=fy;dF bP=Y;G_(c,dv bP,dv kg){kZ d6 cj;Q(v co>jv)d6[fy jN i1(d);}G_(c,dD bP,dD kg){kZ d7 cj;Q(jf>x co)d7[Y jN i1(d);}}dq[g jB=fy;dF[g jB=Y;hb kX af kX am b1 bX{Q(x cj==v cj)++hb;af+=cU cj.count();am+=hx cj;}ha=D(hb)/H_(1,g);ga=(g>1)?(2.*D(af)/(D(g)*(g-1))):1.;
hy=D(am)/H_(1,g);iQ=(ga<.48&&ha<.06);iO();}I_ Z ik(Z N,Z P)C{kV 1,cE=g,M b1 W_(cp<=cE){I fP=(cp+cE)>>1;I n=gF[fP];Q(cw[n]*P<=N*cs[n]){M=fP;cp=fP+1;}E{cE=fP-1;}}R P*hs[M]+N*(gG[g]-gG[M]);}n_ V iO(){bX gF bW c;t_(gF+1,gF+g+1,[&](I e,I f){Z M=cw[e bU f],N=cw[f bU e];R(M!=N)?(M<N):(e<f);});hs[0]b1 gG[0]b1 bX{I n=gF cj;hs bW hs[c jW+cw[n];gG bW gG[c jW+cs[n];}bN{h0 bP=ik(jQ,ce);}bN{hr[(b<<9)|b]jh M_(d,b+1,g){Z cD=ik(jQ+jF,ce+j2)-h0 bP-h0 co;D hq=(cD>0)?(D(cD)*cZ):0.;hr ju=hq;hr[(d<<9)|b]=hq;
}}}I_ D iL(I b,I d)C{R hr ju;}I_ Z io(ky,I b,I d)C{I eK=H_(1,ln);I eJ=Y_(g-1,lu);Q(eK>eJ)R(1LL<<60);I cN=ka,t=jX;I e=(cN<t)?cN:t;I f=(cN<t)?t:cN;Z Y=cl g];Z ac=ce*jo cN jW+jQ*(Y-cl cN])+j2*jo t jW+jF*(Y-cl t])-((cN<t)?(cd):(jF*ce));Z ad=Y-ce-j2;Z ho=jQ+jF,f0=ce+j2,ae=cd;A_ S je(I h)->Z{I es=h-1;Z W=0,X b1 Q(e<=es){++es;I aa=b3];W-=cw[aa];X-=cs[aa];}Q(f<=es){++es;I ab cf];W-=cw[ab];X-=cs[ab];}W+=jo es];X+=cl es];R(f0*W+ae+ho*(ad-X))-ac;};I M=c_((cN<t)?cN:(cN-1),eK,eJ);I N=c_((cN<t)?(t-1):t,eK,eJ);
I P=(M+N)>>1;I U=(f0>0)?c_(I((ce*M+j2*N)/f0),eK,eJ):P;
Z dz=S(M);Q(N!=M)dz=Y_(dz,S(N));Q(P!=M&&P!=N)dz=Y_(dz,S(P));Q(U!=M&&U!=N&&U!=P)dz=Y_(dz,S(U));R dz;}n_ V iG(){Q(g<=1){fi[1]jh R;}B U bO;bX U bW T;I eC=g,ah b1 I eT[o],N[o],ae jz W_(eC>0){I G kX ho=0,f0 b1 L_(Y,fk){b8 fj[Y];Q(U bP){eT[G jN b;ho+=jQ;f0+=ce;}}D X=D(ho)/D(kl(1,f0));I aa=G;I W jz m_(W,eT,G jt);L_(ab,5){I P=G,S=G+1;fs.iM(G+2);s_(N,-1,(g+1)jt);L_(c,G)N[eT cj]=c;D ag jh L_(c,G){b8 eT cj;D n=X*D(ce)-D(jQ);Q(n>0.){fs.hw(P,c,n);ag+=n;}E Q(n<0.){fs.hw(c,S,-n);}G_(m,dv bP,dv kg){
kY d6[m];Q(N[k]!=-1)fs.hw(c,N[k],1e18);}}D g3=fs.iR(P,S);Q(ag-g3<=1e-6)K_;fs.h9(P,S);I M kX ac=0,ad b1 L_(c,G){Q(fs.ex cj!=-1){ae[M jN eT cj;ac+=cw[eT cj];ad+=cs[eT cj];}}Q(M==0||M==G)K_;D af=D(ac)/D(kl(1,ad));Q(af<X-1e-9){X=af;aa=M;m_(W,ae,M jt);}E{K_;}}L_(c,aa){b8 W cj;fi bP=D(ah++)+1e-4*atan(f3 bP);U bP=F;--eC;}}}B eG(ky)C{bX{Q(a.H cj<g7 cj||a.H cj>hk cj)bT}jO{Q(jx fd[m]]>=jx fe[m]])bT}k0}V dS(s&a)C{jo 0]b1 cl 0]b1 bL 0]b1 bL g jB b1 a.eo cn a.ep cn Z M=gI,r b1 b9{b8 ch;ka=i1(h);
jo h]=jo kE+e1 bP;cl h]=cl kE+fT bP;Q(jv==h)km el(h);Q(jf==h)kv el(h);r+=ce*M+hP bP*jQ;M+=jQ;}a.r=r;Z P=0,N b1 la{b8 ch,d=bL h jB;P+=cy(b,d);N+=cA(b,d);}a.cr=P;a.cS=N;a.z=(a kd)&&eG(a);}jR gA(s&a,I cp,I cE)C{Q(cp>cE)R;km ic(cp,cE+1);kv ic(cp,cE+1);M_(k,cp,cE){lc kb;jx p]=i1(k);jo k]=jo k jW+e1[p];cl k]=cl k jW+fT[p];Q(x[p]==k)km el(k);Q(v[p]==k)kv el(k);}}V et(ky){Q(a kn)R;D dJ jk Q(!ji||dJ>gV j4){Q(!eG(a))R;ct=a;ji=T;gV=dJ;Q(hl)ib(a,T);g9=ct;}}I hF(b6 e,b6 f)C{I M bO;la M[e kA]=e.i[h jB;
I N b1 la{Q(M[f kA]==f.i[h jB)++N;}R N;}V dP(ky){Q(!a.z||a kn)R;et(a);D dJ jk I U=H_(1,I((g-1)*.9));O(A_&M:du){Q(hF(M,a)>=U){Q(dJ>da(M.cr,M.cS,M.r)j4)M=a;R;}}Q(I(du jU)<h3){du.pb(a);}E{I S kx N=da(du[0].cr,du[0].cS,du[0].r);G_(c,1,h3){D P=da(du cj.cr,du cj.cS,du cj.r);Q(P<N){N=P;S=c;}}Q(dJ>N j4)du[S]=a;}}n_ V i6(I dx){M_(l,0,dx){gj kD jh gk kD jh fa kD b1 hK kD b1}D N[c8];u1 fl[c8];M_(c,1,dx){fa[0]=c;I M kQ(l,0,dx){N kD=1e30;fl kD b1}do{fl[M]=1;I U=fa[M],S kx P=1e30;C D*fU=dU+U*c8;
D W=gj[U];M_(l,1,dx){Q(!fl kD){D cQ=fU kD-W-gk kD;Q(cQ<N kD){N kD=cQ;hK kD=M;}Q(N kD<P){P=N kD;S=l;}}}M_(l,0,dx){Q(fl kD){gj[fa kD]+=P;gk kD-=P;}E{N kD-=P;}}M=S;}W_(fa[M]!=0);do{I S=hK[M];fa[M]=fa[S];M=S;}W_(M);}}n_ B iY(C i1*P,D M,s&dj){I ab bO;I S bO;b9{b8 P[h];Q(b jH b<=g){ab bP=h;Q(h<g&&P[h jB jH P[h jB<=g)S bP=P[h jB;}}kO Z fg bO;bN{ej bP=dv kg-dv bP;++fq[jf];Q(M>0.){Z e2 kQ(cC,1,g){Q(b!=cC)e2+=ef(b,cC);}fg bP=e2;}}D gR=gi>0.?gi:(b5);D ac=1./H_(1,g);M_(cz,1,g){I gc=g;I fz b1
cm
I cL=(cz>1)?dj.i[cz jW:0;I Y=(cL>0)?S[cL]:0;I aa=(cL>0&&fN)?fE[cL]:0;I dd=-1;D W=1e100;O(k5){I hC=(dK==0)?gc:g;bN{Q(eW bP||ej bP!=0||jv>cz||jf>hC)kz D ft=(cL>0)?(cY(gR,cL,b)):0.;D N jh D X=(M<=.25)?.22:.045;Q(b==Y&&Y>0)N+=X;Q(b==aa&&aa>0)N+=X*.75;I U=S bP?S bP:(fN?fE bP:0);Q(U jH U jq!eW[U])N+=.004;D ad=.012*D(ab bP)*ac;D ae=(M>0.)?(M*D(fg bP)*cZ):0.;D cJ=ad+ae-ft-N+1e-6*(jf-cz);Q(cJ<W){W=cJ;dd=b;}}}Q(dd==-1)bT dj.i[cz]=i1(dd);eW[dd]=T;--fq[v[dd]];Q(M>0.){M_(p,1,g){Q(!eW[p])fg[p]-=ef(p,dd);
}}jZ}dS(dj);R eG(dj);}n_ B i0(s&a){b9 jx ch]=i1(h);A_ M je(I dT,I dN){Q(dT==dN)R;i1 b=bL dT];Q(dT<dN){G_(k,dT,dN){kb=bL k jB;jx kb]=i1(k);}}E{O(kY dT;k>dN;--k){kb=bL k jW;jx kb]=i1(k);}}bL dN]=b;ka=i1(dN);};I ab=g*3+40;L_(X,ab){I P=-1,S=g+5;jO{I cN=jx fd[m]],t=jx fe[m]];Q(cN>=t){I gz=cN-t;Q(gz<S){S=gz;P=m;}}}Q(P!=-1){b8 fd[P],d=fe[P];I cN=ka,t=jX;B U=(t>=jv&&t<=jf);B W=(cN>=x co&&cN<=v co);Q(U&&W){D gQ=gi>0.?gi:(b5);D Y=gQ*(cy(bL cN jW,b)+(cN<g?cy(b,bL cN jB):0))-2e-6*(cA(bL cN jW,b)+(cN<g?cA(b,bL cN jB):0));
D aa=gQ*((t>1?cy(ke,d):0)+cy(d,bL t jB))-2e-6*((t>1?cA(ke,d):0)+cA(d,bL t jB));Q(Y<=aa)M(cN,t);E M(t,cN);}E Q(U){M(cN,t);}E Q(W){M(t,cN);}E{I fP=c_((cN+t)/2,jv,Y_(jf,g-1));M(cN,fP);Q(jX<=ka){I ac=c_(ka+1,x co,v co);M(jX,ac);}}kz}I N=-1;bN{kY ka;Q(k<jv||k>jf){N=b kJ}}Q(N==-1){dS(a);R eG(a);}kY jx N];I em=(k<x[N])?x[N]:v[N];M(k,em);}dS(a);R eG(a);}n_ B it(Z hu,D ao,D W,D ag,D av,C s*eL,s&N,s*am=o_,B*ac=o_){Q(ac)*ac=F;Q(g<2)bT C I P=g+1;C I dx=g+1;S_ X_ D U=1e6;jD(hu);gi=cO;A_ ax kw->D{
Q(b==P&&d==P)R-U;
Q(b==P){
R(x co==1&&dv co==dv[d jB)?0.:-U;}Q(d==P){R(jf==g&&dD bP==dD kg)?0.:-U;}Q(!gX bP.cM(d))R-U;D aj=D(ef(b,d))*cZ;D af=(W>0.||ag>0.)?iL(b,d):0.;D al jh Q(eL!=o_&&ag>0.){D ae=D(io(*eL,b,d))*cZ;Q(ae>=0.){al=H_(0.,ae-(aj+af))+.25*ae;}E{al=H_(-.0012,.2*ae);}}E Q(il&&W>0.){I eK=ln,eJ=lu;I cN=hW bP,ay=hW co;I aw=(cN<eK)?(eK-cN):((cN>eJ)?(cN-eJ):0);D au=8e-5*W*D(aw);Q(ga>=.12){au+=1e-5*W*D(a_(ay-(cN+1)));}R kM-ao*aj-W*af-au;}R kM-ao*aj-W*af-ag*al;};M_(b,1,dx){D*fU=dU+b*c8;fU[0]jh M_(d,1,dx)fU co=-ax(b,d);
}i6(dx);I cB[c8]{},X[c8 j1 M_(l,1,dx){b8 fa kD;Q(b jH b<=dx){cB bP=l;X kD=b;}}Z an b1 bN{fE bP=(cB bP jH cB bP<=g)?cB bP:0;hQ bP=(X bP jH X bP<=g)?X bP:0;Q(fE bP>0)an+=cy(b,fE bP);}g8=H_(g8,an);fN=T;I M[c8];W_(T){s_(M,0,(dx+1)jt);I ah kQ(u,1,dx){Q(M[u]!=0)kz++ah;I cQ=u,ar b1 W_(M[cQ]jM ar<=dx+2){M[cQ]=ah;cQ=cB[cQ];++ar;}}Q(ah<=1)K_;I ad=M[P];D ab=js I dY=-1,Y=-1;M_(e,1,dx){lB];D az=k2 f];M_(q,1,dx){lA];D as=k2 cD];D at=k9 f];Q(as<=-U*.5||at<=-U*.5)kz D aA=k9 cD kF.05 lt.05;D aa=as+at-az-aA-S;
Q(aa>ab){
ab=aa;dY=e;Y=q;}}}Q(dY==-1){M_(e,1,dx){lB];M_(q,1,dx){lA kF 2. lt 2.;D aa=(k2 cD])+(k9 f])-(k2 f])-(k9 cD])-S;Q(aa>ab){ab=aa;dY=e;Y=q;}}}}Q(dY==-1)bT I f=cB[dY],cD=cB[Y];cB[dY]=cD;X[cD]=dY;cB[Y]=f;X[f]=Y;}I cQ=cB[P];B fY bO;b9{Q(cQ<1||cQ>g||fY[cQ])bT fY[cQ]=T;N kA=i1(cQ);cQ=cB[cQ];}Q(cQ!=P)bT dS(N);Q(eG(N))k0 s ak=N;B aq=i0(ak);s ai;B ap=iY(N.i,av,ai);Q(aq&&ap){N=ak;Q(am&&ac){*am=ai;*ac=T;}k0}Q(aq){N=ak;k0}Q(ap){N=ai;k0}bT}jR ir(I b,I d,D d3){D hS=cY(d3,b,d)-jY-.65*hL ju;u6&eZ=cv(b,d);
Z ei=Z(c_(hS,-.249,.249)*2097152.);eZ=(eZ&((jE 44)-1))|(u6(ei)<<44);}n_ V gu(Z hu,C s*eL=o_){jD(hu);B ac=hm==0.;D hJ=dX?.65:.15;U_ W{D P;I d;};W eE jz D U[o],M jz I aa bO;I first[o],c9 jz Q(eL!=o_){bN{first bP=jv;c9 bP=jf;G_(l,dv bP,dv kg)first bP=H_(first bP,eL->H[d6 kD]+1);G_(l,dD bP,dD kg)c9 bP=Y_(c9 bP,eL->H[d7 kD]-1);}}bN{I c1 b1 kf{u6 cx=gX bP.n[n];W_(cx){I d bV;jC Q(d<1||d>g)kz D eR=kM;D P=eR;Q(eL){I cN=eL->H bP,t=eL->H co;I K=c_(cN,first co-1,c9 co-1);I n=c_(t-1,first bP,c9 bP);
I cD=Y_(a_(K-cN),a_(n-t+1));D dt=D(io(*eL,b,d))*cZ;P=eR-(.9+gy*.5)*H_(dt,-0.00065)-1.2e-06*a_(cN-t)-0.00065*cD/(cD+9.);}dU[b*c8+d]=-P;eE[c1]={P,d};Q(ac)U[c1]=eR-hJ*D(ef(b,d))*cZ;M[c1]=eR;++c1;}}Q(c1==0){jG b1 hX bP jh gw bP jh fA bP jh kz}Q(ac){ne(U,U+c1/2,U+c1);D af=U[c1/2];hX bP=af;}ne(M,M+c1/2,M+c1);D ae=M[c1/2];I ab=H_(c1/2,c1-1-Y_(3,(c1-1)/8));ne(M+c1/2,M+ab,M+c1);gw bP=ae;fA bP=M[ab];I h=Y_(c1,fG);q_(eE,eE+h,eE+c1,[](C W&e,C W&f){R e.P>f.P;});L_(j,h)dA bP[j]=eE[j].d;jG=h;
L_(c,c1){
kZ eE cj.d;e9 co[aa co jN{-eE cj.P,b};}}jp{I c1=aa co;I h=Y_(c1,fG);Q(c1>h)q_(e9 co,e9 co+h,e9 co+c1);E t_(e9 co,e9 co+c1);dr co=h;fw co jh I dw=Y_(h,4);L_(c,dw)fw co+=cY(cO,e9 co jj,d);Q(dw)fw co/=dw;L_(c,h)eF co bW e9 co jj;}D fX=9e-05;I X b1 A_ Y kw{D K=(-dU[b*c8+d]-.5*(fA bP+fw co))/fX;hO[X jN{b,d,e_(c_(K,-50.,50.))};};bX{L_(cq,cX cj)Y(c,dA cj[cq]);L_(cq,dr cj){b8 eF cj[cq];Q(find(dA bP,dA bP+jG,c)!=dA bP+jG)kz Y(b,c);}}C D c3=e_(Y_(45.,.0016/fX));C D ad=e_(1.);D dj bO,fv bO
,eh jz bX dj bW fv bW 1.;L_(cz,8){f_(eh,o,0.);L_(m,X){A_&N=hO[m];eh[N.b]+=N.fO*fv[N.d];}bX dj jS:1.;f_(eh,o,0.);L_(m,X){A_&N=hO[m];eh[N.d]+=N.fO*dj[N.b];}bX fv jS:1.;}bX{hi bW.5*fw cj-fX*l_(fv cj);hj bW.5*fA cj-fX*l_(dj cj);}bX{L_(j,2){A_ ed je(I p){R j?dU[c*c8+p]+.95*hi[p]:dU[p*c8+c]+.95*hj[p];};I*S=j?dA cj:eF cj,cK=j?cX cj:dr cj;G_(l,1,cK){lc S kD,h=l;W_(h>0&&ed(p)<ed(S[kE)){S[h]=S[kE;--h;}S[h]=p;}}}bX{dr bW Y_(dr cj,16);cX bW Y_(cX cj,16);}M_(p,1,g)M_(cC,1,g)ir(p,cC,cO);}n_ B id(I d5,B c5,D gW,D W,s&dj){
kO bN{ej bP ld(dD kg-dD bP):(dv kg-dv bP);I X ld(g+1-jv):jf;++fq[X];}Z fg bO;Q(d5>=3){bN{Z e2 kQ(cC,1,g){Q(b!=cC)e2+=c5?ef(cC,b):ef(b,cC);}fg bP=e2;}}D gR=b5;M_(cz,1,g){I gc=g;I fz b1 cm I dd=-1;D S=1e100;I M=(cz>1)?(c5?dj.i[g+2-cz]:dj.i[cz jW):0;I U b1 Q(fN&&M>0){U ld hQ[M]:fE[M];}O(k5){I hC=(dK==0)?gc:g;bN{Q(eW bP||ej bP!=0)kz I ac ld(g+1-jf):jv;I N ld(g+1-jv):jf;Q(ac>cz||N>hC)kz D cJ jh Q(d5==0){cJ ld(-fi bP+1e-3*N):(fi bP+1e-3*N);}E Q(d5==1){cJ=N*1000.+(c5?-fi bP:fi bP);}E Q(d5==2){
cJ=(c5?-f3 bP:f3 bP)+.03*(c5?-fi bP:fi bP);}E Q(d5==4){cJ=D(fg bP)*cZ+1e-5*N;
}E{D ft jh Q(M>0){ft ld(cY(gR,b,M)):(cY(gR,M,b));}Q(d5==5&&fN){Q(b==U)ft+=.003;Q(M>0){D ad ld(dU[b*c8+M]-gj bP-gk[M]):(dU[M*c8+b]-gj[M]-gk bP);ft-=.45*H_(0.,ad);}I P ld hQ bP:fE bP;Q(P jH P jq!eW[P])ft+=0.0008;}D ab=D(fg bP)*cZ;cJ=-ft+gW*ab+1e-5*(N-cz);}Q(W>0.)cJ+=W*(jl-.5);Q(cJ<S){S=cJ;dd=b;}}}Q(dd==-1)bT I aa ld(g+1-cz):cz;dj.i[aa]=i1(dd);eW[dd]=T;I Y ld(g+1-x[dd]):v[dd];--fq[Y];Q(d5>=3){M_(p,1,g){Q(!eW[p]){fg[p]-=(c5?ef(dd,p):ef(p,dd));}}}Q(c5){G_(m,dv[dd],dv[dd jB)--ej[d6[m]];
}E{jZ}}dS(dj);R eG(dj);}I_ B hB(ky,I b,I f)C{Q(f<jv||f>jf)bT O(I m=dF bP,c3=dF kg lo){Q(jP<=f)bT}k0}I_ B hA(ky,I b,I f)C{Q(f<jv||f>jf)bT O(I m=dq bP,c3=dq kg lo){Q(kH>=f)bT}k0}I_ B gY(ky,I e,I f)C{b8 b3],d cf];R hB(a,b,f)&&hA(a,d,e);}jR g2(ky,I e,I A,I f,Z&w,Z&L,Z&J,I*d1=o_)C{C Z go=jo e jW,er=cl e jW;Z M=jo e kk-go,y=cl e kk-er;w=y*(jo f]-go)-M*(cl f]-er);I cL=b3 jW,gD=b3],gE=b3 kk;I gm=b3+A],fb cf],cB cf jB;u6 db=(cv(cL,gm)+cv(fb,gD)+cv(gE,cB))-(cv(cL,gD)+cv(gE,gm)+cv(fb,cB));
J=bQ;}jR hE(ky,I e,I A,I f,Z&w,Z&L,Z&J)C{Z gM=dC(a,e,e+A-1),lr(a,f,e-1),f5=dL(a,f,e-1);w=gM*f5-gN*f4;I cL cf jW,gm cf],fb=b3 jW;I gD=b3],gE=b3 kk,cB=b3+A];u6 db=(cv(cL,gD)+cv(gE,gm)+cv(fb,cB))-(cv(cL,gm)+cv(fb,gD)+cv(gE,cB));J=i1(db);L=fu(db);}jR g1(ky,I e,I f,Z&w,Z&L,Z&J,I*d1=o_)C{b8 b3],d cf];Z f4=dC(a,e+1,f-1),f5=dL(a,e+1,f-1);w=(jF-jQ)*f5+f4*(ce-j2)+(jF*ce-cd);I er=b3 jW,M=b3 jB,eA cf jW,dc cf jB;u6 db=(cv(er,d)+cv(d,M)+cv(eA,b)+cv(b,dc))-(cv(er,b)+cv(b,M)+cv(eA,d)+cv(d,dc));
J=bQ;}jR gS(s&a,I h){b8 ch,d=bL h jB;I cL=bL kE,cB=bL h+2];Z w=jF*ce-cd kq ch=i1(d);bL h jB=i1(b);jX=i1(h);ka=i1(h+1);jo h]=jo kE+e1 co;cl h]=cl kE+fT co;km e3(h,x co==h);kv e3(h,v co==h);km e3(h+1,jv==h+1);kv e3(h+1,jf==h+1);a.r+=w;bZ;}jR fI(s&a,I e,I A,I f,Z fr,Z L,Z J){kL j];M_(k,e,f-A)kb=bL k+A];L_(j,A)bL f-A+1+j]=gC[j];gA(a,e,f);kI}jR gT(s&a,I e,I A,I f,Z fr,Z L,Z J){kL j];D_(k,e+A-1,f+A)kb=bL k-A];L_(j,A)bL f+j]=gC[j];gA(a,f,e+A-1);kI}jR gU(s&a,I e,I f,Z fr,Z L,Z J){i1 b=b3],d cf];
b3]=d;bL f]=b;jX=i1(e);ka=i1(f);i3 M=e1 co-e1 bP;i3 N=fT co-fT bP;G_(k,e,f){jo k]+=M;cl k]+=N;}km e3(e,x co==e);kv e3(e,v co==e);km e3(f,jv==f);kv e3(f,jf==f);kI}U_ fH{B eU=F;B dl=T;I e=0,f=0,G b1 I e4[3 j1 Z w=0,L=0,J b1};fH ij(ky,I e,I f)C{fH y;Q(e==f||f<1||f>g)R y;b8 b3];Q(f>e){Q(!hB(a,b,f))R y;Q(km cM(f))R y;I cQ=e+1;W_(cQ<=f-1){I j=km fQ(cQ,f-1);Q(j>f-1)K_;Q(y.G kj)R y;I n=jT],K=jT jB;Q(x[K]>j-1||cU[n].cM(K))R y;y.e4[y.G jN j;cQ=j+1;}g2(a,e,1,f,y.w,y.L,y.J);li{I j=y.e4 kD;
I n=jT],K=jT jB;I M=(j==e+1)?b3 jW:jT jW;I N=(j==f-1)?b:jT+2];y.w+=cw[K bU n]-cw[n bU K];y.L+=(cy(M,K)+cy(K,n)+cy(n,N))-(cy(M,n)+cy(n,K)+cy(K,N));y.J+=(cA(M,K)+cA(K,n)+cA(n,N))-(cA(M,n)+cA(n,K)+cA(K,N));}y.eU=T;y.dl=T;y.e=e;y.f=f;R y;}E{Q(!hA(a,b,f))R y;Q(kv cM(f))R y;I cQ=f+1;W_(cQ<=e-1){I j=kv fQ(cQ,e-1);Q(j>e-1)K_;Q(y.G kj)R y;I K=jT jW,n=jT];Q(v[K]<j+1||cU[K].cM(n))R y;y.e4[y.G jN j;cQ=j+1;}hE(a,e,1,f,y.w,y.L,y.J);li{I j=y.e4 kD;I K=jT jW,n=jT];I M=(j==f+1)?b:jT-2];I N=(j==e-1)?b3 jB:jT jB;
y.w+=cw[n bU K]-cw[K bU n];y.L+=(cy(M,n)+cy(n,K)+cy(K,N))-(cy(M,K)+cy(K,n)+cy(n,N));y.J+=(cA(M,n)+cA(n,K)+cA(K,N))-(cA(M,K)+cA(K,n)+cA(n,N));}y.eU=T;y.dl=F;y.e=e;y.f=f;R y;}}jR iE(s&a,C fH&y){Q(y.G==0){Q(y.dl)fI(a,y.e,1,y.f,y.w,y.L,y.J);E gT(a,y.e,1,y.f,y.w,y.L,y.J);R;}Z M,P,N;Q(y.dl){g2(a,y.e,1,y.f,M,P,N);fI(a,y.e,1,y.f,M,P,N);li gS(a,y.e4 kD-1);}E{hE(a,y.e,1,y.f,M,P,N);gT(a,y.e,1,y.f,M,P,N);li gS(a,y.e4 kD);}}I_ B hz(ky,I e,I f,I A)C{Q(A<1||e<1||e+A>f||f+A-1>g)bT I N=f+A-1;L_(j,A){
lc b3+j];I cC cf+j];Q(f+j>v[p]||e+j<x[cC])bT O(I m=dF[p],c3=dF[p jB lo){I t=jP;Q(t>=e+A&&t<=N)bT}O(I m=dq[cC],c3=dq[cC jB lo){I M=kH;Q(M>=e&&M<=f-1)bT}}k0}jR hD(ky,I e,I f,I A,Z&w,Z&L,Z&J,I*d1=o_)C{Z gM=dC(a,e,e+A-1),lr(a,e+A,f-1),f5=dL(a,e+A,f-1);Z W=dC(a,f,f+A-1),X=dL(a,f,f+A-1);w=(W*gN-gM*X)+(W-gM)*f5+f4*(gN-X);I U=b3 jW,M=b3],N=b3 kk;I P cf],dy cf kk,S cf+A];Q(f==e+A){u6 db=(cv(U,P)+cv(dy,M)+cv(N,S))-(cv(U,M)+cv(N,P)+cv(dy,S));J=bQ;}E{I Y=b3+A],fb cf jW;u6 db=(cv(U,P)+cv(dy,Y)+cv(fb,M)+cv(N,S))-(cv(U,M)+cv(N,Y)+cv(fb,P)+cv(dy,S));
J=bQ;}}jR f7(s&a,I e,I f,I A,Z fr,Z L,Z J){i3 M=(jo f kk-jo f jW)-(jo e kk-jo e jW);i3 N=(cl f kk-cl f jW)-(cl e kk-cl e jW);L_(j,A)w_(b3+j],bL f+j]);gA(a,e,e+A-1);G_(k,e+A,f){jo k]+=M;cl k]+=N;}gA(a,f,f+A-1);kI}I_ B iV(ky,I m,I u,I j,I h)C{A_ N je(I k){Q(k>=m&&k<m+h)R k+u-m;Q(k>=u&&k<u+h)R k+j-u;Q(k>=j&&k<m)R k+h;Q(k>=m+h&&k<j+h)R k-h;R k;};O(I e:{u,m}){I M=e==u?j:u;L_(c,h){lc b3+c],cq=M+c;Q(cq<x[p]||cq>v[p])bT Q(e>M){G_(l,dq[p],dq[p jB)Q(N(jx d6 kD])>=cq)bT}E{G_(l,dF[p],dF[p jB)Q(N(jx d7 kD])<=cq)bT
}}}k0}template<class ix>jR iU(ky,I m,I u,I j,I h,Z&dt,Z&d9,Z&ev,C ix&U,I*d1=o_)C{I e=Y_(u,m),f=H_(u,m);Z gp=dC(a,e,e+h-1),N=dL(a,e,e+h-1);Z S=dC(a,f,f+h-1),P=dL(a,f,f+h-1);dt=(S*N-gp*P)+(S-gp)*dL(a,e+h,f-1)+dC(a,e+h,f-1)*(N-P);I c=j<m?j:m+h,l=j<m?m-1:j+h-1;dt+=(j<m?1:-1)*(dC(a,u,u+h-1)*dL(a,c,l)-dL(a,u,u+h-1)*dC(a,c,l));b8 bL m],d=bL m+kE,p=bL u],cC=bL u+kE;u6 db b1 A_ M je(I n,I K){db+=cv(n,K);U(n,K);};M(bL u jW,b);M(d,bL u+h]);db-=cv(bL u jW,p)+cv(cC,bL u+h])+cv(bL m jW,b)+cv(d,bL m+h]);
Q(j<m){
M(jT jW,p);M(cC,jT]);M(bL m jW,bL m+h]);db-=cv(jT jW,jT]);}E{M(bL m jW,bL m+h]);M(jT+kE,p);M(cC,jT+h]);db-=cv(jT+kE,jT+h]);}ev=i1(db);d9=fu(db);Q(d1)*d1=fJ(db);}jR iD(s&a,I m,I u,I j,I h,I di,Z dt,Z d9,Z ev){A_ M je(I dT,I dN){Q(dT>dN)gT(a,dT,h,dN,0,0,0);E fI(a,dT,h,dN+h-1,0,0,0);};Q(di<0)M(j,m);f7(a,Y_(m,u),H_(m,u),h,di*dt,di*d9,di*ev);Q(di>0)M(m,j);}I_ D gd(I b,D hH=.24)C{R gw bP+hH*H_(0.,fA bP-gw bP)+1e-9;}h_ B fS(s&a,I ab,B eg){Q(g<4||bM>=c4)bT lh u1 M bO;Q(ab==0){b9 M[h]=u1(b0 1);
}E Q(ab==1){b9 M[h]=u1(h&1);}E Q(ab==2){D az[o],ao jz la{az[h]=cY(cO,ch,bL h jB);ao[kE=az[h];}ne(ao,ao+(g-1)/3,ao+(g-1));D a3=ao[(g-1)/3];u1 aS=u1(b0 1);b9{M[h]=aS;Q(h<g&&az[h]<=a3&&(b0 3)!=0)aS^=1;}}E Q(ab==3){L_(eM,g/3+4){j3 le k_(t==h+1)kz M[h]b1 M[t]=1;kV Y_(h,t)+1,cE=H_(h,t)-1;M_(k,cp,cE){Q(M[k]jM(b0 1))M[k]=1;}}b9{lq M[h]^=1;}}E Q(ab==4){pair<D,I>ag jz b9{D a5=(h>1)?cY(cO,bL kE,ch):0.;D be=(h<g)?cY(cO,ch,bL h jB):0.;ag[kE={a5+be+1e-4*jl,h};}I gq=c_(g/4,2,g-2);ne(ag,ag+gq,ag+g);
L_(c,gq)M[ag jj]=1;
}E Q(ab==5){D al jz b9 al[kE=f3[ch];ne(al,al+g/2,al+g);D aD=al[g/2];b9{u1 q=(f3[ch]>aD)?1:0;lq q^=1;M[h]=q;}}E Q(ab==6){I P[o],dy jz I dc b1 kT{Q(x[ch]==v[ch]){++h;kz}I cq=h;W_(kS 5&&x cb(b7],.25)){++cq;}P[dc]=h;dy[dc]=cq;++dc;h=cq+1;}B bi=((b0 1)!=0);I as=0,aC=0,aY=-4;B aZ bO;I bh=(dc>4)?cu.cR(0,Y_(4,dc-1)):0;G_(f,bh,dc){Q(P[f]<=aY+3)kz B aW=F;jA Q(aZ[k]){aW=T kJ}Q(aW)kz I ac=g+5;Q(!bi){b8 bL dy[f]];I c3=Y_(4,jG);L_(X,c3){I t=jx dA bP[X]];Q((t<P[f]||t>dy[f]+1)&&M[t]jM t>aC+2&&t<ac)ac=t;
}}E{I n=bL P[f]];I c3=Y_(4,dr[n]);L_(X,c3){I dp=jx eF[n][X]];Q((dp<P[f]-1||dp>dy[f])&&M[dp]jM dp>aC+2&&dp<ac)ac=dp;}}Q(ac<=g){jA M[k]=1;aZ[ac]=T;aC=ac;aY=dy[f];++as;}}Q(as<2&&dc>=2){pair<D,I>au jz L_(f,dc){I aE=P[f],aF=dy[f];D bf=(aE>1)?cY(cO,bL aE jW,bL aE]):0.;D bg=(aF<g)?cY(cO,bL aF],bL aF jB):0.;au[f]={bf+bg+5e-4*jl,f};}t_(au,au+dc);I a0=H_(4,g/18);I bj=c_(g/22,2,18);O(k8 dc&&as<bj;++c){I f=au jj;B f9=F;M_(k,H_(1,P[f]-a0),Y_(g,dy[f]+a0)){Q(M[k]==1){f9=T kJ}}Q(!f9){jA M[k]=1;
++as;}}}}E Q(ab==7){I P[o],dy jz D f8[o],ap jz I dc kx hH=.36*jl;kT{I cq=h;Q(x[ch]<v[ch]){W_(kS 18&&x cb(b7],hH)){++cq;}}P[dc]=h;dy[dc]=cq;f8[dc]=D(dC(a,h,cq))/D(kl(1,dL(a,h,cq)));ap[dc]=f8[dc];++dc;h=cq+1;}ne(ap,ap+dc/2,ap+dc);D aD=ap[dc/2];L_(f,dc){u1 q=(f8[f]>aD)?1:0;lq q^=1;jA M[k]=q;}}E{I fp bO,aP bO,aR bO;I c7 b1 kT{I cq=h;W_(kS 7&&x[b7]]<v[b7]]&&x cb(b7],.24)){++cq;}M_(k,h,cq)fp[k]=c7;aP[c7]=ch;aR[c7]=b7];++c7;h=cq+1;}I N jz f_(N,c7,-1);L_(dk,c7/2+6){I f bR(0,c7-1);I aa=f;
Q((dk&1)==0){
b8 aR[f]le;aa=fp[jX];}E{I n=aP[f];Q(dr[n]==0)kz lc eF[n][cu.cR(0,Y_(5,dr[n])-1)];aa=fp[jx p]];}Q(aa==f)kz Q(N[f]<0&&N[aa]<0){N[f]=I(b0 1);N[aa]=N[f]^1;}E Q(N[f]<0){N[f]=N[aa]^1;}E Q(N[aa]<0){N[aa]=N[f]^1;}}L_(f,c7){Q(N[f]<0){N[f]=(f>0&&(b0 3)!=0)?(N[f jW^1):I(b0 1);}}b9 M[h]=u1(N[fp[h]]);}I S[o],U jz I G=0,cK b1 b9{Q(M[h]==0)S[++G]=ch;E U[++cK]=ch;}Q(G==0||cK==0)bT Z aG bO,aH bO;M_(c,1,G)aG bW aG[c jW+cw[S cj];M_(l,1,cK)aH kD=aH[l jW+cw[U kD];I ak bO,aj bO;M_(c,1,G){b8 S cj;D_(l,cK,1){
Q(eO bP.cM(U kD)){
ak bW l kJ}}}M_(l,1,cK){kZ U kD;D_(c,G,1){Q(eO co.cM(S cj)){aj kD=c kJ}
}}I aJ kQ(c,0,G){Q(c>0&&ak cj>aJ)aJ=ak cj;kV aJ;Q(c>0&&x[S cj]-c>cp)cp=x[S cj]-c;Q(c>0&&ec[c jW>cp)cp=ec[c jW;ec bW cp;eq bW(c<G)?Y_(cK,v[S jL]-c-1):cK;}I aI kQ(l,1,cK){Q(aj kD>aI)aI=aj kD;I bc=H_(aI,x[U kD]-l);O(k8 bc&&c<=G;++c){Q(l-1<eq cj)eq bW l-1;}Q(l<=cK){I a6=v[U kD]-l;M_(c,H_(0,a6+1),G){Q(l>ec cj)ec bW l;}}}M_(c,1,G)ec bW H_(ec cj,ec[c jW);D_(c,G-1,0)eq bW Y_(eq cj,eq jL);C I Y=cK+1;S_ X_ D dO=js Q(!eg&&a kn)eg=T;C D a2[]={1.,3.2,14.,65.,320.};D ar jk Z aN=a.r;B ea=F;s aq;
A_ aK je(D dm,s&aL)->B{D ks;M_(c,0,G){kV ec cj,cE=eq cj;Q(cp<=cE){I aM=c*Y+cp;I c2=cE-cp+1;f_(en[0]+aM,c2,dO);f_(en[1]+aM,c2,dO);}}Q(0>=ec[1]&&0<=eq[1]&&ak[1]jM x[S[1]]<=1&&1<=v[S[1]]){en[0][1*Y+0]jh gB[0][1*Y+0]b1}Q(1>=ec[0]&&1<=eq[0]&&aj[1]jM x[U[1]]<=1&&1<=v[U[1]]){en[1][0*Y jB jh gB[1][0*Y jB=1;}M_(c,0,G){I aX=ec cj,aB=eq cj;Q(aX>aB)kz I fU=c*Y;I a7=(c+1)*Y;I av=(c>0)?S cj:0;I ad kU S jL:0;I dc kU ak jL:0;I a4 kU x[ad]:0;I bd kU v[ad]:0;I a9 kU ec jL:(cK+1);I a8 kU eq jL:-1;
Z ba=aG cj;M_(l,aX,aB){Q(c jM l==0)kz I eu=fU+l;D am=en[0][eu];D an=en[1][eu];Q(am<=lk&&an<=lk)kz I j=c+l+1;Z gZ=ba+aH kD;I aw=(l>0)?U kD:0;Q(c<G&&l>=dc&&l>=a9&&l<=a8&&a4<=j&&j<=bd){D ai=dm*D(cs[ad]*gZ);ly{W=am+fm*cy(av,ad)k1(av,ad)-ai;}Q(an>lk){D dQ=an+fm*cy(aw,ad)k1(aw,ad)-ai;Q(dQ>W){W=dQ;ah=1;}}I dH=a7+l;Q(W>en[0][dH]){en[0][dH]=W;gB[0][dH]=ah;}}Q(l<cK&&l+1<=aB){I ae=U[l jB;Q(c>=aj[l jB&&x[ae]<=j&&j<=v[ae]){D ai=dm*D(cs[ae]*gZ);ly{W=am+fm*cy(av,ae)k1(av,ae)-ai;}Q(an>lk){D dQ=an+fm*cy(aw,ae)k1(aw,ae)-ai;
Q(dQ>W){
W=dQ;ah=1;}}I dH=eu+1;Q(W>en[1][dH]){en[1][dH]=W;gB[1][dH]=ah;}}}}}Q(cK<ec[G]||cK>eq[G])bT I ay=G*Y+cK;I aT=(en[1][ay]>en[0][ay])?1:0;Q(en[aT][ay]<=lk)bT I X=G,aQ=cK,ax=aT;D_(at,g,1){I eu=X*Y+aQ;u1 bb=gB[ax][eu];Q(ax==0)aL.i[at]=i1(S[X--]);E aL.i[at]=i1(U[aQ--]);ax=bb;}dS(aL);k0};Q(eg){s c6;Q(aK(1.,c6)&&eG(c6)&&c6.r<aN){aN=c6.r;aq=c6;ea=T;}}E{D e6=cZ;L_(d_,5){lC K_;D dm=cZ*a2[d_];s c6;Q(!aK(dm,c6))K_;Q(c6.z){D kW;Q(dJ>ar j4){ar=dJ;aq=c6;ea=T;}Q(d_>0 b2){D aV=e6,aU=dm;O(I aO b1 aO<2 b2;++aO){
D aA=r_(aV*aU);s af;Q(!aK(aA,af))K_;Q(af.z){D a1=da(af.cr,af.cS,af.r);Q(a1>ar j4){ar=a1;aq=af;ea=T;}aU=aA;}E{aV=aA;}}}K_;}e6=dm;}}Q(ea){a=aq;Q(a.z)et(a);}R ea;}n_ B hg(b6 W,b6 X,s&ap,B c5=F){Q(g<4||bM>=c4)bT Q(hF(W,X)>=g-2)bT i1 aa[o],ab jz I al[o],am jz b9{aa[h]ld W.i[g+1-h]:W kA;ab[h]ld X.i[g+1-h]:X kA;al[aa[h]]=h;am[ab[h]]=h;}jD(H_(W.cr,X.cr));C D av[]={1.,4.,22.,140.};ci ah=512;D as=H_(da(W.cr,W.cS,W.r),da(X.cr,X.cS,X.r));B ea=F;A_ at je(D dm,B&aq)->B{aq=F;M_(j,0,g)ff[j]cn
++gr;Q(gr==0){s_(hh,0,Q_(hh));gr=1;}ff[0].pb({0,0,0,-1,0,0.});B ao=F;L_(j,g){A_&dR=ff[j];Q(dR cg){ao=T kJ}Q(I(dR jU)>ah){ne(dR j_,dR j_+ah,dR.end(),[](C gO&e,C gO&f){R e.dW>f.dW;});dR.resize(ah);}A_&ae=ff[j jB;I af ld(g-j):(j+1);A_ ar je(I fy,I aj,I f8,I b,i3 U,Z Y,D ak){I eu=fy*iz+aj;Q(hh[eu]!=gr){hh[eu]=gr;hN[0][eu]=-1;hN[1][eu]=-1;}i3&ag=hN[f8][eu];Q(ag==-1){ag=i3(ae jU);ae.pb({i1(fy),i1(aj),i1(b),U,Y,ak});}E Q(ak>ae[ag].dW){ae[ag]={i1(fy),i1(aj),i1(b),U,Y,ak};}};L_(U,I(dR jU)){
C gO M=dR[U];I c=M.c,l=M.l;I S=c+1;W_(S jq am[aa[S]]<=l)++S;Q(S<=g){b8 aa[S];Q(jv<=af&&af<=jf){I N=l;W_(N>0&&al[ab[N]]<=S)--N;Z fZ=(c5?jQ:ce)*M.g0;Z Y=M.g0+(c5?ce:jQ);D cJ=M lm(cO,b,M.fx):cY(cO,M.fx,b);ar(S,N,0,b,U,Y,cJ);}}I N=l+1;W_(N jq al[ab[N]]<=c)++N;Q(N<=g){kZ ab[N];Q(d!=(S<=g?aa[S]:-1)&&x co<=af&&af<=v co){I ad=c;W_(ad>0&&am[aa[ad]]<=N)--ad;Z fZ=(c5?jF:j2)*M.g0;Z Y=M.g0+(c5?j2:jF);D cJ=M lm(cO,d,M.fx):cY(cO,M.fx,d);ar(ad,N,1,d,U,Y,cJ);}}}}Q(ao||ff[g]cg)bT C A_&ac=ff[g];
I ai b1 G_(P,1,I(ac jU)){Q(ac[P].dW>ac[ai].dW)ai=P;}L_(P,I(ac jU)){s c6;I cQ=P;D_(u,g,1){I au ld(g+1-u):u;c6.i[au]=ff[u][cQ].fx;cQ=ff[u][cQ].iX;}dS(c6);Q(c6.z){Q(P==ai)aq=T;D kW;Q(dJ>as j4){as=dJ;ap=c6;ea=T;}}}k0};D e6=cZ;O(I d_ b1 d_<4 b2;++d_){D dm=cZ*av[d_];B an=F;Q(!at(dm,an))K_;Q(an){Q(d_>0 b2){B gb=F;at(r_(e6*dm),gb);}K_;}e6=dm;}Q(ea)dP(ap);R ea;}n_ B eV(s&a,I M,I N,I ak,I ad,B eg){lC bT M=H_(1,M);N=Y_(g,N);I am=N-M+1;ak=Y_({ak,c0,am});Q(ak<3)bT lh I W=ak-1;Q(N-M<W)bT I aa[32];
I S b1 B ah bO;A_ av je(I k)->B{Q(k>=M&&k<N&&!ah[k]&&S<W){j0;k0}bT};Q(!eg&&(ad==3||ad==4)){O(I a2 b1 a2<3&&S<W-1;++a2){I aj bR(M,N-1);D a5=cY(cO,bL aj],bL aj jB);L_(dk,3){I aD bR(M,N-1);D a6=cY(cO,bL aD],bL aD jB);Q(a6<a5){a5=a6;aj=aD;}}av(aj);Q(ad==3){I aF=bL aj];lf{I d0=cX[aF kt F;L_(j,Y_(6,d0)){kZ dA[aF][(aG+j)%d0]k_(t>M&&t<=N&&av(t-1)){aF=ke;an=T kJ}}Q(!an)K_;}}E{I aE=bL aj jB;lf{I d0=dr[aE kt F;L_(j,Y_(6,d0)){lc eF[aE][(aG+j)%d0];I dp=jx p];Q(dp>=M&&dp<N&&av(dp)){aE=bL dp jB;
an=T kJ}}Q(!an)K_;}}}}Q(S<W){pair<D,I>Y jz I ai b1 I aO=c_(am/14,2,18);G_(k,M,N){Q(ah[k])kz b8 kb,d=bL k jB;D eR=kM;D cJ=eR;Q(ad==1){I aP=H_(M,k-aO+1),aX=Y_(N,k+aO);Z a7=dC(a,aP,k),a9=dL(a,aP,k);Z a8=dC(a,k+1,aX),ba=dL(a,k+1,aX);D be=D(kl(0,a7*ba-a8*a9))*cZ;D bj=D(kl(0,cd-jF*ce))*cZ;cJ=eR-1.35*be-2.*bj+0.0004*jl;}E Q(ad==2){B bh=(jv==jf)||(x co==v co);cJ=eR-(bh?.05:0.)+.0025*jl;}E{cJ=eR+0.0004*jl;}Y[ai jN{cJ,k};}I aI=W-S;Q(ai<aI)bT Q(ad==1&&am>=40){t_(Y,Y+ai);I bf=H_(3,am/(ak*2));
O(k8 ai&&S<W;++c){
kY Y jj;B f9=F;L_(l,S){Q(a_(aa kD-k)<bf){f9=T kJ}}Q(!f9){j0;}}O(k8 ai&&S<W;++c){kY Y jj;Q(!ah[k]){j0;}}}E{ne(Y,Y+aI,Y+ai);L_(c,aI)aa[S jN Y jj;}}t_(aa,aa+W);I a0 lb,a1 lb,ar lb,P lb,U lb;I aB lb,aA lb;Z aC lb,ap lb;fo aN lb,aM lb;I de=ak;I dR=M;k6{I ac=(c<W)?aa cj:N;a0 bW dR;a1 bW ac;ar bW ac-dR+1;P bW bL dR];U bW bL ac];aC bW dC(a,dR,ac);ap bW dL(a,dR,ac);kV M,cE=N-ar cj+1;L_(j,ar cj){b8 bL dR+j];Q(jv-j>cp)cp=jv-j;Q(jf-j<cE)cE=jf-j;aN cj.el(b);aM cj|=cU bP;}Q(cp>cE)bT aB bW cp;
aA bW cE;dR=ac+1;}u3 au[c0 j1 k6{L_(l,de){Q(c!=l&&aM kD.im(aN cj)){au cj|=(1U<<l);}}}C Z aw=gI+dC(a,1,M-1);C I ae=bL M jW;C I ag=bL N jB;Z aH=0,aY=aw;Z aT=cy(ae,P[0])+cy(U[de jW,ag);Z aS=cA(ae,P[0])+cA(U[de jW,ag);k6{aH+=ap cj*aY;aY+=aC cj;Q(c+1<de){aT+=cy(U cj,P jL);aS+=cA(U cj,P jL);}}C u3 ab=(1U<<de);g5[0]b1 g4[0]b1 O(u3 G=1;G<ab;++G){I f=z_(G);u3 cL=G^(1U<<f);g5[G]=g5[cL]+aC[f];g4[G]=g4[cL]+ar[f];}Q(!eg&&a kn)eg=T;C D bg[]={1.,3.2,14.,65.,300.};S_ X_ D dO=js B ea=F;I ay[c0 j1
D aK jk Z ax=a.r;A_ aJ je(D dm,B&bi)->B{D ks;O(u3 G b1 G<ab;++G){k6 e8[G]bW dO;}k6{Q(au cj!=0||M<aB cj||M>aA cj)kz Z aZ=ap cj*aw;D cJ=-dm*D(aZ)+fm*cy(ae,P cj)k1(ae,P cj);e8[1U<<c]bW cJ;ge[1U<<c]bW aZ;hI[1U<<c]bW 255;}O(u3 cx=1;cx<ab-1U;++cx){I aV=M+g4[cx];Z gZ=aw+g5[cx];u3 al b1 u3 eC=(ab-1U)^cx;W_(eC){I cB=z_(eC);eC&=eC-1;Q((au[cB]&cx)==au[cB]&&aB[cB]<=aV&&aV<=aA[cB]){al|=(1U<<cB);}}Q(!al)kz B bd=((cx|(al&-al))==ab-1U)&&(p_(cx)==de-1);u3 as=cx;W_(as){I c9=z_(as);as&=as-1;D aW=e8[cx][c9];
Q(aW<=lk)kz
Z bb=ge[cx][c9];I a3=U[c9];u3 c6=al;W_(c6){I cB=z_(c6);c6&=c6-1;Z fZ=ap[cB]*gZ;D cJ=aW-dm*D(fZ)+fm*cy(a3,P[cB])k1(a3,P[cB]);Q(bd){cJ+=fm*cy(U[cB],ag)k1(U[cB],ag);}u3 at=cx|(1U<<cB);Q(cJ>e8[at][cB]){e8[at][cB]=cJ;ge[at][cB]=bb+fZ;hI[at][cB]=u1(c9);}}}}u3 af=ab-1U;I az=-1;D aL=dO;L_(c9,de){Q(e8[af][c9]>aL){aL=e8[af][c9];az=c9;}}Q(az==-1)bT bi=(a.r-aH+ge[af][az])<=cF;L_(c9,de){Q(e8[af][c9]<=lk)kz Z ao=a.r-aH+ge[af][c9];Q(!eg&&ao>cF)kz I X lb;u3 fK=af;I aq=c9;D_(u,de-1,0){X[u]=aq;
u1 y=hI[fK][aq];fK^=(1U<<aq);aq=y;}Z aR=cy(ae,P[X[0]])+cy(U[X[de jW],ag);Z aQ=cA(ae,P[X[0]])+cA(U[X[de jW],ag);O(I u b1 u+1<de;++u){aR+=cy(U[X[u]],P[X[u jB]);aQ+=cA(U[X[u]],P[X[u jB]);}Q(eg){Q(ao<ax){kP T;}}E{D dJ=da(a.cr-aT+aR,a.cS-aS+aQ,ao);Q(dJ>aK j4){aK=dJ;kP T;}}}k0};Q(eg){B bc=F;aJ(1.,bc);}E{D e6=cZ;O(I d_ b1 d_<5 b2;++d_){D dm=cZ*bg[d_];B a4=F;Q(!aJ(dm,a4))K_;Q(a4){Q(d_>0 b2){B gb=F;aJ(r_(e6*dm),gb);}K_;}e6=dm;}}Q(ea){i1 aU jz m_(aU+M,a.i+M,am*Q_(i1));I bk=M;L_(u,de){I fp=ay[u];
M_(k,a0[fp],a1[fp]){
bL bk jN aU[k];}}dS(a);Q(a.z)et(a);}R ea;}n_ V is(s&a,D N){Q(a kd)R;O(I M b1 M<16&&a kn&&bM<N;++M){eV(a,1,g,c0,M%3,T);Q(a kd)K_;fS(a,M%6,T);}Q(a kd)R;D fX=H_(1.,D(a.r-fF)/H_(1,g));D eD=fX*.22;I eb b1 W_(a kn){Q((++eb&1023)==0){Q(bM>=N)K_;Q((eb&8191)==0){fS(a,(eb>>13)%6,T);Q(a kd)K_;Q(g>=4){I de=Y_(g,c0);I A bR(1,g-de+1);eV(a,A,A+de-1,de,0,T);Q(a kd)K_;}}}I gp bR(0,2);Q(gp jM g>=2){j3,d bY*j2;lz{gS(a,h);}}E Q(gp==1&&g>=2){I e bR(1,g);b8 b3];I d8=e;Z dG kQ(f,e+1,jf){Q(!hB(a,b,f)||km cM(f))K_;
Z w=ce*dC(a,e+1,f)-jQ*dL(a,e+1,f);Q(w<dG){dG=w;d8=f;}}D_(f,e-1,jv){Q(!hA(a,b,f)||kv cM(f))K_;Z w=jQ*dL(a,f,e-1)-ce*dC(a,f,e-1);Q(w<dG){
dG=w;d8=f;}}Q(d8>e){Z w,L,J;g2(a,e,1,d8,w,L,J);fI(a,e,1,d8,w,L,J);}E Q(d8<e){Z w,L,J;hE(a,e,1,d8,w,L,J);gT(a,e,1,d8,w,L,J);}}E Q(g>=3){I e bR(1,g-2);I f bR(e+2,g);Q(!gY(a,e,f))kz Z w,L,J;g1(a,e,f,w,L,J);lz{gU(a,e,f,w,L,J);}}eD=H_(1.,eD*.99985);}dS(a);}n_ v_<s>iF(){v_<s>cT;cT jr(28);U_ ae{I d5;B af;D gW;D aj;};C ae am[]={{0,F,0.,0.},{0,T,0.,0.},{4,F,0.,0.},{4,T,0.,0.},{2,F,0.,0.},{1,F,0.,0.},{3,F,.15,0.},{3,T,.15,0.},{3,F,.8,0.},{3,T,.8,0.},{3,F,2.5,0.},{3,F,.03,0.},};Z M=numeric_limits<Z>::H_();
Z ab kX N=Z(65000)*H_(1,g-1);s ac;B aa=F;D az=bM;O(C A_&q:am){Q(bM-az>.14&&!cT cg)K_;s a;lx{Q(a.r<M){M=a.r;ac=a;aa=T;bN hW bP=ka;il=T;}ab=H_(ab,a.r);Q(a.z)N=H_(N,a.cr);cT kR;}}Q(!cT cg){hd=M;D aB=D(kl(0,M-fF));D aA=D(kl(1,gH));dX=(M>cF||aB/aA>.82||D(cF-M)<.04*D(kl(1,ab-M)));}Q(g<=500&&bM<.85){A_ ai je(s&u){Q(!u.z&&u kn){O(I W b1 W<6&&u kn;++W){eV(u,1,g,c0,W%3,T);Q(u kd)K_;fS(u,W%6,T);}}cT.pb(u);Q(u.z){dP(u);N=H_(N,u.cr);s P=u;fV(P,4,5);fW(P,10);cT.pb(P);dP(P);N=H_(N,P.cr);}};Z aw=ji?ct.r:M;
B X=(!dX&&D(aw)*cZ<.45);Q(bM<.55){C s*ax=(!X&&aa)?&ac:o_;D ar=dX?1.25:(X?.38:.42);D ap=dX?.52:(X?.18:.22);D at=dX?.28:(X?0.:.09);D an=dX?1.1:.18;s ak,S;B ag=F;Q(it(ji?ct.cr:N,ar,ap,at,an,ax,ak,&S,&ag)){ai(ak);Q(ag){cT.pb(S);Q(S.z)dP(S);}}}C s*ad=ji?&ct:(aa?&ac:o_);Z ay=(ad!=o_)?ad->r:M;B Y=(!dX&&D(ay)*cZ<.45);D as=dX?.85:(Y?.18:.22);D aq=dX?.26:(Y?0.:.09);D au=dX?.16:(Y?0.:.05);D ao=dX?.9:.12;s al,U;B ah=F;Q(it(ji?ct.cr:N,as,aq,au,ao,Y?o_:ad,al,&U,&ah)){ai(al);Q(ah){cT.pb(U);Q(U.z)dP(U);
}}C ae av[]={{5,F,.15,0.},{5,T,.15,0.},{5,F,.75,0.},{5,T,.75,0.},{5,F,2.2,0.},{5,F,.25,0.0005},{5,T,.25,0.0005},{3,F,.4,0.0006},};O(C A_&q:av){Q(bM>.68&&!cT cg)K_;s a;lx{M=Y_(M,a.r);hd=M;cT kR;}}}Q(!ji&&!cT cg){jy;O(ki++c){is(cT cj,1.5);Q(cT cj.z)dP(cT cj);}}R cT;}n_ D ia(ky){lh D hJ=dX?.65:.15;v_<D>N;N jr(g);bN{Q(jG==0)kz I W=dA bP[0];D dd=cY(cO,b,W)-hJ*D(ef(b,W))*cZ;D e7=dd-hX bP;Q(e7>1e-7)N.pb(e7);}D P=0.00035;Q(!N cg){ne(N j_,N j_+N jU/2,N.end());D Y=N[N jU/2];D X=l_(H_(3.5,hy/2.8));
P=Y/X;}D S jk v_<D>M;M jr(512);O(I eM b1 eM<1400&&M jU<400;++eM){j3;Q((eM&1)==0||jG==0){I d bY*j2;Q(lp>cF)kz I cL=bL kE,cB=bL h+2]kq jK pb(-cI);}E{kZ ko(0,Y_(6,jG)-1)]k_(t==h+1)kz I em=(t<h)?h:(h+1);fH y=ij(a,t,em);Q(y.eU&&a.r+y.w<=cF){D cI=da(a.cr+y.L,a.cS+y.J,a.r+y.w)-S;Q(cI<-1e-9)M.pb(-cI);}E Q(h+1 jq a_(t-(h+1))>=2){I e=Y_(t,h+1),f=H_(t,h+1);Q(gY(a,e,f)){Z w,L,J;g1(a,e,f,w,L,J);Q(lp<=cF){jK pb(-cI);}}}}}gl=c_(P*1.15,8e-5,0.00085);D U=P;Q(M jU>=16){uz cP=M jU/5;ne(M j_,M j_+cP,M.end());
U=M[cP]/(-l_(.32));}R c_(.55*P+.45*U,6e-5,.0042);}I_ B g6(b6 u)C{R fN&&g8>0&&u.z&&ga<.24&&D(u.cr)>=.9*D(g8)&&D(kl(0,u.r-hd))*cZ<=.016;}template<class N>jR iK(ky,I e,I d2,I dZ,N f2)C{Z dt=0,d9=0,ev=0,M=0,gz b1 I ey=0,df=Y_(dZ-1,d2>0?g-e:e-1);M_(c,0,df){I f=e+c*d2,d cf];ey=H_(ey,c+d2*((d2>0?x co:v co)-e));df=Y_(df,c+d2*((d2>0?v co:x co)-e));Q(ey>df||c>df)K_;Q(d2>0){G_(m,dq co,dq[d jB)Q(kH>=e)R;}E{G_(m,dF co,dF[d jB)Q(jP<=e)R;}dt+=d2*(jF*gz-j2*M);M+=jF;gz+=j2;Q(c==0)kz I k cf-d2];
d9+=d2*(cy(d,k)-cy(k,d));ev+=d2*(cA(d,k)-cA(k,d));Q(c<ey)kz lc Y_(e,f),cC=H_(e,f),b=bL p],n=bL cC],cL=bL p jW,ee=bL cC jB;f2(p,cC,dt,d9+cy(cL,n)+cy(b,ee)-cy(cL,b)-cy(n,ee),ev+cA(cL,n)+cA(b,ee)-cA(cL,b)-cA(n,ee));}}jR iJ(s&a,I e,I f,Z dt,Z d9,Z ev){reverse(a.i+e,a.i+f+1);gA(a,e,f);a.cr+=d9;a.cS+=ev;a.r+=dt;a.z=a kd;}float hL[o*o j1 D hm jh D gy b1 unsigned iw[o*o j1 n_ B iS(b6 e,b6 f,s&ds,D hR,B reverse)C{I dM[o],S[o],ac[o],cK b1 b6 p=reverse?f:e;b6 cC=reverse?e:f;M_(k,1,g){I K=cC.H[p.i[k]];
I n=I(lower_bound(dM+1,dM+1+cK,K)-dM);ac[k]=n==1?0:S[n jW;dM[n]=K;S[n]=k;cK+=n>cK;}Q(cK==g)bT I b bO,d bO,M[o],eI jz b[cK jB=d[cK jB=g+1;O(I n=cK,j=S[cK];n;--n,j=ac[j]){I ab=p.i[j];b[n]=e.H[ab];d[n]=f.H[ab];}kN{M bW c;G_(k,b cj+1,b jL)eI[e.i[k]]=c;}A_ find je(I j){W_(M[j]!=j){M[j]=M[M[j]];j=M[j];}R j;};kN G_(j,d cj+1,d jL){kY find(c),cq=find(eI[f.i[j]]);Q(k!=cq)M[k]=cq;}U_ ag{Z dt=0,d9=0,X=0,W kx P b1};ag eS jz I af[o],ae[o],count b1 B U bO;kN{I l=af bW find(c);Q(b cj+1==b jL&&d cj+1==d jL)kz
A_&cD=eS kD;Q(!U kD){U kD=T;ae[count jN l;}Z dj=0,fv b1 A_ f6 je(b6 fh,I gg,I ad,I di){M_(j,gg+1,ad){I cL=fh.i[j jW,cQ=fh.i[j];cD.d9+=di*cy(cL,cQ);cD.X+=di*cA(cL,cQ);Q(j==ad)K_;cD.dt+=di*cs[cQ]*(fh jd j jW-fh jd gg]);dj+=di*cw[cQ];fv+=di*cs[cQ];}};f6(e,b cj,b jL,-1);f6(f,d cj,d jL,1);cD.dt+=(e jd b cj]+cD.W)*fv+dj*(e.cW[g]-e.cW[b jL jW);cD.W+=dj;}jD(e.cr),dz=da(e.cr,e.cS,e.r);B aa=F,dw bO;I N[o],size b1 L_(j,count){I l=ae[j];A_&cD=eS kD;cD.P=cO*cD.d9-2.e-6*cD.X-hR*cD.dt;Q(cD.P<=1.e-13)kz
kY size++;W_(k&&eS[N[k jW].P<cD.P){N[k]=N[k jW;--k;}N[k]=l;dw kD=T;}Q(!size)bT A_ Y je(){s cM;I k b1 kN{B gq=dw[af cj];C I*n=gq?d:b;C A_&fD=gq?f:e;G_(j,n cj+1,n jL)cM.i[++k]=fD.i[j];Q(c<cK)cM.i[++k]=e.i[b jL];}Q(k!=g)bT dS(cM);Q(!cM.z||!eG(cM))bT D dJ=da(cM.cr,cM.cS,cM.r);Q(dJ<=dz+1.e-13)bT dz=dJ;ds=cM;aa=T;k0};Q(!Y()&&size>1){f_(dw,cK+1,F);L_(c,Y_(size,12)){I l=N cj;dw kD=T;Q(!Y())dw kD=F;}}R aa;}ci d4=2048;i1 h8[o][d4];n_ B iT(b6 U,C i1**ez,I count,s&ds,D hS,D hp){u6 dh[d4]{
},W bO;gP X(982231451);bN W bP=X.hM();fo e5[d4];jD(U.cr);D dW[d4]{},ee[d4];I S[2*d4],P[d4],eI[d4],M[d4],eY[d4];I gs[d4 j1 ez[0]=U.i;M_(k,1,g){Q(!(k&15)&&bM>=hp)bT s_(S,-1,Q_(S));L_(e,count){I ed=I(dh[e]&(2*d4-1));I dg=S[ed];O(;dg>=0;dg=P[dg]){Q(dh[dg]!=dh[e])kz I cq b1 W_(cq<8&&e5[dg].n[cq]==e5[e].n[cq])++cq;Q(cq==8)K_;}Q(dg<0){dg=e;M[e]=-1;P[e]=S[ed];S[ed]=e;}eI[e]=dg;I l=M[dg];W_(l>=0&&ez[eY kD][k jW!=ez[e][k jW)l=l==dg?-1:P kD;Q(l<0){Q(e==dg){M[e]=e;}E{P[e]=M[dg];M[dg]=e;}eY[e]=e;
}E Q(dW[e]>dW[eY kD])eY kD=e;}L_(e,count){I dg=eI[e],b=ez[e][k],dT kx df=-1.e90;O(I l=M[dg];;l=P kD){I K=eY kD;D ei=dW[K]+cY(cO,ez[K][k jW,b);Q(ei>df){df=ei;dT=K;}Q(l==dg)K_;}h8[k][e]=i1(dT);ee[e]=df-hS*gs[e]*ce;gs[e]+=e1 bP;e5[e].el(b);dh[e]^=W bP;}m_(dW,ee,count*Q_(D));}I N b1 G_(e,1,count)Q(dW[e]>dW[N])N=e;O(kY g;k;--k){ds.i[k]=ez[N][k];N=h8[k][N];}dS(ds);R ds.z&&da(ds.cr,ds.cS,ds.r)>da(U.cr,U.cS,U.r)+1.e-13;}ci gf=256;ci in=d4-1-gf;i1 hZ[d4]jz I hU=0,g_=0,he b1 B hl=F;gP i2{
42590419};n_ V ib(b6 u,B N){I M;Q(N){M=hU++%gf;}E{I l=he<in?he:i2.cR(0,he);++he;Q(l>=in)R;g_=H_(g_,l+1);M=gf+l;}m_(hZ[M],u.i,(g+2)*Q_(i1));}n_ V iI(){Q(!ji||hU+g_<2)R;C i1*fh[d4];I cK=1;L_(l,Y_(hU,gf))fh[cK jN hZ kD;L_(l,g_)fh[cK jN hZ[l+gf];D hp=c4-.012;O(I l b1 l<3&&bM<hp;++l){s j;D hR=l?(l==1?1.12:1.55)*cZ:cZ;Q(iT(ct,fh,cK,j,hR,hp))et(j);Q(j kd)K_;}}h_ V gx(s&a,D aS,D a3,D bI,B ai){Q(g<=1)R;D lv D ba=0,bj b1 bN L_(c,Y_(5,jG)){kZ dA bP cj;D m=cY(d3,b,d);ba+=a_(m-cY(d3,d,b));
bj+=H_(0.,m-gw bP);}D aw=dX?3.5:12.;Z aY=kl(1,cF/125);A_ ac je(Z q)->D{R(q<=cF)?0.:(aw*D(q-cF)*cZ);};D f1=bM;D an=H_(1e-4,aS-f1);D eD=a3;D bG=bI/H_(1e-12,a3);I aR kx aZ=1.,em=.085;I aF=0,ay kx aW jh I aL kx bf=f1;u6 eb b1 A_ aT je(Z L,Z J,Z w)->D{D aQ jh{D p=D(L)*d3;Q(p>-.02&&p<.02)aQ=p*(1.-.5*p);E Q(1.+p>1e-12)aQ=l_(1.+p);E R js}R aQ-D(w)*(1.+gy)*cZ-2e-6*D(J);};A_ ak je(Z L,Z J,Z w)->D{Z c7=lp;Q(!ai&&c7>cF)R js Q(ai&&c7>cF+aY)R js R aT(L,J,w)-(ac(c7)-ac(a.r));};A_ al je(D cI,Z bB)->B{
Q(cI<=-1e20)bT
++ay;Q(bB<=cF)++aF;B bu=(cI>=0.)||(cI>eD*hc[(iP++)&65535]);aR+=bu&&cI<-1e-12;R bu;};A_ bH kw{R cY(d3,b,d)-jY;};A_ ap kw{R D(Z(cv(b,d))>>44)*(1./2097152.);};A_ aI je()->I{I dQ jI lq R dQ;D bt=ap(bL dQ],bL dQ jB);L_(dk,5){I aP jI D bb=ap(bL aP],bL aP jB);Q(bb<bt){bt=bb;dQ=aP;}}R dQ;};W_(T){Q(ay>=1024){D by=a.r*cZ-.9992;gy=c_(gy+.12*c_(by*600.,-1.,1.),0.,3.);Q(ai){D bm=D(aF)/D(ay);Q(bm<.4)aw=Y_(300.,aw*1.35);E Q(bm>.85)aw=H_(1.2,aw*.85);Q(aF jM ji){a=ct;lv}}Q(an>1.){D bF=(ay*em+2.)/(aR+2.);
aZ=c_(aZ*x_(bF,.095),.165,2.1);}aR b1 ay b1 aF b1}Q((++eb&127)jM hl&&an>1.&&eb%384==0)ib(a,F);Q((eb&255)==0){D now=bM;Q(now>=aS||now>=c4)K_;D ah=(now-f1)/an;eD=a3*x_(bG,ah);Q(an>1.){em=.11*x_(.05,ah);eD*=aZ;Q(ah>=.18)hl=T;hm=eD;aW=(ah>.1&&ah<.96)?eD*(.4)/24.:0.;Q((eb&1023)==0){C i1*i=a.i;++aL;G_(k,1,g)++iw[(i[k]<<9)|i[k jB];}}Q(ah>.85)ai=F;Q(!ai&&a kn&&ji){a=ct;lv}Q(an>1.&&(eb&2047)jM ah>=.26&&ji){s ds;Q(iS(ct,a,ds,cZ*(1.+gy),B((eb/2048)&1))){et(ds);}}Q(now-bf>=.25&&now+.045<aS){
C s*bl=(!a.z&&ji)?&ct:&a;Q(an>1.&&aL>0){D v=24./aL;bN jp{A_&count=iw ju;I ex=I(v*count+.5);i4(b,d,ex);count b1}aL b1}gu(bl->cr,bl);bf=now;}}Q(ba<.7*bj&&(b0 127)<45U){
I q jI I e=0,f kX dt=0,d9=0,ev kx dz=js A_ f2 je(I p,I cC,Z r,Z eS,Z gv){D d=ak(eS,gv,r);Q(d>dz){e=p;f=cC;dt=r;d9=eS;ev=gv;dz=d;}};iK(a,q,1,14,f2);Q(e&&al(dz,a.r+dt)){iJ(a,e,f,dt,d9,ev);ca;}kz}u3 aK=b0 127;Q(aK<6){j3,d bY*j2;I cL=bL kE,cB=bL h+2]kq j8;Q(al(cI,lp)){gS(a,h);ca;}}E Q(aK<23){I q=aI();I W=bL q],U=j6;Q(!P&&dr[U]==0)kz I aB kx N=js fH a6;I a7=0,a8 kX dG=0,ab=0,aa b1 I d0 kK;I bK=Y_(d0,5);u3 a4 b1 L_(j,bK){I cP;Q(j<2&&j<d0&&(b0 3)!=0){cP=j;}E{D ax=jl;cP=Y_(d0-1,I(ax*ax*d0));
}Q(a4&(1U<<cP)){cP=j%d0;Q(a4&(1U<<cP))kz}a4|=(1U<<cP);I p,cC;Q(P){p=W;cC=dA[W][cP];}E{p=eF[U][cP];cC=U;}I dp=jx p],ae=jx cC];Q(ae==dp+1)kz A_ bs je(I bA,I bJ){fH y=ij(a,bA,bJ);Q(y.eU){D cI=ak(y.L,y.J,y.w);Q(cI>N){N=cI;aB=1;a6=y;dG=y.w;}}};A_ br je(I er,I eA){Q(eA jH eA jq a_(er-eA)>=2){I fB=Y_(er,eA),fC=H_(er,eA);Q(gY(a,fB,fC)){Z w,L,J;g1(a,fB,fC,w,L,J);j8;Q(cI>N){N=cI;aB=2;a7=fB;a8=fC kr;}}}};bs(ae,(ae<dp)?dp:(dp+1));bs(dp,(dp<ae)?(ae-1):ae);br(ae,dp+1);br(dp,ae-1);}Q(aB!=0 k4){
Q(aB==1)iE(a,a6);
E gU(a,a7,a8,dG,ab,aa);
ca;}}E Q(aK<112){U_ aA{I e,c2,f;Z dg,m,q;I j=0,d1 b1};X_ I aD=19;aA ez[aD],aH{};I a2 kx bi b1 I am=0,dw kX aG=0,aE=0,aC=0,bc=a.r,aV=a.r;D df=js C Z aq=cF+(ai?aY:0);C Z bd=aq+aY;I ao=0,bo kx bn=1.;I q=aI();B a1=((b0 255)<85U);A_ a0 je(C aA&j,I di){Q(j.j)iD(a,j.e,j.f,j.j,-j.c2,di,j.q,j.dg,j.m);E Q(j.c2==-1&&j.f>j.e+1)gU(a,j.e,j.f,ll q,ll dg,ll m);E Q(j.c2<0)f7(a,j.e,j.f,-j.c2,ll q,ll dg,ll m);E fI(a,j.e,di<0?j.f+1-j.e-j.c2:j.c2,j.f,ll q,ll dg,ll m);};L_(S,aD){aA cz{};D N=-1e30,ag=js
C B aJ=a1&&S+1<aD;A_ aj je(I e,I c2,I f)__attribute__((always_inline)){Z w;u6 at,au,av,aU=0,eh;Q(c2>0||e-c2==f){kY e-1,cq=k+a_(c2),end=c2>0?f:f-c2-1;Z fR=jo k],n=cl k];w=(cl cq]-n)*(jo end]-fR)-(jo cq]-fR)*(cl end]-n);b8 kb,d=b7],K=bL end];lc b3],cC=b7 jB,dh=bL end jB;at=cv(b,cC);au=cv(d,dh);av=cv(K,p);eh=at+au+av-cv(b,p)-cv(d,cC)-cv(K,dh);}E{kY e-1,cq=k-c2,v=f-1,j=v-c2;Z go=jo cq]-jo k],er=cl cq]-cl k];Z bg=jo j]-jo v],eA=cl j]-cl v];Z bC=jo v]-jo cq],bD=cl v]-cl cq];w=bg*er-go*eA+(bg-go)*bD+bC*(er-eA);
b8 kb,d=b7],n=bL v],K=jT];lc b3],cC=b7 jB,dh cf],gg=jT jB;at=cv(b,dh);au=cv(d,gg);av=cv(n,p);aU=cv(K,cC);eh=at+au+av+aU-cv(b,p)-cv(d,cC)-cv(n,dh)-cv(K,gg);}Z L=fu(eh),J=i1(eh);I ad=fJ(eh);Q(S){C aA&cL=ez[S jW;Q(!(aG+L||aE+J||aC+w)||!(cL.dg+L||cL.m+J||cL.q+w))R;}Z lw R;D cI jw{lg{e,c2,f,L,J,w,0,ad};}jV=cI;Q(aJ&&cI<0&&cI>-.005){lc I(Z(at)>>44),cC=I(Z(au)>>44);I K=I(Z(av)>>44),n=I(Z(aU)>>44);I a5=Y_(p,cC),a9=Y_(K,n);I bw=Y_(0,Y_(a5,a9));I gb=Y_(0,Y_(H_(a5,a9),Y_(H_(p,cC),H_(K,n))));
D as=bw/2097152.,bx=gb/2097152.;ed-=as*.8+bx*.24;}Q(cI>=0)ed+=10;Q(ed>ag){ag=ed;N=cI;cz={e,c2,f,L,J,w,0,ad};}};A_ bh je(I u,I j,I h,I d2){Q(u<1||j<1||H_(u,j)+h>g+1||a_(j-u)<=h)R;lc bL u];Q(j<x[p]||j>v[p])R;M_(cD,1,8){I m=j+cD*d2;Q(m<1||m+h>g+1||a_(m-u)<=h)K_;I G=d2>0?m-1:m+h;Q(d2>0?G+h>v[bL G]]:G-h<x[bL G]])K_;Q(!iV(a,m,u,j,h))kz Z w,L,J;I ad kx as b1 iU(a,m,u,j,h,w,L,J,[&](I b,I d){Q(aJ&&b&&d)as=Y_(as,ap(b,d));},&ad);Z lw kz D cI jw{lg{m,-h,u,L,J,w,j,ad};}jV=cI+(cI>=0?10.:-.8*as);
Q(ed>ag){
ag=ed;N=cI;cz={m,-h,u,L,J,w,j,ad};}}};I W=bL q],U=j6;Q(!P&&dr[U]==0)K_;I X kK;static_assert(fG<=32);u6 aM b1 L_(dk,(S?10:2)){Q(!S&&(dk>=X||cz.c2))K_;Q(S&&dk){Q(cX[W]&&dr[U])P=!P;X kK;}Q(S)X=Y_(X,10);D ax=jl;I cP=Y_(X-1,I(ax*ax*X));Q(!S&&(b0 255)<240U){A_ bk je(I K){I M=P?q:jx eF[U][K]];I t=P?jx dA[W][K]]:q+1;Q(t==M+1||(ku-1))R-1e6;lc bL M],cC=bL t],e=ke,f=bL M jB;D dW=-.6*(P?ap(e,cC):ap(p,f))-4e-05*K;Q((aM>>(K+32*I(P)))&1)R-1e6;R dW;};D bp=bk(cP);G_(c,1,2){I K=Y_(X-1,I(jl*jl*X));
Q(K==cP)kz
D ei=bk(K);Q(ei>bp){cP=K;bp=ei;}}}u6 aO=1ull<<(cP+32*I(P));Q(aM&aO){Q(!S||ag>-.00020)kz u3 cx=u3(~(aM>>(32*I(P))))&((1U<<X)-1);Q(!cx)kz cP=z_(cx);aO=jE(cP+32*I(P));}aM|=aO;I M=P?q:jx eF[U][cP]];I t=P?jx dA[W][cP]]:(q+1);Q(t==M+1)kz __builtin_prefetch(&cv(bL M],bL t]),0,1);__builtin_prefetch(&cv(ke,bL M jB),0,1);Q(ku-1)kz{kV Y_(M+1,t),cE=H_(M+1,t);I c3=Y_(cE-cp-I(t<=M),4);I dl=1,dV=1;O(I h=1;h<=c3&&(dV<=c3||dl<=c3);++h){Q(dl<=c3){I e=cp+h-1,f=cE+h-1;Q(f>g||f>v[b3]]||e<x[bL f]])dl=c3+1;
E{
I cC cf],p=b3];G_(m,dq[cC],dq[cC jB){I K=kH;k3{dl=c3+1 kJ}}jm{I K=jP;Q(K<cE)dl=H_(dl,K-cp+1);}Q(h>=dl)aj(cp,-h,cE);}}Q(dV<=c3){I e=cp-h,f=cE-h;Q(e<1||f>v[b3]]||e<x[bL f]])dV=c3+1;E{I cC cf],p=b3];jm{I K=jP;k3{dV=c3+1 kJ}}G_(m,dq[cC],dq[cC jB){I K=kH;Q(K>=cp)dV=H_(dV,cE-K);}Q(h>=dV)aj(e,-h,f);}}}}Q(a1&&!S){I h bR(1,3);bh(t,M+1,h,1);bh(M+1-h,t-h,h,-1);}Q(t>M+1){I e7=t-1-M;I dl=(x[bL t]]<=M+1)?Y_(g-t+1,36):0;I dV=(v[bL M]]>=t-1)?Y_(M,36):0;Q(dl&&kv fQ(M+1,t-1)<t)dl b1 Q(dV&&km fQ(M+1,t-1)<t)dV b1
Q(!(dl|dV))kz
G_(k,M+1,t){
lc kb;dl=Y_(dl,v[p]-k);dV=Y_(dV,k-x[p]);}G_(f,t,t+dl){I p cf];Q(x[p]>f-e7)K_;B ar=F;G_(m,dq[p],dq[p jB){kY jx d6 jn}Q(ar)K_;aj(M+1,e7,f);}O(I e=M;e>M-dV;--e){lc b3];Q(v[p]<e+e7)K_;B ar=F;jm{kY jx d7 jn}Q(ar)K_;aj(e,M-e+1,t-1);}}E{kV H_(t,t+M-v[bL t]]);I cE=Y_(M-1,t+M-1-x[bL M]]);cE=kv fQ(t,cE)-1;Q(cp>cE||km fQ(cE+1,M)<=M)kz i1 eX jz eX[M jB=g;O(kY M;k>cp;--k){eX[k]=i1(Y_<I>(eX[k jB,k-x[kb]));Q(eX[k]<=cp-t){cp=k kJ}}O(I f=t;f<=cE&&cp<=cE;++f){I p cf];cp=H_(cp,f+M-v[p]);jm{kY jP;
Q(k<=M)cp=H_(cp,k);
}I c2=f-t+1;Q(f>=cp&&c2<=eX[f jB)aj(t,c2,M);}}}Q(S){I dZ=7;kV H_(q+1-dZ,1);O(kG f){kh(e,q,cp){Q(v[b3]]<e+f-q){cp=e+1 kJ}aj(e,q+1-e,f);}}}Q(S>0){b8 bL q],d=bL q jB;D bE=H_(0.,-bH(b,d));D bv=c_(N-bi+(N<0?.5*(ag-N):0.),0.,.004);D fM=(bv-bE-hL ju)*.15;hL ju+=float(fM);ir(b,d,d3);}bi=N;Q(!cz.c2)K_;ez[am jN cz;a2+=cz.d1;aG+=cz.dg;aE+=cz.m;aC+=cz.q;B bz=am<aD&&am-dw<5&&df<0&&N>-.003&&a1&&ag>df-0.00068;Q(!bz){--am kJ}a0(cz,1);I Y kx af=1.;D az=1e30;I h=cz.c2;O(I k:{cz.j?cz.j-1:cz.e-1,cz.j?cz.j-h-1:(h<0?cz.e-h-1:cz.f-h),h<0?cz.f-1:cz.f,h<0?cz.f-h-1:0,cz.j?(cz.j<cz.e?cz.e-h-1:cz.e-1):0}){
Q(k<1||k>=g)kz
D n=ap(kb,bL k jB);Q(n<az){af=az;Y=q;az=n;q=k;}E Q(n<af){af=n;Y=k;}}Q(ao&&jx ao]+1==jx bo]){D d=bn+8e-05;Q(d<az-2e-05){af=az;Y=q;q=jx ao];}E Q(d<af){af=d;Y=jx ao];}}bn=af;ao b1 Q(Y>0&&Y<g&&Y!=q&&af<-0.0002){ao=bL Y];bo=bL Y jB;}}D fO jh L_(c,dw){C A_&p=c+1==dw?aH:ez cj;fO+=p.j?5:p.c2<0&&p.f>p.e-p.c2?4:3;}fO*=.25;B be=dw&&al(df<0?df+eD*(.56)*Y_(5.,fO):df,aV);dw=be?dw-1:0;W_(am>dw){a0(ez[--am],-1);}Q(be){a0(aH,1);ca;}}E Q(aK<115&&g>=6){I dQ=aI();b8 bL dQ],n=bL dQ jB;I dY=0,d8=0,aN kX dG=0,ab=0,aa kx N=js
A_ bq je(I p,I cC,B aX){kV Y_(p,cC),cE=H_(p,cC);I c3=Y_(cE-cp-I(aX?cC>p:cC<p),9);c3=Y_(c3,aX?cp:g+1-cE);M_(A,2,c3){I hf=aX?1-A:0;I e=cp+hf,f=cE+hf;Q(!hz(a,e,f,A))kz Z w,L,J;hD(a,e,f,A,w,L,J);j8;Q(cI>N){N=cI;dY=e;d8=f;aN=A kr;}}};Q(jG)bq(dQ+1,jx ko(0,Y_(6,jG)-1)]],F);Q(dr[n])bq(dQ,jx eF[n][cu.cR(0,Y_(6,dr[n])-1)]],T);Q(aN!=0 k4){f7(a,dY,d8,aN,dG,ab,aa);ca;}}E Q(g>=5){I q=aI();I dZ=(ha>.02||ga>.05)?12:5;kV H_(q+1-dZ,1);I dY=0,d8 kX dG=0,ab=0,aa kx N=js O(kG f){kh(e,q,cp){Q(v[b3]]<e+f-q){
cp=e+1 kJ}Z w,L,J;g2(a,e,q+1-e,f,w,L,J);j8;Q(cI>N){N=cI;dY=e;d8=f kr;}}}Q(dY k4){fI(a,dY,q+1-dY,d8,dG,ab,aa);ca;}}}}V fW(s&a,I P){C I N[]={2,7,3,5,6,2,7,8,4,5,0,1};B S=(!dX&&D(a.r)*cZ<.4);O(I q b1 q<P b2;++q){I M=N[(i_++)%12];Q(S&&M==5)M=7;fS(a,M,F);}}V fV(s&a,I P,I S){Q(g<4)R;C I N[]={3,4,0,1,3,2,4,0};O(I q b1 q<P b2;++q){k7 N[q&7]:(q%3);eV(a,1,g,c0,fK,F);}Q(g>28){C I U[]={46,78,128,56};O(I n b1 n<S b2;++n){I M=Y_(g,U[n&3]);I A bR(1,g-M+1);k7 N[(n+1)&7]:(n%3);eV(a,A,A+M-1,c0,fK,F);
}}}n_ V iW(s&a,I X){Q(g<=5)R;lh Z P=cF+kl(1,cF/200);I M=H_(8,g/4);I e5 b1 O(I eM b1 eM<X*30&&e5<X;++eM){I e bR(2,g-2);L_(dk,2){I N bR(2,g-2);Q(cY(cO,bL N jW,bL N])<cY(cO,b3 jW,b3]))e=N;}I U=Y_(6,g-e);I W=eM&3;Q(W==0){I A=1;W_(A<U&&x[b3+A]]<v[b3+A]]&&cY(cO,b3 kk,b3+A])>=gd(b3 kk,.25)){++A;}I S=b3 jW;Q(cX[S]>0){kZ dA[S][cu.cR(0,Y_(6,cX[S])-1)]k_(t>=e+A&&t<=e+M&&t+A-1 jq cY(cO,ke,d)<gd(ke,.45)&&hz(a,e,t,A)){Z w,L,J;hD(a,e,t,A,w,L,J);Q(lp<=P&&J<=25000){f7(a,e,t,A,w,L,J);++e5;kz}}}
}Q(W<=2){I A bR(1,U);Q(e+2*A<=g){I f bR(e+A,Y_(g-A+1,e+M));Q(hz(a,e,f,A)){Z w,L,J;hD(a,e,f,A,w,L,J);Q(lp<=P){f7(a,e,f,A,w,L,J);++e5;kz}}}}I f bR(H_(1,e-M),Y_(g,e+M));Q(a_(e-f)>=2){I fB=Y_(e,f),fC=H_(e,f);Q(gY(a,fB,fC)){Z w,L,J;g1(a,fB,fC,w,L,J);Q(lp<=P){gU(a,fB,fC,w,L,J);++e5;}}}}}n_ V hY(s&dB,I,B){lC R;fV(dB,kc?3:5,kc?8:16);fW(dB,kc?28:16);Q(bM<c4)fV(dB,kc?2:4,2);Q(bM<c4)fW(dB,kc?12:8);Q(dB.z)dP(dB);Q(ji&&dB.z b2){s ds;Q(hg(ct,dB,ds,F))dB=ds;
Q(hg(ct,dB,ds,T))dB=ds;
}Q(du jU>=2&&dB.z b2){O(uz eQ b1 eQ<du jU b2;++eQ){s ds;Q(hg(dB,du[eQ],ds,(eQ&1)!=0))dB=ds;}}Q(dB.z)dP(dB);}I_ I jc(b6 u,I k)C{R u.i[k];}n_ B i8()C{I gn[11]{},M[11]{},i[11]{},dz[11 j1 jO gn[fe[m]]|=1<<fd[m];bX M_(l,g7 cj,hk cj)M kD|=1<<c;D ei=-1e100;A_ f2 je(A_&&N,I j,I fl,Z dj,Z r,Z eS,Z gv)->V{Q(r>cF)R;Q(j>g){D K=da(eS,gv,r);Q(K>ei){ei=K;bX dz bW i cj;}R;}I c9=i[j jW;O(I cx=M[j]&~fl;cx;cx&=cx-1){lc z_(cx);Q(gn[p]&~fl)kz i[j]=p;N(N,j+1,fl|(1<<p),dj+cw[p],r+dj*cs[p],eS+cy(c9,p),gv+cA(c9,p));
}};f2(f2,1,0,0,fF,0,0);Q(!dz[1])bT bX printf("%d%c",dz cj,c==g?'\n':' ');k0}n_ V iH(s&aa)C{I P[o],N jz bN{P bP=g7 bP;N bP=hk bP;}L_(c,fk){I dV=fj cj,dl=fj[fk-c jW;jO{b8 fd[m],d=fe[m];Q(b==dV)P co=H_(P co,P bP+1);Q(d==dl)N bP=Y_(N bP,N co-1);}}L_(d5,4){B M=d5&1,Y=d5>=2;I ej bO,U[o],dI[o],W bO;jO++ej[M?fd[m]:fe[m]];bN{U bP=M?g+1-N bP:P bP;lj=M?g+1-P bP:N bP;Q(U bP>lj||U bP<1||lj>g)R;++W[lj];}s S;bX{I X=g;Q(!Y){I count kQ(l,c,g){count+=W kD;Q(count==l-c+1){X=l kJ}}}I p b1 bN Q(!ej bP&&U bP<=c&&c<=lj&&lj<=X){
Q(!p){
p=b;kz}Z fM=jQ*cs[p]-cw[p]*ce;Q(M)fM=-fM;Q((Y&&lj!=dI[p])?lj<dI[p]:fM<0||(fM jM lj<dI[p]))p=b;}Q(!p)K_;S.i[M?g+1-c:c]=i1(p);--W[dI[p]];ej[p]=-1;jO{b8 fd[m],d=fe[m];Q(M?p==d:p==b)--ej[M?b:d];}Q(c==g){dS(S);Q(S.z){aa=S;R;}}}}}n_ B i7(){C D al=bM+.215;I aa bO;bN{++aa[jv];--aa[jf jB;}bX Q((aa cj+=aa[c jW)>64)bT using P=__int128_t;U_ ag{u6 cx;I gs,ew;};U_ an{P ei;I ao,c9;};X_ I af=1<<18;X_ I ae=110000,aj=940000,ak=8350000;v_<ag>fD,dH;v_<an>dM,ee;v_<I>X(af);v_<u3>N;fD jr(ae);dH jr(ae);
Z em=65000LL*(g-1);v_<P>am((g+1)*(g+1));Z ey=0,S=100000LL*(g-1);I ad=1,ac=1;M_(dK,0,9){Z fL=eN+em;Q(!fL||bM>1.95)bT Q(dK==1){dM jr(ac);ee jr(ac);N jr(ad);}Q(dK){bN jp am[b*(g+1)+d]=P(cF)*(500000LL*cy(d,b)-fL*cA(d,b));}fD cn dM cn N cn fD.pb({0,0,0});dM.pb({0,-1,0});N.pb(0);I ab[64 j1 u6 U kQ(H,1,g){Q(bM>(dK?2.25:al))bT I ah b1 u6 ai=0,dI=0,gn[64 j1 bN{Q(jv!=H)kz Q(!~U)bT I f=Z_(~U);ab[f]=b;ai|=jE f;U|=jE f;}O(u6 G=U;G;G&=G-1){I f=Z_(G),b=ab[f];Q(jf==H)dI|=jE f;O(u6 dh=U;dh;dh&=dh-1){
I K=Z_(dh);Q(eO bP.cM(ab[K]))gn[f]|=jE K;}}U&=~dI;dH cn ee cn I W=(dK*o+H)*af;I hf=I(N jU-dM jU);O(C A_&eI:fD){u6 cx=eI.cx|ai;u6 Y=cx&dI;Q(Y&(Y-1))kz O(u6 G=Y?Y:cx;G;G&=G-1){I f=Z_(G);Q(cx&gn[f])kz b8 ab[f];u6 eC=cx^(jE f);I dh=I((eC*11400714819323198485ULL)>>46);W_(X[dh]>=W&&dH[X[dh]-W].cx!=eC)dh=(dh+1)&(af-1);Q(X[dh]<W){Q(I(dH jU)>=ae)bT X[dh]=W+I(dH jU);dH.pb({eC,eI.gs+e1 bP,-1});}Q(!dK){Q(++ah>aj||++ad>ak)bT Q(!(ad&65535)&&bM>al)bT kz}P df b1 I dT=-1;O(I h=eI.ew;h>=0;h=dM[h].ao){
kZ dM[h].c9;P K=dM[h].ei+am[b*(g+1)+d];Q(dT<0||K>df){df=K;dT=h;}}Q(I(ee jU)>=aj||I(N jU)>=ak)bT df-=P(fL)*500000*eI.gs*ce;ag&f6=dH[X[dh]-W];ee.pb({df,f6.ew,b});f6.ew=I(ee jU)-1;N.pb((u3(hf+dT)<<9)|u3(b));}}Q(dH cg)bT fD.w_(dH);Q(dK)dM.w_(ee);E ac=H_(ac,ah);}Q(!dK)kz I eY b1 G_(h,1,I(dM jU))Q(dM[h].ei>dM[eY].ei)eY=h;s M;I j=I(N jU-dM jU)+eY;O(I H=g;H;--H){M.i[H]=i1(N[j]&511);j=I(N[j]>>9);}dS(M);Q(!M.z)bT et(M);Q(M.cr==em){ct=M;k0}Q(M.cr>em){ey=em+1;S=Y_(S,M.cr);}E{S=em-1;ey=H_(ey,M.cr);
}Q(ey>S)K_;em=M.cr<ey||M.cr>S?(ey+S)/2:M.cr;}bT}n_ V i5(){iN();iZ();Q(g==1){printf("1\n");R;}Q(g<=10&&i8())R;ja();Q(hb==g){s ah;bX ah.i[x cj]=i1(c);b9{Q(h>1)putchar(' ');printf("%d",ah kA);}putchar('\n');R;}Q(hy<=54.&&bM<1.95&&i7()){bX printf("%d%c",ct.i cj,c==g?'\n':' ');R;}iG();A_ cT=iF();Q(cT cg){s a;b9 ch=i1(fj[kE);dS(a);cT kR;}Q(!ji){jy;O(ki++c){D as=Y_(c4-.15,bM+1.8);is(cT cj,as);Q(cT cj.z)dP(cT cj);}}b6 am=ji?ct:cT[0];gu(am.cr,&am);Q(g<=c0&&ji){s ae=ct;eV(ae,1,g,g,0,F);
D aq=ia(ct);gx(ae,Y_(1.8,c4),aq*1.4,aq*.02,T);Q(ji){s dB=ct;eV(dB,1,g,g,0,F);}}E{t_(cT j_,cT.end(),[&](b6 e,b6 f){Q(e.z!=f.z)R e.z>f.z;Q(!e.z)R e.r<f.r;R da(e.cr,e.cS,e.r)>da(f.cr,f.cS,f.r);});B aa=(kc&&ha<.02&&(dX||D(ji?ct.r:hd)*cZ>=.45));v_<s>P;uz aw=aa?2:3;I aD=H_(1,I((g-1)*.86));O(C A_&c6:cT){B af=F;O(C A_&u:P){Q(hF(c6,u)>=aD){af=T kJ}}Q(!af)P.pb(c6);Q(P jU>=aw)K_;}Q(P cg)P.pb(cT[0]);O(A_&u:P){Q(u.z){fV(u,4,2);fW(u,8);dP(u);}}D S=ia(ji?ct:P[0]);D ag=.13;D now=bM;Q(now<ag&&P jU>1){
D az=(ag-now)/D(P jU);O(uz Y b1 Y<P jU;++Y){A_&u=P[Y];B ac=(Y jM g6(u));D aF=ac?Y_(S*.88,gl*.95):(S*(aa?.9:1.));D aG=ac?Y_(S*.28,gl*.3):(S*(aa?.32:.34));gx(u,bM+az,aF,aG,T);Q(!u.z&&u kn){eV(u,1,g,c0,1,T);fS(u,2,T);}Q(u.z){fV(u,3,6);fW(u,8);dP(u);}}Q(du jU>=2&&ji){s cQ=ct;O(uz eQ b1 eQ<du jU;++eQ){s ai;Q(hg(cQ,du[eQ],ai,(eQ&1)!=0))cQ=ai;}}}s M=ji?ct:P[0];gu(M.cr,&M);D ap ls;D aj=4.36;D ao=4.6;Q(bM<aj){gx(M,aj,ap*.58,ap*.16,T);Q(ji)M=ct;fV(M,4,12);fW(M,12);Q(M.z)dP(M);gu(M.cr,&M);
}Q(bM<ao){Q(ji&&da(ct.cr,ct.cS,ct.r)>da(M.cr,M.cS,M.r)j4){M=ct;}D aE ls;D an=hm>0.?hm:aE*.16;gx(M,ao,an,an*.18,T);Q(!M.z&&ji)M=ct;Q(M.z)dP(M);}hl=F;Q(ji b2){iI();s at=ct;hY(at,0,T);Q(ji&&bM+.045<c4)gu(ct.cr,&ct);}I W=1;I ab b1 I ak=H_(3,g/55);I au=H_(7,g/22);I av=H_(8,g/14+3);I X=ak;W_(ji b2-.018){D aA=gV;s U=(W%3 jM du jU>=2)?du[cu.cR(0,I(du jU)-1)]:ct;iW(U,X);D ar=Y_(c4,bM+(kc?.22:.15));gx(U,ar,S*(kc?.42:.28),S*.015,T);Q(!U.z&&U kn b2){C I aB[]={5,7,2,0,7,5};eV(U,1,g,c0,W%3,T);
Q(U kn)fS(U,aB[W%6],T);
}lC K_;Q(eG(U)){hY(U,W,(W&1)==1);}++W;Q(gV>aA j4){X=ak;ab b1 s aC=ct;hY(aC,W++,F);}E{++ab;B ad=(kc&&ab>=2&&!g6(ct)&&D(ct.r)*cZ>=.48);X=Y_(ad?av:au,X+(ad?2:1));}}}s N=ji?ct:g9;dS(N);Q(!N.z&&g9.z){N=g9;dS(N);}Q(!N.z&&!cT cg)N=cT[0];Q(!N.z)iH(N);{B fY bO;I al jz I ay b1 b9{kZ N kA;Q(d jH d jq!fY co)fY co=T;E N kA b1}jp Q(!fY co)al[ay jN d;O(I h=1,ax b1 h<=g;++h){Q(N kA==0)N kA=i1(al[ax++]);}}b9{Q(h>1)putchar(' ');printf("%d",N kA);}putchar('\n');fflush(stdout);}};}
int main(){static iA i9;i9.i5();return 0;}
