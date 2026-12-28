// Direct verifier for integer residual sweeps. Little-endian input.
#include <bits/stdc++.h>
using namespace std;
using I=__int128_t; using U=uint32_t; using L=uint64_t;
const U N=66394558, M=65535;
const I S=I(1000000000000000000LL);
void need(bool x){if(!x){cerr<<"failure\n";exit(1);}}
I number(){
 string s;need(bool(cin>>s)&&s.size()<=28);
 I n=0;for(auto c:s){need(c>='0'&&c<='9');n=10*n+c-'0';}
 need(n>0&&n<S);return n;
}
template<typename T> vector<T> readfile(const char* name){
 vector<T> t(N);ifstream f(name,ios::binary);
 need(bool(f.read((char*)t.data(),N*sizeof(T)))&&f.peek()==EOF);return t;
}
struct Scan {U arm,delta;};
Scan line[65536][2][2];
int head(int a){return (a>>1)&1;}
unsigned history[65536];
U opposite(U m){return (m>>1)+2*(m&1);}
struct Pair{ L mask; U rank; } __attribute__((packed));
vector<Pair> address(1<<26);
vector<L> keys;
vector<array<long,4>> P;
I coeff[256][2];
U findrow(U a,U b){
 U key=(a<<16)+b;
 if(a&2)key^=0xaaaaaaaaU;
 Pair z=address[key>>6]; L bit=1ULL<<(key%64);
 U i=z.rank+__builtin_popcountll((bit-1)&z.mask);
 need(i<N&&keys[i]==key);
 return i;
}
// Cache one packet for each swap orbit. The child index fits 26 bits.
struct Arm {
 U child[4];
 unsigned char hist,flag;
 void prepare(U a,U b){
   hist=history[a];
   flag=(a>>14&1)?0:1+((a>>15)^head(a));
   for(U t=0;t<2;t++)for(U c=0;c<2;c++){
    U u=head(a)^t;
    auto [next,d]=line[b][u][c];
    child[2*t+c]=findrow((4*a+2*u+d)&M,next)+d*(1U<<26);
   }
 }
};
struct Packet {U i,j;Arm x,y;};
struct Cost {
 I term[2][2][4];
 void init(const Arm& a){
   for(int t=0;t<2;t++)for(int c=0;c<2;c++){
    U z=a.child[2*t+c];
    auto &row=P[z&((1<<26)-1)];
    long w=long(coeff[2*a.hist+t][z>>26]);
    auto price=[&](long p){return I(w+(p>0))*p;};
    int m=t?opposite(a.flag):a.flag;
    I first=price(row[m]),last=price(row[m?3:0]);
    term[t][c][0]=first;term[t][c][3]=last;
    term[t][c][1]=a.flag==2?last:first;
    term[t][c][2]=a.flag==1?last:first;
   }
 }
 I eval(U m,U n,U d)const{
   return term[0][(n>>d)&1][m]+term[1][(n>>(1-d))&1][m];
 }
};
inline long half(I x){
 // Truncate the two high factors of x/(2*S) downward, then correct exactly.
 using W=__uint128_t;
 constexpr W r=(W(1)<<122)/(2*S);
 long y=long(((W(x)>>58)*r)>>64);
 I remain=x-I(y)*(2*S);
 if(remain>=2*S)++y;
 if(remain>=4*S)++y;
 return y;
}
int main(int argc,char**argv){
 need(argc==5&&sizeof(P[0])==32);
 for(auto& a:coeff)for(auto& v:a)v=number();
 keys=readfile<L>(argv[1]);
 P=readfile<array<long,4>>(argv[2]);
 for(auto &row:P)for(long p:row)need(p>-(1L<<58)&&p<(1L<<58));
 for(U i=0;i<N;i++){
  L k=keys[i];need(k<=UINT32_MAX&&!(k&0x20000)&&(!i||keys[i-1]<k));
  auto& z=address[k>>6];if(!z.mask)z.rank=i;
  z.mask|=1ULL<<(k%64);
 }
 findrow(0x5555,0x5555);
 for(U b=0;b<=M;b++){
  int c0=head(b);
  for(int i=7;i>0;i--)history[b]=2*history[b]+(head(b>>(2*i))^c0);
  for(int u=0;u<2;u++)for(int c=0;c<2;c++){
   int top[9]={},bottom[9]={c};U v=0;
   for(int k=1;k<=8;k++){
    U code=b>>(16-2*k)&3;
    top[k]=top[k-1]+(code&1);
    bottom[k]=max({top[k],bottom[k-1],top[k-1]+int((code>>1)==unsigned(u))});
    v=v*4+(code&2)+bottom[k]-bottom[k-1];
   }
   line[b][u][c]={v,U(bottom[8]-top[8])};
  }
 }

 vector<Packet> work(33201327);
 U next=0;
 for(U i=0;i<N;i++){
   U a=keys[i]>>16,b=keys[i]&M;
   U j=findrow(b,a);
   if(i<=j){need(next<work.size());work[next].i=i;work[next++].j=j|(head(b)<<26);}
 }
 need(next==work.size());
 #pragma omp parallel for schedule(dynamic,8192)
 for(U k=0;k<next;k++){
    auto& p=work[k]; U a=keys[p.i]>>16,b=keys[p.i]&M;
    p.x.prepare(a,b);p.y.prepare(b,a);
 }
 vector<L>().swap(keys);vector<Pair>().swap(address);
 vector<array<long,4>> R(N);
 int count=stoi(argv[3]);
 for(int it=0;it<count;it++){
 long minimum=LONG_MAX;
 
 
 #pragma omp parallel for schedule(dynamic,4096) reduction(min:minimum)
 for(U k=0;k<next;k++){
   auto& p=work[k];
   U i=p.i,j=p.j&((1<<26)-1),d=p.j>>26;
   if(k+14<next){
     auto& f=work[k+14];
     __builtin_prefetch(&P[f.j&((1<<26)-1)]);
     for(int a=0;a<4;a++){
       __builtin_prefetch(&P[f.x.child[a]&((1<<26)-1)]);
       __builtin_prefetch(&P[f.y.child[a]&((1<<26)-1)]);
     }
   }
   Cost x,y;x.init(p.x);y.init(p.y);
   I lr[4],rl[4];
   for(int m=0;m<4;m++)lr[m]=rl[m]=I(1)<<125;
   long ma=*min_element(P[i].begin(),P[i].end()),mb=*min_element(P[j].begin(),P[j].end());
   minimum=min(minimum,ma+mb);need(ma+mb>=10000000);
   for(U m=0;m<4;m++)for(U n=0;n<4;n++){
     long H=P[i][m]+P[j][n];
     I slack=H*S-x.eval(m,n,d)-y.eval(n,m,d);
     need(slack>=0);
     lr[m]=min(lr[m],slack);rl[n]=min(rl[n],slack);
   }
   for(int m=0;m<4;m++){
     lr[m]=min(lr[m],(P[i][m]+mb-10000000)*S);
     rl[m]=min(rl[m],(P[j][m]+ma-10000000)*S);
     R[i][m]=P[i][m]-half(lr[m]);
     if(j!=i)R[j][m]=P[j][m]-half(rl[m]);
     else need(lr[m]==rl[m]);
     need(abs(R[i][m])<(1L<<58)&&abs(R[j][m])<(1L<<58));
   }
 }
 cout<<"sweep "<<it<<" min_mass "<<minimum<<endl;
 if(it<count)P.swap(R);
 }
 if(string(argv[4])!="-"){
 ofstream out(argv[4],ios::binary);out.write((char*)P.data(),32L*N);out.close();need(bool(out));
 }
}
