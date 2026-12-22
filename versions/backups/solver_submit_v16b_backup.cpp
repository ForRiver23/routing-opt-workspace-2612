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
#define bO a.i[
#define bP cL.cK()
#define bQ M_(b,1,g)
#define bR [o]{}
#define bS [b]
#define bT .cp[
#define bU i1(da);H=fd(da);Q(dR)*dR=fy(da)
#define bV =ct.cT
#define bW ]*cs[
#define bX =(n<<6)+Z_(cD)
#define bY [c]=
#define bZ =0;
#define b0 M_(c,1,g)
#define b1 =bO h+1];Q(cU bS.cN(d)||h+1>v bS||h<y[d])N_;Z w=cu[d]*cs bS-cu bS
#define b2 a.cw+=H;a.cX+=G;a.A=(a.s<=cG)
#define b3 ct.dl()&
#define b4 a bT
#define b5 &&bP<c6
#define b6 bO f
#define b7 chrono::steady_clock::
#define b8 1./H_(1000.,D(eK)+65000.*(g-1))
#define b9 R F;
#define b_ .size
#define ca bO cr
#define cb M_(h,1,g)
#define cc =(cz(cJ,d)+cz(d,b)+cz(b,cA))-(cz(cJ,b)+cz(b,d)+cz(d,cA))
#define cd dU=dF(a.cw);Q(a.A)ew(a)
#define ce [ca+1]]<v[ca+1]]&&c1(cR,ca],ca+1])>=f1
#define cf cD=cU bS.n[n];W_(cD)
#define cg cu bS*cs[d]
#define ch =bO e
#define ci ct.d8()
#define cj cs bS
#define ck bO h]
#define cl C u&
#define cm I b=
#define cn =(cB(cJ,d)+cB(d,b)+cB(b,cA))-(cB(cJ,b)+cB(b,d)+cB(d,cA))
#define co a.cW[
#define iF M_(cE,cx,g){fk+=e8[cE];Q(fk>cE-cx+1)b9 Q(fk==cE-cx+1){f0=cE;K_;}}
#define iG .empty()
#define iH [c].second
#define iI .cV[
#define iJ =[&]
#define iK alignas(64)
#define iL [d]
#define iM v bS
#define iN =0.;
#define iO cD&=cD-1;
#define iP =df(a.cw,a.cX,a.s);
#define iQ G_(m,dB[p],dB[p+1])
#define iR cI.el()
#define iS [m]];Q(unsigned(k-L-1)<unsigned(eR)){aq=T;K_;}
#define iT [c]
#define iU a iI
#define iV cv.A
#define iW <=g&&
#define iX -1e30;
#define iY *Q_(I)
#define iZ [(b<<9)|d]
#define i0 S_ X_ I
#define i2 =aV(aH+H,aF+G,aD+w)+(a4+ac)*aY-(ab(c8)-ab(be));Q(cH>dT&&c8<=ap)
#define i4 t_(cS.begin(),cS.end(),[](cl f,cl e){R f.s<e.s;})
#define i5 [o];
#define i6 M_(k,N[e],dv[e])
#define i7 a.cp bS
#define i8 +1]
#define i9 bV(1,g-1)
#define i_ y bS
#define ja cu iL
#define jb cY bS
#define jc >=1&&
#define jd L_(m,eJ)
#define je =dF(a.cw);
#define jf P;Q(cH<-1e-9)L.pb(-cH)
#define jg bO q i8;B N=(cY[U]>0)&&(dp[S]==0||(b3 1))
#define jh [c i8
#define ji -1]
#define jj D cH=ai(H,G,w)
#define jk .115*(fm bS+fg iL)-.75*(g1 bS+g0 iL)
#define jl .begin()
#define jm b4 dX[m]]
#define jn M_(d,1,g)
#define jo cu bS
#define jp I_ V
#define jq Q(c8>cG)cH=Y_(-1e-12,cH+(1.-.15)*ab(c8));D er
#define jr ==0&&
#define js G_(m,dA[dc],dA[dc i8)--d7[dX[m]];
#define jt ++]=
#define ju b_()
#define jv bY d6 iT>0?c_(ac/d6 iT,1./c4,c4)
#define jw bO j
#define jx cs iL
#define jy bO k]
#define jz a.d_.
#define jA I h i9;cm ck
#define jB +1e-13
#define jC Q(jb==0)N_;I d=dx bS[ct.cT(0,Y_(5,jb)-1)
#define jD ;J=H_(J,q+1+y iL-e);G_(l,dn iL,dn[d i8)
#define jE uz c bZ c<Y_<uz>(3,cS ju)&&!iV;
#define jF a.ea.
#define jG cU bS.
#define jH g>=300
#define jI r=b4 d];
#define jJ ag[k]=T;Y[P jt k
#define jK >=3||(x.K>0&&j<x.eO[x.K ji+3)
#define jL bO r ji
#define jM L_(n,8)
#define jN [b i8
#define jO I d ch]jD{I k=b4 dW[l]];Q(k<=q)J=H_(J,k+1);}D_
#define jP a.s<=cG
#define jQ +z ji
#define jR H_<Z>
#define jS cU iL.cN(b)
#define jT ;Z H cc;Z G cn;
#define jU e5=d5?0.:cR;D e6=d5?0.:2e-6
#define jV cl a
#define jW ;K_;
#define jX ]{};
#define jY .i[h]
#define jZ q=eW()
#define j0 ];Q(dQ==0)K_;I aF bV(0,Y_(3,dQ-1));B am=
#define j1 r>L&&y[bO r]]>L+1&&v[bO L]]<r
#define j2 .s>cG
#define j3 iJ(I b,I d)
#define j4 q!=0&&(unsigned char)(q)<=
#define j5 bZ D
#define j6 h ji
#define j7 =N?cY[U]:dp[S]
#define j8 ;dC=w;aa=H;Y=G
#define j9 i1 gn i5 L_(j,z)gn[j]=b6+
#define j_ I fx=c*eP;M_(l,1,g)fb[fx+
#define ka clear()
#define kb ];D P iN Q(f iW cE iW cU[cE].cN(f))P+=
#define kc I e=q+1;e<=Y_(g,q+dP)&&J<=q;++
#define kd b4 dW[m]]
#define ke D cH=df(a.cw+H,a.cX+G,a.s+w)
#define kf c1(cR,b,d)
#define kg M_(c,0,cP)
#define kh I d7 bR;B eF bR;I e8 bR;
#define ki aw=an;m_(ax,W,de iY);d2=
#define kj I fz=(cY[1]>0||cY[g]>0)?
#define kk I cq=
#define kl N_;
#define km H_(i_,y iL-1)
#define kn I d bX;Q(d jc d<=g)
#define ko a.s+=e9;b2;
#define kp cr<g&&(cr-h+1)<
#define kq I fj bZ fj<2&&dc==-1;++fj
#define kr =(c<K)?
#define ks [l]
#define kt bZ Z
#define ku -e6*cB
#define kv -dL[f*c9+
#define kw I k=
#define kx [cZ]
#define ky R T;
#define kz .pb(a);Q(a.A)dI(a)
#define kA dx bS[ct.cT(0,Y_(6,jb)-1)]
#define kB O(I h=1;h<=g;)
#define kC L_(c,de)
#define kD unsigned(cq-J)<unsigned
#define kE dD=df(c7.cw,c7.cX,c7.s)
#define kF I c bZ c<
#define kG -dL[q*c9+
#define kH ;m<c4;++m
#define kI G_(h,1,g)
#define kJ I p=
#define kK =c5?
#define kL .eG-dk*D(fN);Q(L.fh>0)cI+=c5?c1
#define kM &&ak(M,a.s+dC)
#define kN O(I cx bZ cx<6&&P<U;++cx)
#define kO Y_(iM,v iL-1)
#define kP dT=cH;dt=P+1;aX=c8;aI=
#define kQ L_(l,x.K)
#define kR dH*.5
#define kS dg*j.
#define kT c8=a.s+w;Q(c8>bf||(!aL&&c8>ap))
#define kU gy=dE(a,f,f+z-1);Z fT=dz
#define kV =gQ(L)?Y_(P,f8*1.15):P
#define kW Q((b3 7)==0)
#define kX ;Q(q iW e iW cU[e].cN(q))P+=
#define kY Q(hL(q.dV,q.ae,q.gG,q.ai,a))
#define kZ D U=dH;u1 ah bZ Q(am>kR)
#define k0 Q(w<=0||ci<e_(-D(w)/em))
#define k1 Q(L[q]==ac)kl I cE=cA[q
#define k2 Q(L[f]!=ac)kl I e=cA[f
#define k3 Q(bP>=c6)
namespace{using namespace std;using I=int;using D=double;using Z=int64_t;using i3=int32_t;using i1=int16_t;using u6=uint64_t;using u3=uint32_t;using u1=uint8_t;using uz=size_t;
X_ I o=512;X_ D c6=4.68;U_ hE{b7 time_point fP;D hM;S_ D hN(){timespec L{};Q(clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&L)==0)R D(L.tv_sec)+D(L.tv_nsec)*1e-9;R chrono::duration<D>(b7 now().time_since_epoch()).count();}hE():fP(b7 now()),hM(hN()){}I_ D cK()C{D L=hN()-hM;D M=chrono::duration<D>(b7 now()-fP).count();R H_(L,M*.6);}};U_ hF{u6 t;explicit hF(u6 h0=0x9e3779b97f4a7c15ULL):t(h0?h0:1ULL){}I_ u6 hU(){u6 p=t;p^=p<<13;p^=p>>7;p^=p<<17;t=p;R p;}I_ u3 dl(){R u3(hU()>>32);}I_ I cT(I J,I cF){
R(cF<=J)?J:(J+I((u6(dl())*u3(cF-J+1))>>32));}I_ D d8(){R D(hU()>>11)*(1./9007199254740992.);}};U_ iK fr{u6 n[8 jX jp ka{s_(n,0,Q_(n));}jp hK(I J,I cF){I f=J>>6,e=cF>>6;u6 M=(1ULL<<(J&63))-1,L=(~0ULL)<<(cF&63);Q(f==e)n[f]&=M|L;E{n[f]&=M;G_(c,f+1,e)n bY 0;n[e]&=L;}}jp eg(I cO){n[cO>>6]|=(1ULL<<(cO&63));}jp eN(I cO,B g6){u6 K=1ULL<<(cO&63);Q(g6)n[cO>>6]|=K;E n[cO>>6]&=~K;}I_ B cN(I cO)C{R(n[cO>>6]>>(cO&63))&1ULL;}jp operator|=(C fr&fF){L_(c,8)n iT|=fF.n iT;}I_ B hS(C fr&fF)C{u6 eL bZ
L_(c,8)eL|=(n iT&fF.n iT);
R eL!=0;}I_ I count()C{I q bZ L_(c,8)q+=P_(n iT);R q;}I_ I fE(I J,I cF)C{Q(J>cF)R cF+1;I L=J>>6;u6 K=n[L]&(~0ULL<<(J&63));W_(!K){Q(++L>=8||(L<<6)>cF)R cF+1;K=n[L];}kw(L<<6)+Z_(K);R(k<=cF)?k:(cF+1);}};I_ Z g4(Z f,Z e){X_ Z hA=(1LL<<61);R f>=hA-e?hA:f+e;}U_ h4{S_ X_ uz hz=1<<16;char en[hz];uz cO=0,c2 bZ I_ char eW(){Q(cO>=c2){c2=fread(en,1,hz,stdin);cO bZ Q(c2==0)R 0;}R en[cO++];}I_ Z el(){char jZ;W_(j4' ')jZ;Z d bZ W_(q>='0'&&q<='9'){d=d*10+(q-'0');jZ;}R d;}I_ i3 ht(){char jZ;W_(j4' ')jZ;
i3 N bZ W_(q>='0'&&q<='9'){N=N*10+(q-'0');jZ;}i3 M=0,L bZ Q(q=='.'){jZ;W_(q>='0'&&q<='9'){Q(L<3){M=M*10+(q-'0');++L;}jZ;}}W_(L<3){M*=10;++L;}R N*1000+M;}};U_ h7{i0 gv=520;i0 gu=140000;I fe[gv],ej[gv],hW[gv],cr[gv];I dG[gu],cA[gu];D dP[gu];I eq=0,cP bZ V ii(I eC){cP=eC;eq bZ s_(fe,-1,cP iY);}jp hb(I b,I d,D q){Q(eq+2>=gu)R;dG[eq]=d;dP[eq]=q;cA[eq]=fe bS;fe bS=eq++;dG[eq]=b;dP[eq]iN cA[eq]=fe iL;fe iL=eq++;}B hI(I t,I j){s_(ej,-1,cP iY);I M=0,L bZ ej[t]bZ cr[L jt t;W_(M<L){cm cr[M++];
O(I m=fe bS;m!=-1;m=cA[m]){
Q(dP[m]>1e-9&&ej[dG[m]]==-1){
ej[dG[m]]=ej bS+1;cr[L jt dG[m];}}}R ej[j]!=-1;}D hO(I b,I j,D ge){Q(ge<=1e-9||b==j)R ge;O(I&m=hW bS;m!=-1;m=cA[m]){I d=dG[m];Q(dP[m]<=1e-9||ej iL!=ej bS+1)kl D di=hO(d,j,Y_(ge,dP[m]));Q(di<=1e-9)kl dP[m]-=di;dP[m^1]+=di;R di;}R 0.;}D in(I t,I j){D gN iN W_(hI(t,j)){m_(hW,fe,cP iY);W_(D ge=hO(t,j,1e30))gN+=ge;}R gN;}};U_ h6{hE cL;hF ct{202612182291ULL};I g=0,eJ kt gt=0,cG kt fs=0,gs=0,g9 kt eK j5 hD=0.,ha=0.,c3 iN i3 hC bR;Z cu bR,cs bR,hr bR;iK i3 fu bR,fH bR;I gR bR,g2 bR;I y bR
,v bR;I eX[5005]{},eY[5005 jX iK u6 fb[o*o jX I eP bZ fr cU[o],eM[o],gH i5 I hc bR,hG bR;D hH iN i1 dW[o*o]{},dX[o*o jX i3 ds[o i8{},dA[o i8{};i3 dn[o i8{},dB[o i8{};I e2 bR,e3=0,iD bR;D e1 bR,fS bR;I gq bR;Z g8 bR,gr bR,hy bR;iK D g7[o*o jX I hv bR;B hR=F;h7 fa;B dN=F;B im=F;I gV j5 gU iN D fY iN i0 c9=505;D dL[c9*c9 jX D f6[c9]{},f7[c9 jX I eU[c9]{},hn[c9 jX I fp bR,hs bR;B fB=F;D f5 iN Z gS kt gX j5 f8=0.00035;i0 ft=18;I dx[o][ft]{},cY bR;I eo[o][ft]{},dp bR;D g0 bR,g1 bR;U_ h8{
I b,d;D fC;};h8 hq[2*o*ft jX D hw bR;D fg bR;D gh bR,fm bR;pair<D,I>eT[o]i5 D gW[65536 jX u3 il bZ u3 iB bZ i0 h5=504;i0 gw=504*504;D d9[2][gw];u1 gm[2][gw];I d3 bR,ed bR;U_ gz{i1 c,l;i1 fh;i3 is;Z gK;D eG;};v_<gz>eZ i5 u3 gZ[gw jX i3 hp[2][gw jX u3 gd=1;i0 cZ=13;D eS[1<<cZ]kx;Z f2[1<<cZ]kx;u1 hl[1<<cZ]kx;Z gP[1<<cZ];I gO[1<<cZ];U_ u{i1 i bR;i1 cp bR;iK i3 cV bR;iK i3 cW bR;fr d_,ea;Z s kt cw kt cX bZ B A=F;};u cv;u gT;D gF=-1e100;i0 hB=6;v_<u>dr;S_ I_ i3 fd(u6 eI){R i3(((eI+32768)>>16)<<12)>>12;
}S_ I_ I fy(u6 eI){R int8_t((eI+(1ULL<<35)+32768)>>36);}jp iw(I b,I d,I cq){A_&eI=fb[b*eP+d];eI=(eI&~(255ULL<<36))|(u6(cq)<<36);}I_ u6 cy(I b,I d)C{R fb[b*eP+d];}I_ i3 cz(I b,I d)C{R i3((cy(b,d)>>16)&131071);}I_ i3 cB(I b,I d)C{R i3(cy(b,d)&65535);}I_ D c1(D gA,I b,I d)C{R gA*cz(b,d)-2e-6*cB(b,d);}I_ D dF(Z cw)C{Q(ha<=0.)R 0.;Z L=eK+cw;R(L>0)?(1./D(L)):1.;}I_ D df(Z cw,Z cX,Z s)C{D M iN Q(ha>0.){Z L=eK+cw;Q(L<=0)R-1e90-D(s)*c3;M=l_(D(L));}R M-D(s)*c3-2e-6*D(cX);}I_ Z dz(jV,I f4,I ef)C{
R(f4>ef)?0:Z(iU ef]-iU f4 ji);}I_ Z dE(jV,I f4,I ef)C{R(f4>ef)?0:Z(co ef]-co f4 ji);}V ij(){L_(c,65536){D b=(D(c)+.5)/65536.;gW bY l_(b);}O(I c=65535;c>0;--c){I l bV(0,c);w_(gW iT,gW ks);}}n_ V iu(){h4 cI;g=I(iR);eP=((g+8)&~15)+8;gt=iR;cG=iR;fs bZ eK bZ b0{hC bY cI.ht();cu bY iR;cs bY iR;hr bY iR;fu bY i3(cu iT);fH bY i3(cs iT);eK+=hC iT;fs+=gt*cs iT+cu iT*hr iT;fS bY D(cu iT)/D(cs iT);}gs=cG-fs;hD=D(eK)*.001;ha=hD+100.*(g-1);c3=1./D(cG);b0{j_ l]=u6(cI.ht())<<16;}b0{j_ l]|=cI.ht();
}eJ=I(iR);jd{cm I(iR);I d=I(iR);eX[m]=b;eY[m]=d;jG eg(d);}b0{gR bY y bY I(iR);g2 bY v bY I(iR);}}n_ V hu(){I M bR;bQ{jM{u6 cf{kn++M iL;iO}}}e3 bZ b0{Q(M iT==0)e2[e3 jt c;}L_(L,e3){cm e2[L];iD bS=L;jM{u6 cf{I d bX;Q(d jc d iW--M iL==0)e2[e3 jt d;iO}}}D_(cO,e3-1,0){cm e2[cO];jM{u6 cf{kn cU bS|=cU iL;iO}}}b0 eM iT.ka;bQ{jM{u6 cf{kn eM iL.eg(b);iO}}}}I_ Z hV(I b,I d)C{Q(jG cN(d))R cg;Q(jS)R ja*cj;Z f=cg,e=ja*cj;R(f<e)?f:e;}I_ Z d4(I b,I d)C{R cg-hV(b,d);}n_ B h1(){B ex=F;I c0 i5 bQ{
s_(c0,0,(g+2)iY);jM{u6 cD=eM bS.n[n];W_(cD){I f bX;Q(f jc f<=g)++c0[y[f]];iO}}I U=0,L=i_;D_(N,g,1){U+=c0[N];Q(U>0&&N+U>L)L=N+U;}Q(L>i_&&L<=iM){i_=L;ex=T;}s_(c0,0,(g+2)iY);jM{u6 cf{I cE bX;Q(cE jc cE<=g)++c0[v[cE]];iO}}I S=0,M=iM;M_(P,1,g){S+=c0[P];Q(S>0&&P-S<M)M=P-S;}Q(M<iM&&M>=i_){iM=M;ex=T;}}R ex;}n_ V iC(){hu();I M[o],ab i5 L_(ec,12){Q(ec>0&&bP>.22)K_;B ex=h1();M_(f,1,g){s_(M+f,-1,(g-f+1)iY);b0{Q(y iT>=f){ab bY M[v iT];M[v iT]=c;}}I W bZ fr aj;M_(e,f,g){O(cm M[e];b!=-1;b=ab bS){
++W;aj.eg(b);}Q(W==e-f+1&&W<g){M_(l,1,g){Q(aj.cN(l))kl Q(y ks>=f&&y ks<=e&&e+1<=v ks){y ks=e+1;ex=T;}Q(v ks<=e&&v ks>=f&&f-1>=y ks){v ks=f-1;ex=T;}}}}}B ah=F;bQ{I aq=iM;jn{Q(b!=d&&aq<=y iL&&!jG cN(d)&&!jS){jG eg(d);ah=T;}}}Q(ah){hu();ex=T;}Z N bZ bQ{M_(d,b+1,g)N=g4(N,hV(b,d));}g9=N;Z eH=gs-N;Q(eH>=0){B S=F;bQ{M_(d,b+1,g){Q(jG cN(d)||jS)kl Z am=cg;Z an=ja*cj;Q(am-an>eH){cU iL.eg(b);S=T;}E Q(an-am>eH){jG eg(d);S=T;}}}Q(S){hu();ex=T;}}I ag bZ b0{Q(y iT==v iT)++ag;}Q(ag==g||!ex)K_;
}h1();Z L=gs-g9;B U=(L>=0&&L<jR(1,g9/3));I Y bZ dA[1]bZ bQ{gH bS.ka;hc bS bZ hG bS bZ}i1 ak bR;bQ{Q(U&&(b&7)jr bP>.24)U=F;dA bS=Y;jn{Q(b==d)kl B ai=jG hS(eM iL);Q(jG cN(d)&&!ai){dX[Y jt i1(d);++ak iL;}I et=km;I es=kO;Q(!jS&&!ai&&et<=es){B eD=T;Q(U){Z P=d4(b,d);Q(P>L){eD=F;}E{M_(n,1,g){Q(n==b||n==d)kl B ac=!jG cN(n)&&!cU iL.cN(n)&&(y[n]<=es-1);B ad=!eM bS.cN(n)&&!eM iL.cN(n)&&(v[n]>=et+2);Q(!ac&&!ad){eD=F jW}X_ Z aa=(1LL<<61);Z ao=ac?g4(d4(n,b),d4(n,d)):aa;Z ap=ad?g4(d4(b,n),d4(d,n)):aa;
P=g4(P,Y_(ao,ap));Q(P>L){eD=F jW}}}}Q(eD){gH bS.eg(d);++hc bS;++hG iL;}}}}dA[g i8=Y;ds[1]bZ jn ds[d i8=ds iL+ak iL;i3 af i5 m_(af,ds,(g+1)*Q_(i3));bQ{G_(m,dA bS,dA jN){I d=dX[m];dW[af iL jt i1(b);}}I fi=ds[g i8,X=dA[g i8;bQ{dn bS=fi;dB bS=X;G_(c,ds bS,ds jN){I d=dW iT;Q(v iL>i_)dW[fi jt i1(d);}G_(c,dA bS,dA jN){I d=dX iT;Q(iM>y iL)dX[X jt i1(d);}}dn[g i8=fi;dB[g i8=X;gV kt ae kt al bZ b0{Q(y iT==v iT)++gV;ae+=cU iT.count();al+=hc iT;}gU=D(gV)/H_(1,g);fY=(g>1)?(2.*D(ae)/(D(g)*(g-1))):1.;
hH=D(al)/H_(1,g);im=(fY<.48&&gU<.06);ik();}I_ Z hQ(Z M,Z N)C{I J=1,cF=g,L bZ W_(J<=cF){I fD=(J+cF)>>1;I n=gq[fD];Q(cu[n]*N<=M*cs[n]){L=fD;J=fD+1;}E{cF=fD-1;}}R N*g8[L]+M*(gr[g]-gr[L]);}n_ V ik(){b0 gq bY c;t_(gq+1,gq+g+1,[&](I f,I e){Z L=cu[f bW e],M=cu[e bW f];R(L!=M)?(L<M):(f<e);});g8[0]bZ gr[0]bZ b0{I n=gq iT;g8 bY g8[c ji+cu[n];gr bY gr[c ji+cs[n];}bQ{hy bS=hQ(jo,cj);}bQ{g7[(b<<9)|b]iN M_(d,b+1,g){Z cE=hQ(jo+ja,cj+jx)-hy bS-hy iL;D g6=(cE>0)?(D(cE)*c3):0.;g7 iZ=g6;g7[(d<<9)|b]=g6;
}}}I_ D ih(I b,I d)C{R g7 iZ;}I_ Z hT(jV,I b,I d)C{I et=H_(1,km);I es=Y_(g-1,kO);Q(et>es)R(1LL<<60);I cM=i7,jI I f=(cM<r)?cM:r;I e=(cM<r)?r:cM;Z X=co g];Z ab=cj*iU cM ji+jo*(X-co cM])+jx*iU r ji+ja*(X-co r])-((cM<r)?(cg):(ja*cj));Z ac=X-cj-jx;Z g5=jo+ja,fO=cj+jx,ad=cg;A_ P iJ(I h)->Z{I ef=h-1;Z U=0,W bZ Q(f<=ef){++ef;I Y=b6];U-=cu[Y];W-=cs[Y];}Q(e<=ef){++ef;I aa ch];U-=cu[aa];W-=cs[aa];}U+=iU ef];W+=co ef];R(fO*U+ad+g5*(ac-W))-ab;};I L=c_((cM<r)?cM:(cM-1),et,es);I M=c_((cM<r)?(r-1):r,et,es);
I N=(L+M)>>1;I S=(fO>0)?c_(I((cj*L+jx*M)/fO),et,es):N;Z dw=P(L);Q(M!=L)dw=Y_(dw,P(M));Q(N!=L&&N!=M)dw=Y_(dw,P(N));
Q(S!=L&&S!=M&&S!=N)dw=Y_(dw,P(S));
R dw;}n_ V ic(){Q(g<=1){e1[1]iN R;}B S bR;b0 S bY T;I fl=g,ag bZ I eC[o],M[o],ad i5 W_(fl>0){I K kt g5=0,fO bZ L_(X,e3){cm e2[X];Q(S bS){eC[K jt b;g5+=jo;fO+=cj;}}D W=D(g5)/D(jR(1,fO));I Y=K;I U i5 m_(U,eC,K iY);L_(aa,5){I N=K,P=K+1;fa.ii(K+2);s_(M,-1,(g+1)iY);L_(c,K)M[eC iT]=c;D af iN L_(c,K){cm eC iT;D n=W*D(cj)-D(jo);Q(n>0.){fa.hb(N,c,n);af+=n;}E Q(n<0.){fa.hb(c,P,-n);}G_(m,ds bS,ds jN){kw dW[m];Q(M[k]!=-1)fa.hb(c,M[k],1e18);}}D gN=fa.in(N,P);Q(af-gN<=1e-6)K_;fa.hI(N,P);I L kt ab=0,ac bZ
L_(c,K){
Q(fa.ej iT!=-1){
ad[L jt eC iT;ab+=cu[eC iT];ac+=cs[eC iT];}}Q(L==0||L==K)K_;D ae=D(ab)/D(jR(1,ac));Q(ae<W-1e-9){W=ae;Y=L;m_(U,ad,L iY);}E{K_;}}L_(c,Y){cm U iT;e1 bS=D(ag++)+1e-4*atan(fS bS);S bS=F;--fl;}}}B ep(jV)C{b0{Q(b4 c]<gR iT||b4 c]>g2 iT)b9}jd{Q(b4 eX[m]]>=b4 eY[m]])b9}ky}V d0(u&a)C{iU 0]bZ co 0]bZ bO 0]bZ bO g i8 bZ jz ka;jF ka;Z L=gt,s bZ cb{cm ck;i7=i1(h);iU h]=iU j6+fu bS;co h]=co j6+fH bS;Q(i_==h)jz eg(h);Q(iM==h)jF eg(h);s+=cj*L+hr bS*jo;L+=jo;}a.s=s;Z N=0,M bZ kI{cm ck,d=bO h i8;
N+=cz(b,d);M+=cB(b,d);}a.cw=N;a.cX=M;a.A=(jP)&&ep(a);}jp gl(u&a,I J,I cF)C{Q(J>cF)R;jz hK(J,cF+1);jF hK(J,cF+1);M_(k,J,cF){kJ jy;b4 p]=i1(k);iU k]=iU k ji+fu[p];co k]=co k ji+fH[p];Q(y[p]==k)jz eg(k);Q(v[p]==k)jF eg(k);}}V ew(jV){Q(a j2)R;D dD iP Q(!iV||dD>gF jB){Q(!ep(a))R;cv=a;iV=T;gF=dD;gT=cv;}}I hj(cl f,cl e)C{I L bR;kI L[f jY]=f.i[h i8;I M bZ kI{Q(L[e jY]==e.i[h i8)++M;}R M;}V dI(jV){Q(!a.A||a j2)R;ew(a);D dD iP I S=H_(1,I((g-1)*.9));O(A_&L:dr){Q(hj(L,a)>=S){Q(dD>df(L.cw,L.cX,L.s)jB)L=a;
R;}}Q(I(dr ju)<hB){dr.pb(a);}E{I P j5 M=df(dr[0].cw,dr[0].cX,dr[0].s);G_(c,1,hB){D N=df(dr iT.cw,dr iT.cX,dr iT.s);Q(N<M){M=N;P=c;}}Q(dD>M jB)dr[P]=a;}}n_ V iy(I du){M_(l,0,du){f6 ks iN f7 ks iN eU ks bZ hn ks bZ}D M[c9];u1 e4[c9];M_(c,1,du){eU[0]=c;I L bZ M_(l,0,du){M ks=1e30;e4 ks bZ}do{e4[L]=1;I S=eU[L],P j5 N=1e30;C D*fI=dL+S*c9;D U=f6[S];M_(l,1,du){Q(!e4 ks){D cQ=fI ks-U-f7 ks;Q(cQ<M ks){M ks=cQ;hn ks=L;}Q(M ks<N){N=M ks;P=l;}}}M_(l,0,du){Q(e4 ks){f6[eU ks]+=N;f7 ks-=N;}E{
M ks-=N;}}L=P;}W_(eU[L]!=0);do{I P=hn[L];eU[L]=eU[P];L=P;}W_(L);}}n_ B it(C i1*N,D L,u&dh){I aa bR;I P bR;cb{cm N[h];Q(b jc b<=g){aa bS=h;Q(h<g&&N[h i8 jc N[h i8<=g)P bS=N[h i8;}}kh Z e0 bR;bQ{d7 bS=ds jN-ds bS;++e8[iM];Q(L>0.){Z eL bZ M_(cC,1,g){Q(b!=cC)eL+=d4(b,cC);}e0 bS=eL;}}D gB=f5>0.?f5:(b8);D ab=1./H_(1,g);M_(cx,1,g){I f0=g;I fk bZ iF I cJ=(cx>1)?dh.i[cx ji:0;I X=(cJ>0)?P[cJ]:0;I Y=(cJ>0&&fB)?fp[cJ]:0;I dc=-1;D U=1e100;O(kq){I hg=(fj==0)?f0:g;bQ{Q(eF bS||d7 bS!=0||i_>cx||iM>hg)kl
D fc=(cJ>0)?(c1(gB,cJ,b)):0.;D M iN D W=(L<=.25)?.22:.045;Q(b==X&&X>0)M+=W;Q(b==Y&&Y>0)M+=W*.75;I S=P bS?P bS:(fB?fp bS:0);Q(S jc S iW!eF[S])M+=.004;D ac=.012*D(aa bS)*ab;D ad=(L>0.)?(L*D(e0 bS)*c3):0.;D cI=ac+ad-fc-M+1e-6*(iM-cx);Q(cI<U){U=cI;dc=b;}}}Q(dc==-1)b9 dh.i[cx]=i1(dc);eF[dc]=T;--e8[v[dc]];Q(L>0.){M_(p,1,g){Q(!eF[p])e0[p]-=d4(p,dc);}}js}d0(dh);R ep(dh);}n_ B iv(u&a){cb b4 ck]=i1(h);A_ L iJ(I eA,I dG){Q(eA==dG)R;i1 b=bO eA];Q(eA<dG){G_(k,eA,dG){jy=bO k i8;b4 jy]=i1(k);
}}E{O(kw eA;k>dG;--k){jy=bO k ji;b4 jy]=i1(k);}}bO dG]=b;i7=i1(dG);};I aa=g*3+40;L_(W,aa){I N=-1,P=g+5;jd{I cM=b4 eX[m]],r=b4 eY[m]];Q(cM>=r){I gk=cM-r;Q(gk<P){P=gk;N=m;}}}Q(N!=-1){cm eX[N],d=eY[N];I cM=i7,jI B S=(r>=i_&&r<=iM);B U=(cM>=y iL&&cM<=v iL);Q(S&&U){D gA=f5>0.?f5:(b8);D X=gA*(cz(bO cM ji,b)+(cM<g?cz(b,bO cM i8):0))-2e-6*(cB(bO cM ji,b)+(cM<g?cB(b,bO cM i8):0));D Y=gA*((r>1?cz(jL,d):0)+cz(d,bO r i8))-2e-6*((r>1?cB(jL,d):0)+cB(d,bO r i8));Q(X<=Y)L(cM,r);E L(r,cM);}E Q(S){
L(cM,r);}E Q(U){L(r,cM);}E{I fD=c_((cM+r)/2,i_,Y_(iM,g-1));L(cM,fD);Q(b4 d]<=i7){I ab=c_(i7+1,y iL,v iL);L(b4 d],ab);}}kl}I M=-1;bQ{kw i7;Q(k<i_||k>iM){M=b jW}}Q(M==-1){d0(a);R ep(a);}kw b4 M];I fQ=(k<y[M])?y[M]:v[M];L(k,fQ);}d0(a);R ep(a);}n_ B hZ(Z g_,D an,D U,D af,D au,C u*eu,u&M,u*al=o_,B*ab=o_){Q(ab)*ab=F;Q(g<2)b9 C I N=g+1;C I du=g+1;S_ X_ D S=1e6;D cR=dF(g_);f5=cR;A_ aw j3->D{Q(b==N&&d==N)R-S;Q(b==N){R(y iL==1&&ds iL==ds[d i8)?0.:-S;}Q(d==N){R(iM==g&&dA bS==dA jN)?0.:-S;
}Q(!gH bS.cN(d))R-S;D ai=D(d4(b,d))*c3;D ae=(U>0.||af>0.)?ih(b,d):0.;D ak iN Q(eu!=o_&&af>0.){D ad=D(hT(*eu,b,d))*c3;Q(ad>=0.){ak=H_(0.,ad-(ai+ae))+.25*ad;}E{ak=H_(-.0012,.2*ad);}}E Q(hR&&U>0.){I et=km,es=kO;I cM=hv bS,ax=hv iL;I av=(cM<et)?(et-cM):((cM>es)?(cM-es):0);D at=8e-5*U*D(av);Q(fY>=.12){at+=1e-5*U*D(a_(ax-(cM+1)));}R kf-an*ai-U*ae-at;}R kf-an*ai-U*ae-af*ak;};M_(b,1,du){D*fI=dL+b*c9;fI[0]iN M_(d,1,du)fI iL=-aw(b,d);}iy(du);I cA[c9]{},W[c9 jX M_(l,1,du){cm eU ks;Q(b jc b<=du){
cA bS=l;W ks=b;}}Z am bZ bQ{fp bS=(cA bS jc cA bS<=g)?cA bS:0;hs bS=(W bS jc W bS<=g)?W bS:0;Q(fp bS>0)am+=cz(b,fp bS);}gS=H_(gS,am);fB=T;I L[c9];W_(T){s_(L,0,(du+1)iY);I ag bZ M_(t,1,du){Q(L[t]!=0)kl++ag;I cQ=t,aq bZ W_(L[cQ]jr aq<=du+2){L[cQ]=ag;cQ=cA[cQ];++aq;}}Q(ag<=1)K_;I ac=L[N];D aa=iX I dO=-1,X=-1;M_(f,1,du){k2];D ay=kv e];M_(q,1,du){k1];D ar=kv cE];D as=kG e];Q(ar<=-S*.5||as<=-S*.5)kl D az=kG cE kb.05 kX.05;D Y=ar+as-ay-az-P;Q(Y>aa){aa=Y;dO=f;X=q;}}}Q(dO==-1){M_(f,1,du){
k2];
M_(q,1,du){
k1 kb 2. kX 2.;
D Y=(kv cE])+(kG e])-(kv e])-(kG cE])-P;Q(Y>aa){aa=Y;dO=f;X=q;}}}}Q(dO==-1)b9 I e=cA[dO],cE=cA[X];cA[dO]=cE;W[cE]=dO;cA[X]=e;W[e]=X;}I cQ=cA[N];B fM bR;cb{Q(cQ<1||cQ>g||fM[cQ])b9 fM[cQ]=T;M jY=i1(cQ);cQ=cA[cQ];}Q(cQ!=N)b9 d0(M);Q(ep(M))ky u aj=M;B ap=iv(aj);u ah;B ao=it(M.i,au,ah);Q(ap&&ao){M=aj;Q(al&&ab){*al=ah;*ab=T;}ky}Q(ap){M=aj;ky}Q(ao){M=ah;ky}b9}jp hX(I b,I d,D dU){D L=c1(dU,b,d)-jk-.65*ho iZ;u6&eI=fb[b*eP+d];Z fq=Z(c_(L,-.249,.249)*2097152.);eI=(eI&((1ULL<<44)-1))|(u6(fq)<<44);
}n_ V gf(Z g_,C u*eu=o_){D cR=dF(g_);B ab=g3==0.;D hm=dN?.65:.15;U_ U{D N;I d;};U en i5 D S[o],L i5 I Y bR;I first[o],dd i5 Q(eu!=o_){bQ{first bS=i_;dd bS=iM;G_(l,ds bS,ds jN)first bS=H_(first bS,eu->cp[dW ks]+1);G_(l,dA bS,dA jN)dd bS=Y_(dd bS,eu->cp[dX ks]-1);}}bQ{I c0 bZ jM{u6 cD=gH bS.n[n];W_(cD){I d bX;iO Q(d<1||d>g)kl D ez=kf;D N=ez;Q(eu){I cM=eu->cp bS,r=eu->cp iL;kk c_(cM,first iL-1,dd iL-1);I n=c_(r-1,first bS,dd bS);I cE=Y_(a_(cq-cM),a_(n-r+1));D dq=D(hT(*eu,b,d))*c3;
N=ez-(.9+gj*.5)*H_(dq,-0.00065)-1.2e-06*a_(cM-r)-0.00065*cE/(cE+9.);}dL[b*c9+d]=-N;en[c0]={N,d};Q(ab)S[c0]=ez-hm*D(d4(b,d))*c3;L[c0]=ez;++c0;}}Q(c0==0){jb bZ hw bS iN gh bS iN fm bS iN kl}Q(ab){ne(S,S+c0/2,S+c0);D ae=S[c0/2];hw bS=ae;}ne(L,L+c0/2,L+c0);D ad=L[c0/2];I aa=H_(c0/2,c0-1-Y_(3,(c0-1)/8));ne(L+c0/2,L+aa,L+c0);gh bS=ad;fm bS=L[aa];I h=Y_(c0,ft);q_(en,en+h,en+c0,[](C U&f,C U&e){R f.N>e.N;});L_(j,h)dx bS[j]=en[j].d;jb=h;L_(c,c0){I d=en iT.d;eT iL[Y iL jt{-en iT.N,b};}}jn{
I c0=Y iL;I h=Y_(c0,ft);Q(c0>h)q_(eT iL,eT iL+h,eT iL+c0);E t_(eT iL,eT iL+c0);dp iL=h;fg iL iN I dt=Y_(h,4);L_(c,dt)fg iL+=c1(cR,eT iL iH,d);Q(dt)fg iL/=dt;L_(c,h)eo iL bY eT iL iH;}D fL=9e-05;I W bZ A_ X j3{D cq=(-dL[b*c9+d]-.5*(fm bS+fg iL))/fL;hq[W jt{b,d,e_(c_(cq,-50.,50.))};};b0{L_(cr,cY iT)X(c,dx iT[cr]);L_(cr,dp iT){cm eo iT[cr];Q(find(dx bS,dx bS+jb,c)!=dx bS+jb)kl X(b,c);}}C D c4=e_(Y_(45.,.0016/fL));C D ac=e_(1.);D dh bR,ff bR,d6 i5 b0 dh bY ff bY 1.;L_(cx,8){f_(d6,o,0.);
L_(m,W){
A_&M=hq[m];d6[M.b]+=M.fC*ff[M.d];}b0 dh jv:1.;f_(d6,o,0.);L_(m,W){A_&M=hq[m];d6[M.d]+=M.fC*dh[M.b];}b0 ff jv:1.;}b0{g0 bY.5*fg iT-fL*l_(ff iT);g1 bY.5*fm iT-fL*l_(dh iT);}b0{L_(j,2){A_ er iJ(I p){R j?dL[c*c9+p]+.95*g0[p]:dL[p*c9+c]+.95*g1[p];};I*P=j?dx iT:eo iT,cP=j?cY iT:dp iT;G_(l,1,cP){kJ P ks,h=l;W_(h>0&&er(p)<er(P[j6)){P[h]=P[j6;--h;}P[h]=p;}}}b0{dp bY Y_(dp iT,16);cY bY Y_(cY iT,16);}M_(p,1,g)M_(cC,1,g)hX(p,cC,cR);}n_ B hL(I dV,B c5,D gG,D U,u&dh){kh bQ{d7 bS kK(dA jN-dA bS):(ds jN-ds bS);
I W kK(g+1-i_):iM;++e8[W];}Z e0 bR;Q(dV>=3){bQ{Z eL bZ M_(cC,1,g){Q(b!=cC)eL+=c5?d4(cC,b):d4(b,cC);}e0 bS=eL;}}D gB=b8;M_(cx,1,g){I f0=g;I fk bZ iF I dc=-1;D P=1e100;I L=(cx>1)?(c5?dh.i[g+2-cx]:dh.i[cx ji):0;I S bZ Q(fB&&L>0){S kK hs[L]:fp[L];}O(kq){I hg=(fj==0)?f0:g;bQ{Q(eF bS||d7 bS!=0)kl I ab kK(g+1-iM):i_;I M kK(g+1-i_):iM;Q(ab>cx||M>hg)kl D cI iN Q(dV==0){cI kK(-e1 bS+1e-3*M):(e1 bS+1e-3*M);}E Q(dV==1){cI=M*1000.+(c5?-e1 bS:e1 bS);}E Q(dV==2){cI=(c5?-fS bS:fS bS)+.03*(c5?-e1 bS:e1 bS);
}E Q(dV==4){cI=D(e0 bS)*c3+1e-5*M;}E{D fc iN Q(L>0){fc kK(c1(gB,b,L)):(c1(gB,L,b));}Q(dV==5&&fB){
Q(b==S)fc+=.003;
Q(L>0){
D ac kK(dL[b*c9+L]-f6 bS-f7[L]):(dL[L*c9+b]-f6[L]-f7 bS);fc-=.45*H_(0.,ac);}I N kK hs bS:fp bS;Q(N jc N iW!eF[N])fc+=0.0008;}D aa=D(e0 bS)*c3;cI=-fc+gG*aa+1e-5*(M-cx);}Q(U>0.)cI+=U*(ci-.5);Q(cI<P){P=cI;dc=b;}}}Q(dc==-1)b9 I Y kK(g+1-cx):cx;dh.i[Y]=i1(dc);eF[dc]=T;I X kK(g+1-y[dc]):v[dc];--e8[X];Q(dV>=3){M_(p,1,g){Q(!eF[p]){e0[p]-=(c5?d4(dc,p):d4(p,dc));}}}Q(c5){G_(m,ds[dc],ds[dc i8)--d7[dW[m]];}E{js}}d0(dh);R ep(dh);}I_ B hf(jV,I b,I e)C{Q(e<i_||e>iM)b9 O(I m=dB bS,c4=dB jN kH){
Q(jm<=e)b9
}ky}I_ B he(jV,I b,I e)C{Q(e<i_||e>iM)b9 O(I m=dn bS,c4=dn jN kH){Q(kd>=e)b9}ky}I_ B gI(jV,I f,I e)C{cm b6],d ch];R hf(a,b,e)&&he(a,d,f);}jp gM(jV,I f,I z,I e,Z&w,Z&H,Z&G,I*dR=o_)C{C Z ga=iU f ji,ee=co f ji;Z L=iU f jQ-ga,x=co f jQ-ee;w=x*(iU e]-ga)-L*(co e]-ee);I cJ=b6 ji,go=b6],gp=b6 jQ;I f9=b6+z],eV ch],cA ch i8;u6 da=(cy(cJ,f9)+cy(eV,go)+cy(gp,cA))-(cy(cJ,go)+cy(gp,f9)+cy(eV,cA));G=bU;}jp hi(jV,I f,I z,I e,Z&w,Z&H,Z&G)C{Z gx=dz(a,f,f+z-1),kU(a,e,f-1),fU=dE(a,e,f-1);w=gx*fU-gy*fT;
I cJ ch ji,f9 ch],eV=b6 ji;I go=b6],gp=b6 jQ,cA=b6+z];u6 da=(cy(cJ,go)+cy(gp,f9)+cy(eV,cA))-(cy(cJ,f9)+cy(eV,go)+cy(gp,cA));G=i1(da);H=fd(da);}jp gL(jV,I f,I e,Z&w,Z&H,Z&G,I*dR=o_)C{cm b6],d ch];Z fT=dz(a,f+1,e-1),fU=dE(a,f+1,e-1);w=(ja-jo)*fU+fT*(cj-jx)+(ja*cj-cg);I ee=b6 ji,L=b6 i8,ek ch ji,db ch i8;u6 da=(cy(ee,d)+cy(d,L)+cy(ek,b)+cy(b,db))-(cy(ee,b)+cy(b,L)+cy(ek,d)+cy(d,db));G=bU;}jp gC(u&a,I h){cm ck,d=bO h i8;I cJ=bO j6,cA=bO h+2];Z w=ja*cj-cg jT ck=i1(d);bO h i8=i1(b);
b4 d]=i1(h);i7=i1(h+1);iU h]=iU j6+fu iL;co h]=co j6+fH iL;jz eN(h,y iL==h);jF eN(h,v iL==h);jz eN(h+1,i_==h+1);jF eN(h+1,iM==h+1);a.s+=w;b2;}jp fw(u&a,I f,I z,I e,Z e9,Z H,Z G){j9 j];M_(k,f,e-z)jy=bO k+z];L_(j,z)bO e-z+1+j]=gn[j];gl(a,f,e);ko}jp gD(u&a,I f,I z,I e,Z e9,Z H,Z G){j9 j];D_(k,f+z-1,e+z)jy=bO k-z];L_(j,z)bO e+j]=gn[j];gl(a,e,f+z-1);ko}jp gE(u&a,I f,I e,Z e9,Z H,Z G){i1 b=b6],d ch];b6]=d;bO e]=b;b4 d]=i1(f);i7=i1(e);i3 L=fu iL-fu bS;i3 M=fH iL-fH bS;G_(k,f,e){iU k]+=L;
co k]+=M;}jz eN(f,y iL==f);jF eN(f,v iL==f);jz eN(e,i_==e);jF eN(e,iM==e);ko}U_ fv{B eD=F;B dj=T;I f=0,e=0,K bZ I eO[3 jX Z w=0,H=0,G bZ};fv hP(jV,I f,I e)C{fv x;Q(f==e||e<1||e>g)R x;cm b6];Q(e>f){Q(!hf(a,b,e))R x;Q(jz cN(e))R x;I cQ=f+1;W_(cQ<=e-1){I j=jz fE(cQ,e-1);Q(j>e-1)K_;Q(x.K jK)R x;I n=jw],cq=jw i8;Q(y[cq]>j-1||cU[n].cN(cq))R x;x.eO[x.K jt j;cQ=j+1;}gM(a,f,1,e,x.w,x.H,x.G);kQ{I j=x.eO ks;I n=jw],cq=jw i8;I L=(j==f+1)?b6 ji:jw ji;I M=(j==e-1)?b:jw+2];x.w+=cu[cq bW n]-cu[n bW cq];
x.H+=(cz(L,cq)+cz(cq,n)+cz(n,M))-(cz(L,n)+cz(n,cq)+cz(cq,M));x.G+=(cB(L,cq)+cB(cq,n)+cB(n,M))-(cB(L,n)+cB(n,cq)+cB(cq,M));}x.eD=T;x.dj=T;x.f=f;x.e=e;R x;}E{Q(!he(a,b,e))R x;Q(jF cN(e))R x;I cQ=e+1;W_(cQ<=f-1){I j=jF fE(cQ,f-1);Q(j>f-1)K_;Q(x.K jK)R x;kk jw ji,n=jw];Q(v[cq]<j+1||cU[cq].cN(n))R x;x.eO[x.K jt j;cQ=j+1;}hi(a,f,1,e,x.w,x.H,x.G);kQ{I j=x.eO ks;kk jw ji,n=jw];I L=(j==e+1)?b:jw-2];I M=(j==f-1)?b6 i8:jw i8;x.w+=cu[n bW cq]-cu[cq bW n];x.H+=(cz(L,n)+cz(n,cq)+cz(cq,M))-(cz(L,cq)+cz(cq,n)+cz(n,M));
x.G+=(cB(L,n)+cB(n,cq)+cB(cq,M))-(cB(L,cq)+cB(cq,n)+cB(n,M));}x.eD=T;x.dj=F;x.f=f;x.e=e;R x;}}jp ia(u&a,C fv&x){Q(x.K==0){Q(x.dj)fw(a,x.f,1,x.e,x.w,x.H,x.G);E gD(a,x.f,1,x.e,x.w,x.H,x.G);R;}Z L,N,M;Q(x.dj){gM(a,x.f,1,x.e,L,N,M);fw(a,x.f,1,x.e,L,N,M);kQ gC(a,x.eO ks-1);}E{hi(a,x.f,1,x.e,L,N,M);gD(a,x.f,1,x.e,L,N,M);kQ gC(a,x.eO ks);}}I_ B hd(jV,I f,I e,I z)C{Q(z<1||f<1||f+z>e||e+z-1>g)b9 I M=e+z-1;L_(j,z){kJ b6+j];I cC ch+j];Q(e+j>v[p]||f+j<y[cC])b9 O(I m=dB[p],c4=dB[p i8 kH){I r=jm;
Q(r>=f+z&&r<=M)b9
}O(I m=dn[cC],c4=dn[cC i8 kH){I L=kd;Q(L>=f&&L<=e-1)b9}}ky}jp hh(jV,I f,I e,I z,Z&w,Z&H,Z&G,I*dR=o_)C{Z gx=dz(a,f,f+z-1),kU(a,f+z,e-1),fU=dE(a,f+z,e-1);Z U=dz(a,e,e+z-1),W=dE(a,e,e+z-1);w=(U*gy-gx*W)+(U-gx)*fU+fT*(gy-W);I S=b6 ji,L=b6],M=b6 jQ;I N ch],dv ch jQ,P ch+z];Q(e==f+z){u6 da=(cy(S,N)+cy(dv,L)+cy(M,P))-(cy(S,L)+cy(M,N)+cy(dv,P));G=bU;}E{I X=b6+z],eV ch ji;u6 da=(cy(S,N)+cy(dv,X)+cy(eV,L)+cy(M,P))-(cy(S,L)+cy(M,X)+cy(eV,N)+cy(dv,P));G=bU;}}jp fV(u&a,I f,I e,I z,Z e9,Z H,Z G){
i3 L=(iU e jQ-iU e ji)-(iU f jQ-iU f ji);i3 M=(co e jQ-co e ji)-(co f jQ-co f ji);L_(j,z)w_(b6+j],bO e+j]);gl(a,f,f+z-1);G_(k,f+z,e){iU k]+=L;co k]+=M;}gl(a,e,e+z-1);ko}I_ B iq(jV,I m,I t,I j,I h)C{A_ M iJ(I k){Q(k>=m&&k<m+h)R k+t-m;Q(k>=t&&k<t+h)R k+j-t;Q(k>=j&&k<m)R k+h;Q(k>=m+h&&k<j+h)R k-h;R k;};O(I f:{t,m}){I L=f==t?j:t;L_(c,h){kJ b6+c],cr=L+c;Q(cr<y[p]||cr>v[p])b9 Q(f>L){G_(l,dn[p],dn[p i8)Q(M(b4 dW ks])>=cr)b9}E{G_(l,dB[p],dB[p i8)Q(M(b4 dX ks])<=cr)b9}}}ky}template<class h3>jp ip(jV,I m,I t,I j,I h,Z&dq,Z&dZ,Z&ei,C h3&S,I*dR=o_)C{
I f=Y_(t,m),e=H_(t,m);Z gb=dz(a,f,f+h-1),M=dE(a,f,f+h-1);Z P=dz(a,e,e+h-1),N=dE(a,e,e+h-1);dq=(P*M-gb*N)+(P-gb)*dE(a,f+h,e-1)+dz(a,f+h,e-1)*(M-N);I c=j<m?j:m+h,l=j<m?m-1:j+h-1;dq+=(j<m?1:-1)*(dz(a,t,t+h-1)*dE(a,c,l)-dE(a,t,t+h-1)*dz(a,c,l));cm bO m],d=bO m+j6,p=bO t],cC=bO t+j6;u6 da bZ A_ L iJ(I n,I cq){da+=cy(n,cq);S(n,cq);};L(bO t ji,b);L(d,bO t+h]);da-=cy(bO t ji,p)+cy(cC,bO t+h])+cy(bO m ji,b)+cy(d,bO m+h]);Q(j<m){L(jw ji,p);L(cC,jw]);L(bO m ji,bO m+h]);da-=cy(jw ji,jw]);
}E{L(bO m ji,bO m+h]);L(jw+j6,p);L(cC,jw+h]);da-=cy(jw+j6,jw+h]);}ei=i1(da);dZ=fd(da);Q(dR)*dR=fy(da);}jp h9(u&a,I m,I t,I j,I h,I dg,Z dq,Z dZ,Z ei){A_ L iJ(I eA,I dG){Q(eA>dG)gD(a,eA,h,dG,0,0,0);E fw(a,eA,h,dG+h-1,0,0,0);};Q(dg<0)L(j,m);fV(a,Y_(m,t),H_(m,t),h,dg*dq,dg*dZ,dg*ei);Q(dg>0)L(m,j);}I_ D f1(I b,D hk=.24)C{R gh bS+hk*H_(0.,fm bS-gh bS)+1e-9;}h_ B fG(u&a,I aa,B d5){Q(g<4||bP>=c6)b9 D cR je u1 L bR;Q(aa==0){cb L[h]=u1(b3 1);}E Q(aa==1){cb L[h]=u1(h&1);}E Q(aa==2){D az[o],ao i5
kI{
az[h]=c1(cR,ck,bO h i8);ao[j6=az[h];}ne(ao,ao+(g-1)/3,ao+(g-1));D a2=ao[(g-1)/3];u1 aR=u1(b3 1);cb{L[h]=aR;Q(h<g&&az[h]<=a2&&(b3 3)!=0)aR^=1;}}E Q(aa==3){L_(ev,g/3+4){jA;jC];I jI Q(r==h+1)kl L[h]bZ L[r]=1;I J=Y_(h,r)+1,cF=H_(h,r)-1;M_(k,J,cF){Q(L[k]jr(b3 1))L[k]=1;}}cb{kW L[h]^=1;}}E Q(aa==4){pair<D,I>ag i5 cb{D a4=(h>1)?c1(cR,bO j6,ck):0.;D bd=(h<g)?c1(cR,ck,bO h i8):0.;ag[j6={a4+bd+1e-4*ci,h};}I gc=c_(g/4,2,g-2);ne(ag,ag+gc,ag+g);L_(c,gc)L[ag iH]=1;}E Q(aa==5){D al i5 cb al[j6=fS[ck];
ne(al,al+g/2,al+g);D aD=al[g/2];cb{u1 q=(fS[ck]>aD)?1:0;kW q^=1;L[h]=q;}}E Q(aa==6){I N[o],dv i5 I db bZ kB{Q(y[ck]==v[ck]){++h;kl}I cr=h;W_(kp 5&&y ce(ca],.25)){++cr;}N[db]=h;dv[db]=cr;++db;h=cr+1;}B bh=((b3 1)!=0);I as=0,aC=0,aX=-4;B aY bR;I bg=(db>4)?ct.cT(0,Y_(4,db-1)):0;G_(e,bg,db){Q(N[e]<=aX+3)kl B aV=F;i6 Q(aY[k]){aV=T jW}Q(aV)kl I ab=g+5;Q(!bh){cm bO dv[e]];I c4=Y_(4,jb);L_(W,c4){I r=b4 dx bS[W]];Q((r<N[e]||r>dv[e]+1)&&L[r]jr r>aC+2&&r<ab)ab=r;}}E{I n=bO N[e]];I c4=Y_(4,dp[n]);
L_(W,c4){
I dm=b4 eo[n][W]];Q((dm<N[e]-1||dm>dv[e])&&L[dm]jr dm>aC+2&&dm<ab)ab=dm;}}Q(ab<=g){i6 L[k]=1;aY[ab]=T;aC=ab;aX=dv[e];++as;}}Q(as<2&&db>=2){pair<D,I>au i5 L_(e,db){I aE=N[e],aF=dv[e];D be=(aE>1)?c1(cR,bO aE ji,bO aE]):0.;D bf=(aF<g)?c1(cR,bO aF],bO aF i8):0.;au[e]={be+bf+5e-4*ci,e};}t_(au,au+db);I aZ=H_(4,g/18);I bi=c_(g/22,2,18);O(kF db&&as<bi;++c){I e=au iH;B fX=F;M_(k,H_(1,N[e]-aZ),Y_(g,dv[e]+aZ)){Q(L[k]==1){fX=T jW}}Q(!fX){i6 L[k]=1;++as;}}}}E Q(aa==7){I N[o],dv i5 D fW[o],ap i5
I db j5 hk=.36*ci;kB{I cr=h;Q(y[ck]<v[ck]){W_(kp 18&&y ce(ca],hk)){++cr;}}N[db]=h;dv[db]=cr;fW[db]=D(dz(a,h,cr))/D(jR(1,dE(a,h,cr)));ap[db]=fW[db];++db;h=cr+1;}ne(ap,ap+db/2,ap+db);D aD=ap[db/2];L_(e,db){u1 q=(fW[e]>aD)?1:0;kW q^=1;i6 L[k]=q;}}E{I e7 bR,aO bR,aQ bR;I c8 bZ kB{I cr=h;W_(kp 7&&y[ca]]<v[ca]]&&y ce(ca],.24)){++cr;}M_(k,h,cr)e7[k]=c8;aO[c8]=ck;aQ[c8]=ca];++c8;h=cr+1;}I M i5 f_(M,c8,-1);L_(di,c8/2+6){I e bV(0,c8-1);I Y=e;Q((di&1)==0){cm aQ[e];jC];Y=e7[b4 d]];}E{I n=aO[e];
Q(dp[n]==0)kl
kJ eo[n][ct.cT(0,Y_(5,dp[n])-1)];Y=e7[b4 p]];}Q(Y==e)kl Q(M[e]<0&&M[Y]<0){M[e]=I(b3 1);M[Y]=M[e]^1;}E Q(M[e]<0){M[e]=M[Y]^1;}E Q(M[Y]<0){M[Y]=M[e]^1;}}L_(e,c8){Q(M[e]<0){M[e]=(e>0&&(b3 3)!=0)?(M[e ji^1):I(b3 1);}}cb L[h]=u1(M[e7[h]]);}I P[o],S i5 I K=0,cP bZ cb{Q(L[h]==0)P[++K]=ck;E S[++cP]=ck;}Q(K==0||cP==0)b9 Z aG bR,aH bR;M_(c,1,K)aG bY aG[c ji+cu[P iT];M_(l,1,cP)aH ks=aH[l ji+cu[S ks];I ak bR,aj bR;M_(c,1,K){cm P iT;D_(l,cP,1){Q(eM bS.cN(S ks)){ak bY l jW}}}M_(l,1,cP){I d=S ks;
D_(c,K,1){
Q(eM iL.cN(P iT)){
aj ks=c jW}}}I aJ bZ M_(c,0,K){
Q(c>0&&ak iT>aJ)aJ=ak iT;
I J=aJ;Q(c>0&&y[P iT]-c>J)J=y[P iT]-c;Q(c>0&&d3[c ji>J)J=d3[c ji;d3 bY J;ed bY(c<K)?Y_(cP,v[P jh]-c-1):cP;}I aI bZ M_(l,1,cP){Q(aj ks>aI)aI=aj ks;I bb=H_(aI,y[S ks]-l);O(kF bb&&c<=K;++c){Q(l-1<ed iT)ed bY l-1;}Q(l<=cP){I a5=v[S ks]-l;M_(c,H_(0,a5+1),K){Q(l>d3 iT)d3 bY l;}}}M_(c,1,K)d3 bY H_(d3 iT,d3[c ji);D_(c,K-1,0)ed bY Y_(ed iT,ed jh);C I X=cP+1;S_ X_ D dH=iX Q(!d5&&a j2)d5=T;C D a1[]={1.,3.2,14.,65.,320.};D ar iP Z aM=a.s;B d2=F;u aq;A_ aK iJ(D dk,u&aL)->B{D jU;M_(c,0,K){I J=d3 iT,cF=ed iT;
Q(J<=cF){
I fx=c*X+J;I c2=cF-J+1;f_(d9[0]+fx,c2,dH);f_(d9[1]+fx,c2,dH);}}Q(0>=d3[1]&&0<=ed[1]&&ak[1]jr y[P[1]]<=1&&1<=v[P[1]]){d9[0][1*X+0]iN gm[0][1*X+0]bZ}Q(1>=d3[0]&&1<=ed[0]&&aj[1]jr y[S[1]]<=1&&1<=v[S[1]]){d9[1][0*X i8 iN gm[1][0*X i8=1;}M_(c,0,K){I aW=d3 iT,aB=ed iT;Q(aW>aB)kl I fI=c*X;I a6=(c+1)*X;I av=(c>0)?P iT:0;I ad kr P jh:0;I db kr ak jh:0;I a3 kr y[ad]:0;I bc kr v[ad]:0;I a8 kr d3 jh:(cP+1);I a7 kr ed jh:-1;Z a9=aG iT;M_(l,aW,aB){Q(c jr l==0)kl I eh=fI+l;D am=d9[0][eh];D an=d9[1][eh];
Q(am<=kR&&an<=kR)kl
I j=c+l+1;Z gJ=a9+aH ks;I aw=(l>0)?S ks:0;Q(c<K&&l>=db&&l>=a8&&l<=a7&&a3<=j&&j<=bc){D ai=dk*D(cs[ad]*gJ);kZ{U=am+e5*cz(av,ad)ku(av,ad)-ai;}Q(an>kR){D dJ=an+e5*cz(aw,ad)ku(aw,ad)-ai;Q(dJ>U){U=dJ;ah=1;}}I ac=a6+l;Q(U>d9[0][ac]){d9[0][ac]=U;gm[0][ac]=ah;}}Q(l<cP&&l+1<=aB){I ae=S[l i8;Q(c>=aj[l i8&&y[ae]<=j&&j<=v[ae]){D ai=dk*D(cs[ae]*gJ);kZ{U=am+e5*cz(av,ae)ku(av,ae)-ai;}Q(an>kR){D dJ=an+e5*cz(aw,ae)ku(aw,ae)-ai;Q(dJ>U){U=dJ;ah=1;}}I ac=eh+1;Q(U>d9[1][ac]){d9[1][ac]=U;gm[1][ac]=ah;
}}}}}Q(cP<d3[K]||cP>ed[K])b9 I ay=K*X+cP;I aS=(d9[1][ay]>d9[0][ay])?1:0;Q(d9[aS][ay]<=kR)b9 I W=K,aP=cP,ax=aS;D_(at,g,1){I eh=W*X+aP;u1 ba=gm[ax][eh];Q(ax==0)aL.i[at]=i1(P[W--]);E aL.i[at]=i1(S[aP--]);ax=ba;}d0(aL);ky};Q(d5){u c7;Q(aK(1.,c7)&&ep(c7)&&c7.s<aM){aM=c7.s;aq=c7;d2=T;}}E{D eQ=c3;L_(d1,5){k3 K_;D dk=c3*a1[d1];u c7;Q(!aK(dk,c7))K_;Q(c7.A){D kE;Q(dD>ar jB){ar=dD;aq=c7;d2=T;}Q(d1>0 b5){D aU=eQ,aT=dk;O(I aN bZ aN<2 b5;++aN){D aA=r_(aU*aT);u af;Q(!aK(aA,af))K_;Q(af.A){D a0=df(af.cw,af.cX,af.s);
Q(a0>ar jB){
ar=a0;aq=af;d2=T;}aT=aA;}E{aU=aA;}}}K_;}eQ=dk;}}Q(d2){a=aq;Q(a.A)ew(a);}R d2;}n_ B gY(cl U,cl W,u&ao,B c5=F){Q(g<4||bP>=c6)b9 Q(hj(U,W)>=g-2)b9 i1 Y[o],aa i5 I ak[o],al i5 cb{Y[h]kK U.i[g+1-h]:U jY;aa[h]kK W.i[g+1-h]:W jY;ak[Y[h]]=h;al[aa[h]]=h;}D cR=dF(H_(U.cw,W.cw));C D au[]={1.,4.,22.,140.};i0 ag=512;D ar=H_(df(U.cw,U.cX,U.s),df(W.cw,W.cX,W.s));B d2=F;A_ as iJ(D dk,B&ap)->B{ap=F;M_(j,0,g)eZ[j].ka;++gd;Q(gd==0){s_(gZ,0,Q_(gZ));gd=1;}eZ[0].pb({0,0,0,-1,0,0.});B an=F;L_(j,g){A_&dK=eZ[j];
Q(dK iG){
an=T jW}Q(I(dK ju)>ag){ne(dK jl,dK jl+ag,dK.end(),[](C gz&f,C gz&e){R f.eG>e.eG;});dK.resize(ag);}A_&ad=eZ[j i8;I ae kK(g-j):(j+1);A_ aq iJ(I fi,I ai,I fW,I b,i3 S,Z X,D aj){I eh=fi*h5+ai;Q(gZ[eh]!=gd){gZ[eh]=gd;hp[0][eh]=-1;hp[1][eh]=-1;}i3&af=hp[fW][eh];Q(af==-1){af=i3(ad ju);ad.pb({i1(fi),i1(ai),i1(b),S,X,aj});}E Q(aj>ad[af].eG){ad[af]={i1(fi),i1(ai),i1(b),S,X,aj};}};L_(S,I(dK ju)){C gz L=dK[S];I c=L.c,l=L.l;I P=c+1;W_(P iW al[Y[P]]<=l)++P;Q(P<=g){cm Y[P];Q(i_<=ae&&ae<=iM){
I M=l;W_(M>0&&ak[aa[M]]<=P)--M;Z fN=(c5?jo:cj)*L.gK;Z X=L.gK+(c5?cj:jo);D cI=L kL(cR,b,L.fh):c1(cR,L.fh,b);aq(P,M,0,b,S,X,cI);}}I M=l+1;W_(M iW ak[aa[M]]<=c)++M;Q(M<=g){I d=aa[M];Q(d!=(P<=g?Y[P]:-1)&&y iL<=ae&&ae<=v iL){I ac=c;W_(ac>0&&al[Y[ac]]<=M)--ac;Z fN=(c5?ja:jx)*L.gK;Z X=L.gK+(c5?jx:ja);D cI=L kL(cR,d,L.fh):c1(cR,L.fh,d);aq(ac,M,1,d,S,X,cI);}}}}Q(an||eZ[g]iG)b9 C A_&ab=eZ[g];I ah bZ G_(N,1,I(ab ju)){Q(ab[N].eG>ab[ah].eG)ah=N;}L_(N,I(ab ju)){u c7;I cQ=N;D_(t,g,1){I at kK(g+1-t):t;
c7.i[at]=eZ[t][cQ].fh;cQ=eZ[t][cQ].is;}d0(c7);Q(c7.A){Q(N==ah)ap=T;D kE;Q(dD>ar jB){ar=dD;ao=c7;d2=T;}}}ky};D eQ=c3;O(I d1 bZ d1<4 b5;++d1){D dk=c3*au[d1];B am=F;Q(!as(dk,am))K_;Q(am){Q(d1>0 b5){B fZ=F;as(r_(eQ*dk),fZ);}K_;}eQ=dk;}Q(d2)dI(ao);R d2;}n_ B eE(u&a,I L,I M,I aj,I ac,B d5){k3 b9 L=H_(1,L);M=Y_(g,M);I al=M-L+1;aj=Y_({aj,cZ,al});Q(aj<3)b9 D cR je I U=aj-1;Q(M-L<U)b9 I Y[32];I P bZ B ag bR;A_ au iJ(I k)->B{Q(k>=L&&k<M&&!ag[k]&&P<U){jJ;ky}b9};Q(!d5&&(ac==3||ac==4)){O(I a1 bZ a1<3&&P<U-1;++a1){
I ai bV(L,M-1);D a4=c1(cR,bO ai],bO ai i8);L_(di,3){I aC bV(L,M-1);D a5=c1(cR,bO aC],bO aC i8);Q(a5<a4){a4=a5;ai=aC;}}au(ai);Q(ac==3){I aE=bO ai];kN{I dQ=cY[aE j0 F;L_(j,Y_(6,dQ)){I d=dx[aE][(aF+j)%dQ];I jI Q(r>L&&r<=M&&au(r-1)){aE=jL;am=T jW}}Q(!am)K_;}}E{I aD=bO ai i8;kN{I dQ=dp[aD j0 F;L_(j,Y_(6,dQ)){kJ eo[aD][(aF+j)%dQ];I dm=b4 p];Q(dm>=L&&dm<M&&au(dm)){aD=bO dm i8;am=T jW}}Q(!am)K_;}}}}Q(P<U){pair<D,I>X i5 I ah bZ I aN=c_(al/14,2,18);G_(k,L,M){Q(ag[k])kl cm jy,d=bO k i8;D ez=kf;
D cI=ez;Q(ac==1){I aO=H_(L,k-aN+1),aW=Y_(M,k+aN);Z a6=dz(a,aO,k),a8=dE(a,aO,k);Z a7=dz(a,k+1,aW),a9=dE(a,k+1,aW);D bd=D(jR(0,a6*a9-a7*a8))*c3;D bi=D(jR(0,cg-ja*cj))*c3;cI=ez-1.35*bd-2.*bi+0.0004*ci;}E Q(ac==2){B bg=(i_==iM)||(y iL==v iL);cI=ez-(bg?.05:0.)+.0025*ci;}E{cI=ez+0.0004*ci;}X[ah jt{cI,k};}I aH=U-P;Q(ah<aH)b9 Q(ac==1&&al>=40){t_(X,X+ah);I be=H_(3,al/(aj*2));O(kF ah&&P<U;++c){kw X iH;B fX=F;L_(l,P){Q(a_(Y ks-k)<be){fX=T jW}}Q(!fX){jJ;}}O(kF ah&&P<U;++c){kw X iH;Q(!ag[k]){
jJ;}}}E{ne(X,X+aH,X+ah);L_(c,aH)Y[P jt X iH;}}t_(Y,Y+U);I aZ kx,a0 kx,aq kx,N kx,S kx;I aA kx,az kx;Z aB kx,ao kx;fr aM kx,aL kx;I de=aj;I dK=L;kC{I ab=(c<U)?Y iT:M;aZ bY dK;a0 bY ab;aq bY ab-dK+1;N bY bO dK];S bY bO ab];aB bY dz(a,dK,ab);ao bY dE(a,dK,ab);I J=L,cF=M-aq iT+1;L_(j,aq iT){cm bO dK+j];Q(i_-j>J)J=i_-j;Q(iM-j<cF)cF=iM-j;aM iT.eg(b);aL iT|=cU bS;}Q(J>cF)b9 aA bY J;az bY cF;dK=ab+1;}u3 at[cZ jX kC{L_(l,de){Q(c!=l&&aL ks.hS(aM iT)){at iT|=(1U<<l);}}}C Z av=gt+dz(a,1,L-1);
C I ad=bO L ji;C I af=bO M i8;Z aG=0,aX=av;Z aS=cz(ad,N[0])+cz(S[de ji,af);Z aR=cB(ad,N[0])+cB(S[de ji,af);kC{aG+=ao iT*aX;aX+=aB iT;Q(c+1<de){aS+=cz(S iT,N jh);aR+=cB(S iT,N jh);}}C u3 aa=(1U<<de);gP[0]bZ gO[0]bZ O(u3 K=1;K<aa;++K){I e=z_(K);u3 cJ=K^(1U<<e);gP[K]=gP[cJ]+aB[e];gO[K]=gO[cJ]+aq[e];}Q(!d5&&a j2)d5=T;C D bf[]={1.,3.2,14.,65.,300.};S_ X_ D dH=iX B d2=F;I ax[cZ jX D aJ iP Z aw=a.s;A_ aI iJ(D dk,B&bh)->B{D jU;O(u3 K bZ K<aa;++K){kC eS[K]bY dH;}kC{Q(at iT!=0||L<aA iT||L>az iT)kl
Z aY=ao iT*av;D cI=-dk*D(aY)+e5*cz(ad,N iT)ku(ad,N iT);eS[1U<<c]bY cI;f2[1U<<c]bY aY;hl[1U<<c]bY 255;}O(u3 cD=1;cD<aa-1U;++cD){I aU=L+gO[cD];Z gJ=av+gP[cD];u3 ak bZ u3 fl=(aa-1U)^cD;W_(fl){I cA=z_(fl);fl&=fl-1;Q((at[cA]&cD)==at[cA]&&aA[cA]<=aU&&aU<=az[cA]){ak|=(1U<<cA);}}Q(!ak)kl B bc=((cD|(ak&-ak))==aa-1U)&&(p_(cD)==de-1);u3 ar=cD;W_(ar){I dd=z_(ar);ar&=ar-1;D aV=eS[cD][dd];Q(aV<=kR)kl Z ba=f2[cD][dd];I a2=S[dd];u3 c7=ak;W_(c7){I cA=z_(c7);c7&=c7-1;Z fN=ao[cA]*gJ;D cI=aV-dk*D(fN)+e5*cz(a2,N[cA])ku(a2,N[cA]);
Q(bc){
cI+=e5*cz(S[cA],af)ku(S[cA],af);}u3 as=cD|(1U<<cA);Q(cI>eS[as][cA]){eS[as][cA]=cI;f2[as][cA]=ba+fN;hl[as][cA]=u1(dd);}}}}u3 ae=aa-1U;I ay=-1;D aK=dH;L_(dd,de){Q(eS[ae][dd]>aK){aK=eS[ae][dd];ay=dd;}}Q(ay==-1)b9 bh=(a.s-aG+f2[ae][ay])<=cG;L_(dd,de){Q(eS[ae][dd]<=kR)kl Z an=a.s-aG+f2[ae][dd];Q(!d5&&an>cG)kl I W kx;u3 fz=ae;I ap=dd;D_(t,de-1,0){W[t]=ap;u1 x=hl[fz][ap];fz^=(1U<<ap);ap=x;}Z aQ=cz(ad,N[W[0]])+cz(S[W[de ji],af);Z aP=cB(ad,N[W[0]])+cB(S[W[de ji],af);O(I t bZ t+1<de;++t){
aQ+=cz(S[W[t]],N[W[t i8]);aP+=cB(S[W[t]],N[W[t i8]);}Q(d5){Q(an<aw){ki T;}}E{D dD=df(a.cw-aS+aQ,a.cX-aR+aP,an);Q(dD>aJ jB){aJ=dD;ki T;}}}ky};Q(d5){B bb=F;aI(1.,bb);}E{D eQ=c3;O(I d1 bZ d1<5 b5;++d1){D dk=c3*bf[d1];B a3=F;Q(!aI(dk,a3))K_;Q(a3){Q(d1>0 b5){B fZ=F;aI(r_(eQ*dk),fZ);}K_;}eQ=dk;}}Q(d2){i1 aT i5 m_(aT+L,a.i+L,al*Q_(i1));I bj=L;L_(t,de){I e7=ax[t];M_(k,aZ[e7],a0[e7]){bO bj jt aT[k];}}d0(a);Q(a.A)ew(a);}R d2;}n_ V hY(u&a,D M){Q(jP)R;O(I L bZ L<16&&a j2&&bP<M;++L){eE(a,1,g,cZ,L%3,T);
Q(jP)K_;
fG(a,L%6,T);}Q(jP)R;D fL=H_(1.,D(a.s-fs)/H_(1,g));D em=fL*.22;I ec bZ W_(a j2){Q((++ec&1023)==0){Q(bP>=M)K_;Q((ec&8191)==0){fG(a,(ec>>13)%6,T);Q(jP)K_;Q(g>=4){I de=Y_(g,cZ);I z bV(1,g-de+1);eE(a,z,z+de-1,de,0,T);Q(jP)K_;}}}I gb bV(0,2);Q(gb jr g>=2){jA,d b1*jx;k0{gC(a,h);}}E Q(gb==1&&g>=2){I f bV(1,g);cm b6];I dY=f;Z dC bZ M_(e,f+1,iM){Q(!hf(a,b,e)||jz cN(e))K_;Z w=cj*dz(a,f+1,e)-jo*dE(a,f+1,e);Q(w<dC){dC=w;dY=e;}}D_(e,f-1,i_){Q(!he(a,b,e)||jF cN(e))K_;Z w=jo*dE(a,e,f-1)-cj*dz(a,e,f-1);
Q(w<dC){
dC=w;dY=e;}}Q(dY>f){Z w,H,G;
gM(a,f,1,dY,w,H,G);fw(a,f,1,dY,w,H,G);}E Q(dY<f){Z w,H,G;hi(a,f,1,dY,w,H,G);gD(a,f,1,dY,w,H,G);}}E Q(g>=3){I f bV(1,g-2);I e bV(f+2,g);Q(!gI(a,f,e))kl Z w,H,G;gL(a,f,e,w,H,G);k0{gE(a,f,e,w,H,G);}}em=H_(1.,em*.99985);}d0(a);}n_ v_<u>ib(){v_<u>cS;cS.reserve(28);U_ ad{I dV;B ae;D gG;D ai;};C ad al[]={{0,F,0.,0.},{0,T,0.,0.},{4,F,0.,0.},{4,T,0.,0.},{2,F,0.,0.},{1,F,0.,0.},{3,F,.15,0.},{3,T,.15,0.},{3,F,.8,0.},{3,T,.8,0.},{3,F,2.5,0.},{3,F,.03,0.},};Z L=numeric_limits<Z>::H_();Z aa kt M=Z(65000)*H_(1,g-1);
u ab;B Y=F;D ay=bP;O(C A_&q:al){Q(bP-ay>.14&&!cS iG)K_;u a;kY{Q(a.s<L){L=a.s;ab=a;Y=T;bQ hv bS=i7;hR=T;}aa=H_(aa,a.s);Q(a.A)M=H_(M,a.cw);cS kz;}}Q(!cS iG){gX=L;D aA=D(jR(0,L-fs));D az=D(jR(1,gs));dN=(L>cG||aA/az>.82||D(cG-L)<.04*D(jR(1,aa-L)));}Q(g<=500&&bP<.85){A_ ah iJ(u&t){Q(!t.A&&t j2){O(I U bZ U<6&&t j2;++U){eE(t,1,g,cZ,U%3,T);Q(t.s<=cG)K_;fG(t,U%6,T);}}cS.pb(t);Q(t.A){dI(t);M=H_(M,t.cw);u N=t;fJ(N,4,5);fK(N,10);cS.pb(N);dI(N);M=H_(M,N.cw);}};Z av=iV?cv.s:L;B W=(!dN&&D(av)*c3<.45);
Q(bP<.55){
C u*aw=(!W&&Y)?&ab:o_;D aq=dN?1.25:(W?.38:.42);D ao=dN?.52:(W?.18:.22);D as=dN?.28:(W?0.:.09);D am=dN?1.1:.18;u aj,P;B af=F;Q(hZ(iV?cv.cw:M,aq,ao,as,am,aw,aj,&P,&af)){ah(aj);Q(af){cS.pb(P);Q(P.A)dI(P);}}}C u*ac=iV?&cv:(Y?&ab:o_);Z ax=(ac!=o_)?ac->s:L;B X=(!dN&&D(ax)*c3<.45);D ar=dN?.85:(X?.18:.22);D ap=dN?.26:(X?0.:.09);D at=dN?.16:(X?0.:.05);D an=dN?.9:.12;u ak,S;B ag=F;Q(hZ(iV?cv.cw:M,ar,ap,at,an,X?o_:ac,ak,&S,&ag)){ah(ak);Q(ag){cS.pb(S);Q(S.A)dI(S);}}C ad au[]={{5,F,.15,0.}
,{5,T,.15,0.},{5,F,.75,0.},{5,T,.75,0.},{5,F,2.2,0.},{5,F,.25,0.0005},{5,T,.25,0.0005},{3,F,.4,0.0006},};O(C A_&q:au){Q(bP>.68&&!cS iG)K_;u a;kY{L=Y_(L,a.s);gX=L;cS kz;}}}Q(!iV&&!cS iG){i4;O(jE++c){hY(cS iT,1.5);Q(cS iT.A)dI(cS iT);}}R cS;}n_ D hJ(jV){D cR je D hm=dN?.65:.15;v_<D>M;M.reserve(g);bQ{Q(jb==0)kl I U=dx bS[0];D dc=c1(cR,b,U)-hm*D(d4(b,U))*c3;D eR=dc-hw bS;Q(eR>1e-7)M.pb(eR);}D N=0.00035;Q(!M iG){ne(M jl,M jl+M ju/2,M.end());D X=M[M ju/2];D W=l_(H_(3.5,hH/2.8));N=X/W;
}D P iP v_<D>L;L.reserve(512);O(I ev bZ ev<1400&&L ju<400;++ev){jA;Q((ev&1)==0||jb==0){I d b1*jx;Q(a.s+w>cG)kl I cJ=bO j6,cA=bO h+2]jT ke-jf;}E{I d=kA;I jI Q(r==h+1)kl I fQ=(r<h)?h:(h+1);fv x=hP(a,r,fQ);Q(x.eD&&a.s+x.w<=cG){D cH=df(a.cw+x.H,a.cX+x.G,a.s+x.w)-jf;}E Q(h+1 iW a_(r-(h+1))>=2){I f=Y_(r,h+1),e=H_(r,h+1);Q(gI(a,f,e)){Z w,H,G;gL(a,f,e,w,H,G);Q(a.s+w<=cG){ke-jf;}}}}}f8=c_(N*1.15,8e-5,0.00085);D S=N;Q(L ju>=16){uz cO=L ju/5;ne(L jl,L jl+cO,L.end());S=L[cO]/(-l_(.32));}R c_(.55*N+.45*S,6e-5,.0042);
}I_ B gQ(cl t)C{R fB&&gS>0&&t.A&&fY<.24&&D(t.cw)>=.9*D(gS)&&D(jR(0,t.s-gX))*c3<=.016;}template<class P>jp ig(jV,I f,I dS,I dP,P fR)C{Z dq=0,dZ=0,ei=0,N=0,gk bZ I L=0,dT=Y_(dP-1,dS>0?g-f:f-1);M_(c,0,dT){I e=f+c*dS,d ch];L=H_(L,c+dS*((dS>0?y iL:v iL)-f));dT=Y_(dT,c+dS*((dS>0?v iL:y iL)-f));Q(L>dT||c>dT)K_;Q(dS>0){G_(m,dn iL,dn[d i8)Q(kd>=f)R;}E{G_(m,dB iL,dB[d i8)Q(jm<=f)R;}dq+=dS*(ja*gk-jx*N);N+=ja;gk+=jx;Q(c==0)kl I k ch-dS];dZ+=dS*(cz(d,k)-cz(k,d));ei+=dS*(cB(d,k)-cB(k,d));Q(c<L)kl
kJ Y_(f,e),cC=H_(f,e),b=bO p],n=bO cC],cJ=bO p ji,M=bO cC i8;fR(p,cC,dq,dZ+cz(cJ,n)+cz(b,M)-cz(cJ,b)-cz(n,M),ei+cB(cJ,n)+cB(b,M)-cB(cJ,b)-cB(n,M));}}jp ie(u&a,I f,I e,Z dq,Z dZ,Z ei){reverse(a.i+f,a.i+e+1);gl(a,f,e);a.cw+=dZ;a.cX+=ei;a.s+=dq;a.A=jP;}float ho[o*o jX D g3 iN D gj bZ unsigned h2[o*o jX n_ B io(cl f,cl e,u&eb,D ak,B reverse)C{I S[o],U[o],af[o],cP bZ cl p=reverse?e:f;cl cC=reverse?f:e;M_(k,1,g){kk cC bT p.i[k]];I n=I(lower_bound(S+1,S+1+cP,cq)-S);af[k]=n==1?0:U[n ji;
S[n]=cq;U[n]=k;cP+=n>cP;}Q(cP==g)b9 I b bR,d bR,L[o],ad i5 b[cP i8=d[cP i8=g+1;O(I n=cP,j=U[cP];n;--n,j=af[j]){I ae=p.i[j];b[n]=f bT ae];d[n]=e bT ae];}kg{L bY c;G_(k,b iT+1,b jh)ad[f.i[k]]=c;}A_ find iJ(I j){W_(L[j]!=j){L[j]=L[L[j]];j=L[j];}R j;};kg G_(j,d iT+1,d jh){kw find(c),cr=find(ad[e.i[j]]);Q(k!=cr)L[k]=cr;}U_ aj{Z dq=0,dZ=0,aa=0,Y j5 N bZ};aj eB i5 I ai[o],ah[o],count bZ B W bR;kg{I l=ai bY find(c);Q(b iT+1==b jh&&d iT+1==d jh)kl A_&cE=eB ks;Q(!W ks){W ks=T;ah[count jt l;
}Z dh=0,ff bZ A_ X iJ(cl P,I f3,I ag,I dg){M_(j,f3+1,ag){I cJ=P.i[j ji,cQ=P.i[j];cE.dZ+=dg*cz(cJ,cQ);cE.aa+=dg*cB(cJ,cQ);Q(j==ag)K_;cE.dq+=dg*cs[cQ]*(P iI j ji-P iI f3]);dh+=dg*cu[cQ];ff+=dg*cs[cQ];}};X(f,b iT,b jh,-1);X(e,d iT,d jh,1);cE.dq+=(f iI b iT]+cE.Y)*ff+dh*(f.cW[g]-f.cW[b jh ji);cE.Y+=dh;}D cR=dF(f.cw),dw=df(f.cw,f.cX,f.s);B ac=F,dt bR;I M[o],size bZ L_(j,count){I l=ah[j];A_&cE=eB ks;cE.N=cR*cE.dZ-2.e-6*cE.aa-ak*cE.dq;Q(cE.N<=1.e-13)kl kw size++;W_(k&&eB[M[k ji].N<cE.N){
M[k]=M[k ji;--k;}M[k]=l;dt ks=T;}Q(!size)b9 A_ ab iJ(){u cN;I k bZ kg{B gc=dt[ai iT];C I*n=gc?d:b;C A_&al=gc?e:f;G_(j,n iT+1,n jh)cN.i[++k]=al.i[j];Q(c<cP)cN.i[++k]=f.i[b jh];}Q(k!=g)b9 d0(cN);Q(!cN.A||!ep(cN))b9 D dD=df(cN.cw,cN.cX,cN.s);Q(dD<=dw+1.e-13)b9 dw=dD;eb=cN;ac=T;ky};Q(!ab()&&size>1){f_(dt,cP+1,F);L_(c,Y_(size,12)){I l=M iT;dt ks=T;Q(!ab())dt ks=F;}}R ac;}h_ V gi(u&a,D aU,D a5,D bL,B ag){Q(g<=1)R;D dU je D bc=0,bm bZ bQ L_(c,Y_(5,jb)){I d=dx bS iT;D m=c1(dU,b,d);bc+=a_(m-c1(dU,d,b));
bm+=H_(0.,m-gh bS);}D aw=dN?3.5:12.;Z a0=jR(1,cG/125);A_ ab iJ(Z q)->D{R(q<=cG)?0.:(aw*D(q-cG)*c3);};D fP=bP;D ay=H_(1e-4,aU-fP);D em=a5;D bJ=bL/H_(1e-12,a5);I aT j5 a1=1.,fQ=.085;I aG=0,az j5 aY iN I aN j5 bh=fP;u6 ec bZ A_ aV iJ(Z H,Z G,Z w)->D{D aS iN{D p=D(H)*dU;Q(p>-.02&&p<.02)aS=p*(1.-.5*p);E Q(1.+p>1e-12)aS=l_(1.+p);E R iX}R aS-D(w)*(1.+gj)*c3-2e-6*D(G);};A_ ai iJ(Z H,Z G,Z w)->D{Z c8=a.s+w;Q(!ag&&c8>cG)R iX Q(ag&&c8>cG+a0)R iX R aV(H,G,w)-(ab(c8)-ab(a.s));};A_ ak iJ(D cH,Z bE)->B{
Q(cH<=-1e20)b9
++az;Q(bE<=cG)++aG;B bx=(cH>=0.)||(cH>em*gW[(il++)&65535]);aT+=bx&&cH<-1e-12;R bx;};A_ bK j3{R c1(dU,b,d)-jk;};A_ ao j3{R D(Z(cy(b,d))>>44)*(1./2097152.);};A_ aK iJ()->I{I dJ i9;kW R dJ;D bw=ao(bO dJ],bO dJ i8);L_(di,5){I aR i9;D bd=ao(bO aR],bO aR i8);Q(bd<bw){bw=bd;dJ=aR;}}R dJ;};W_(T){Q(az>=1024){D bB=a.s*c3-.9992;gj=c_(gj+.12*c_(bB*600.,-1.,1.),0.,3.);Q(ag){D bp=D(aG)/D(az);Q(bp<.4)aw=Y_(300.,aw*1.35);E Q(bp>.85)aw=H_(1.2,aw*.85);Q(aG jr iV){a=cv;dU je}}Q(ay>1.){D bI=(az*fQ+2.)/(aT+2.);
a1=c_(a1*x_(bI,.095),.165,2.1);}aT bZ az bZ aG bZ}Q((++ec&255)==0){D now=bP;Q(now>=aU||now>=c6)K_;D am=(now-fP)/ay;em=a5*x_(bJ,am);Q(ay>1.){fQ=.11*x_(.05,am);em*=a1;g3=em;aY=(am>.1&&am<.96)?em*(.4)/24.:0.;Q((ec&1023)==0){C i1*i=a.i;++aN;G_(k,1,g)++h2[(i[k]<<9)|i[k i8];}}Q(am>.85)ag=F;Q(!ag&&a j2&&iV){a=cv;dU je}Q(ay>1.&&(ec&2047)jr am>=.26&&iV){u eb;Q(io(cv,a,eb,c3*(1.+gj),B((ec/2048)&1))){ew(eb);}}Q(now-bh>=.25&&now+.045<aU){C u*bo=(!a.A&&iV)?&cv:&a;Q(ay>1.&&aN>0){D v=24./aN;
bQ jn{
A_&count=h2 iZ;I ej=I(v*count+.5);iw(b,d,ej);count bZ}aN bZ}gf(bo->cw,bo);bh=now;}}Q(bc<.7*bm&&(b3 127)<45U){I q i9;I f=0,e kt dq=0,dZ=0,ei j5 dw=iX A_ fR iJ(I p,I cC,Z s,Z eB,Z gg){D d=ai(eB,gg,s);Q(d>dw){f=p;e=cC;dq=s;dZ=eB;ei=gg;dw=d;}};ig(a,q,1,14,fR);Q(f&&ak(dw,a.s+dq)){ie(a,f,e,dq,dZ,ei);cd;}kl}u3 aM=b3 127;Q(aM<6){jA,d b1*jx;I cJ=bO j6,cA=bO h+2]jT jj;Q(ak(cH,a.s+w)){gC(a,h);cd;}}E Q(aM<23){I q=aK();I U=bO q],S=jg;Q(!N&&dp[S]==0)kl I aC j5 M=iX fv a8;I a9=0,ba kt dC=0,aa=0,Y bZ
I dQ j7;I bN=Y_(dQ,5);u3 a6 bZ L_(j,bN){I cO;Q(j<2&&j<dQ&&(b3 3)!=0){cO=j;}E{D ax=ci;cO=Y_(dQ-1,I(ax*ax*dQ));}Q(a6&(1U<<cO)){cO=j%dQ;Q(a6&(1U<<cO))kl}a6|=(1U<<cO);I p,cC;Q(N){p=U;cC=dx[U][cO];}E{p=eo[S][cO];cC=S;}I dm=b4 p],ad=b4 cC];Q(ad==dm+1)kl A_ bv iJ(I bD,I bM){fv x=hP(a,bD,bM);Q(x.eD){D cH=ai(x.H,x.G,x.w);Q(cH>M){M=cH;aC=1;a8=x;dC=x.w;}}};A_ bu iJ(I ee,I ek){Q(ek jc ek iW a_(ee-ek)>=2){I fn=Y_(ee,ek),fo=H_(ee,ek);Q(gI(a,fn,fo)){Z w,H,G;gL(a,fn,fo,w,H,G);jj;Q(cH>M){M=cH;
aC=2;a9=fn;ba=fo j8;}}}};bv(ad,(ad<dm)?dm:(dm+1));bv(dm,(dm<ad)?(ad-1):ad);bu(ad,dm+1);bu(dm,ad-1);}Q(aC!=0 kM){Q(aC==1)ia(a,a8);E gE(a,a9,ba,dC,aa,Y);cd;}}E Q(aM<112){U_ aB{I f,c2,e;Z aj,m,q;I j=0,dR bZ};X_ I aE=19;aB aJ[aE],aI{};I a4 j5 bl bZ I al=0,dt kt aH=0,aF=0,aD=0,be=a.s,aX=a.s;D dT=iX C Z ap=cG+(ag?a0:0);C Z bf=ap+a0;I an=0,br j5 bq=1.;I q=aK();B a3=((b3 255)<85U);A_ a2 iJ(C aB&j,I dg){Q(j.j)h9(a,j.f,j.e,j.j,-j.c2,dg,j.q,j.aj,j.m);E Q(j.c2==-1&&j.e>j.f+1)gE(a,j.f,j.e,kS q,kS aj,kS m);
E Q(j.c2<0)fV(a,j.f,j.e,-j.c2,kS q,kS aj,kS m);
E fw(a,j.f,dg<0?j.e+1-j.f-j.c2:j.c2,j.e,kS q,kS aj,kS m);
};L_(P,aE){aB cx{};
D M=-1e30,af=iX C B aL=a3&&P+1<aE;A_ ah iJ(I f,I c2,I e)__attribute__((always_inline)){Z w;u6 as,at,au,aW=0,d6;Q(c2>0||f-c2==e){kw f-1,cr=k+a_(c2),end=c2>0?e:e-c2-1;Z fF=iU k],n=co k];w=(co cr]-n)*(iU end]-fF)-(iU cr]-fF)*(co end]-n);cm jy,d=ca],cq=bO end];kJ b6],cC=ca i8,av=bO end i8;as=cy(b,cC);at=cy(d,av);au=cy(cq,p);d6=as+at+au-cy(b,p)-cy(d,cC)-cy(cq,av);}E{kw f-1,cr=k-c2,v=e-1,j=v-c2;Z ga=iU cr]-iU k],ee=co cr]-co k];Z bi=iU j]-iU v],ek=co j]-co v];Z bF=iU v]-iU cr],bG=co v]-co cr];
w=bi*ee-ga*ek+(bi-ga)*bG+bF*(ee-ek);cm jy,d=ca],n=bO v],cq=jw];kJ b6],cC=ca i8,av ch],f3=jw i8;as=cy(b,av);at=cy(d,f3);au=cy(n,p);aW=cy(cq,cC);d6=as+at+au+aW-cy(b,p)-cy(d,cC)-cy(n,av)-cy(cq,f3);}Z H=fd(d6),G=i1(d6);I ac=fy(d6);Q(P){C aB&cJ=aJ[P ji;Q(!(aH+H||aF+G||aD+w)||!(cJ.aj+H||cJ.m+G||cJ.q+w))R;}Z kT R;D cH i2{kP{f,c2,e,H,G,w,0,ac};}jq=cH;Q(aL&&cH<0&&cH>-.005){kJ I(Z(as)>>44),cC=I(Z(at)>>44);kk I(Z(au)>>44),n=I(Z(aW)>>44);I a7=Y_(p,cC),bb=Y_(cq,n);I bz=Y_(0,Y_(a7,bb));I fZ=Y_(0,Y_(H_(a7,bb),Y_(H_(p,cC),H_(cq,n))));
D ar=bz/2097152.,bA=fZ/2097152.;er-=ar*.8+bA*.24;}Q(cH>=0)er+=10;Q(er>af){af=er;M=cH;cx={f,c2,e,H,G,w,0,ac};}};A_ bk iJ(I t,I j,I h,I dS){Q(t<1||j<1||H_(t,j)+h>g+1||a_(j-t)<=h)R;kJ bO t];Q(j<y[p]||j>v[p])R;M_(cE,1,8){I m=j+cE*dS;Q(m<1||m+h>g+1||a_(m-t)<=h)K_;I K=dS>0?m-1:m+h;Q(dS>0?K+h>v[bO K]]:K-h<y[bO K]])K_;Q(!iq(a,m,t,j,h))kl Z w,H,G;I ac j5 ar bZ ip(a,m,t,j,h,w,H,G,[&](I b,I d){Q(aL&&b&&d)ar=Y_(ar,ao(b,d));},&ac);Z kT kl D cH i2{kP{m,-h,t,H,G,w,j,ac};}jq=cH+(cH>=0?10.:-.8*ar);
Q(er>af){
af=er;M=cH;cx={m,-h,t,H,G,w,j,ac};}}};I U=bO q],S=jg;Q(!N&&dp[S]==0)K_;I W j7;static_assert(ft<=32);u6 aO bZ L_(di,(P?10:2)){Q(!P&&(di>=W||cx.c2))K_;Q(P&&di){Q(cY[U]&&dp[S])N=!N;W j7;}Q(P)W=Y_(W,10);D ax=ci;I cO=Y_(W-1,I(ax*ax*W));Q(!P&&(b3 255)<240U){A_ bn iJ(I cq){I L=N?q:b4 eo[S][cq]];I r=N?b4 dx[U][cq]]:q+1;Q(r==L+1||(j1-1))R-1e6;kJ bO L],cC=bO r],f=jL,e=bO L i8;D eG=-.6*(N?ao(f,cC):ao(p,e))-4e-05*cq;Q((aO>>(cq+32*I(N)))&1)R-1e6;R eG;};D bs=bn(cO);G_(c,1,2){kk Y_(W-1,I(ci*ci*W));
Q(cq==cO)kl
D fq=bn(cq);Q(fq>bs){cO=cq;bs=fq;}}}u6 aQ=1ull<<(cO+32*I(N));Q(aO&aQ){Q(!P||af>-.00020)kl u3 cD=u3(~(aO>>(32*I(N))))&((1U<<W)-1);Q(!cD)kl cO=z_(cD);aQ=1ULL<<(cO+32*I(N));}aO|=aQ;I L=N?q:b4 eo[S][cO]];I r=N?b4 dx[U][cO]]:(q+1);Q(r==L+1)kl __builtin_prefetch(&fb[bO L]*eP+bO r]],0,1);__builtin_prefetch(&fb[jL*eP+bO L i8],0,1);Q(j1-1)kl{I J=Y_(L+1,r),cF=H_(L+1,r);I c4=Y_(cF-J-I(r<=L),4);I dj=1,dM=1;O(I h=1;h<=c4&&(dM<=c4||dj<=c4);++h){Q(dj<=c4){I f=J+h-1,e=cF+h-1;Q(e>g||e>v[b6]]||f<y[bO e]])dj=c4+1;
E{
I cC ch],p=b6];G_(m,dn[cC],dn[cC i8){kk kd;Q(kD(cF-J)){dj=c4+1 jW}}iQ{kk jm;Q(cq<cF)dj=H_(dj,cq-J+1);}Q(h>=dj)ah(J,-h,cF);}}Q(dM<=c4){I f=J-h,e=cF-h;Q(f<1||e>v[b6]]||f<y[bO e]])dM=c4+1;E{I cC ch],p=b6];iQ{kk jm;Q(kD(cF-J)){dM=c4+1 jW}}G_(m,dn[cC],dn[cC i8){kk kd;Q(cq>=J)dM=H_(dM,cF-cq);}Q(h>=dM)ah(f,-h,e);}}}}Q(a3&&!P){I h bV(1,3);bk(r,L+1,h,1);bk(L+1-h,r-h,h,-1);}Q(r>L+1){I eR=r-1-L;I dj=(y[bO r]]<=L+1)?Y_(g-r+1,36):0;I dM=(v[bO L]]>=r-1)?Y_(L,36):0;Q(dj&&jF fE(L+1,r-1)<r)dj bZ
Q(dM&&jz fE(L+1,r-1)<r)dM bZ
Q(!(dj|dM))kl
G_(k,L+1,r){
kJ jy;dj=Y_(dj,v[p]-k);dM=Y_(dM,k-y[p]);}G_(e,r,r+dj){I p ch];Q(y[p]>e-eR)K_;B aq=F;G_(m,dn[p],dn[p i8){kw b4 dW iS}Q(aq)K_;ah(L+1,eR,e);}O(I f=L;f>L-dM;--f){kJ b6];Q(v[p]<f+eR)K_;B aq=F;iQ{kw b4 dX iS}Q(aq)K_;ah(f,L-f+1,r-1);}}E{I J=H_(r,r+L-v[bO r]]);I cF=Y_(L-1,r+L-1-y[bO L]]);cF=jF fE(r,cF)-1;Q(J>cF||jz fE(cF+1,L)<=L)kl i1 eH i5 eH[L i8=g;O(kw L;k>J;--k){eH[k]=i1(Y_<I>(eH[k i8,k-y[jy]));Q(eH[k]<=J-r){J=k jW}}O(I e=r;e<=cF&&J<=cF;++e){I p ch];J=H_(J,e+L-v[p]);iQ{kw jm;Q(k<=L)J=H_(J,k);
}I c2=e-r+1;Q(e>=J&&c2<=eH[e i8)ah(r,c2,L);}}}Q(P){I dP=7;I J=H_(q+1-dP,1);O(kc e){jO(f,q,J){Q(v[b6]]<f+e-q){J=f+1 jW}ah(f,q+1-f,e);}}}Q(P>0){cm bO q],d=bO q i8;D bH=H_(0.,-bK(b,d));D by=c_(M-bl+(M<0?.5*(af-M):0.),0.,.004);D fA=(by-bH-ho iZ)*.15;ho iZ+=float(fA);hX(b,d,dU);}bl=M;Q(!cx.c2)K_;aJ[al jt cx;a4+=cx.dR;aH+=cx.aj;aF+=cx.m;aD+=cx.q;B bC=al<aE&&al-dt<5&&dT<0&&M>-.003&&a3&&af>dT-0.00068;Q(!bC){--al jW}a2(cx,1);I X j5 ae=1.;D aA=1e30;I h=cx.c2;O(I k:{cx.j?cx.j-1:cx.f-1,cx.j?cx.j-h-1:(h<0?cx.f-h-1:cx.e-h),h<0?cx.e-1:cx.e,h<0?cx.e-h-1:0,cx.j?(cx.j<cx.f?cx.f-h-1:cx.f-1):0}){
Q(k<1||k>=g)kl
D n=ao(jy,bO k i8);Q(n<aA){ae=aA;X=q;aA=n;q=k;}E Q(n<ae){ae=n;X=k;}}Q(an&&b4 an]+1==b4 br]){D d=bq+8e-05;Q(d<aA-2e-05){ae=aA;X=q;q=b4 an];}E Q(d<ae){ae=d;X=b4 an];}}bq=ae;an bZ Q(X>0&&X<g&&X!=q&&ae<-0.0002){an=bO X];br=bO X i8;}}D fC iN L_(c,dt){C A_&p=c+1==dt?aI:aJ iT;fC+=p.j?5:p.c2<0&&p.e>p.f-p.c2?4:3;}fC*=.25;B bg=dt&&ak(dT<0?dT+em*(.56)*Y_(5.,fC):dT,aX);dt=bg?dt-1:0;W_(al>dt){a2(aJ[--al],-1);}Q(bg){a2(aI,1);cd;}}E Q(aM<115&&g>=6){I dJ=aK();cm bO dJ],n=bO dJ i8;I dO=0,dY=0,aP kt dC=0,aa=0,Y j5 M=iX
A_ bt iJ(I p,I cC,B aZ){I J=Y_(p,cC),cF=H_(p,cC);I c4=Y_(cF-J-I(aZ?cC>p:cC<p),9);c4=Y_(c4,aZ?J:g+1-cF);M_(z,2,c4){I bj=aZ?1-z:0;I f=J+bj,e=cF+bj;Q(!hd(a,f,e,z))kl Z w,H,G;hh(a,f,e,z,w,H,G);jj;Q(cH>M){M=cH;dO=f;dY=e;aP=z j8;}}};Q(jb)bt(dJ+1,b4 kA],F);Q(dp[n])bt(dJ,b4 eo[n][ct.cT(0,Y_(6,dp[n])-1)]],T);Q(aP!=0 kM){fV(a,dO,dY,aP,dC,aa,Y);cd;}}E Q(g>=5){I q=aK();I dP=(gU>.02||fY>.05)?12:5;I J=H_(q+1-dP,1);I dO=0,dY kt dC=0,aa=0,Y j5 M=iX O(kc e){jO(f,q,J){Q(v[b6]]<f+e-q){J=f+1 jW}
Z w,H,G;gM(a,f,q+1-f,e,w,H,G);jj;Q(cH>M){M=cH;dO=f;dY=e j8;}}}Q(dO kM){fw(a,dO,q+1-dO,dY,dC,aa,Y);cd;}}}}V fK(u&a,I N){C I M[]={2,7,3,5,6,2,7,8,4,5,0,1};B P=(!dN&&D(a.s)*c3<.4);O(I q bZ q<N b5;++q){I L=M[(iB++)%12];Q(P&&L==5)L=7;fG(a,L,F);}}V fJ(u&a,I N,I P){Q(g<4)R;C I M[]={3,4,0,1,3,2,4,0};O(I q bZ q<N b5;++q){kj M[q&7]:(q%3);eE(a,1,g,cZ,fz,F);}Q(g>28){C I S[]={46,78,128,56};O(I n bZ n<P b5;++n){I L=Y_(g,S[n&3]);I z bV(1,g-L+1);kj M[(n+1)&7]:(n%3);eE(a,z,z+L-1,cZ,fz,F);}}}n_ V ir(u&a,I X){
Q(g<=5)R;
D cR je Z P=cG+jR(1,cG/200);I M=H_(8,g/4);I L bZ O(I ev bZ ev<X*30&&L<X;++ev){I f bV(2,g-2);L_(di,2){I N bV(2,g-2);Q(c1(cR,bO N ji,bO N])<c1(cR,b6 ji,b6]))f=N;}I U=Y_(6,g-f);I W=ev&3;Q(W==0){I z=1;W_(z<U&&y[b6+z]]<v[b6+z]]&&c1(cR,b6 jQ,b6+z])>=f1(b6 jQ,.25)){++z;}I S=b6 ji;Q(cY[S]>0){I d=dx[S][ct.cT(0,Y_(6,cY[S])-1)];I jI Q(r>=f+z&&r<=f+M&&r+z-1 iW c1(cR,jL,d)<f1(jL,.45)&&hd(a,f,r,z)){Z w,H,G;hh(a,f,r,z,w,H,G);Q(a.s+w<=P&&G<=25000){fV(a,f,r,z,w,H,G);++L;kl}}}}Q(W<=2){I z bV(1,U);
Q(f+2*z<=g){
I e bV(f+z,Y_(g-z+1,f+M));Q(hd(a,f,e,z)){Z w,H,G;hh(a,f,e,z,w,H,G);Q(a.s+w<=P){fV(a,f,e,z,w,H,G);++L;kl}}}}I e bV(H_(1,f-M),Y_(g,f+M));Q(a_(f-e)>=2){I fn=Y_(f,e),fo=H_(f,e);Q(gI(a,fn,fo)){Z w,H,G;gL(a,fn,fo,w,H,G);Q(a.s+w<=P){gE(a,fn,fo,w,H,G);++L;}}}}}n_ V hx(u&dy,I,B){k3 R;fJ(dy,jH?3:5,jH?8:16);fK(dy,jH?28:16);Q(bP<c6)fJ(dy,jH?2:4,2);Q(bP<c6)fK(dy,jH?12:8);Q(dy.A)dI(dy);Q(iV&&dy.A b5){u eb;Q(gY(cv,dy,eb,F))dy=eb;Q(gY(cv,dy,eb,T))dy=eb;}Q(dr ju>=2&&dy.A b5){O(uz ey bZ ey<dr ju b5;++ey){
u eb;Q(gY(dy,dr[ey],eb,(ey&1)!=0))dy=eb;}}Q(dy.A)dI(dy);}I_ I iE(cl t,I k)C{R t.i[k];}n_ B iz()C{I M[11]{},L[11]{},i[11]{},dw[11 jX jd M[eY[m]]|=1<<eX[m];b0 M_(l,gR iT,g2 iT)L ks|=1<<c;D fq=-1e100;A_ fR iJ(A_&&N,I j,I e4,Z dh,Z s,Z eB,Z gg)->V{Q(s>cG)R;Q(j>g){D cq=df(eB,gg,s);Q(cq>fq){fq=cq;b0 dw bY i iT;}R;}I dd=i[j ji;O(I cD=L[j]&~e4;cD;cD&=cD-1){kJ z_(cD);Q(M[p]&~e4)kl i[j]=p;N(N,j+1,e4|(1<<p),dh+cu[p],s+dh*cs[p],eB+cz(dd,p),gg+cB(dd,p));}};fR(fR,1,0,0,fs,0,0);Q(!dw[1])b9 b0 printf("%d%c",dw iT,c==g?'\n':' ');
ky}n_ V id(u&aa)C{I P[o],N i5 bQ{P bS=gR bS;N bS=g2 bS;}L_(c,e3){I dM=e2 iT,dj=e2[e3-c ji;jd{cm eX[m],d=eY[m];Q(b==dM)P iL=H_(P iL,P bS+1);Q(d==dj)N bS=Y_(N bS,N iL-1);}}L_(dV,4){B M=dV&1,Y=dV>=2;I d7 bR,U[o],L[o],W bR;jd++d7[M?eX[m]:eY[m]];bQ{U bS=M?g+1-N bS:P bS;L bS=M?g+1-P bS:N bS;Q(U bS>L bS||U bS<1||L bS>g)R;++W[L bS];}u S;b0{I X=g;Q(!Y){I count bZ M_(l,c,g){count+=W ks;Q(count==l-c+1){X=l jW}}}I p bZ bQ Q(!d7 bS&&U bS<=c&&c<=L bS&&L bS<=X){Q(!p){p=b;kl}Z fA=jo*cs[p]-cu[p]*cj;
Q(M)fA=-fA;
Q((Y&&L bS!=L[p])?L bS<L[p]:fA<0||(fA jr L bS<L[p]))p=b;
}Q(!p)K_;S.i[M?g+1-c:c]=i1(p);--W[L[p]];d7[p]=-1;jd{cm eX[m],d=eY[m];Q(M?p==d:p==b)--d7[M?b:d];}Q(c==g){d0(S);Q(S.A){aa=S;R;}}}}}n_ V ix(){ij();iu();Q(g==1){printf("1\n");R;}Q(g<=10&&iz())R;iC();Q(gV==g){u ag;b0 ag.i[y iT]=i1(c);cb{Q(h>1)putchar(' ');printf("%d",ag jY);}putchar('\n');R;}ic();A_ cS=ib();Q(cS iG){
u a;cb ck=i1(e2[j6);d0(a);cS kz;}Q(!iV){i4;O(jE++c){D ar=Y_(c6-.15,bP+1.8);hY(cS iT,ar);Q(cS iT.A)dI(cS iT);}}cl al=iV?cv:cS[0];gf(al.cw,&al);Q(g<=cZ&&iV){u ad=cv;eE(ad,1,g,g,0,F);D ap=hJ(cv);gi(ad,Y_(1.8,c6),ap*1.4,ap*.02,T);Q(iV){u dy=cv;eE(dy,1,g,g,0,F);}}E{t_(cS jl,cS.end(),[&](cl f,cl e){Q(f.A!=e.A)R f.A>e.A;Q(!f.A)R f.s<e.s;R df(f.cw,f.cX,f.s)>df(e.cw,e.cX,e.s);});B Y=(jH&&gU<.02&&(dN||D(iV?cv.s:gX)*c3>=.45));v_<u>N;uz av=Y?2:3;I aC=H_(1,I((g-1)*.86));O(C A_&c7:cS){B ae=F;
O(C A_&t:N){
Q(hj(c7,t)>=aC){
ae=T jW}}Q(!ae)N.pb(c7);Q(N ju>=av)K_;}Q(N iG)N.pb(cS[0]);O(A_&t:N){Q(t.A){fJ(t,4,2);fK(t,8);dI(t);}}D P=hJ(iV?cv:N[0]);D af=.13;D now=bP;Q(now<af&&N ju>1){D ay=(af-now)/D(N ju);O(uz X bZ X<N ju;++X){A_&t=N[X];B ab=(X jr gQ(t));D aE=ab?Y_(P*.88,f8*.95):(P*(Y?.9:1.));D aF=ab?Y_(P*.28,f8*.3):(P*(Y?.32:.34));gi(t,bP+ay,aE,aF,T);Q(!t.A&&t j2){eE(t,1,g,cZ,1,T);fG(t,2,T);}Q(t.A){fJ(t,3,6);fK(t,8);dI(t);}}Q(dr ju>=2&&iV){u cQ=cv;O(uz ey bZ ey<dr ju;++ey){u ah;Q(gY(cQ,dr[ey],ah,(ey&1)!=0))cQ=ah;
}}}u L=iV?cv:N[0];gf(L.cw,&L);D ao kV;D ai=4.36;D an=4.6;Q(bP<ai){gi(L,ai,ao*.58,ao*.16,T);Q(iV)L=cv;fJ(L,4,12);fK(L,12);Q(L.A)dI(L);gf(L.cw,&L);}Q(bP<an){Q(iV&&df(cv.cw,cv.cX,cv.s)>df(L.cw,L.cX,L.s)jB){L=cv;}D aD kV;D am=g3>0.?g3:aD*.16;gi(L,an,am,am*.18,T);Q(!L.A&&iV)L=cv;Q(L.A)dI(L);}Q(iV b5){u as=cv;hx(as,0,T);Q(iV&&bP+.045<c6)gf(cv.cw,&cv);}I U=1;I aa bZ I aj=H_(3,g/55);I at=H_(7,g/22);I au=H_(8,g/14+3);I W=aj;W_(iV b5-.018){D az=gF;u S=(U%3 jr dr ju>=2)?dr[ct.cT(0,I(dr ju)-1)]:cv;
ir(S,W);D aq=Y_(c6,bP+(jH?.22:.15));gi(S,aq,P*(jH?.42:.28),P*.015,T);Q(!S.A&&S j2 b5){C I aA[]={5,7,2,0,7,5};eE(S,1,g,cZ,U%3,T);Q(S j2)fG(S,aA[U%6],T);}k3 K_;Q(ep(S)){hx(S,U,(U&1)==1);}++U;Q(gF>az jB){W=aj;aa bZ u aB=cv;hx(aB,U++,F);}E{++aa;B ac=(jH&&aa>=2&&!gQ(cv)&&D(cv.s)*c3>=.48);W=Y_(ac?au:at,W+(ac?2:1));}}}u M=iV?cv:gT;d0(M);Q(!M.A&&gT.A){M=gT;d0(M);}Q(!M.A&&!cS iG)M=cS[0];Q(!M.A)id(M);{B fM bR;I ak i5 I ax bZ cb{I d=M jY;Q(d jc d iW!fM iL)fM iL=T;E M jY bZ}jn Q(!fM iL)ak[ax jt d;
O(I h=1,aw bZ h<=g;++h){
Q(M jY==0)M jY=i1(ak[aw++]);
}}cb{Q(h>1)putchar(' ');printf("%d",M jY);}putchar('\n');fflush(stdout);}};}
int main(){static h6 iA;iA.ix();return 0;}
