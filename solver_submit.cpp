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
#define bP a.h[
#define bQ cK.cJ()
#define bR [o]{}
#define bS M_(b,1,i)
#define bT ];Q(cU[b].cM(d)||g+1>v[b]||g<y[d])N_;Z w=ct[d]*cr[b]-ct
#define bU =cs.cS
#define bV =(n<<6)+Z_(cD);
#define bW [c]=
#define bX =0;
#define bY chrono::steady_clock::
#define bZ R F;
#define b0 .size
#define b1 M_(c,1,i)
#define b2 =(cy(cI,d)+cy(d,b)+cy(b,cz))-(cy(cI,b)+cy(b,d)+cy(d,cz))
#define b3 dR=dC(a.cv);Q(a.A)et(a)
#define b4 &&y[bP cq+1]]<v[bP cq+1]]&&c1(cP,bP cq],bP cq+1])>=fW
#define b5 [b]
#define b6 cs.dm()&
#define b7 =bP f
#define b8 ].n[n];W_(cD)
#define b9 ]*cr[
#define b_ &&bQ<c7
#define ca bP g]
#define cb C u&
#define cc M_(g,1,i)
#define cd =(cA(cI,d)+cA(d,b)+cA(b,cz))-(cA(cI,b)+cA(b,d)+cA(d,cz))
#define ce i1(db);H=e8(db);Q(dO)*dO=fs(db)
#define cf a.L[
#define cg cD=cU b5.n[n];W_(cD)
#define ch ct b5*cr[d]
#define ci =bP e
#define cj cs.d3()
#define ck cr b5
#define cl G_(m,c3[p],c3[p+1])
#define cm [c].second
#define cn .cV[
#define co a.cv+=H;a.cX+=G;a.A=(a.s<=cF)
#define iA M_(cC,cw,i){fe+=e3[cC];Q(fe>cC-cw+1)bZ Q(fe==cC-cw+1){fV=cC;K_;}}
#define iB [(b<<9)|d]
#define iC .empty()
#define iD =aU(aI+H,aG+G,aE+w)+(a3+ad)*aX-(ab(c9)-ab(bf))
#define iE .cW[
#define iF =[&]
#define iG I b=
#define iH alignas(64)
#define iI [c]
#define iJ a cn
#define iK =0.;
#define iL =dg(a.cv,a.cX,a.s);
#define iM 1./H_(1000.,D(eH)+65000.*(i-1))
#define iN cH.ei()
#define iO [o];
#define iP a iE
#define iQ [d]
#define iR M_(k,P[e],du[e])
#define iS S;Q(cG<-1e-9)M.pb(-cG)
#define iT cf d5[m]]
#define iU v b5
#define iV cu.A
#define iW <=i&&
#define iX U=bP q+1];B P=(cY[W]>0)&&(dp[U]==0||(b6 1));Q(!P&&dp[U]==0)
#define iY t_(cR.begin(),cR.end(),[](cb f,cb e){R f.s<e.s;})
#define iZ cD&=cD-1;
#define i0 =dC(a.cv)
#define i2 -1e30;
#define i4 *Q_(I)
#define i5 S_ X_ I
#define i6 D cG=aj(H,G,w)
#define i7 .115*(fg b5+fb iQ)-.75*(gW b5+gV iQ)
#define i8 ct iQ
#define i9 cY b5
#define i_ >=1&&
#define ja bU(1,i-1);
#define jb [c+1]
#define jc ];D S iK Q(f iW cC iW cU[cC].cM(f))S+=
#define jd y b5
#define je .begin()
#define jf L_(m,eG)
#define jg cf d4[m]]
#define jh ct b5
#define ji ==0&&
#define jj a.L b5
#define jk I_ V
#define jl bW d1 iI>0?c_(ad/d1 iI,1./c5,c5)
#define jm I d ci];J=H_(J,q+1+y iQ-e);G_(l,cT iQ,cT[d+1])
#define jn uz c bX c<Y_<uz>(3,cR b0())&&!iV;++c
#define jo +z-1
#define jp M_(d,1,i)
#define jq Q(a.s<=cF)
#define jr ah[k]=T;aa[S++]=k
#define js bP j
#define jt cr iQ
#define ju I g ja iG ca
#define jv ;K_;
#define jw +1e-13
#define jx cU b5.
#define jy Q(c9>cF)cG=Y_(-1e-12,cG+(1.-.15)*ab(c9));D eo
#define jz +1];
#define jA bP k]
#define jB a.d7.
#define jC b0()
#define jD i>=300
#define jE L_(n,8)
#define jF H_<Z>
#define jG ]{};
#define jH dw b5[cs.cS
#define jI cU iQ.cM(b)
#define jJ iF(I b,I d)
#define jK ];Q(dN==0)K_;I aG bU(0,Y_(3,dN-1));B an=
#define jL d=bP g+1 bT b5*jt;
#define jM a.d8.
#define jN .s>cF
#define jO jz m<c5;++m
#define jP ;Z H b2;Z G cd;
#define jQ e0=d0?0.:cP;D e1=d0?0.:2e-6
#define jR cb a
#define jS cf d]
#define jT .h[g]
#define jU bP cq]
#define jV q=eR()
#define jW ;Q(x.K>=3||(x.K>0&&j<x.eL[x.K-1]+3))R x;
#define jX I e=q+1;e<=Y_(i,q+dM)&&J<=q;++
#define jY D cG=dg(a.cv+H,a.cX+G,a.s+w)
#define jZ bX D
#define j0 ++]=
#define j1 =P?cY[W]:dp[U]
#define j2 ;dz=w;aa=H;Y=G
#define j3 i1 gi iO L_(j,z)gi[j]b7+j
#define j4 I fr=c<<9;M_(l,1,i)e6[fr|
#define j5 c1(cP,b,d)
#define j6 clear()
#define j7 =(c<K)?
#define j8 I d bV Q(d i_ d<=i)
#define j9 -1]
#define j_ r>M&&y[bP r]]>M+1&&v[bP M]]<r
#define ka a.s+=e4;co;
#define kb q!=0&&(unsigned char)(q)<=
#define kc O(I cw bX cw<6&&S<W;++cw)
#define kd M_(c,0,cN)
#define ke I k=
#define kf N_;
#define kg [l]
#define kh I d2 bR;B eC bR;I e3 bR;
#define ki ax=ao;m_(ay,X,df i4);dX=
#define kj .pb(a);Q(a.A)dF(a)
#define kk G_(m,c3[dd],c3[dd+1])--d2[d5[m]
#define kl bP r j9
#define km g j9
#define kn O(I g=1;g<=i;)
#define ko L_(c,df)
#define kp I cp=
#define kq H_(jd,y iQ-1)
#define kr dA=dg(c8.cv,c8.cX,c8.s)
#define ks bX Z
#define kt -e1*cA
#define ku ||e>v[bP f]]||f<y[bP e
#define kv ke cf d4 kg];Q(k<=q)J=H_(J,k+1);
#define kw &&al(N,a.s+dz)
#define kx I fd bX fd<2&&dd==-1;++fd
#define ky I ft=(cY[1]>0||cY[i]>0)?
#define kz I c bX c<
#define kA -dI[f*da+
#define kB G_(g,1,i)
#define kC L_(l,x.K)
#define kD [cZ]
#define kE R T;
#define kF =c6?
#define kG =T jv
#define kH Q(i9==0)kf I d=jH(0,Y_(5,i9)-1)
#define kI gt=dB(a,f,f jo);Z fO=dy
#define kJ dQ=cG;ds=S+1;aW=c9;aJ=
#define kK -dI[q*da+
#define kL ;I r=jS;Q
#define kM dE*.5
#define kN dh*j.
#define kO a.s+w
#define kP .eD-dl*D(fI);Q(M.fc>0)cH+=c6?c1
#define kQ cq<i&&(cq-g+1)<
#define kR Q((b6 7)==0)
#define kS Y_(iU,v iQ-1)
#define kT ;Q(q iW e iW cU[e].cM(q))S+=
#define kU =gL(M)?Y_(S,f3*1.15):S
#define kV c9=kO;Q(c9>bg||(!aM&&c9>aq))
#define kW Q(hG(q.dS,q.af,q.gB,q.aj,a))
#define kX Q(v[bP f]]<f+e-q){J=f+1 jv}
#define kY D W=dE;u1 ai bX Q(an>kM)
#define kZ D cG iD;Q(cG>dQ&&c9<=aq)
#define k0 Q(w<=0||cj<e_(-D(w)/ej))
#define k1 Q(M[q]==ad)kf I cC=cz[q
#define k2 Q(M[f]!=ad)kf I e=cz[f
#define k3 Q(bQ>=c7)
namespace{using namespace std;using I=int;using D=double;using Z=int64_t;using i3=int32_t;using i1=int16_t;using u6=uint64_t;using u3=uint32_t;using u1=uint8_t;using uz=size_t;
X_ I o=512;X_ D c7=4.68;U_ hz{bY time_point fK;D hH;S_ D hI(){timespec M{};Q(clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&M)==0)R D(M.tv_sec)+D(M.tv_nsec)*1e-9;R chrono::duration<D>(bY now().time_since_epoch()).count();}hz():fK(bY now()),hH(hI()){}I_ D cJ()C{D M=hI()-hH;D N=chrono::duration<D>(bY now()-fK).count();R H_(M,N*.6);}};U_ hA{u6 t;explicit hA(u6 hV=0x9e3779b97f4a7c15ULL):t(hV?hV:1ULL){}I_ u6 hP(){u6 p=t;p^=p<<13;p^=p>>7;p^=p<<17;t=p;R p;}I_ u3 dm(){R u3(hP()>>32);}I_ I cS(I J,I cE){
R(cE<=J)?J:(J+I((u6(dm())*u3(cE-J+1))>>32));}I_ D d3(){R D(hP()>>11)*(1./9007199254740992.);}};U_ iH fl{u6 n[8 jG jk j6{s_(n,0,Q_(n));}jk hF(I J,I cE){I f=J>>6,e=cE>>6;u6 N=(1ULL<<(J&63))-1,M=(~0ULL)<<(cE&63);Q(f==e)n[f]&=N|M;E{n[f]&=N;G_(c,f+1,e)n bW 0;n[e]&=M;}}jk ed(I cQ){n[cQ>>6]|=(1ULL<<(cQ&63));}jk eK(I cQ,B g1){u6 K=1ULL<<(cQ&63);Q(g1)n[cQ>>6]|=K;E n[cQ>>6]&=~K;}I_ B cM(I cQ)C{R(n[cQ>>6]>>(cQ&63))&1ULL;}jk operator|=(C fl&fA){L_(c,8)n iI|=fA.n iI;}I_ B hN(C fl&fA)C{u6 eI bX
L_(c,8)eI|=(n iI&fA.n iI);
R eI!=0;}I_ I count()C{I q bX L_(c,8)q+=P_(n iI);R q;}I_ I fz(I J,I cE)C{Q(J>cE)R cE+1;I M=J>>6;u6 K=n[M]&(~0ULL<<(J&63));W_(!K){Q(++M>=8||(M<<6)>cE)R cE+1;K=n[M];}ke(M<<6)+Z_(K);R(k<=cE)?k:(cE+1);}};I_ Z gZ(Z f,Z e){X_ Z hv=(1LL<<61);R f>=hv-e?hv:f+e;}U_ hZ{S_ X_ uz hu=1<<16;char ek[hu];uz cQ=0,c2 bX I_ char eR(){Q(cQ>=c2){c2=fread(ek,1,hu,stdin);cQ bX Q(c2==0)R 0;}R ek[cQ++];}I_ Z ei(){char jV;W_(kb' ')jV;Z d bX W_(q>='0'&&q<='9'){d=d*10+(q-'0');jV;}R d;}I_ i3 ho(){char jV;W_(kb' ')jV;
i3 P bX W_(q>='0'&&q<='9'){P=P*10+(q-'0');jV;}i3 N=0,M bX Q(q=='.'){jV;W_(q>='0'&&q<='9'){Q(M<3){N=N*10+(q-'0');++M;}jV;}}W_(M<3){N*=10;++M;}R P*1000+N;}};U_ h2{i5 gq=520;i5 gp=140000;I e9[gq],eg[gq],hR[gq],cq[gq];I dD[gp],cz[gp];D dM[gp];I en=0,cN bX V ic(I ez){cN=ez;en bX s_(e9,-1,cN i4);}jk g7(I b,I d,D q){Q(en+2>=gp)R;dD[en]=d;dM[en]=q;cz[en]=e9 b5;e9 b5=en++;dD[en]=b;dM[en]iK cz[en]=e9 iQ;e9 iQ=en++;}B hD(I t,I j){s_(eg,-1,cN i4);I N=0,M bX eg[t]bX cq[M j0 t;W_(N<M){iG cq[N++];
O(I m=e9 b5;m!=-1;m=cz[m]){
Q(dM[m]>1e-9&&eg[dD[m]]==-1){
eg[dD[m]]=eg b5+1;cq[M j0 dD[m];}}}R eg[j]!=-1;}D hJ(I b,I j,D f9){Q(f9<=1e-9||b==j)R f9;O(I&m=hR b5;m!=-1;m=cz[m]){I d=dD[m];Q(dM[m]<=1e-9||eg iQ!=eg b5+1)kf D dj=hJ(d,j,Y_(f9,dM[m]));Q(dj<=1e-9)kf dM[m]-=dj;dM[m^1]+=dj;R dj;}R 0.;}D ii(I t,I j){D gI iK W_(hD(t,j)){m_(hR,e9,cN i4);W_(D f9=hJ(t,j,1e30))gI+=f9;}R gI;}};U_ h1{hz cK;hA cs{202612182291ULL};I i=0,eG ks go=0,cF ks fm=0,gn=0,g4 ks eH jZ hy=0.,g6=0.,c4 iK i3 hx bR;Z ct bR,cr bR,hm bR;iH i3 fo bR,fC bR;I gM bR,gX bR;I y bR
,v bR;I eS[5005]{},eT[5005 jG iH u6 e6[o*o jG fl cU[o],eJ[o],gC iO I g8 bR,hB bR;D hC iK i1 d4[o*o]{},d5[o*o jG i3 cT[o+1]{},c3[o+1 jG I eX bR,eY=0,iy bR;D eW bR,fN bR;I gl bR;Z g3 bR,gm bR,ht bR;iH D g2[o*o jG I hq bR;B hM=F;h2 e5;B dK=F;B ih=F;I gQ jZ gP iK D fT iK i5 da=505;D dI[da*da jG D f1[da]{},f2[da jG I eP[da]{},hi[da jG I fj bR,hn bR;B fw=F;D f0 iK Z gN ks gS jZ f3=0.00035;i5 fn=18;I dw[o][fn]{},cY bR;I el[o][fn]{},dp bR;D gV bR,gW bR;U_ h3{I b,d;D fx;};h3 hl[2*o*fn jG
D hr bR;D fb bR;D gc bR,fg bR;pair<D,I>eO[o]iO D gR[65536 jG u3 ig bX u3 iw bX i5 h0=504;i5 gr=504*504;D d6[2][gr];u1 gh[2][gr];I dY bR,ea bR;U_ gu{i1 c,l;i1 fc;i3 in;Z gF;D eD;};v_<gu>eU iO u3 gU[gr jG i3 hk[2][gr jG u3 f8=1;i5 cZ=13;D eN[1<<cZ]kD;Z fX[1<<cZ]kD;u1 hg[1<<cZ]kD;Z gK[1<<cZ];I gJ[1<<cZ];U_ u{i1 h bR;i1 L bR;iH i3 cV bR;iH i3 cW bR;fl d7,d8;Z s ks cv ks cX bX B A=F;};u cu;u gO;D gA=-1e100;i5 hw=6;v_<u>dr;S_ I_ i3 e8(u6 eF){R i3(((eF+32768)>>16)<<12)>>12;}S_ I_ I fs(u6 eF){
R int8_t((eF+(1ULL<<35)+32768)>>36);}jk ir(I b,I d,I cp){A_&eF=e6 iB;eF=(eF&~(255ULL<<36))|(u6(cp)<<36);}I_ u6 cx(I b,I d)C{R e6 iB;}I_ i3 cy(I b,I d)C{R i3((cx(b,d)>>16)&131071);}I_ i3 cA(I b,I d)C{R i3(cx(b,d)&65535);}I_ D c1(D gv,I b,I d)C{R gv*cy(b,d)-2e-6*cA(b,d);}I_ D dC(Z cv)C{Q(g6<=0.)R 0.;Z M=eH+cv;R(M>0)?(1./D(M)):1.;}I_ D dg(Z cv,Z cX,Z s)C{D N iK Q(g6>0.){Z M=eH+cv;Q(M<=0)R-1e90-D(s)*c4;N=l_(D(M));}R N-D(s)*c4-2e-6*D(cX);}I_ Z dy(jR,I fZ,I ec)C{R(fZ>ec)?0:Z(iJ ec]-iJ fZ j9);
}I_ Z dB(jR,I fZ,I ec)C{R(fZ>ec)?0:Z(iP ec]-iP fZ j9);}V id(){L_(c,65536){D b=(D(c)+.5)/65536.;gR bW l_(b);}O(I c=65535;c>0;--c){I l bU(0,c);w_(gR iI,gR kg);}}n_ V ip(){hZ cH;i=I(iN);go=iN;cF=iN;fm bX eH bX b1{hx bW cH.ho();ct bW iN;cr bW iN;hm bW iN;fo bW i3(ct iI);fC bW i3(cr iI);eH+=hx iI;fm+=go*cr iI+ct iI*hm iI;fN bW D(ct iI)/D(cr iI);}gn=cF-fm;hy=D(eH)*.001;g6=hy+100.*(i-1);c4=1./D(cF);b1{j4 l]=u6(cH.ho())<<16;}b1{j4 l]|=cH.ho();}eG=I(iN);jf{iG I(iN);I d=I(iN);eS[m]=b;eT[m]=d;
jx ed(d);}b1{gM bW y bW I(iN);gX bW v bW I(iN);}}n_ V hp(){I N bR;bS{jE{u6 cg{j8++N iQ;iZ}}}eY bX b1{Q(N iI==0)eX[eY j0 c;}L_(M,eY){iG eX[M];iy b5=M;jE{u6 cg{I d bV Q(d i_ d iW--N iQ==0)eX[eY j0 d;iZ}}}D_(cQ,eY-1,0){iG eX[cQ];jE{u6 cg{j8 cU b5|=cU iQ;iZ}}}b1 eJ iI.j6;bS{jE{u6 cg{j8 eJ iQ.ed(b);iZ}}}}I_ Z hQ(I b,I d)C{Q(jx cM(d))R ch;Q(jI)R i8*ck;Z f=ch,e=i8*ck;R(f<e)?f:e;}I_ Z dZ(I b,I d)C{R ch-hQ(b,d);}n_ B hW(){B eu=F;I c0 iO bS{s_(c0,0,(i+2)i4);jE{u6 cD=eJ b5.n[n];W_(cD){I f bV
Q(f i_ f<=i)++c0[y[f]];
iZ}}I W=0,M=jd;D_(P,i,1){W+=c0[P];Q(W>0&&P+W>M)M=P+W;}Q(M>jd&&M<=iU){jd=M;eu=T;}s_(c0,0,(i+2)i4);jE{u6 cg{I cC bV Q(cC i_ cC<=i)++c0[v[cC]];iZ}}I U=0,N=iU;M_(S,1,i){U+=c0[S];Q(U>0&&S-U<N)N=S-U;}Q(N<iU&&N>=jd){iU=N;eu=T;}}R eu;}n_ V ix(){hp();I N[o],ab iO L_(d_,12){Q(d_>0&&bQ>.22)K_;B eu=hW();M_(f,1,i){s_(N+f,-1,(i-f+1)i4);b1{Q(y iI>=f){ab bW N[v iI];N[v iI]=c;}}I X bX fl aj;M_(e,f,i){O(iG N[e];b!=-1;b=ab b5){++X;aj.ed(b);}Q(X==e-f+1&&X<i){M_(l,1,i){Q(aj.cM(l))kf Q(y kg>=f&&y kg<=e&&e+1<=v kg){
y kg=e+1;eu=T;}Q(v kg<=e&&v kg>=f&&f-1>=y kg){v kg=f-1;eu=T;}}}}}B ah=F;bS{I aq=iU;jp{Q(b!=d&&aq<=y iQ&&!jx cM(d)&&!jI){jx ed(d);ah=T;}}}Q(ah){hp();eu=T;}Z P bX bS{M_(d,b+1,i)P=gZ(P,hQ(b,d));}g4=P;Z eE=gn-P;Q(eE>=0){B U=F;bS{M_(d,b+1,i){Q(jx cM(d)||jI)kf Z am=ch;Z an=i8*ck;Q(am-an>eE){cU iQ.ed(b);U=T;}E Q(an-am>eE){jx ed(d);U=T;}}}Q(U){hp();eu=T;}}I ag bX b1{Q(y iI==v iI)++ag;}Q(ag==i||!eu)K_;}hW();Z M=gn-g4;B W=(M>=0&&M<jF(1,g4/3));I Y bX c3[1]bX bS{gC b5.j6;g8 b5 bX hB b5 bX
}i1 ak bR;bS{Q(W&&(b&7)ji bQ>.24)W=F;c3 b5=Y;jp{Q(b==d)kf B ai=jx hN(eJ iQ);Q(jx cM(d)&&!ai){d5[Y j0 i1(d);++ak iQ;}I eq=kq;I ep=kS;Q(!jI&&!ai&&eq<=ep){B eA=T;Q(W){Z S=dZ(b,d);Q(S>M){eA=F;}E{M_(n,1,i){Q(n==b||n==d)kf B ac=!jx cM(n)&&!cU iQ.cM(n)&&(y[n]<=ep-1);B ad=!eJ b5.cM(n)&&!eJ iQ.cM(n)&&(v[n]>=eq+2);Q(!ac&&!ad){eA=F jv}X_ Z aa=(1LL<<61);Z ao=ac?gZ(dZ(n,b),dZ(n,d)):aa;Z ap=ad?gZ(dZ(b,n),dZ(d,n)):aa;S=gZ(S,Y_(ao,ap));Q(S>M){eA=F jv}}}}Q(eA){gC b5.ed(d);++g8 b5;++hB iQ;}}}}c3[i+1]=Y;
cT[1]bX jp cT[d+1]=cT iQ+ak iQ;i3 af iO m_(af,cT,(i+1)*Q_(i3));bS{G_(m,c3 b5,c3[b+1]){I d=d5[m];d4[af iQ j0 i1(b);}}gQ ks ae ks al bX b1{Q(y iI==v iI)++gQ;ae+=cU iI.count();al+=g8 iI;}gP=D(gQ)/H_(1,i);fT=(i>1)?(2.*D(ae)/(D(i)*(i-1))):1.;hC=D(al)/H_(1,i);ih=(fT<.48&&gP<.06);ie();}I_ Z hL(Z N,Z P)C{I J=1,cE=i,M bX W_(J<=cE){I fy=(J+cE)>>1;I n=gl[fy];Q(ct[n]*P<=N*cr[n]){M=fy;J=fy+1;}E{cE=fy-1;}}R P*g3[M]+N*(gm[i]-gm[M]);}n_ V ie(){b1 gl bW c;t_(gl+1,gl+i+1,[&](I f,I e){Z M=ct[f b9 e],N=ct[e b9 f];R(M!=N)?(M<N):(f<e);});
g3[0]bX gm[0]bX b1{I n=gl iI;g3 bW g3[c j9+ct[n];gm bW gm[c j9+cr[n];}bS{ht b5=hL(jh,ck);}bS{g2[(b<<9)|b]iK M_(d,b+1,i){Z cC=hL(jh+i8,ck+jt)-ht b5-ht iQ;D g1=(cC>0)?(D(cC)*c4):0.;g2 iB=g1;g2[(d<<9)|b]=g1;}}}I_ D ib(I b,I d)C{R g2 iB;}I_ Z hO(jR,I b,I d)C{I eq=H_(1,kq);I ep=Y_(i-1,kS);Q(eq>ep)R(1LL<<60);I cL=jj,r=jS;I f=(cL<r)?cL:r;I e=(cL<r)?r:cL;Z Y=iP i];Z ac=ck*iJ cL j9+jh*(Y-iP cL])+jt*iJ r j9+i8*(Y-iP r])-((cL<r)?(ch):(i8*ck));Z ad=Y-ck-jt;Z g0=jh+i8,fJ=ck+jt,ae=ch;A_ S iF(I g)->Z{
I ec=g-1;Z W=0,X bX Q(f<=ec){++ec;I aa b7];W-=ct[aa];X-=cr[aa];}Q(e<=ec){++ec;I ab ci];W-=ct[ab];X-=cr[ab];}W+=iJ ec];X+=iP ec];R(fJ*W+ae+g0*(ad-X))-ac;};I M=c_((cL<r)?cL:(cL-1),eq,ep);I N=c_((cL<r)?(r-1):r,eq,ep);I P=(M+N)>>1;I U=(fJ>0)?c_(I((ck*M+jt*N)/fJ),eq,ep):P;Z dv=S(M);Q(N!=M)dv=Y_(dv,S(N));Q(P!=M&&P!=N)dv=Y_(dv,S(P));Q(U!=M&&U!=N&&U!=P)dv=Y_(dv,S(U));R dv;}n_ V h7(){Q(i<=1){eW[1]iK R;}B U bR;b1 U bW T;I ff=i,ah bX I ez[o],N[o],ae iO W_(ff>0){I K ks g0=0,fJ bX L_(Y,eY){
iG eX[Y];Q(U b5){ez[K j0 b;g0+=jh;fJ+=ck;}}D X=D(g0)/D(jF(1,fJ));
I aa=K;I W iO m_(W,ez,K i4);L_(ab,5){I P=K,S=K+1;e5.ic(K+2);s_(N,-1,(i+1)i4);L_(c,K)N[ez iI]=c;D ag iK L_(c,K){iG ez iI;D n=X*D(ck)-D(jh);Q(n>0.){e5.g7(P,c,n);ag+=n;}E Q(n<0.){e5.g7(c,S,-n);}G_(m,cT b5,cT[b+1]){ke d4[m];Q(N[k]!=-1)e5.g7(c,N[k],1e18);}}D gI=e5.ii(P,S);Q(ag-gI<=1e-6)K_;e5.hD(P,S);I M ks ac=0,ad bX L_(c,K){Q(e5.eg iI!=-1){ae[M j0 ez iI;ac+=ct[ez iI];ad+=cr[ez iI];}}Q(M==0||M==K)K_;D af=D(ac)/D(jF(1,ad));Q(af<X-1e-9){X=af;aa=M;m_(W,ae,M i4);}E{K_;}}L_(c,aa){iG W iI;
eW b5=D(ah++)+1e-4*atan(fN b5);U b5=F;--ff;}}}B em(jR)C{b1{Q(cf c]<gM iI||cf c]>gX iI)bZ}jf{Q(cf eS[m]]>=cf eT[m]])bZ}kE}V dV(u&a)C{iJ 0]bX iP 0]bX bP 0]bX bP i+1]bX jB j6;jM j6;Z M=go,s bX cc{iG ca;jj=i1(g);iJ g]=iJ km+fo b5;iP g]=iP km+fC b5;Q(jd==g)jB ed(g);Q(iU==g)jM ed(g);s+=ck*M+hm b5*jh;M+=jh;}a.s=s;Z P=0,N bX kB{iG ca,d=bP g jz P+=cy(b,d);N+=cA(b,d);}a.cv=P;a.cX=N;a.A=(a.s<=cF)&&em(a);}jk gg(u&a,I J,I cE)C{Q(J>cE)R;jB hF(J,cE+1);jM hF(J,cE+1);M_(k,J,cE){I p=jA;cf p]=i1(k);
iJ k]=iJ k j9+fo[p];iP k]=iP k j9+fC[p];Q(y[p]==k)jB ed(k);Q(v[p]==k)jM ed(k);}}V et(jR){Q(a jN)R;D dA iL Q(!iV||dA>gA jw){Q(!em(a))R;cu=a;iV=T;gA=dA;gO=cu;}}I he(cb f,cb e)C{I M bR;kB M[f jT]=f.h[g jz I N bX kB{Q(M[e jT]==e.h[g+1])++N;}R N;}V dF(jR){Q(!a.A||a jN)R;et(a);D dA iL I U=H_(1,I((i-1)*.9));O(A_&M:dr){Q(he(M,a)>=U){Q(dA>dg(M.cv,M.cX,M.s)jw)M=a;R;}}Q(I(dr jC)<hw){dr.pb(a);}E{I S jZ N=dg(dr[0].cv,dr[0].cX,dr[0].s);G_(c,1,hw){D P=dg(dr iI.cv,dr iI.cX,dr iI.s);Q(P<N){N=P;
S=c;}}Q(dA>N jw)dr[S]=a;}}n_ V it(I dt){M_(l,0,dt){f1 kg iK f2 kg iK eP kg bX hi kg bX}D N[da];u1 eZ[da];M_(c,1,dt){eP[0]=c;I M bX M_(l,0,dt){N kg=1e30;eZ kg bX}do{eZ[M]=1;I U=eP[M],S jZ P=1e30;C D*fD=dI+U*da;D W=f1[U];M_(l,1,dt){Q(!eZ kg){D cO=fD kg-W-f2 kg;Q(cO<N kg){N kg=cO;hi kg=M;}Q(N kg<P){P=N kg;S=l;}}}M_(l,0,dt){Q(eZ kg){f1[eP kg]+=P;f2 kg-=P;}E{N kg-=P;}}M=S;}W_(eP[M]!=0);do{I S=hi[M];eP[M]=eP[S];M=S;}W_(M);}}n_ B io(C i1*P,D M,u&di){I ab bR;I S bR;cc{iG P[g];Q(b i_ b<=i){
ab b5=g;Q(g<i&&P[g+1]i_ P[g+1]<=i)S b5=P[g jz}}kh Z eV bR;bS{d2 b5=cT[b+1]-cT b5;++e3[iU];Q(M>0.){Z eI bX M_(cB,1,i){Q(b!=cB)eI+=dZ(b,cB);}eV b5=eI;}}D gw=f0>0.?f0:(iM);D ac=1./H_(1,i);M_(cw,1,i){I fV=i;I fe bX iA I cI=(cw>1)?di.h[cw j9:0;I Y=(cI>0)?S[cI]:0;I aa=(cI>0&&fw)?fj[cI]:0;I dd=-1;D W=1e100;O(kx){I hb=(fd==0)?fV:i;bS{Q(eC b5||d2 b5!=0||jd>cw||iU>hb)kf D e7=(cI>0)?(c1(gw,cI,b)):0.;D N iK D X=(M<=.25)?.22:.045;Q(b==Y&&Y>0)N+=X;Q(b==aa&&aa>0)N+=X*.75;I U=S b5?S b5:(fw?fj b5:0);
Q(U i_ U iW!eC[U])N+=.004;
D ad=.012*D(ab b5)*ac;D ae=(M>0.)?(M*D(eV b5)*c4):0.;D cH=ad+ae-e7-N+1e-6*(iU-cw);Q(cH<W){W=cH;dd=b;}}}Q(dd==-1)bZ di.h[cw]=i1(dd);eC[dd]=T;--e3[v[dd]];Q(M>0.){M_(p,1,i){Q(!eC[p])eV[p]-=dZ(p,dd);}}kk];}dV(di);R em(di);}n_ B iq(u&a){cc cf ca]=i1(g);A_ M iF(I ex,I dD){Q(ex==dD)R;i1 b=bP ex];Q(ex<dD){G_(k,ex,dD){jA=bP k jz cf jA]=i1(k);}}E{O(ke ex;k>dD;--k){jA=bP k j9;cf jA]=i1(k);}}bP dD]=b;jj=i1(dD);};I ab=i*3+40;L_(X,ab){I P=-1,S=i+5;jf{I cL=cf eS[m]],r=cf eT[m]];Q(cL>=r){I gf=cL-r;
Q(gf<S){
S=gf;P=m;}}}Q(P!=-1){iG eS[P],d=eT[P];I cL=jj,r=jS;B U=(r>=jd&&r<=iU);B W=(cL>=y iQ&&cL<=v iQ);Q(U&&W){D gv=f0>0.?f0:(iM);D Y=gv*(cy(bP cL j9,b)+(cL<i?cy(b,bP cL+1]):0))-2e-6*(cA(bP cL j9,b)+(cL<i?cA(b,bP cL+1]):0));D aa=gv*((r>1?cy(kl,d):0)+cy(d,bP r+1]))-2e-6*((r>1?cA(kl,d):0)+cA(d,bP r+1]));Q(Y<=aa)M(cL,r);E M(r,cL);}E Q(U){M(cL,r);}E Q(W){M(r,cL);}E{I fy=c_((cL+r)/2,jd,Y_(iU,i-1));M(cL,fy);Q(jS<=jj){I ac=c_(jj+1,y iQ,v iQ);M(jS,ac);}}kf}I N=-1;bS{ke jj;Q(k<jd||k>iU){N=b jv
}}Q(N==-1){dV(a);R em(a);}ke cf N];I fL=(k<y[N])?y[N]:v[N];M(k,fL);}dV(a);R em(a);}n_ B hU(Z g5,D ao,D W,D ag,D av,C u*er,u&N,u*am=o_,B*ac=o_){Q(ac)*ac=F;Q(i<2)bZ C I P=i+1;C I dt=i+1;S_ X_ D U=1e6;D cP=dC(g5);f0=cP;A_ ax jJ->D{Q(b==P&&d==P)R-U;Q(b==P){R(y iQ==1&&cT iQ==cT[d+1])?0.:-U;}Q(d==P){R(iU==i&&c3 b5==c3[b+1])?0.:-U;}Q(!gC b5.cM(d))R-U;D aj=D(dZ(b,d))*c4;D af=(W>0.||ag>0.)?ib(b,d):0.;D al iK Q(er!=o_&&ag>0.){D ae=D(hO(*er,b,d))*c4;Q(ae>=0.){al=H_(0.,ae-(aj+af))+.25*ae;
}E{al=H_(-.0012,.2*ae);}}E Q(hM&&W>0.){I eq=kq,ep=kS;I cL=hq b5,ay=hq iQ;I aw=(cL<eq)?(eq-cL):((cL>ep)?(cL-ep):0);D au=8e-5*W*D(aw);Q(fT>=.12){au+=1e-5*W*D(a_(ay-(cL+1)));}R j5-ao*aj-W*af-au;}R j5-ao*aj-W*af-ag*al;};M_(b,1,dt){D*fD=dI+b*da;fD[0]iK M_(d,1,dt)fD iQ=-ax(b,d);}it(dt);I cz[da]{},X[da jG M_(l,1,dt){iG eP kg;Q(b i_ b<=dt){cz b5=l;X kg=b;}}Z an bX bS{fj b5=(cz b5 i_ cz b5<=i)?cz b5:0;hn b5=(X b5 i_ X b5<=i)?X b5:0;Q(fj b5>0)an+=cy(b,fj b5);}gN=H_(gN,an);fw=T;I M[da];W_(T){
s_(M,0,(dt+1)i4);I ah bX M_(t,1,dt){Q(M[t]!=0)kf++ah;I cO=t,ar bX W_(M[cO]ji ar<=dt+2){M[cO]=ah;cO=cz[cO];++ar;}}Q(ah<=1)K_;I ad=M[P];D ab=i2 I dL=-1,Y=-1;M_(f,1,dt){k2];D az=kA e];M_(q,1,dt){k1];D as=kA cC];D at=kK e];Q(as<=-U*.5||at<=-U*.5)kf D aA=kK cC jc.05 kT.05;D aa=as+at-az-aA-S;Q(aa>ab){ab=aa;dL=f;Y=q;}}}Q(dL==-1){M_(f,1,dt){k2];M_(q,1,dt){k1 jc 2. kT 2.;D aa=(kA cC])+(kK e])-(kA e])-(kK cC])-S;Q(aa>ab){ab=aa;dL=f;Y=q;}}}}Q(dL==-1)bZ I e=cz[dL],cC=cz[Y];cz[dL]=cC;X[cC]=dL;
cz[Y]=e;X[e]=Y;}I cO=cz[P];B fH bR;cc{Q(cO<1||cO>i||fH[cO])bZ fH[cO]=T;N jT=i1(cO);cO=cz[cO];}Q(cO!=P)bZ dV(N);Q(em(N))kE u ak=N;B aq=iq(ak);u ai;B ap=io(N.h,av,ai);Q(aq&&ap){N=ak;Q(am&&ac){*am=ai;*ac=T;}kE}Q(aq){N=ak;kE}Q(ap){N=ai;kE}bZ}jk hS(I b,I d,D dR){D M=c1(dR,b,d)-i7-.65*hj iB;u6&eF=e6 iB;Z fk=Z(c_(M,-.249,.249)*2097152.);eF=(eF&((1ULL<<44)-1))|(u6(fk)<<44);}n_ V ga(Z g5,C u*er=o_){D cP=dC(g5);B ac=gY==0.;D hh=dK?.65:.15;U_ W{D P;I d;};W ek iO D U[o],M iO I aa bR;I first[o],de iO
Q(er!=o_){
bS{
first b5=jd;de b5=iU;G_(l,cT b5,cT[b+1])first b5=H_(first b5,er->L[d4 kg]+1);G_(l,c3 b5,c3[b+1])de b5=Y_(de b5,er->L[d5 kg]-1);}}bS{I c0 bX jE{u6 cD=gC b5.n[n];W_(cD){I d bV iZ Q(d<1||d>i)kf D ew=j5;D P=ew;Q(er){I cL=er->L b5,r=er->L iQ;kp c_(cL,first iQ-1,de iQ-1);I n=c_(r-1,first b5,de b5);I cC=Y_(a_(cp-cL),a_(n-r+1));D dq=D(hO(*er,b,d))*c4;P=ew-(.9+ge*.5)*H_(dq,-0.00065)-1.2e-06*a_(cL-r)-0.00065*cC/(cC+9.);}dI[b*da+d]=-P;ek[c0]={P,d};Q(ac)U[c0]=ew-hh*D(dZ(b,d))*c4;M[c0]=ew;
++c0;}}Q(c0==0){i9 bX hr b5 iK gc b5 iK fg b5 iK kf}Q(ac){ne(U,U+c0/2,U+c0);D af=U[c0/2];hr b5=af;}ne(M,M+c0/2,M+c0);D ae=M[c0/2];I ab=H_(c0/2,c0-1-Y_(3,(c0-1)/8));ne(M+c0/2,M+ab,M+c0);gc b5=ae;fg b5=M[ab];I g=Y_(c0,fn);q_(ek,ek+g,ek+c0,[](C W&f,C W&e){R f.P>e.P;});L_(j,g)dw b5[j]=ek[j].d;i9=g;L_(c,c0){I d=ek iI.d;eO iQ[aa iQ j0{-ek iI.P,b};}}jp{I c0=aa iQ;I g=Y_(c0,fn);Q(c0>g)q_(eO iQ,eO iQ+g,eO iQ+c0);E t_(eO iQ,eO iQ+c0);dp iQ=g;fb iQ iK I ds=Y_(g,4);L_(c,ds)fb iQ+=c1(cP,eO iQ cm,d);
Q(ds)fb iQ/=ds;
L_(c,g)el iQ bW eO iQ cm;
}D fG=9e-05;I X bX A_ Y jJ{D cp=(-dI[b*da+d]-.5*(fg b5+fb iQ))/fG;hl[X j0{b,d,e_(c_(cp,-50.,50.))};};b1{L_(cq,cY iI)Y(c,dw iI[cq]);L_(cq,dp iI){iG el iI[cq];Q(find(dw b5,dw b5+i9,c)!=dw b5+i9)kf Y(b,c);}}C D c5=e_(Y_(45.,.0016/fG));C D ad=e_(1.);D di bR,fa bR,d1 iO b1 di bW fa bW 1.;L_(cw,8){f_(d1,o,0.);L_(m,X){A_&N=hl[m];d1[N.b]+=N.fx*fa[N.d];}b1 di jl:1.;f_(d1,o,0.);L_(m,X){A_&N=hl[m];d1[N.d]+=N.fx*di[N.b];}b1 fa jl:1.;}b1{gV bW.5*fb iI-fG*l_(fa iI);gW bW.5*fg iI-fG*l_(di iI);
}b1{L_(j,2){A_ eo iF(I p){R j?dI[c*da+p]+.95*gV[p]:dI[p*da+c]+.95*gW[p];};I*S=j?dw iI:el iI,cN=j?cY iI:dp iI;G_(l,1,cN){I p=S kg,g=l;W_(g>0&&eo(p)<eo(S[km)){S[g]=S[km;--g;}S[g]=p;}}}b1{dp bW Y_(dp iI,16);cY bW Y_(cY iI,16);}M_(p,1,i)M_(cB,1,i)hS(p,cB,cP);}n_ B hG(I dS,B c6,D gB,D W,u&di){kh bS{d2 b5 kF(c3[b+1]-c3 b5):(cT[b+1]-cT b5);I X kF(i+1-jd):iU;++e3[X];}Z eV bR;Q(dS>=3){bS{Z eI bX M_(cB,1,i){Q(b!=cB)eI+=c6?dZ(cB,b):dZ(b,cB);}eV b5=eI;}}D gw=iM;M_(cw,1,i){I fV=i;I fe bX iA
I dd=-1;D S=1e100;I M=(cw>1)?(c6?di.h[i+2-cw]:di.h[cw j9):0;I U bX Q(fw&&M>0){U kF hn[M]:fj[M];}O(kx){I hb=(fd==0)?fV:i;bS{Q(eC b5||d2 b5!=0)kf I ac kF(i+1-iU):jd;I N kF(i+1-jd):iU;Q(ac>cw||N>hb)kf D cH iK Q(dS==0){cH kF(-eW b5+1e-3*N):(eW b5+1e-3*N);}E Q(dS==1){cH=N*1000.+(c6?-eW b5:eW b5);}E Q(dS==2){cH=(c6?-fN b5:fN b5)+.03*(c6?-eW b5:eW b5);}E Q(dS==4){cH=D(eV b5)*c4+1e-5*N;}E{D e7 iK Q(M>0){e7 kF(c1(gw,b,M)):(c1(gw,M,b));}Q(dS==5&&fw){Q(b==U)e7+=.003;Q(M>0){D ad kF(dI[b*da+M]-f1 b5-f2[M]):(dI[M*da+b]-f1[M]-f2 b5);
e7-=.45*H_(0.,ad);}I P kF hn b5:fj b5;Q(P i_ P iW!eC[P])e7+=0.0008;}D ab=D(eV b5)*c4;cH=-e7+gB*ab+1e-5*(N-cw);}Q(W>0.)cH+=W*(cj-.5);
Q(cH<S){
S=cH;dd=b;}}}Q(dd==-1)bZ I aa kF(i+1-cw):cw;di.h[aa]=i1(dd);eC[dd]=T;I Y kF(i+1-y[dd]):v[dd];--e3[Y];Q(dS>=3){M_(p,1,i){Q(!eC[p]){eV[p]-=(c6?dZ(dd,p):dZ(p,dd));}}}Q(c6){G_(m,cT[dd],cT[dd+1])--d2[d4[m]];}E{kk];}}dV(di);R em(di);}I_ B ha(jR,I b,I e)C{Q(e<jd||e>iU)bZ O(I m=c3 b5,c5=c3[b jO){Q(iT<=e)bZ}kE}I_ B g_(jR,I b,I e)C{Q(e<jd||e>iU)bZ O(I m=cT b5,c5=cT[b jO){Q(jg>=e)bZ}kE}I_ B gD(jR,I f,I e)C{I b b7],d ci];R ha(a,b,e)&&g_(a,d,f);}jk gH(jR,I f,I z,I e,Z&w,Z&H,Z&G,I*dO=o_)C{C Z f5=iJ f j9,eb=iP f j9;
Z M=iJ f jo]-f5,x=iP f jo]-eb;w=x*(iJ e]-f5)-M*(iP e]-eb);I cI b7 j9,gj b7],gk b7 jo];I f4 b7+z],eQ ci],cz ci jz u6 db=(cx(cI,f4)+cx(eQ,gj)+cx(gk,cz))-(cx(cI,gj)+cx(gk,f4)+cx(eQ,cz));G=ce;}jk hd(jR,I f,I z,I e,Z&w,Z&H,Z&G)C{Z gs=dy(a,f,f jo),kI(a,e,f-1),fP=dB(a,e,f-1);w=gs*fP-gt*fO;I cI ci j9,f4 ci],eQ b7 j9;I gj b7],gk b7 jo],cz b7+z];u6 db=(cx(cI,gj)+cx(gk,f4)+cx(eQ,cz))-(cx(cI,f4)+cx(eQ,gj)+cx(gk,cz));G=i1(db);H=e8(db);}jk gG(jR,I f,I e,Z&w,Z&H,Z&G,I*dO=o_)C{I b b7],d ci];Z fO=dy(a,f+1,e-1),fP=dB(a,f+1,e-1);
w=(i8-jh)*fP+fO*(ck-jt)+(i8*ck-ch);I eb b7 j9,M b7+1],eh ci j9,dc ci jz u6 db=(cx(eb,d)+cx(d,M)+cx(eh,b)+cx(b,dc))-(cx(eb,b)+cx(b,M)+cx(eh,d)+cx(d,dc));G=ce;}jk gx(u&a,I g){iG ca,d=bP g jz I cI=bP km,cz=bP g+2];Z w=i8*ck-ch jP ca=i1(d);bP g+1]=i1(b);jS=i1(g);jj=i1(g+1);iJ g]=iJ km+fo iQ;iP g]=iP km+fC iQ;jB eK(g,y iQ==g);jM eK(g,v iQ==g);jB eK(g+1,jd==g+1);jM eK(g+1,iU==g+1);a.s+=w;co;}jk fq(u&a,I f,I z,I e,Z e4,Z H,Z G){j3];M_(k,f,e-z)jA=bP k+z];L_(j,z)bP e-z+1+j]=gi[j];gg(a,f,e);
ka}jk gy(u&a,I f,I z,I e,Z e4,Z H,Z G){j3];D_(k,f jo,e+z)jA=bP k-z];L_(j,z)bP e+j]=gi[j];gg(a,e,f jo);ka}jk gz(u&a,I f,I e,Z e4,Z H,Z G){i1 b b7],d ci];bP f]=d;bP e]=b;jS=i1(f);jj=i1(e);i3 M=fo iQ-fo b5;i3 N=fC iQ-fC b5;G_(k,f,e){iJ k]+=M;iP k]+=N;}jB eK(f,y iQ==f);jM eK(f,v iQ==f);jB eK(e,jd==e);jM eK(e,iU==e);ka}U_ fp{B eA=F;B dk=T;I f=0,e=0,K bX I eL[3 jG Z w=0,H=0,G bX};fp hK(jR,I f,I e)C{fp x;Q(f==e||e<1||e>i)R x;I b b7];Q(e>f){Q(!ha(a,b,e))R x;Q(jB cM(e))R x;I cO=f+1;W_(cO<=e-1){
I j=jB fz(cO,e-1);Q(j>e-1)K_ jW I n=js],cp=js jz Q(y[cp]>j-1||cU[n].cM(cp))R x;x.eL[x.K j0 j;cO=j+1;}gH(a,f,1,e,x.w,x.H,x.G);kC{I j=x.eL kg;I n=js],cp=js jz I M=(j==f+1)?bP f j9:js j9;I N=(j==e-1)?b:js+2];x.w+=ct[cp b9 n]-ct[n b9 cp];x.H+=(cy(M,cp)+cy(cp,n)+cy(n,N))-(cy(M,n)+cy(n,cp)+cy(cp,N));x.G+=(cA(M,cp)+cA(cp,n)+cA(n,N))-(cA(M,n)+cA(n,cp)+cA(cp,N));}x.eA=T;x.dk=T;x.f=f;x.e=e;R x;}E{Q(!g_(a,b,e))R x;Q(jM cM(e))R x;I cO=e+1;W_(cO<=f-1){I j=jM fz(cO,f-1);Q(j>f-1)K_ jW kp js j9,n=js];
Q(v[cp]<j+1||cU[cp].cM(n))R x;
x.eL[x.K j0 j;cO=j+1;}hd(a,f,1,e,x.w,x.H,x.G);kC{I j=x.eL kg;kp js j9,n=js];I M=(j==e+1)?b:js-2];I N=(j==f-1)?bP f+1]:js jz x.w+=ct[n b9 cp]-ct[cp b9 n];x.H+=(cy(M,n)+cy(n,cp)+cy(cp,N))-(cy(M,cp)+cy(cp,n)+cy(n,N));x.G+=(cA(M,n)+cA(n,cp)+cA(cp,N))-(cA(M,cp)+cA(cp,n)+cA(n,N));}x.eA=T;x.dk=F;x.f=f;x.e=e;R x;}}jk h5(u&a,C fp&x){Q(x.K==0){Q(x.dk)fq(a,x.f,1,x.e,x.w,x.H,x.G);E gy(a,x.f,1,x.e,x.w,x.H,x.G);R;}Z M,P,N;Q(x.dk){gH(a,x.f,1,x.e,M,P,N);fq(a,x.f,1,x.e,M,P,N);kC gx(a,x.eL kg-1);
}E{hd(a,x.f,1,x.e,M,P,N);gy(a,x.f,1,x.e,M,P,N);kC gx(a,x.eL kg);}}I_ B g9(jR,I f,I e,I z)C{Q(z<1||f<1||f+z>e||e jo>i)bZ I N=e jo;L_(j,z){I p b7+j];I cB ci+j];Q(e+j>v[p]||f+j<y[cB])bZ O(I m=c3[p],c5=c3[p jO){I r=iT;Q(r>=f+z&&r<=N)bZ}O(I m=cT[cB],c5=cT[cB jO){I M=jg;Q(M>=f&&M<=e-1)bZ}}kE}jk hc(jR,I f,I e,I z,Z&w,Z&H,Z&G,I*dO=o_)C{Z gs=dy(a,f,f jo),kI(a,f+z,e-1),fP=dB(a,f+z,e-1);Z W=dy(a,e,e jo),X=dB(a,e,e jo);w=(W*gt-gs*X)+(W-gs)*fP+fO*(gt-X);I U b7 j9,M b7],N b7 jo];I P ci],du ci jo],S ci+z];
Q(e==f+z){
u6 db=(cx(U,P)+cx(du,M)+cx(N,S))-(cx(U,M)+cx(N,P)+cx(du,S));G=ce;}E{I Y b7+z],eQ ci j9;u6 db=(cx(U,P)+cx(du,Y)+cx(eQ,M)+cx(N,S))-(cx(U,M)+cx(N,Y)+cx(eQ,P)+cx(du,S));G=ce;}}jk fQ(u&a,I f,I e,I z,Z e4,Z H,Z G){i3 M=(iJ e jo]-iJ e j9)-(iJ f jo]-iJ f j9);i3 N=(iP e jo]-iP e j9)-(iP f jo]-iP f j9);L_(j,z)w_(bP f+j],bP e+j]);gg(a,f,f jo);G_(k,f+z,e){iJ k]+=M;iP k]+=N;}gg(a,e,e jo);ka}I_ B il(jR,I m,I t,I j,I g)C{A_ N iF(I k){Q(k>=m&&k<m+g)R k+t-m;Q(k>=t&&k<t+g)R k+j-t;Q(k>=j&&k<m)R k+g;
Q(k>=m+g&&k<j+g)R k-g;
R k;};O(I f:{t,m}){I M=f==t?j:t;L_(c,g){I p b7+c],cq=M+c;Q(cq<y[p]||cq>v[p])bZ Q(f>M){G_(l,cT[p],cT[p+1])Q(N(cf d4 kg])>=cq)bZ}E{G_(l,c3[p],c3[p+1])Q(N(cf d5 kg])<=cq)bZ}}}kE}template<class hY>jk ik(jR,I m,I t,I j,I g,Z&dq,Z&dU,Z&ef,C hY&U,I*dO=o_)C{I f=Y_(t,m),e=H_(t,m);Z f6=dy(a,f,f+g-1),N=dB(a,f,f+g-1);Z S=dy(a,e,e+g-1),P=dB(a,e,e+g-1);dq=(S*N-f6*P)+(S-f6)*dB(a,f+g,e-1)+dy(a,f+g,e-1)*(N-P);I c=j<m?j:m+g,l=j<m?m-1:j+g-1;dq+=(j<m?1:-1)*(dy(a,t,t+g-1)*dB(a,c,l)-dB(a,t,t+g-1)*dy(a,c,l));
iG bP m],d=bP m+km,p=bP t],cB=bP t+km;u6 db bX A_ M iF(I n,I cp){db+=cx(n,cp);U(n,cp);};M(bP t j9,b);M(d,bP t+g]);db-=cx(bP t j9,p)+cx(cB,bP t+g])+cx(bP m j9,b)+cx(d,bP m+g]);Q(j<m){M(js j9,p);M(cB,js]);M(bP m j9,bP m+g]);db-=cx(js j9,js]);}E{M(bP m j9,bP m+g]);M(js+km,p);M(cB,js+g]);db-=cx(js+km,js+g]);}ef=i1(db);dU=e8(db);Q(dO)*dO=fs(db);}jk h4(u&a,I m,I t,I j,I g,I dh,Z dq,Z dU,Z ef){A_ M iF(I ex,I dD){Q(ex>dD)gy(a,ex,g,dD,0,0,0);E fq(a,ex,g,dD+g-1,0,0,0);};Q(dh<0)M(j,m);fQ(a,Y_(m,t),H_(m,t),g,dh*dq,dh*dU,dh*ef);
Q(dh>0)M(m,j);
}I_ D fW(I b,D hf=.24)C{R gc b5+hf*H_(0.,fg b5-gc b5)+1e-9;}h_ B fB(u&a,I ab,B d0){Q(i<4||bQ>=c7)bZ D cP i0;u1 M bR;Q(ab==0){cc M[g]=u1(b6 1);}E Q(ab==1){cc M[g]=u1(g&1);}E Q(ab==2){D aA[o],ap iO kB{aA[g]=c1(cP,ca,bP g+1]);ap[km=aA[g];}ne(ap,ap+(i-1)/3,ap+(i-1));D a3=ap[(i-1)/3];u1 aS=u1(b6 1);cc{M[g]=aS;Q(g<i&&aA[g]<=a3&&(b6 3)!=0)aS^=1;}}E Q(ab==3){L_(es,i/3+4){ju;kH]kL(r==g+1)kf M[g]bX M[r]=1;I J=Y_(g,r)+1,cE=H_(g,r)-1;M_(k,J,cE){Q(M[k]ji(b6 1))M[k]=1;}}cc{kR M[g]^=1;}}E Q(ab==4){
pair<D,I>ah iO cc{D a5=(g>1)?c1(cP,bP km,ca):0.;D be=(g<i)?c1(cP,ca,bP g+1]):0.;ah[km={a5+be+1e-4*cj,g};}I f7=c_(i/4,2,i-2);ne(ah,ah+f7,ah+i);L_(c,f7)M[ah cm]=1;}E Q(ab==5){D am iO cc am[km=fN[ca];ne(am,am+i/2,am+i);D aE=am[i/2];cc{u1 q=(fN[ca]>aE)?1:0;kR q^=1;M[g]=q;}}E Q(ab==6){I P[o],du iO I dc bX kn{Q(y[ca]==v[ca]){++g;kf}I cq=g;W_(kQ 5 b4(jU,.25)){++cq;}P[dc]=g;du[dc]=cq;++dc;g=cq+1;}B bi=((b6 1)!=0);I at=0,aD=0,aY=-4;B aZ bR;I bh=(dc>4)?cs.cS(0,Y_(4,dc-1)):0;G_(e,bh,dc){
Q(P[e]<=aY+3)kf
B aW=F;iR Q(aZ[k]){aW kG}Q(aW)kf I ac=i+5;Q(!bi){iG bP du[e]];I c5=Y_(4,i9);L_(X,c5){I r=cf dw b5[X]];Q((r<P[e]||r>du[e]+1)&&M[r]ji r>aD+2&&r<ac)ac=r;}}E{I n=bP P[e]];I c5=Y_(4,dp[n]);L_(X,c5){I dn=cf el[n][X]];Q((dn<P[e]-1||dn>du[e])&&M[dn]ji dn>aD+2&&dn<ac)ac=dn;}}Q(ac<=i){iR M[k]=1;aZ[ac]=T;aD=ac;aY=du[e];++at;}}Q(at<2&&dc>=2){pair<D,I>av iO L_(e,dc){I aF=P[e],aG=du[e];D bf=(aF>1)?c1(cP,bP aF j9,bP aF]):0.;D bg=(aG<i)?c1(cP,bP aG],bP aG+1]):0.;av[e]={bf+bg+5e-4*cj,e};}t_(av,av+dc);
I a0=H_(4,i/18);I bj=c_(i/22,2,18);O(kz dc&&at<bj;++c){I e=av cm;B fS=F;M_(k,H_(1,P[e]-a0),Y_(i,du[e]+a0)){Q(M[k]==1){fS kG}}Q(!fS){iR M[k]=1;++at;}}}}E Q(ab==7){I P[o],du iO D fR[o],aq iO I dc jZ hf=.36*cj;kn{I cq=g;Q(y[ca]<v[ca]){W_(kQ 18 b4(jU,hf)){++cq;}}P[dc]=g;du[dc]=cq;fR[dc]=D(dy(a,g,cq))/D(jF(1,dB(a,g,cq)));aq[dc]=fR[dc];++dc;g=cq+1;}ne(aq,aq+dc/2,aq+dc);D aE=aq[dc/2];L_(e,dc){u1 q=(fR[e]>aE)?1:0;kR q^=1;iR M[k]=q;}}E{I e2 bR,aP bR,aR bR;I c9 bX kn{I cq=g;W_(kQ 7&&y[jU]<v[jU]b4(jU,.24)){
++cq;}M_(k,g,cq)e2[k]=c9;aP[c9]=ca;aR[c9]=jU;++c9;g=cq+1;}I N iO f_(N,c9,-1);L_(dj,c9/2+6){I e bU(0,c9-1);I aa=e;Q((dj&1)==0){iG aR[e];kH];aa=e2[jS];}E{I n=aP[e];Q(dp[n]==0)kf I p=el[n][cs.cS(0,Y_(5,dp[n])-1)];aa=e2[cf p]];}Q(aa==e)kf Q(N[e]<0&&N[aa]<0){N[e]=I(b6 1);N[aa]=N[e]^1;}E Q(N[e]<0){N[e]=N[aa]^1;}E Q(N[aa]<0){N[aa]=N[e]^1;}}L_(e,c9){Q(N[e]<0){N[e]=(e>0&&(b6 3)!=0)?(N[e j9^1):I(b6 1);}}cc M[g]=u1(N[e2[g]]);}I S[o],U iO I K=0,cN bX cc{Q(M[g]==0)S[++K]=ca;E U[++cN]=ca;}Q(K==0||cN==0)bZ
Z aH bR,aI bR;M_(c,1,K)aH bW aH[c j9+ct[S iI];M_(l,1,cN)aI kg=aI[l j9+ct[U kg];I al bR,ak bR;M_(c,1,K){iG S iI;D_(l,cN,1){Q(eJ b5.cM(U kg)){al bW l jv}}}M_(l,1,cN){I d=U kg;D_(c,K,1){Q(eJ iQ.cM(S iI)){ak kg=c jv}}}I aK bX M_(c,0,K){Q(c>0&&al iI>aK)aK=al iI;I J=aK;Q(c>0&&y[S iI]-c>J)J=y[S iI]-c;Q(c>0&&dY[c j9>J)J=dY[c j9;dY bW J;ea bW(c<K)?Y_(cN,v[S jb]-c-1):cN;}I aJ bX M_(l,1,cN){Q(ak kg>aJ)aJ=ak kg;I bc=H_(aJ,y[U kg]-l);O(kz bc&&c<=K;++c){Q(l-1<ea iI)ea bW l-1;}Q(l<=cN){I a6=v[U kg]-l;
M_(c,H_(0,a6+1),K){
Q(l>dY iI)dY bW l;
}}}M_(c,1,K)dY bW H_(dY iI,dY[c j9);D_(c,K-1,0)ea bW Y_(ea iI,ea jb);C I Y=cN+1;S_ X_ D dE=i2 Q(!d0&&a jN)d0=T;C D a2[]={1.,3.2,14.,65.,320.};D as iL Z aN=a.s;B dX=F;u ar;A_ aL iF(D dl,u&aM)->B{D jQ;M_(c,0,K){I J=dY iI,cE=ea iI;Q(J<=cE){I fr=c*Y+J;I c2=cE-J+1;f_(d6[0]+fr,c2,dE);f_(d6[1]+fr,c2,dE);}}Q(0>=dY[1]&&0<=ea[1]&&al[1]ji y[S[1]]<=1&&1<=v[S[1]]){d6[0][1*Y+0]iK gh[0][1*Y+0]bX}Q(1>=dY[0]&&1<=ea[0]&&ak[1]ji y[U[1]]<=1&&1<=v[U[1]]){d6[1][0*Y+1]iK gh[1][0*Y+1]=1;}M_(c,0,K){I aX=dY iI,aC=ea iI;
Q(aX>aC)kf
I fD=c*Y;I a7=(c+1)*Y;I aw=(c>0)?S iI:0;I ae j7 S jb:0;I dc j7 al jb:0;I a4 j7 y[ae]:0;I bd j7 v[ae]:0;I a9 j7 dY jb:(cN+1);I a8 j7 ea jb:-1;Z ba=aH iI;M_(l,aX,aC){Q(c ji l==0)kf I ee=fD+l;D an=d6[0][ee];D ao=d6[1][ee];Q(an<=kM&&ao<=kM)kf I j=c+l+1;Z gE=ba+aI kg;I ax=(l>0)?U kg:0;Q(c<K&&l>=dc&&l>=a9&&l<=a8&&a4<=j&&j<=bd){D aj=dl*D(cr[ae]*gE);kY{W=an+e0*cy(aw,ae)kt(aw,ae)-aj;}Q(ao>kM){D dG=ao+e0*cy(ax,ae)kt(ax,ae)-aj;Q(dG>W){W=dG;ai=1;}}I ad=a7+l;Q(W>d6[0][ad]){d6[0][ad]=W;gh[0][ad]=ai;
}}Q(l<cN&&l+1<=aC){I af=U[l jz Q(c>=ak[l+1]&&y[af]<=j&&j<=v[af]){D aj=dl*D(cr[af]*gE);kY{W=an+e0*cy(aw,af)kt(aw,af)-aj;}Q(ao>kM){D dG=ao+e0*cy(ax,af)kt(ax,af)-aj;Q(dG>W){W=dG;ai=1;}}I ad=ee+1;Q(W>d6[1][ad]){d6[1][ad]=W;gh[1][ad]=ai;}}}}}Q(cN<dY[K]||cN>ea[K])bZ I az=K*Y+cN;I aT=(d6[1][az]>d6[0][az])?1:0;Q(d6[aT][az]<=kM)bZ I X=K,aQ=cN,ay=aT;D_(au,i,1){I ee=X*Y+aQ;u1 bb=gh[ay][ee];Q(ay==0)aM.h[au]=i1(S[X--]);E aM.h[au]=i1(U[aQ--]);ay=bb;}dV(aM);kE};Q(d0){u c8;Q(aL(1.,c8)&&em(c8)&&c8.s<aN){
aN=c8.s;ar=c8;dX=T;}}E{D eM=c4;L_(dW,5){k3 K_;D dl=c4*a2[dW];u c8;Q(!aL(dl,c8))K_;Q(c8.A){D kr;Q(dA>as jw){as=dA;ar=c8;dX=T;}Q(dW>0 b_){D aV=eM,aU=dl;O(I aO bX aO<2 b_;++aO){D aB=r_(aV*aU);u ag;Q(!aL(aB,ag))K_;Q(ag.A){D a1=dg(ag.cv,ag.cX,ag.s);Q(a1>as jw){as=a1;ar=ag;dX=T;}aU=aB;}E{aV=aB;}}}K_;}eM=dl;}}Q(dX){a=ar;Q(a.A)et(a);}R dX;}n_ B gT(cb W,cb X,u&aq,B c6=F){Q(i<4||bQ>=c7)bZ Q(he(W,X)>=i-2)bZ i1 aa[o],ab iO I am[o],an iO cc{aa[g]kF W.h[i+1-g]:W jT;ab[g]kF X.h[i+1-g]:X jT;am[aa[g]]=g;
an[ab[g]]=g;}D cP=dC(H_(W.cv,X.cv));C D aw[]={1.,4.,22.,140.};i5 ah=512;D at=H_(dg(W.cv,W.cX,W.s),dg(X.cv,X.cX,X.s));B dX=F;A_ au iF(D dl,B&ar)->B{ar=F;M_(j,0,i)eU[j].j6;++f8;Q(f8==0){s_(gU,0,Q_(gU));f8=1;}eU[0].pb({0,0,0,-1,0,0.});B ap=F;L_(j,i){A_&dH=eU[j];Q(dH iC){ap kG}Q(I(dH jC)>ah){ne(dH je,dH je+ah,dH.end(),[](C gu&f,C gu&e){R f.eD>e.eD;});dH.resize(ah);}A_&ae=eU[j jz I af kF(i-j):(j+1);A_ as iF(I aj,I ak,I fR,I b,i3 U,Z Y,D al){I ee=aj*h0+ak;Q(gU[ee]!=f8){gU[ee]=f8;hk[0][ee]=-1;
hk[1][ee]=-1;}i3&ag=hk[fR][ee];Q(ag==-1){ag=i3(ae jC);ae.pb({i1(aj),i1(ak),i1(b),U,Y,al});}E Q(al>ae[ag].eD){ae[ag]={i1(aj),i1(ak),i1(b),U,Y,al};}};L_(U,I(dH jC)){C gu M=dH[U];I c=M.c,l=M.l;I S=c+1;W_(S iW an[aa[S]]<=l)++S;Q(S<=i){iG aa[S];Q(jd<=af&&af<=iU){I N=l;W_(N>0&&am[ab[N]]<=S)--N;Z fI=(c6?jh:ck)*M.gF;Z Y=M.gF+(c6?ck:jh);D cH=M kP(cP,b,M.fc):c1(cP,M.fc,b);as(S,N,0,b,U,Y,cH);}}I N=l+1;W_(N iW am[ab[N]]<=c)++N;Q(N<=i){I d=ab[N];Q(d!=(S<=i?aa[S]:-1)&&y iQ<=af&&af<=v iQ){I ad=c;
W_(ad>0&&an[aa[ad]]<=N)--ad;
Z fI=(c6?i8:jt)*M.gF;Z Y=M.gF+(c6?jt:i8);D cH=M kP(cP,d,M.fc):c1(cP,M.fc,d);as(ad,N,1,d,U,Y,cH);}}}}Q(ap||eU[i]iC)bZ C A_&ac=eU[i];I ai bX G_(P,1,I(ac jC)){Q(ac[P].eD>ac[ai].eD)ai=P;}L_(P,I(ac jC)){u c8;I cO=P;D_(t,i,1){I av kF(i+1-t):t;c8.h[av]=eU[t][cO].fc;cO=eU[t][cO].in;}dV(c8);Q(c8.A){Q(P==ai)ar=T;D kr;Q(dA>at jw){at=dA;aq=c8;dX=T;}}}kE};D eM=c4;O(I dW bX dW<4 b_;++dW){D dl=c4*aw[dW];B ao=F;Q(!au(dl,ao))K_;Q(ao){Q(dW>0 b_){B fU=F;au(r_(eM*dl),fU);}K_;}eM=dl;}Q(dX)dF(aq);R dX;
}n_ B eB(u&a,I M,I N,I ak,I ad,B d0){k3 bZ M=H_(1,M);N=Y_(i,N);I am=N-M+1;ak=Y_({ak,cZ,am});Q(ak<3)bZ D cP i0;I W=ak-1;Q(N-M<W)bZ I aa[32];I S bX B ah bR;A_ av iF(I k)->B{Q(k>=M&&k<N&&!ah[k]&&S<W){jr;kE}bZ};Q(!d0&&(ad==3||ad==4)){O(I a2 bX a2<3&&S<W-1;++a2){I aj bU(M,N-1);D a5=c1(cP,bP aj],bP aj+1]);L_(dj,3){I aD bU(M,N-1);D a6=c1(cP,bP aD],bP aD+1]);Q(a6<a5){a5=a6;aj=aD;}}av(aj);Q(ad==3){I aF=bP aj];kc{I dN=cY[aF jK F;L_(j,Y_(6,dN)){I d=dw[aF][(aG+j)%dN]kL(r>M&&r<=N&&av(r-1)){
aF=kl;an kG}}Q(!an)K_;}}E{I aE=bP aj jz kc{I dN=dp[aE jK F;L_(j,Y_(6,dN)){I p=el[aE][(aG+j)%dN];I dn=cf p];Q(dn>=M&&dn<N&&av(dn)){aE=bP dn jz an kG}}Q(!an)K_;}}}}Q(S<W){pair<D,I>Y iO I ai bX I aO=c_(am/14,2,18);G_(k,M,N){Q(ah[k])kf iG jA,d=bP k jz D ew=j5;D cH=ew;Q(ad==1){I aP=H_(M,k-aO+1),aX=Y_(N,k+aO);Z a7=dy(a,aP,k),a9=dB(a,aP,k);Z a8=dy(a,k+1,aX),ba=dB(a,k+1,aX);D be=D(jF(0,a7*ba-a8*a9))*c4;D bj=D(jF(0,ch-i8*ck))*c4;cH=ew-1.35*be-2.*bj+0.0004*cj;}E Q(ad==2){B bh=(jd==iU)||(y iQ==v iQ);
cH=ew-(bh?.05:0.)+.0025*cj;}E{cH=ew+0.0004*cj;}Y[ai j0{cH,k};}I aI=W-S;Q(ai<aI)bZ Q(ad==1&&am>=40){t_(Y,Y+ai);I bf=H_(3,am/(ak*2));O(kz ai&&S<W;++c){ke Y cm;B fS=F;L_(l,S){Q(a_(aa kg-k)<bf){fS kG}}Q(!fS){jr;}}O(kz ai&&S<W;++c){ke Y cm;Q(!ah[k]){jr;}}}E{ne(Y,Y+aI,Y+ai);L_(c,aI)aa[S j0 Y cm;}}t_(aa,aa+W);I a0 kD,a1 kD,ar kD,P kD,U kD;I aB kD,aA kD;Z aC kD,ap kD;fl aN kD,aM kD;I df=ak;I dH=M;ko{I ac=(c<W)?aa iI:N;a0 bW dH;a1 bW ac;ar bW ac-dH+1;P bW bP dH];U bW bP ac];aC bW dy(a,dH,ac);
ap bW dB(a,dH,ac);I J=M,cE=N-ar iI+1;L_(j,ar iI){iG bP dH+j];Q(jd-j>J)J=jd-j;Q(iU-j<cE)cE=iU-j;aN iI.ed(b);aM iI|=cU b5;}Q(J>cE)bZ aB bW J;aA bW cE;dH=ac+1;}u3 au[cZ jG ko{L_(l,df){Q(c!=l&&aM kg.hN(aN iI)){au iI|=(1U<<l);}}}C Z aw=go+dy(a,1,M-1);C I ae=bP M j9;C I ag=bP N jz Z aH=0,aY=aw;Z aT=cy(ae,P[0])+cy(U[df j9,ag);Z aS=cA(ae,P[0])+cA(U[df j9,ag);ko{aH+=ap iI*aY;aY+=aC iI;Q(c+1<df){aT+=cy(U iI,P jb);aS+=cA(U iI,P jb);}}C u3 ab=(1U<<df);gK[0]bX gJ[0]bX O(u3 K=1;K<ab;++K){I e=z_(K);
u3 cI=K^(1U<<e);gK[K]=gK[cI]+aC[e];gJ[K]=gJ[cI]+ar[e];}Q(!d0&&a jN)d0=T;C D bg[]={1.,3.2,14.,65.,300.};S_ X_ D dE=i2 B dX=F;I ay[cZ jG D aK iL Z ax=a.s;A_ aJ iF(D dl,B&bi)->B{D jQ;O(u3 K bX K<ab;++K){ko eN[K]bW dE;}ko{Q(au iI!=0||M<aB iI||M>aA iI)kf Z aZ=ap iI*aw;D cH=-dl*D(aZ)+e0*cy(ae,P iI)kt(ae,P iI);eN[1U<<c]bW cH;fX[1U<<c]bW aZ;hg[1U<<c]bW 255;}O(u3 cD=1;cD<ab-1U;++cD){I aV=M+gJ[cD];Z gE=aw+gK[cD];u3 al bX u3 ff=(ab-1U)^cD;W_(ff){I cz=z_(ff);ff&=ff-1;Q((au[cz]&cD)==au[cz]&&aB[cz]<=aV&&aV<=aA[cz]){
al|=(1U<<cz);}}Q(!al)kf B bd=((cD|(al&-al))==ab-1U)&&(p_(cD)==df-1);u3 as=cD;W_(as){I de=z_(as);as&=as-1;D aW=eN[cD][de];Q(aW<=kM)kf Z bb=fX[cD][de];I a3=U[de];u3 c8=al;W_(c8){I cz=z_(c8);c8&=c8-1;Z fI=ap[cz]*gE;D cH=aW-dl*D(fI)+e0*cy(a3,P[cz])kt(a3,P[cz]);Q(bd){cH+=e0*cy(U[cz],ag)kt(U[cz],ag);}u3 at=cD|(1U<<cz);Q(cH>eN[at][cz]){eN[at][cz]=cH;fX[at][cz]=bb+fI;hg[at][cz]=u1(de);}}}}u3 af=ab-1U;I az=-1;D aL=dE;L_(de,df){Q(eN[af][de]>aL){aL=eN[af][de];az=de;}}Q(az==-1)bZ bi=(a.s-aH+fX[af][az])<=cF;
L_(de,df){
Q(eN[af][de]<=kM)kf
Z ao=a.s-aH+fX[af][de];Q(!d0&&ao>cF)kf I X kD;u3 ft=af;I aq=de;D_(t,df-1,0){X[t]=aq;u1 x=hg[ft][aq];ft^=(1U<<aq);aq=x;}Z aR=cy(ae,P[X[0]])+cy(U[X[df j9],ag);Z aQ=cA(ae,P[X[0]])+cA(U[X[df j9],ag);O(I t bX t+1<df;++t){aR+=cy(U[X[t]],P[X[t+1]]);aQ+=cA(U[X[t]],P[X[t+1]]);}Q(d0){Q(ao<ax){ki T;}}E{D dA=dg(a.cv-aT+aR,a.cX-aS+aQ,ao);Q(dA>aK jw){aK=dA;ki T;}}}kE};Q(d0){B bc=F;aJ(1.,bc);}E{D eM=c4;O(I dW bX dW<5 b_;++dW){D dl=c4*bg[dW];B a4=F;Q(!aJ(dl,a4))K_;Q(a4){Q(dW>0 b_){B fU=F;aJ(r_(eM*dl),fU);
}K_;}eM=dl;}}Q(dX){i1 aU iO m_(aU+M,a.h+M,am*Q_(i1));I bk=M;L_(t,df){I e2=ay[t];M_(k,a0[e2],a1[e2]){bP bk j0 aU[k];}}dV(a);Q(a.A)et(a);}R dX;}n_ V hT(u&a,D N){jq R;O(I M bX M<16&&a jN&&bQ<N;++M){eB(a,1,i,cZ,M%3,T);jq K_;fB(a,M%6,T);}jq R;D fG=H_(1.,D(a.s-fm)/H_(1,i));D ej=fG*.22;I d_ bX W_(a jN){Q((++d_&1023)==0){Q(bQ>=N)K_;Q((d_&8191)==0){fB(a,(d_>>13)%6,T);jq K_;Q(i>=4){I df=Y_(i,cZ);I z bU(1,i-df+1);eB(a,z,z+df-1,df,0,T);jq K_;}}}I f6 bU(0,2);Q(f6 ji i>=2){ju,jL k0{gx(a,g);
}}E Q(f6==1&&i>=2){I f bU(1,i);I b b7];I dT=f;Z dz bX M_(e,f+1,iU){Q(!ha(a,b,e)||jB cM(e))K_;Z w=ck*dy(a,f+1,e)-jh*dB(a,f+1,e);Q(w<dz){dz=w;dT=e;}}D_(e,f-1,jd){Q(!g_(a,b,e)||jM cM(e))K_;Z w=jh*dB(a,e,f-1)-ck*dy(a,e,f-1);Q(w<dz){dz=w;dT=e;}}Q(dT>f){Z w,H,G;gH(a,f,1,dT,w,H,G);fq(a,f,1,dT,w,H,G);}E Q(dT<f){Z w,H,G;hd(a,f,1,dT,w,H,G);gy(a,f,1,dT,w,H,G);}}E Q(i>=3){I f bU(1,i-2);I e bU(f+2,i);Q(!gD(a,f,e))kf Z w,H,G;gG(a,f,e,w,H,G);k0{gz(a,f,e,w,H,G);}}ej=H_(1.,ej*.99985);}dV(a);}n_ v_<u>h6(){
v_<u>cR;cR.reserve(28);U_ ae{I dS;
B af;D gB;D aj;};C ae am[]={{0,F,0.,0.},{0,T,0.,0.},{4,F,0.,0.},{4,T,0.,0.},{2,F,0.,0.},{1,F,0.,0.},{3,F,.15,0.},{3,T,.15,0.},{3,F,.8,0.},{3,T,.8,0.},{3,F,2.5,0.},{3,F,.03,0.},};Z M=numeric_limits<Z>::H_();Z ab ks N=Z(65000)*H_(1,i-1);u ac;B aa=F;D az=bQ;O(C A_&q:am){Q(bQ-az>.14&&!cR iC)K_;u a;kW{Q(a.s<M){M=a.s;ac=a;aa=T;bS hq b5=jj;hM=T;}ab=H_(ab,a.s);Q(a.A)N=H_(N,a.cv);cR kj;}}Q(!cR iC){gS=M;D aB=D(jF(0,M-fm));D aA=D(jF(1,gn));dK=(M>cF||aB/aA>.82||D(cF-M)<.04*D(jF(1,ab-M)));
}Q(i<=500&&bQ<.85){A_ ai iF(u&t){Q(!t.A&&t jN){O(I W bX W<6&&t jN;++W){eB(t,1,i,cZ,W%3,T);Q(t.s<=cF)K_;fB(t,W%6,T);}}cR.pb(t);Q(t.A){dF(t);N=H_(N,t.cv);u P=t;fE(P,4,5);fF(P,10);cR.pb(P);dF(P);N=H_(N,P.cv);}};Z aw=iV?cu.s:M;B X=(!dK&&D(aw)*c4<.45);Q(bQ<.55){C u*ax=(!X&&aa)?&ac:o_;D ar=dK?1.25:(X?.38:.42);D ap=dK?.52:(X?.18:.22);D at=dK?.28:(X?0.:.09);D an=dK?1.1:.18;u ak,S;B ag=F;Q(hU(iV?cu.cv:N,ar,ap,at,an,ax,ak,&S,&ag)){ai(ak);Q(ag){cR.pb(S);Q(S.A)dF(S);}}}C u*ad=iV?&cu:(aa?&ac:o_);
Z ay=(ad!=o_)?ad->s:M;B Y=(!dK&&D(ay)*c4<.45);D as=dK?.85:(Y?.18:.22);D aq=dK?.26:(Y?0.:.09);D au=dK?.16:(Y?0.:.05);D ao=dK?.9:.12;u al,U;B ah=F;Q(hU(iV?cu.cv:N,as,aq,au,ao,Y?o_:ad,al,&U,&ah)){ai(al);Q(ah){cR.pb(U);Q(U.A)dF(U);}}C ae av[]={{5,F,.15,0.},{5,T,.15,0.},{5,F,.75,0.},{5,T,.75,0.},{5,F,2.2,0.},{5,F,.25,0.0005},{5,T,.25,0.0005},{3,F,.4,0.0006},};O(C A_&q:av){Q(bQ>.68&&!cR iC)K_;u a;kW{M=Y_(M,a.s);gS=M;cR kj;}}}Q(!iV&&!cR iC){iY;O(jn){hT(cR iI,1.5);Q(cR iI.A)dF(cR iI);
}}R cR;}n_ D hE(jR){D cP i0;D hh=dK?.65:.15;v_<D>N;N.reserve(i);bS{Q(i9==0)kf I W=dw b5[0];D dd=c1(cP,b,W)-hh*D(dZ(b,W))*c4;D fv=dd-hr b5;Q(fv>1e-7)N.pb(fv);}D P=0.00035;Q(!N iC){ne(N je,N je+N jC/2,N.end());D Y=N[N jC/2];D X=l_(H_(3.5,hC/2.8));P=Y/X;}D S iL v_<D>M;M.reserve(512);O(I es bX es<1400&&M jC<400;++es){ju;Q((es&1)==0||i9==0){I jL Q(kO>cF)kf I cI=bP km,cz=bP g+2]jP jY-iS;}E{I d=jH(0,Y_(6,i9)-1)]kL(r==g+1)kf I fL=(r<g)?g:(g+1);fp x=hK(a,r,fL);Q(x.eA&&a.s+x.w<=cF){D cG=dg(a.cv+x.H,a.cX+x.G,a.s+x.w)-iS;
}E Q(g+1 iW a_(r-(g+1))>=2){I f=Y_(r,g+1),e=H_(r,g+1);Q(gD(a,f,e)){Z w,H,G;gG(a,f,e,w,H,G);Q(kO<=cF){jY-iS;}}}}}f3=c_(P*1.15,8e-5,0.00085);D U=P;Q(M jC>=16){uz cQ=M jC/5;ne(M je,M je+cQ,M.end());U=M[cQ]/(-l_(.32));}R c_(.55*P+.45*U,6e-5,.0042);}I_ B gL(cb t)C{R fw&&gN>0&&t.A&&fT<.24&&D(t.cv)>=.9*D(gN)&&D(jF(0,t.s-gS))*c4<=.016;}template<class S>jk ia(jR,I f,I dP,I dM,S fM)C{Z dq=0,dU=0,ef=0,P=0,gf bX I M=0,dQ=Y_(dM-1,dP>0?i-f:f-1);M_(c,0,dQ){I e=f+c*dP,d ci];M=H_(M,c+dP*((dP>0?y iQ:v iQ)-f));
dQ=Y_(dQ,c+dP*((dP>0?v iQ:y iQ)-f));Q(M>dQ||c>dQ)K_;Q(dP>0){G_(m,cT iQ,cT[d+1])Q(jg>=f)R;}E{G_(m,c3 iQ,c3[d+1])Q(iT<=f)R;}dq+=dP*(i8*gf-jt*P);P+=i8;gf+=jt;Q(c==0)kf I k ci-dP];dU+=dP*(cy(d,k)-cy(k,d));ef+=dP*(cA(d,k)-cA(k,d));Q(c<M)kf I p=Y_(f,e),cB=H_(f,e),b=bP p],n=bP cB],cI=bP p j9,N=bP cB jz fM(p,cB,dq,dU+cy(cI,n)+cy(b,N)-cy(cI,b)-cy(n,N),ef+cA(cI,n)+cA(b,N)-cA(cI,b)-cA(n,N));}}jk h9(u&a,I f,I e,Z dq,Z dU,Z ef){reverse(a.h+f,a.h+e+1);gg(a,f,e);a.cv+=dU;a.cX+=ef;a.s+=dq;a.A=a.s<=cF;
}float hj[o*o jG D gY iK D ge bX unsigned hX[o*o jG n_ B ij(cb f,cb e,u&d9,D al,B reverse)C{I U[o],W[o],ag[o],cN bX cb p=reverse?e:f;cb cB=reverse?f:e;M_(k,1,i){kp cB.L[p.h[k]];I n=I(lower_bound(U+1,U+1+cN,cp)-U);ag[k]=n==1?0:W[n j9;U[n]=cp;W[n]=k;cN+=n>cN;}Q(cN==i)bZ I b bR,d bR,M[o],ae iO b[cN+1]=d[cN+1]=i+1;O(I n=cN,j=W[cN];n;--n,j=ag[j]){I af=p.h[j];b[n]=f.L[af];d[n]=e.L[af];}kd{M bW c;G_(k,b iI+1,b jb)ae[f.h[k]]=c;}A_ find iF(I j){W_(M[j]!=j){M[j]=M[M[j]];j=M[j];}R j;};kd G_(j,d iI+1,d jb){
ke find(c),cq=find(ae[e.h[j]]);Q(k!=cq)M[k]=cq;}U_ ak{Z dq=0,dU=0,ab=0,aa jZ P bX};ak ey iO I aj[o],ai[o],count bX B X bR;kd{I l=aj bW find(c);Q(b iI+1==b jb&&d iI+1==d jb)kf A_&cC=ey kg;Q(!X kg){X kg=T;ai[count j0 l;}Z di=0,fa bX A_ Y iF(cb S,I fY,I ah,I dh){M_(j,fY+1,ah){I cI=S.h[j j9,cO=S.h[j];cC.dU+=dh*cy(cI,cO);cC.ab+=dh*cA(cI,cO);Q(j==ah)K_;cC.dq+=dh*cr[cO]*(S cn j j9-S cn fY]);di+=dh*ct[cO];fa+=dh*cr[cO];}};Y(f,b iI,b jb,-1);Y(e,d iI,d jb,1);cC.dq+=(f cn b iI]+cC.aa)*fa+di*(f iE i]-f iE b jb j9);
cC.aa+=di;}D cP=dC(f.cv),dv=dg(f.cv,f.cX,f.s);B ad=F,ds bR;I N[o],size bX L_(j,count){I l=ai[j];A_&cC=ey kg;cC.P=cP*cC.dU-2.e-6*cC.ab-al*cC.dq;Q(cC.P<=1.e-13)kf ke size++;W_(k&&ey[N[k j9].P<cC.P){N[k]=N[k j9;--k;}N[k]=l;ds kg=T;}Q(!size)bZ A_ ac iF(){u cM;I k bX kd{B f7=ds[aj iI];C I*n=f7?d:b;C A_&am=f7?e:f;G_(j,n iI+1,n jb)cM.h[++k]=am.h[j];Q(c<cN)cM.h[++k]=f.h[b jb];}Q(k!=i)bZ dV(cM);Q(!cM.A||!em(cM))bZ D dA=dg(cM.cv,cM.cX,cM.s);Q(dA<=dv+1.e-13)bZ dv=dA;d9=cM;ad=T;kE};Q(!ac()&&size>1){
f_(ds,cN+1,F);L_(c,Y_(size,12)){I l=N iI;ds kg=T;Q(!ac())ds kg=F;}}R ad;}h_ V gd(u&a,D aT,D a4,D bM,B ag){Q(i<=1)R;D dR i0;D bd=0,bn bX bS L_(c,Y_(5,i9)){I d=dw b5 iI;D m=c1(dR,b,d);bd+=a_(m-c1(dR,d,b));bn+=H_(0.,m-gc b5);}D ax=dK?3.5:12.;Z aZ=jF(1,cF/125);A_ ab iF(Z q)->D{R(q<=cF)?0.:(ax*D(q-cF)*c4);};D fK=bQ;D az=H_(1e-4,aT-fK);D ej=a4;D bK=bM/H_(1e-12,a4);I aS jZ a0=1.,fL=.085;I aH=0,aA jZ aX iK I aO jZ bi=fK;u6 d_ bX A_ aU iF(Z H,Z G,Z w)->D{D aR iK{D p=D(H)*dR;Q(p>-.02&&p<.02)aR=p*(1.-.5*p);
E Q(1.+p>1e-12)aR=l_(1.+p);
E R i2
}R aR-D(w)*(1.+ge)*c4-2e-6*D(G);};A_ aj iF(Z H,Z G,Z w)->D{Z c9=kO;Q(!ag&&c9>cF)R i2 Q(ag&&c9>cF+aZ)R i2 R aU(H,G,w)-(ab(c9)-ab(a.s));};A_ al iF(D cG,Z bF)->B{Q(cG<=-1e20)bZ++aA;Q(bF<=cF)++aH;B by=(cG>=0.)||(cG>ej*gR[(ig++)&65535]);aS+=by&&cG<-1e-12;R by;};A_ bL jJ{R c1(dR,b,d)-i7;};A_ ap jJ{R D(Z(cx(b,d))>>44)*(1./2097152.);};A_ aL iF()->I{I dG ja kR R dG;D bx=ap(bP dG],bP dG+1]);L_(dj,5){I aQ ja D be=ap(bP aQ],bP aQ+1]);Q(be<bx){bx=be;dG=aQ;}}R dG;};W_(T){Q(aA>=1024){D bC=a.s*c4-.9992;
ge=c_(ge+.12*c_(bC*600.,-1.,1.),0.,3.);Q(ag){D bq=D(aH)/D(aA);Q(bq<.4)ax=Y_(300.,ax*1.35);E Q(bq>.85)ax=H_(1.2,ax*.85);Q(aH ji iV){a=cu;dR i0;}}Q(az>1.){D bJ=(aA*fL+2.)/(aS+2.);a0=c_(a0*x_(bJ,.095),.165,2.1);}aS bX aA bX aH bX}Q((++d_&255)==0){D now=bQ;Q(now>=aT||now>=c7)K_;D an=(now-fK)/az;ej=a4*x_(bK,an);Q(az>1.){fL=.11*x_(.05,an);ej*=a0;gY=ej;aX=(an>.1&&an<.96)?ej*(.4)/24.:0.;Q((d_&1023)==0){C i1*h=a.h;++aO;G_(k,1,i)++hX[(h[k]<<9)|h[k+1]];}}Q(an>.85)ag=F;Q(!ag&&a jN&&iV){a=cu;
dR i0;}Q(az>1.&&(d_&2047)ji an>=.26&&iV){u d9;Q(ij(cu,a,d9,c4*(1.+ge),B((d_/2048)&1))){et(d9);}}Q(now-bi>=.25&&now+.045<aT){C u*bp=(!a.A&&iV)?&cu:&a;Q(az>1.&&aO>0){D v=24./aO;bS jp{A_&count=hX iB;I eg=I(v*count+.5);ir(b,d,eg);count bX}aO bX}ga(bp->cv,bp);bi=now;}}Q(bd<.7*bn&&(b6 127)<45U){I q ja I f=0,e ks dq=0,dU=0,ef jZ dv=i2 A_ fM iF(I p,I cB,Z s,Z ey,Z gb){D d=aj(ey,gb,s);Q(d>dv){f=p;e=cB;dq=s;dU=ey;ef=gb;dv=d;}};ia(a,q,1,14,fM);Q(f&&al(dv,a.s+dq)){h9(a,f,e,dq,dU,ef);b3;}kf
}u3 aN=b6 127;Q(aN<6){ju,jL I cI=bP km,cz=bP g+2]jP i6;Q(al(cG,kO)){gx(a,g);b3;}}E Q(aN<23){I q=aL();I W=bP q],iX kf I aD jZ N=i2 fp a8;I a9=0,ba ks dz=0,aa=0,Y bX I dN j1;I bO=Y_(dN,5);u3 a6 bX L_(j,bO){I cQ;Q(j<2&&j<dN&&(b6 3)!=0){cQ=j;}E{D ay=cj;cQ=Y_(dN-1,I(ay*ay*dN));}Q(a6&(1U<<cQ)){cQ=j%dN;Q(a6&(1U<<cQ))kf}a6|=(1U<<cQ);I p,cB;Q(P){p=W;cB=dw[W][cQ];}E{p=el[U][cQ];cB=U;}I dn=cf p],ae=cf cB];Q(ae==dn+1)kf A_ bw iF(I bE,I bN){fp x=hK(a,bE,bN);Q(x.eA){D cG=aj(x.H,x.G,x.w);Q(cG>N){
N=cG;aD=1;a8=x;dz=x.w;}}};A_ bv iF(I eb,I eh){Q(eh i_ eh iW a_(eb-eh)>=2){I fh=Y_(eb,eh),fi=H_(eb,eh);Q(gD(a,fh,fi)){Z w,H,G;gG(a,fh,fi,w,H,G);i6;Q(cG>N){N=cG;aD=2;a9=fh;ba=fi j2;}}}};bw(ae,(ae<dn)?dn:(dn+1));bw(dn,(dn<ae)?(ae-1):ae);bv(ae,dn+1);bv(dn,ae-1);}Q(aD!=0 kw){Q(aD==1)h5(a,a8);E gz(a,a9,ba,dz,aa,Y);b3;}}E Q(aN<112){U_ aC{I f,c2,e;Z ak,m,q;I j=0,dO bX};X_ I aF=19;aC aK[aF],aJ{};I a3 jZ bm bX I am=0,ds ks aI=0,aG=0,aE=0,bf=a.s,aW=a.s;D dQ=i2 C Z aq=cF+(ag?aZ:0);C Z bg=aq+aZ;
I ao=0,bs jZ br=1.;I q=aL();B a2=((b6 255)<85U);A_ a1 iF(C aC&j,I dh){Q(j.j)h4(a,j.f,j.e,j.j,-j.c2,dh,j.q,j.ak,j.m);E Q(j.c2==-1&&j.e>j.f+1)gz(a,j.f,j.e,kN q,kN ak,kN m);E Q(j.c2<0)fQ(a,j.f,j.e,-j.c2,kN q,kN ak,kN m);E fq(a,j.f,dh<0?j.e+1-j.f-j.c2:j.c2,j.e,kN q,kN ak,kN m);};L_(S,aF){aC cw{};D N=-1e30,ah=i2 C B aM=a2&&S+1<aF;A_ ai iF(I f,I c2,I e)__attribute__((always_inline)){Z w;u6 at,au,av,aV=0,d1;Q(c2>0||f-c2==e){ke f-1,cq=k+a_(c2),end=c2>0?e:e-c2-1;Z fA=iJ k],n=iP k];w=(iP cq]-n)*(iJ end]-fA)-(iJ cq]-fA)*(iP end]-n);
iG jA,d=jU,cp=bP end];I p b7],cB=bP cq+1],aw=bP end jz at=cx(b,cB);
au=cx(d,aw);av=cx(cp,p);d1=at+au+av-cx(b,p)-cx(d,cB)-cx(cp,aw);}E{ke f-1,cq=k-c2,v=e-1,j=v-c2;Z f5=iJ cq]-iJ k],eb=iP cq]-iP k];Z bj=iJ j]-iJ v],eh=iP j]-iP v];Z bG=iJ v]-iJ cq],bH=iP v]-iP cq];w=bj*eb-f5*eh+(bj-f5)*bH+bG*(eb-eh);iG jA,d=jU,n=bP v],cp=js];I p b7],cB=bP cq+1],aw ci],fY=js jz at=cx(b,aw);au=cx(d,fY);av=cx(n,p);aV=cx(cp,cB);d1=at+au+av+aV-cx(b,p)-cx(d,cB)-cx(n,aw)-cx(cp,fY);}Z H=e8(d1),G=i1(d1);I ad=fs(d1);Q(S){C aC&cI=aK[S j9;Q(!(aI+H||aG+G||aE+w)||!(cI.ak+H||cI.m+G||cI.q+w))R;
}Z kV R;kZ{kJ{f,c2,e,H,G,w,0,ad};}jy=cG;Q(aM&&cG<0&&cG>-.005){I p=I(Z(at)>>44),cB=I(Z(au)>>44);kp I(Z(av)>>44),n=I(Z(aV)>>44);I a7=Y_(p,cB),bc=Y_(cp,n);I bA=Y_(0,Y_(a7,bc));I fU=Y_(0,Y_(H_(a7,bc),Y_(H_(p,cB),H_(cp,n))));D as=bA/2097152.,bB=fU/2097152.;eo-=as*.8+bB*.24;}Q(cG>=0)eo+=10;Q(eo>ah){ah=eo;N=cG;cw={f,c2,e,H,G,w,0,ad};}};A_ bl iF(I t,I j,I g,I dP){Q(t<1||j<1||H_(t,j)+g>i+1||a_(j-t)<=g)R;I p=bP t];Q(j<y[p]||j>v[p])R;M_(cC,1,8){I m=j+cC*dP;Q(m<1||m+g>i+1||a_(m-t)<=g)K_;I K=dP>0?m-1:m+g;
Q(dP>0?K+g>v[bP K]]:K-g<y[bP K]])K_;
Q(!il(a,m,t,j,g))kf
Z w,H,G;I ad jZ as bX ik(a,m,t,j,g,w,H,G,[&](I b,I d){Q(aM&&b&&d)as=Y_(as,ap(b,d));},&ad);Z kV kf kZ{kJ{m,-g,t,H,G,w,j,ad};}jy=cG+(cG>=0?10.:-.8*as);Q(eo>ah){ah=eo;N=cG;cw={m,-g,t,H,G,w,j,ad};}}};I W=bP q],iX K_;I ac j1;static_assert(fn<=32);u6 a5 bX L_(dj,(S?10:2)){Q(!S&&(dj>=ac||cw.c2))K_;Q(S&&dj){Q(cY[W]&&dp[U])P=!P;ac j1;}Q(S)ac=Y_(ac,10);D ay=cj;I cQ=Y_(ac-1,I(ay*ay*ac));Q(!S&&(b6 255)<240U){A_ bo iF(I cp){I M=P?q:cf el[U][cp]];I r=P?cf dw[W][cp]]:q+1;Q(r==M+1||(j_-1))R-1e6;
I p=bP M],cB=bP r],f=kl,e=bP M jz D eD=-.6*(P?ap(f,cB):ap(p,e))-4e-05*cp;Q((a5>>(cp+32*I(P)))&1)R-1e6;R eD;};D bt=bo(cQ);G_(c,1,2){kp Y_(ac-1,I(cj*cj*ac));Q(cp==cQ)kf D fk=bo(cp);Q(fk>bt){cQ=cp;bt=fk;}}}u6 bb=1ull<<(cQ+32*I(P));Q(a5&bb){kf}a5|=bb;I M=P?q:cf el[U][cQ]];I r=P?cf dw[W][cQ]]:(q+1);Q(r==M+1)kf __builtin_prefetch(&e6[(bP M]<<9)|bP r]],0,1);__builtin_prefetch(&e6[(kl<<9)|bP M+1]],0,1);Q(j_-1)kf{I J=Y_(M+1,r),cE=H_(M+1,r);I c5=Y_(cE-J-I(r<=M),4);I dk=1,dJ=1;O(I g=1;g<=c5&&(dJ<=c5||dk<=c5);++g){
Q(dk<=c5){
I f=J+g-1,e=cE+g-1;Q(e>i ku]])dk=c5+1;E{I cB ci],p b7];G_(m,cT[cB],cT[cB+1]){kp jg;Q(cp>=J&&cp<cE){dk=c5+1 jv}}cl{kp iT;Q(cp<cE)dk=H_(dk,cp-J+1);}Q(g>=dk)ai(J,-g,cE);}}Q(dJ<=c5){I f=J-g,e=cE-g;Q(f<1 ku]])dJ=c5+1;E{I cB ci],p b7];cl{kp iT;Q(cp>=J&&cp<cE){dJ=c5+1 jv}}G_(m,cT[cB],cT[cB+1]){kp jg;Q(cp>=J)dJ=H_(dJ,cE-cp);}Q(g>=dJ)ai(f,-g,e);}}}}Q(a2&&!S){I g bU(1,3);bl(r,M+1,g,1);bl(M+1-g,r-g,g,-1);}Q(r>M+1){I fv=r-1-M;I dk=(y[bP r]]<=M+1)?Y_(i-r+1,36):0;I dJ=(v[bP M]]>=r-1)?Y_(M,36):0;
Q(dk&&jM fz(M+1,r-1)<r)dk bX
Q(dJ&&jB fz(M+1,r-1)<r)dJ bX
Q(!(dk|dJ))kf
G_(k,M+1,r){
I p=jA;dk=Y_(dk,v[p]-k);dJ=Y_(dJ,k-y[p]);}G_(e,r,r+dk){I p ci];Q(y[p]>e-fv)K_;B ar=F;G_(m,cT[p],cT[p+1]){ke jg;Q(k>M&&k<r){ar kG}}Q(ar)K_;ai(M+1,fv,e);}O(I f=M;f>M-dJ;--f){I p b7];Q(v[p]<f+fv)K_;B ar=F;cl{ke iT;Q(k>M&&k<r){ar kG}}Q(ar)K_;ai(f,M-f+1,r-1);}}E{I J=H_(r,r+M-v[bP r]]);I cE=Y_(M-1,r+M-1-y[bP M]]);cE=jM fz(r,cE)-1;Q(J>cE||jB fz(cE+1,M)<=M)kf I eE iO eE[M+1]=i;O(ke M;k>J;--k){eE[k]=Y_(eE[k+1],k-y[jA]);Q(eE[k]<=J-r){J=k jv}}O(I e=r;e<=cE&&J<=cE;++e){I p ci];J=H_(J,e+M-v[p]);
cl{
ke iT;Q(k<=M)J=H_(J,k);}I c2=e-r+1;Q(e>=J&&c2<=eE[e+1])ai(r,c2,M);}}}Q(S){I dM=7;I J=H_(q+1-dM,1);O(jX e){jm{kv}D_(f,q,J){kX ai(f,q+1-f,e);}}}Q(S>0){iG bP q],d=bP q jz D bI=H_(0.,-bL(b,d));D bz=c_(N-bm+(N<0?.5*(ah-N):0.),0.,.004);D fu=(bz-bI-hj iB)*.15;hj iB+=float(fu);hS(b,d,dR);}bm=N;Q(!cw.c2)K_;aK[am j0 cw;a3+=cw.dO;aI+=cw.ak;aG+=cw.m;aE+=cw.q;B bD=am<aF&&am-ds<5&&dQ<0&&N>-.003&&a2&&ah>dQ-0.00068;Q(!bD){--am jv}a1(cw,1);I X jZ af=1.;D aB=1e30;I g=cw.c2;O(I k:{cw.j?cw.j-1:cw.f-1,cw.j?cw.j-g-1:(g<0?cw.f-g-1:cw.e-g),g<0?cw.e-1:cw.e,g<0?cw.e-g-1:0,cw.j?(cw.j<cw.f?cw.f-g-1:cw.f-1):0}){
Q(k<1||k>=i)kf
D n=ap(jA,bP k+1]);Q(n<aB){af=aB;X=q;aB=n;q=k;}E Q(n<af){af=n;X=k;}}Q(ao&&cf ao]+1==cf bs]){D d=br+8e-05;Q(d<aB-2e-05){af=aB;X=q;q=cf ao];}E Q(d<af){af=d;X=cf ao];}}br=af;ao bX Q(X>0&&X<i&&X!=q&&af<-0.0002){ao=bP X];bs=bP X jz}}D fx iK L_(c,ds){C A_&p=c+1==ds?aJ:aK iI;fx+=p.j?5:p.c2<0&&p.e>p.f-p.c2?4:3;}fx*=.25;B bh=ds&&al(dQ<0?dQ+ej*(.56)*Y_(5.,fx):dQ,aW);ds=bh?ds-1:0;W_(am>ds){a1(aK[--am],-1);}Q(bh){a1(aJ,1);b3;}}E Q(aN<115&&i>=6){I dG=aL();iG bP dG],n=bP dG jz I dL=0,dT=0,aP ks dz=0,aa=0,Y jZ N=i2
A_ bu iF(I p,I cB,B aY){I J=Y_(p,cB),cE=H_(p,cB);I c5=Y_(cE-J-I(aY?cB>p:cB<p),9);c5=Y_(c5,aY?J:i+1-cE);M_(z,2,c5){I bk=aY?1-z:0;I f=J+bk,e=cE+bk;Q(!g9(a,f,e,z))kf Z w,H,G;hc(a,f,e,z,w,H,G);i6;Q(cG>N){N=cG;dL=f;dT=e;aP=z j2;}}};Q(i9)bu(dG+1,cf jH(0,Y_(6,i9)-1)]],F);Q(dp[n])bu(dG,cf el[n][cs.cS(0,Y_(6,dp[n])-1)]],T);Q(aP!=0 kw){fQ(a,dL,dT,aP,dz,aa,Y);b3;}}E Q(i>=5){I q=aL();I dM=(gP>.02||fT>.05)?12:5;I J=H_(q+1-dM,1);I dL=0,dT ks dz=0,aa=0,Y jZ N=i2 O(jX e){jm{kv}D_(f,q,J){kX Z w,H,G;
gH(a,f,q+1-f,e,w,H,G);i6;Q(cG>N){N=cG;dL=f;dT=e j2;}}}Q(dL kw){fq(a,dL,q+1-dL,dT,dz,aa,Y);b3;}}}}V fF(u&a,I P){C I N[]={2,7,3,5,6,2,7,8,4,5,0,1};B S=(!dK&&D(a.s)*c4<.4);O(I q bX q<P b_;++q){I M=N[(iw++)%12];Q(S&&M==5)M=7;fB(a,M,F);}}V fE(u&a,I P,I S){Q(i<4)R;C I N[]={3,4,0,1,3,2,4,0};O(I q bX q<P b_;++q){ky N[q&7]:(q%3);eB(a,1,i,cZ,ft,F);}Q(i>28){C I U[]={46,78,128,56};O(I n bX n<S b_;++n){I M=Y_(i,U[n&3]);I z bU(1,i-M+1);ky N[(n+1)&7]:(n%3);eB(a,z,z+M-1,cZ,ft,F);}}}n_ V im(u&a,I Y){
Q(i<=5)R;
D cP i0;Z S=cF+jF(1,cF/200);I N=H_(8,i/4);I M bX O(I es bX es<Y*30&&M<Y;++es){I f bU(2,i-2);L_(dj,2){I P bU(2,i-2);Q(c1(cP,bP P j9,bP P])<c1(cP,bP f j9,bP f]))f=P;}I W=Y_(6,i-f);I X=es&3;Q(X==0){I z=1;W_(z<W&&y[bP f+z]]<v[bP f+z]]&&c1(cP,bP f jo],bP f+z])>=fW(bP f jo],.25)){++z;}I U b7 j9;Q(cY[U]>0){I d=dw[U][cs.cS(0,Y_(6,cY[U])-1)]kL(r>=f+z&&r<=f+N&&r jo iW c1(cP,kl,d)<fW(kl,.45)&&g9(a,f,r,z)){Z w,H,G;hc(a,f,r,z,w,H,G);Q(kO<=S&&G<=25000){fQ(a,f,r,z,w,H,G);++M;kf}}}}Q(X<=2){I z bU(1,W);
Q(f+2*z<=i){
I e bU(f+z,Y_(i-z+1,f+N));Q(g9(a,f,e,z)){Z w,H,G;hc(a,f,e,z,w,H,G);Q(kO<=S){fQ(a,f,e,z,w,H,G);++M;kf}}}}I e bU(H_(1,f-N),Y_(i,f+N));Q(a_(f-e)>=2){I fh=Y_(f,e),fi=H_(f,e);Q(gD(a,fh,fi)){Z w,H,G;gG(a,fh,fi,w,H,G);Q(kO<=S){gz(a,fh,fi,w,H,G);++M;}}}}}n_ V hs(u&dx,I,B){k3 R;fE(dx,jD?3:5,jD?8:16);fF(dx,jD?28:16);Q(bQ<c7)fE(dx,jD?2:4,2);Q(bQ<c7)fF(dx,jD?12:8);Q(dx.A)dF(dx);Q(iV&&dx.A b_){u d9;Q(gT(cu,dx,d9,F))dx=d9;Q(gT(cu,dx,d9,T))dx=d9;}Q(dr jC>=2&&dx.A b_){O(uz ev bX ev<dr jC b_;++ev){
u d9;Q(gT(dx,dr[ev],d9,(ev&1)!=0))dx=d9;}}Q(dx.A)dF(dx);}I_ I iz(cb t,I k)C{R t.h[k];}n_ B iu()C{I N[11]{},M[11]{},h[11]{},dv[11 jG jf N[eT[m]]|=1<<eS[m];b1 M_(l,gM iI,gX iI)M kg|=1<<c;D fk=-1e100;A_ fM iF(A_&&P,I j,I eZ,Z di,Z s,Z ey,Z gb)->V{Q(s>cF)R;Q(j>i){D cp=dg(ey,gb,s);Q(cp>fk){fk=cp;b1 dv bW h iI;}R;}I de=h[j j9;O(I cD=M[j]&~eZ;cD;cD&=cD-1){I p=z_(cD);Q(N[p]&~eZ)kf h[j]=p;P(P,j+1,eZ|(1<<p),di+ct[p],s+di*cr[p],ey+cy(de,p),gb+cA(de,p));}};fM(fM,1,0,0,fm,0,0);Q(!dv[1])bZ b1 printf("%d%c",dv iI,c==i?'\n':' ');
kE}n_ V h8(u&ab)C{I S[o],P iO bS{S b5=gM b5;P b5=gX b5;}L_(c,eY){I dJ=eX iI,dk=eX[eY-c j9;jf{iG eS[m],d=eT[m];Q(b==dJ)S iQ=H_(S iQ,S b5+1);Q(d==dk)P b5=Y_(P b5,P iQ-1);}}L_(dS,4){B N=dS&1,aa=dS>=2;I d2 bR,W[o],M[o],X bR;jf++d2[N?eS[m]:eT[m]];bS{W b5=N?i+1-P b5:S b5;M b5=N?i+1-S b5:P b5;Q(W b5>M b5||W b5<1||M b5>i)R;++X[M b5];}u U;b1{I Y=i;Q(!aa){I count bX M_(l,c,i){count+=X kg;Q(count==l-c+1){Y=l jv}}}I p bX bS Q(!d2 b5&&W b5<=c&&c<=M b5&&M b5<=Y){Q(!p){p=b;kf}Z fu=jh*cr[p]-ct[p]*ck;
Q(N)fu=-fu;
Q((aa&&M b5!=M[p])?M b5<M[p]:fu<0||(fu ji M b5<M[p]))p=b;
}Q(!p)K_;U.h[N?i+1-c:c]=i1(p);--X[M[p]];d2[p]=-1;jf{iG eS[m],d=eT[m];Q(N?p==d:p==b)--d2[N?b:d];}Q(c==i){dV(U);Q(U.A){ab=U;R;}}}}}n_ V is(){id();ip();Q(i==1){printf("1\n");R;}Q(i<=10&&iu())R;ix();Q(gQ==i){u ah;b1 ah.h[y iI]=i1(c);cc{Q(g>1)putchar(' ');printf("%d",ah jT);}putchar('\n');R;}h7();A_ cR=h6();Q(cR iC){u a;cc ca=i1(eX[km);dV(a);cR kj;}Q(!iV){iY;O(jn){D as=Y_(c7-.15,bQ+1.8);hT(cR iI,as);Q(cR iI.A)dF(cR iI);}}cb am=iV?cu:cR[0];ga(am.cv,&am);Q(i<=cZ&&iV){u ae=cu;eB(ae,1,i,i,0,F);
D aq=hE(cu);gd(ae,Y_(1.8,c7),aq*1.4,aq*.02,T);Q(iV){u dx=cu;eB(dx,1,i,i,0,F);}}E{t_(cR je,cR.end(),[&](cb f,cb e){Q(f.A!=e.A)R f.A>e.A;Q(!f.A)R f.s<e.s;R dg(f.cv,f.cX,f.s)>dg(e.cv,e.cX,e.s);});B aa=(jD&&gP<.02&&(dK||D(iV?cu.s:gS)*c4>=.45));
v_<u>P;uz aw=aa?2:3;I aD=H_(1,I((i-1)*.86));O(C A_&c8:cR){B af=F;O(C A_&t:P){Q(he(c8,t)>=aD){af kG}}Q(!af)P.pb(c8);Q(P jC>=aw)K_;}Q(P iC)P.pb(cR[0]);O(A_&t:P){Q(t.A){fE(t,4,2);fF(t,8);dF(t);}}D S=hE(iV?cu:P[0]);D ag=.13;D now=bQ;Q(now<ag&&P jC>1){D az=(ag-now)/D(P jC);O(uz Y bX Y<P jC;++Y){A_&t=P[Y];B ac=(Y ji gL(t));D aF=ac?Y_(S*.88,f3*.95):(S*(aa?.9:1.));D aG=ac?Y_(S*.28,f3*.3):(S*(aa?.32:.34));gd(t,bQ+az,aF,aG,T);Q(!t.A&&t jN){eB(t,1,i,cZ,1,T);fB(t,2,T);}Q(t.A){fE(t,3,6);fF(t,8);
dF(t);}}Q(dr jC>=2&&iV){u cO=cu;O(uz ev bX ev<dr jC;++ev){u ai;Q(gT(cO,dr[ev],ai,(ev&1)!=0))cO=ai;}}}u M=iV?cu:P[0];ga(M.cv,&M);D ap kU;D aj=4.36;D ao=4.6;Q(bQ<aj){gd(M,aj,ap*.58,ap*.16,T);Q(iV)M=cu;fE(M,4,12);fF(M,12);Q(M.A)dF(M);ga(M.cv,&M);}Q(bQ<ao){Q(iV&&dg(cu.cv,cu.cX,cu.s)>dg(M.cv,M.cX,M.s)jw){M=cu;}D aE kU;D an=gY>0.?gY:aE*.16;gd(M,ao,an,an*.18,T);Q(!M.A&&iV)M=cu;Q(M.A)dF(M);}Q(iV b_){u at=cu;hs(at,0,T);Q(iV&&bQ+.045<c7)ga(cu.cv,&cu);}I W=1;I ab bX I ak=H_(3,i/55);I au=H_(7,i/22);
I av=H_(8,i/14+3);I X=ak;W_(iV b_-.018){D aA=gA;u U=(W%3 ji dr jC>=2)?dr[cs.cS(0,I(dr jC)-1)]:cu;im(U,X);D ar=Y_(c7,bQ+(jD?.22:.15));gd(U,ar,S*(jD?.42:.28),S*.015,T);Q(!U.A&&U jN b_){C I aB[]={5,7,2,0,7,5};eB(U,1,i,cZ,W%3,T);Q(U jN)fB(U,aB[W%6],T);}k3 K_;Q(em(U)){hs(U,W,(W&1)==1);}++W;Q(gA>aA jw){X=ak;ab bX u aC=cu;hs(aC,W++,F);}E{++ab;B ad=(jD&&ab>=2&&!gL(cu)&&D(cu.s)*c4>=.48);X=Y_(ad?av:au,X+(ad?2:1));}}}u N=iV?cu:gO;dV(N);Q(!N.A&&gO.A){N=gO;dV(N);}Q(!N.A&&!cR iC)N=cR[0];Q(!N.A)h8(N);
{B fH bR;I al iO I ay bX cc{I d=N jT;Q(d i_ d iW!fH iQ)fH iQ=T;E N jT bX}jp Q(!fH iQ)al[ay j0 d;O(I g=1,ax bX g<=i;++g){Q(N jT==0)N jT=i1(al[ax++]);}}cc{Q(g>1)putchar(' ');printf("%d",N jT);}putchar('\n');fflush(stdout);}};}
int main(){static h1 iv;iv.is();return 0;}
