#include <iostream>
#include <iomanip>
using namespace std;
const int MAX_SIZE=24, MAX_CELLS=576;
const long long SIGN_MOD=1000000007;
// Add a value to a signature.
void add(long long &s,long long x){s=(s*31+x)%SIGN_MOD;
}
// Advance the random state and return it.
long long nextRandom(long long &s){return s=s*48271%2147483647;
}
// Draw an integer in the inclusive interval.
int randomNumber(long long &s,int l,int h){return l+nextRandom(s)%(h-l+1);
}
// Initialize a part's random stream.
void startPart(long long &s,int id,int p){s=id*10+p;
for(int i=0;i<10;i++)nextRandom(s);
}
// Calculate personal parameters.
void calculateParameters(int id,int a[]){
a[0]=12+id%7;
a[1]=40+id%31;
a[2]=id%2;
a[3]=10+id%6;
a[4]=12000+500*(id%13);
a[5]=12+id%5;
a[6]=16+id/10%7;
a[7]=5+id/100%3;
a[8]=id%8;
a[9]=2+id/1000%3;
a[10]=3+id/10000%4;
a[11]=6+id/7%3;
a[12]=20+id%11;
}
// Print a part signature.
void printSignature(int p,long long s,bool showOutput){if(showOutput)cout<<'P'<<p<<" SIGNATURE = "<<s<<'\n';
}
// Compute and optionally print Part 0.
long long part0(int id,int a[],bool showOutput){
calculateParameters(id,a);
long long s=0;
const char names[13][5]={"N","PCT","VAR","M","Q","R","C","SM","DIR","KW","KB","NR","K"};
for(int i=0;i<13;i++) {
add(s,a[i]);
if(showOutput)cout<<names[i]<<" = "<<a[i]<<'\n';
}
printSignature(0,s,showOutput);
return s;
}
// Compare two character arrays.
int compareText(const char a[],const char b[]){int i=0;
while(a[i]&&a[i]==b[i])i++;
return a[i]-b[i];
}
// Return text length.
int length(const char a[]){int i=0;
while(a[i])i++;
return i;
}
// Copy text.
void copyText(char a[],const char b[]){int i=0;
do {
a[i]=b[i];
}
while(b[i++]);
}
// Convert lowercase letters to uppercase.
void toUpperCase(char a[]){for(int i=0;a[i];i++)if(a[i]>='a'&&a[i]<='z')a[i]-=32;
}
// Generate mohallas in the prescribed order.
long long people(int id,int n,int t[],int sizes[],char code[][7],int locationRow[],int locationCol[],long long d[],long long &D,bool showOutput){
long long randomState,s=0;
startPart(randomState,id,1);
D=0;
int count[4]={},lo[4]={50,200,300,5},hi[4]={400,1500,6000,60},rate[4]={120,20,75,3000};
long long total[4]={};
const char types[]="HSRF";
for(int i=0;i<n;i++) {
int x=randomNumber(randomState,1,100);
if(x<=8)t[i]=0;
else if(x<=20)t[i]=1;
else if(x<=40)t[i]=3;
else t[i]=2;
sizes[i]=randomNumber(randomState,lo[t[i]],hi[t[i]]);
bool duplicate;
do {
code[i][0]='A'+randomNumber(randomState,0,25);
code[i][1]='A'+randomNumber(randomState,0,25);
code[i][2]='-';
int k=randomNumber(randomState,100,999);
code[i][3]='0'+k/100;
code[i][4]='0'+k/10%10;
code[i][5]='0'+k%10;
code[i][6]=0;
duplicate=false;
for(int j=0;j<i;j++)if(!compareText(code[i],code[j]))duplicate=true;
}
while(duplicate);
locationRow[i]=randomNumber(randomState,0,99);
locationCol[i]=randomNumber(randomState,0,99);
d[i]=(long long)sizes[i]*rate[t[i]];
D+=d[i];
count[t[i]]++;
total[t[i]]+=d[i];
add(s,t[i]+1);
add(s,sizes[i]);
for(int j=0;j<6;j++)add(s,code[i][j]);
add(s,locationRow[i]);
add(s,locationCol[i]);
add(s,d[i]);
if(showOutput)cout<<i+1<<' '<<code[i]<<' '<<types[t[i]]<<' '<<sizes[i]<<' '<<d[i]<<" ("<<locationRow[i]<<','<<locationCol[i]<<")\n";
}
if(showOutput) {
for(int i=0;i<4;i++)cout<<types[i]<<": "<<count[i]<<' '<<total[i]<<'\n';
cout<<"D = "<<D<<'\n';
}
add(s,D);
printSignature(1,s,showOutput);
return s;
}
// Distribute water proportionally with largest remainders.
void proportional(int n,long long d[],long long V,long long D,long long a[]){
long long rem[MAX_SIZE],left=V;
for(int i=0;i<n;i++) {
a[i]=D?V*d[i]/D:0;
rem[i]=D?V*d[i]%D:0;
left-=a[i];
}
for(int k=0;k<left;k++) {
int j=0;
for(int i=1;i<n;i++)if(rem[i]>rem[j])j=i;
a[j]++;
rem[j]=-1;
}
}
// Sort priority indices and allocate available water.
void priority(int n,int t[],long long d[],int var,long long V,int order[],long long a[]){
for(int i=0;i<n;i++)order[i]=i;
for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) {
int x=order[i],y=order[j];
if(t[y]<t[x]||(t[y]==t[x]&&(d[y]==d[x]?y<x:var?d[y]>d[x]:d[y]<d[x]))) {
order[i]=y;
order[j]=x;
}
}
for(int i=0;i<n;i++) {
int j=order[i];
a[j]=V<d[j]?V:d[j];
V-=a[j];
}
}
// Compute fairness measures.
void measures(int n,long long d[],long long a[],int m[]){m[0]=m[1]=m[3]=0;
m[2]=100;
for(int i=0;i<n;i++) {
int p=a[i]*100/d[i];
m[0]+=a[i]==d[i];
m[1]+=a[i]==0;
if(p<m[2])m[2]=p;
m[3]+=p;
}
m[3]/=n;
}
// Count values no larger than x using both searches.
void searches(int n,long long d[],long long x,int &ans,int &bc,int &locationCol){int l=0,h=n;
bc=locationCol=0;
while(l<h) {
int m=(l+h)/2;
bc++;
if(d[m]<=x)l=m+1;
else h=m;
}
ans=l;
for(int i=0;i<n;i++) {
locationCol++;
if(d[i]>x)break;
}
}
// Compute sharing policies and signature.
long long share(int n,int t[],long long d[],long long D,int pct,int var,bool showOutput){
long long V=D*pct/100,a[MAX_SIZE],b[MAX_SIZE],c[MAX_SIZE],sorted[MAX_SIZE],s=0;
int order[MAX_SIZE],m[4];
priority(n,t,d,var,V,order,a);
proportional(n,d,V,D,b);
long long left=V;
for(int i=0;i<n;i++)c[i]=0;
while(left) {
int active=0;
for(int i=0;i<n;i++)active+=c[i]<d[i];
long long step=left/active;
if(!step)step=1;
for(int i=0;i<n&&left;i++)if(c[i]<d[i]) {
long long v=d[i]-c[i];
if(v>step)v=step;
if(v>left)v=left;
c[i]+=v;
left-=v;
}
}
add(s,V);
if(showOutput) {
cout<<"V = "<<V<<"\nOrder: ";
for(int i=0;i<n;i++)cout<<order[i]+1<<' ';
cout<<'\n';
}
for(int i=0;i<n;i++) {
add(s,a[i]);
sorted[i]=d[i];
if(showOutput)cout<<i+1<<' '<<d[i]<<' '<<a[i]<<' '<<b[i]<<' '<<c[i]<<'\n';
}
for(int i=0;i<n;i++)add(s,b[i]);
for(int k=0;k<3;k++) {
measures(n,d,k==0?a:k==1?b:c,m);
if(showOutput)cout<<char('A'+k)<<" FULL ZERO MIN% AVG%: ";
for(int j=0;j<4;j++) {
if(k<2)add(s,m[j]);
if(showOutput)cout<<m[j]<<' ';
}
if(showOutput)cout<<'\n';
}
for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(sorted[j]<sorted[i]) {
long long x=sorted[i];
sorted[i]=sorted[j];
sorted[j]=x;
}
long long xs[3]={V/n,50000,250000};
for(int i=0;i<3;i++) {
int ans,bc,locationCol;
searches(n,sorted,xs[i],ans,bc,locationCol);
add(s,xs[i]);
add(s,ans);
add(s,bc);
add(s,locationCol);
if(showOutput)cout<<xs[i]<<' '<<ans<<' '<<bc<<' '<<locationCol<<'\n';
}
printSignature(2,s,showOutput);
return s;
}
// Calculate the place value used to record a selected request.
int requestValue(int index){int value=1;
for(int i=0;i<index;i++)value*=2;
return value;
}
// Recursively choose tanker requests, with optional pruning.
void choose(int i,int n,int q,int sizes[],int p[],int v,int l,int prioritySoFar,int selectedGroup,int &best,int &bestLitres,int &bestGroup,long long &calls){
calls++;
if(v==3) {
int bound=prioritySoFar;
for(int j=i;j<n;j++)bound+=p[j];
if(bound<best)return;
}
if(i==n) {
if(l<=q&&(prioritySoFar>best||(prioritySoFar==best&&l<bestLitres))) {
best=prioritySoFar;
bestLitres=l;
bestGroup=selectedGroup;
}
return;
}
if(v==1||l+sizes[i]<=q)choose(i+1,n,q,sizes,p,v,l+sizes[i],prioritySoFar+p[i],selectedGroup+requestValue(i),best,bestLitres,bestGroup,calls);
choose(i+1,n,q,sizes,p,v,l,prioritySoFar,selectedGroup,best,bestLitres,bestGroup,calls);
}
// Add selected request numbers and print them.
void group(int n,int selectedGroup,long long &s,bool showOutput){for(int i=0;i<n;i++)if((selectedGroup/requestValue(i))%2) {
add(s,i+1);
if(showOutput)cout<<i+1<<' ';
}
}
// Generate and solve tanker requests.
long long tanker(int id,int n,int q,bool showOutput){long long randomState,s=0,calls[3];
int sizes[MAX_SIZE],p[MAX_SIZE],best[3],bestLitres[3],bestGroup[3];
startPart(randomState,id,3);
for(int i=0;i<n;i++) {
sizes[i]=randomNumber(randomState,10,90)*100;
p[i]=randomNumber(randomState,1,9);
add(s,sizes[i]);
add(s,p[i]);
if(showOutput)cout<<i+1<<' '<<sizes[i]<<' '<<p[i]<<'\n';
}
for(int v=0;v<3;v++) {
best[v]=bestLitres[v]=bestGroup[v]=0;
calls[v]=0;
choose(0,n,q,sizes,p,v+1,0,0,0,best[v],bestLitres[v],bestGroup[v],calls[v]);
}
group(n,bestGroup[0],s,showOutput);
add(s,best[0]);
add(s,bestLitres[0]);
if(showOutput)cout<<" priority "<<best[0]<<" litres "<<bestLitres[0]<<'\n';
for(int v=0;v<3;v++) {
add(s,calls[v]);
if(showOutput)cout<<"Calls "<<v+1<<": "<<calls[v]<<'\n';
}
if(showOutput)cout<<"SAME ANSWER IN ALL VERSIONS: "<<(bestGroup[0]==bestGroup[1]&&bestGroup[1]==bestGroup[2]?"YES":"NO")<<'\n';
int q4=(sizes[0]+sizes[1]+sizes[2]+sizes[3])/2,bestPriority=0,l=0,m=0;
long long cc=0;
choose(0,4,q4,sizes,p,2,0,0,0,bestPriority,l,m,cc);
add(s,q4);
if(showOutput)cout<<"Q4 = "<<q4<<' ';
group(4,m,s,showOutput);
add(s,bestPriority);
add(s,l);
add(s,cc);
if(showOutput)cout<<bestPriority<<' '<<l<<' '<<cc<<'\n';
printSignature(3,s,showOutput);
return s;
}
// Absolute value of an integer.
int magnitude(int x){return x<0?-x:x;
}
// Generate heights, marks and rainfall.
void terrain(int id,int a[],int h[][MAX_SIZE],int mark[][MAX_SIZE],int rain[][MAX_SIZE]){
int r=a[5],c=a[6],tmp[MAX_SIZE][MAX_SIZE];
long long randomState;
startPart(randomState,id,4);
for(int i=0;i<r;i++)for(int j=0;j<c;j++) {
h[i][j]=randomNumber(randomState,0,499);
mark[i][j]=0;
}
for(int k=0;k<a[7];k++) {
for(int i=0;i<r;i++)for(int j=0;j<c;j++) {
int s=h[i][j],n=1;
if(i) {
s+=h[i-1][j];
n++;
}
if(j) {
s+=h[i][j-1];
n++;
}
if(i+1<r) {
s+=h[i+1][j];
n++;
}
if(j+1<c) {
s+=h[i][j+1];
n++;
}
tmp[i][j]=s/n;
}
for(int i=0;i<r;i++)for(int j=0;j<c;j++)h[i][j]=tmp[i][j];
}
int cr=randomNumber(randomState,0,r-1),cc=randomNumber(randomState,0,c-1);
for(int i=0;i<r;i++)for(int j=0;j<c;j++)h[i][j]+=12*(magnitude(i-cr)+magnitude(j-cc));
for(int k=1;k<=2;k++)for(int n=0;n<a[8+k];n++) {
int i,j;
do {
i=randomNumber(randomState,0,r-1);
j=randomNumber(randomState,0,c-1);
}
while(mark[i][j]);
mark[i][j]=k;
}
int sr=randomNumber(randomState,0,r-1),sc=randomNumber(randomState,0,c-1),p=randomNumber(randomState,60,120);
for(int i=0;i<r;i++)for(int j=0;j<c;j++) {
int v=p-6*(magnitude(i-sr)+magnitude(j-sc));
rain[i][j]=v<0||mark[i][j]==2?0:v;
}
}
// Find downhill destination of each cell.
void flow(int r,int c,int dir,int h[][MAX_SIZE],int mark[][MAX_SIZE],int next[],char arrows[][MAX_SIZE]){
const char orders[8][5]={"NESW","ESWN","SWNE","WNES","NWSE","WSEN","SENW","ENWS"};
for(int i=0;i<r;i++)for(int j=0;j<c;j++) {
int x=i*c+j;
next[x]=x;
arrows[i][j]=mark[i][j]==2?'#':mark[i][j]==1?'W':'o';
if(mark[i][j])continue;
int low=h[i][j];
for(int k=0;k<4;k++) {
char d=orders[dir][k];
int u=i,v=j;
if(d=='S')u++;
else if(d=='N')u--;
else if(d=='E')v++;
else v--;
if(u>=0&&u<r&&v>=0&&v<c&&mark[u][v]!=2&&h[u][v]<low) {
low=h[u][v];
next[x]=u*c+v;
if(d=='N')arrows[i][j]='^';
else if(d=='E')arrows[i][j]='>';
else if(d=='S')arrows[i][j]='v';
else arrows[i][j]='<';
}
}
}
}
// Recursively follow water, optionally caching sink coordinates.
void findSink(int x,int c,int next[],int memo[],bool memory,long long &calls,int &sr,int &sc){calls++;
int y=x;
if(memory&&memo[x]>=0)y=memo[x];
else if(next[x]!=x) {
findSink(next[x],c,next,memo,memory,calls,sr,sc);
y=sr*c+sc;
}
if(memory)memo[x]=y;
sr=y/c;
sc=y%c;
}
// Convert basin index into its name.
char basinName(int i){return i<26?'A'+i:'a'+i-26;
}
// Analyze basins and print maps and statistics.
long long analyze(int r,int c,int dir,int h[][MAX_SIZE],int mark[][MAX_SIZE],int rain[][MAX_SIZE],int labels[][MAX_SIZE],long long water[],int &basinCount,bool showOutput,bool heights){
int next[MAX_CELLS],memo[MAX_CELLS],sinks[MAX_CELLS],index[MAX_CELLS],cells[MAX_CELLS]={};
char arrows[MAX_SIZE][MAX_SIZE];
long long memoCalls=0,normalCalls=0,s=0;
basinCount=0;
flow(r,c,dir,h,mark,next,arrows);
for(int x=0;x<r*c;x++) {
memo[x]=-1;
if(mark[x/c][x%c]!=2&&next[x]==x)sinks[basinCount++]=x;
}
for(int i=0;i<basinCount;i++)for(int j=i+1;j<basinCount;j++) {
int x=sinks[i],y=sinks[j];
if(h[y/c][y%c]<h[x/c][x%c]||(h[y/c][y%c]==h[x/c][x%c]&&y<x)) {
sinks[i]=y;
sinks[j]=x;
}
}
for(int i=0;i<basinCount;i++) {
index[sinks[i]]=i;
water[i]=0;
}
for(int i=0;i<r;i++)for(int j=0;j<c;j++) {
add(s,h[i][j]);
if(mark[i][j]==2) {
labels[i][j]=-1;
continue;
}
int u,v;
findSink(i*c+j,c,next,memo,true,memoCalls,u,v);
int k=index[u*c+v];
labels[i][j]=k;
cells[k]++;
water[k]+=rain[i][j]*200;
findSink(i*c+j,c,next,memo,false,normalCalls,u,v);
}
for(int i=0;i<r;i++)for(int j=0;j<c;j++)add(s,labels[i][j]<0?'#':basinName(labels[i][j]));
if(showOutput) {
if(heights) {
cout<<"HEIGHT MAP\n";
for(int i=0;i<r;i++) {
for(int j=0;j<c;j++)cout<<setw(5)<<h[i][j];
cout<<'\n';
}
}
cout<<"FLOW MAP\n";
for(int i=0;i<r;i++) {
for(int j=0;j<c;j++)cout<<arrows[i][j];
cout<<'\n';
}
cout<<"BASIN MAP\n";
for(int i=0;i<r;i++) {
for(int j=0;j<c;j++)cout<<(labels[i][j]<0?'#':basinName(labels[i][j]));
cout<<'\n';
}
}
for(int k=0;k<basinCount;k++) {
int u=sinks[k]/c,v=sinks[k]%c;
add(s,u);
add(s,v);
add(s,cells[k]);
add(s,water[k]);
if(showOutput)cout<<basinName(k)<<' '<<u<<' '<<v<<' '<<h[u][v]<<' '<<(mark[u][v]==1?"WELL":"NATURAL")<<' '<<cells[k]<<' '<<water[k]<<'\n';
}
add(s,memoCalls);
add(s,normalCalls);
if(showOutput)cout<<"Calls with memory: "<<memoCalls<<" without: "<<normalCalls<<'\n';
return s;
}
// Copy a square matrix.
void matrixCopy(int n,long long a[][MAX_SIZE],long long b[][MAX_SIZE]){for(int i=0;i<n;i++)for(int j=0;j<n;j++)b[i][j]=a[i][j];
}
// Multiply matrices modulo 1000003.
void multiply(int n,long long a[][MAX_SIZE],long long b[][MAX_SIZE],long long showOutput[][MAX_SIZE],int &count){long long t[MAX_SIZE][MAX_SIZE]={};
count++;
for(int i=0;i<n;i++)for(int j=0;j<n;j++)for(int k=0;k<n;k++)t[i][j]=(t[i][j]+a[i][k]*b[k][j])%1000003;
matrixCopy(n,t,showOutput);
}
// Recursively exponentiate a matrix.
void power(int n,long long a[][MAX_SIZE],int k,long long w[][MAX_SIZE],int &count){if(k==1) {
matrixCopy(n,a,w);
return;
}
power(n,a,k/2,w,count);
multiply(n,w,w,w,count);
if(k%2)multiply(n,w,a,w,count);
}
// Recursive determinant expansion along the first row.
long long determinant(long long a[][MAX_SIZE],int n,long long &calls){calls++;
if(n==1)return a[0][0];
long long s=0,b[MAX_SIZE][MAX_SIZE];
for(int j=0;j<n;j++) {
for(int u=1;u<n;u++) {
int k=0;
for(int v=0;v<n;v++)if(v!=j)b[u-1][k++]=a[u][v];
}
long long d=determinant(b,n-1,calls);
s+=(j%2?-1:1)*a[0][j]*d;
}
return s;
}
// Recursively visit connected vertices.
void visit(int x,int n,int a[][MAX_SIZE],bool seen[]){seen[x]=true;
for(int j=0;j<n;j++)if(a[x][j]&&!seen[j])visit(j,n,a,seen);
}
// Enumerate combinations of pipes and count connected plans.
void plans(int n,int m,int u[],int v[],int position,int used,int chosen[],long long &groups,long long &good){if(used==n-1) {
groups++;
int a[MAX_SIZE][MAX_SIZE]={};
bool seen[MAX_SIZE]={};
for(int i=0;i<used;i++) {
int k=chosen[i];
a[u[k]][v[k]]=a[v[k]][u[k]]=1;
}
visit(0,n,a,seen);
for(int i=0;i<n;i++)if(!seen[i])return;
good++;
return;
}
for(int i=position;i<=m-(n-1-used);i++) {
chosen[used]=i;
plans(n,m,u,v,i+1,used+1,chosen,groups,good);
}
}
// Count spanning trees by both methods.
void pipePlans(int n,long long a[][MAX_SIZE],int m,int u[],int v[],long long &d,long long &calls,long long &groups,long long &good){long long l[MAX_SIZE][MAX_SIZE]={};
for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(a[i][j]) {
l[i][i]++;
l[i][j]=-1;
}
calls=groups=good=0;
d=n==1?1:determinant(l,n-1,calls);
int chosen[MAX_SIZE];
plans(n,m,u,v,0,0,chosen,groups,good);
}
// Generate network and compute walk and plan signatures.
long long pipes(int id,int n,int k,bool showOutput){long long a[MAX_SIZE][MAX_SIZE]={},w[MAX_SIZE][MAX_SIZE],w2[MAX_SIZE][MAX_SIZE],randomState,s=0;
startPart(randomState,id,5);
int u[MAX_CELLS],v[MAX_CELLS],m=0;
for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(randomNumber(randomState,1,100)<=40)a[i][j]=a[j][i]=1;
for(int j=1;j<n;j++) {
bool yes=false;
for(int i=0;i<j;i++)if(a[i][j])yes=true;
if(!yes)a[j-1][j]=a[j][j-1]=1;
}
for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(a[i][j]) {
u[m]=i;
v[m++]=j;
}
add(s,n);
add(s,m);
for(int i=0;i<m;i++) {
add(s,u[i]);
add(s,v[i]);
if(showOutput)cout<<char('A'+u[i])<<char('A'+v[i])<<' ';
}
if(showOutput)cout<<"\nA:\n";
for(int i=0;i<n;i++) {
for(int j=0;j<n;j++)if(showOutput)cout<<a[i][j]<<' ';
if(showOutput)cout<<'\n';
}
if(showOutput) {
cout<<"Diagonal A2: ";
for(int i=0;i<n;i++) {
int d=0;
for(int j=0;j<n;j++)d+=a[i][j];
cout<<d<<' ';
}
cout<<'\n';
}
int c1=0,c2=0;
matrixCopy(n,a,w);
for(int i=1;i<k;i++)multiply(n,w,a,w,c1);
power(n,a,k,w2,c2);
if(showOutput)cout<<"W:\n";
for(int i=0;i<n;i++) {
for(int j=0;j<n;j++) {
add(s,w[i][j]);
if(showOutput)cout<<setw(8)<<w[i][j];
}
if(showOutput)cout<<'\n';
}
add(s,c1);
add(s,c2);
long long d,calls,groups,good;
pipePlans(n,a,m,u,v,d,calls,groups,good);
add(s,d);
add(s,calls);
add(s,groups);
add(s,good);
if(showOutput)cout<<"Multiplications: "<<c1<<' '<<c2<<"\nPlans: "<<d<<' '<<good<<"\nDet calls: "<<calls<<" Groups: "<<groups<<'\n';
printSignature(5,s,showOutput);
return s;
}
// Append decimal digits to report.
void appendNumber(char text[],int &position,int x){if(x>=10)appendNumber(text,position,x/10);
text[position++]='0'+x%10;
}
// Encode basin rows and verify decoding.
void encode(int id,int r,int c,int labels[][MAX_SIZE],char text[],int &position,long long &hash,bool &ok){copyText(text,"KAREZ");
position=5;
for(int d=100000;d;d/=10)text[position++]='0'+id/d%10;
text[position++]=':';
for(int i=0;i<r;i++) {
for(int j=0;j<c;) {
int k=j+1;
while(k<c&&labels[i][k]==labels[i][j])k++;
if(k-j>1)appendNumber(text,position,k-j);
text[position++]=labels[i][j]<0?'#':basinName(labels[i][j]);
j=k;
}
if(i+1<r)text[position++]='/';
}
text[position]=0;
hash=0;
for(int i=0;i<position;i++)hash=(hash*131+text[i])%SIGN_MOD;
ok=true;
int row=0,col=0,num=0;
for(int i=12;i<position;i++) {
char ch=text[i];
if(ch>='0'&&ch<='9') {
num=num*10+ch-'0';
continue;
}
if(ch=='/') {
if(col!=c)ok=false;
row++;
col=0;
continue;
}
if(!num)num=1;
while(num--) {
if(row>=r||col>=c)ok=false;
else if(ch!=(labels[row][col]<0?'#':basinName(labels[row][col])))ok=false;
col++;
}
num=0;
}
if(row!=r-1||col!=c)ok=false;
}
// Allocate basin water and calculate report signature.
long long report(int id,int a[],int locationRow[],int locationCol[],char code[][7],long long d[],int labels[][MAX_SIZE],long long water[],int basinCount,bool showOutput){int n=a[0],r=a[5],c=a[6],position,where[MAX_SIZE],cut=0;
char text[2048];
long long hash,s=0,received[MAX_SIZE]={},delivered=0,left=0;
bool ok;
encode(id,r,c,labels,text,position,hash,ok);
add(s,position);
add(s,(position+159)/160);
add(s,hash);
if(showOutput)cout<<text<<"\nLength: "<<position<<" SMS: "<<(position+159)/160<<" Hash: "<<hash<<"\nROUND TRIP: "<<(ok?"OK":"FAILED")<<'\n';
for(int i=0;i<n;i++) {
where[i]=labels[locationRow[i]*r/100][locationCol[i]*c/100];
cut+=where[i]<0;
}
for(int k=0;k<basinCount;k++) {
long long localDemand[MAX_SIZE],localShare[MAX_SIZE],total=0;
int ids[MAX_SIZE],count=0;
for(int i=0;i<n;i++)if(where[i]==k) {
ids[count]=i;
localDemand[count++]=d[i];
total+=d[i];
}
long long supply=water[k]<total?water[k]:total;
left+=water[k]-supply;
if(count) {
proportional(count,localDemand,supply,total,localShare);
for(int j=0;j<count;j++)received[ids[j]]=localShare[j];
}
}
for(int i=0;i<n;i++) {
char ch=where[i]<0?'#':basinName(where[i]);
add(s,ch);
add(s,received[i]);
delivered+=received[i];
if(showOutput)cout<<i+1<<' '<<code[i]<<' '<<ch<<' '<<d[i]<<' '<<received[i]<<' '<<received[i]*100/d[i]<<"%\n";
}
add(s,delivered);
add(s,left);
if(showOutput)cout<<"Delivered: "<<delivered<<" Cut off: "<<cut<<" Water left: "<<left<<'\n';
printSignature(6,s,showOutput);
return s;
}
// Run requested parts, generating dependencies silently.
void run(int id,int command){int a[13],t[MAX_SIZE],sizes[MAX_SIZE],locationRow[MAX_SIZE],locationCol[MAX_SIZE],h[MAX_SIZE][MAX_SIZE],mark[MAX_SIZE][MAX_SIZE],rain[MAX_SIZE][MAX_SIZE],labels[MAX_SIZE][MAX_SIZE],basinCount;
char code[MAX_SIZE][7];
long long d[MAX_SIZE],D,water[MAX_CELLS],s[7],final=0;
bool all=command==7;
s[0]=part0(id,a,all||command==0);
if(command==0)return;
s[1]=people(id,a[0],t,sizes,code,locationRow,locationCol,d,D,all||command==1);
if(command==1)return;
if(all||command==2||command==8)s[2]=share(a[0],t,d,D,a[1],a[2],all||command==2);
if(all||command==3||command==8)s[3]=tanker(id,a[3],a[4],all||command==3);
if(all||command==4||command==6||command==8) {
terrain(id,a,h,mark,rain);
s[4]=analyze(a[5],a[6],a[8],h,mark,rain,labels,water,basinCount,all||command==4,true);
printSignature(4,s[4],all||command==4);
}
if(all||command==5||command==8)s[5]=pipes(id,a[11],a[12],all||command==5);
if(all||command==6||command==8)s[6]=report(id,a,locationRow,locationCol,code,d,labels,water,basinCount,all||command==6);
if(all||command==8) {
for(int i=0;i<7;i++) {
printSignature(i,s[i],true);
add(final,s[i]);
}
cout<<"FINAL = "<<final<<'\n';
}
}
// Find a code by binary search on sorted indices.
void findCode(int id,char key[]){int a[13],t[MAX_SIZE],sizes[MAX_SIZE],locationRow[MAX_SIZE],locationCol[MAX_SIZE],order[MAX_SIZE];
char code[MAX_SIZE][7];
long long d[MAX_SIZE],D;
calculateParameters(id,a);
int n=a[0];
people(id,n,t,sizes,code,locationRow,locationCol,d,D,false);
for(int i=0;i<n;i++)order[i]=i;
for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(compareText(code[order[j]],code[order[i]])<0) {
int x=order[i];
order[i]=order[j];
order[j]=x;
}
int l=0,h=n-1,count=0;
while(l<=h) {
int m=(l+h)/2,k=order[m],v=compareText(code[k],key);
count++;
if(!v) {
cout<<"Mohalla "<<k+1<<' '<<code[k]<<" demand "<<d[k]<<" comparisons "<<count<<'\n';
return;
}
if(v<0)l=m+1;
else h=m-1;
}
cout<<"NOT FOUND; comparisons "<<count<<'\n';
}
// Split a command into uppercase words.
int split(char line[],char words[][101]){int n=0,i=0;
while(line[i]) {
while(line[i]==' '||line[i]=='\t'||line[i]=='\r')i++;
if(!line[i])break;
int j=0;
while(line[i]&&line[i]!=' '&&line[i]!='\t'&&line[i]!='\r')words[n][j++]=line[i++];
words[n][j]=0;
toUpperCase(words[n++]);
}
return n;
}
// Parse a nonnegative integer of at most nine digits.
int number(char a[]){int n=length(a),x=0;
if(!n||n>9)return -1;
for(int i=0;i<n;i++) {
if(a[i]<'0'||a[i]>'9')return -1;
x=x*10+a[i]-'0';
}
return x;
}
// Read and analyze a custom map.
void testMap(int id,int r,int c){if(r<1||r>MAX_SIZE||c<1||c>MAX_SIZE) {
cout<<"ERROR: bad number\n";
return;
}
int h[MAX_SIZE][MAX_SIZE],mark[MAX_SIZE][MAX_SIZE]={},rain[MAX_SIZE][MAX_SIZE]={},labels[MAX_SIZE][MAX_SIZE],basinCount;
long long water[MAX_CELLS];
for(int i=0;i<r;i++)for(int j=0;j<c;j++)cin>>h[i][j];
char rest[101];
cin.getline(rest,101);
analyze(r,c,id%8,h,mark,rain,labels,water,basinCount,true,false);
}
// Read and test a custom pipe network.
void testPipes(int n,int m){if(n<1||n>8||m<0||m>28) {
cout<<"ERROR: bad number\n";
return;
}
long long a[MAX_SIZE][MAX_SIZE]={},d,c,g,p;
int u[MAX_CELLS],v[MAX_CELLS],count=0;
for(int i=0;i<m;i++) {
char x,y;
cin>>x>>y;
int j=x-'A',k=y-'A';
if(j>=0&&j<n&&k>=0&&k<n&&j!=k&&!a[j][k]) {
a[j][k]=a[k][j]=1;
u[count]=j;
v[count++]=k;
}
}
char rest[101];
cin.getline(rest,101);
pipePlans(n,a,count,u,v,d,c,g,p);
cout<<"Plans: "<<d<<' '<<p<<'\n';
}
// Interpret a command and update the current ID.
bool command(char line[],int &id){char w[101][101];
int n=split(line,w);
if(!n)return true;
const char names[15][12]={"PARAMS","PEOPLE","SHARE","TANKER","MAP","PIPES","REPORT","ALL","SIGN","ID","FIND","TESTMAP","TESTPIPES","HELP","QUIT"};
int k=0;
while(k<15&&compareText(w[0],names[k]))k++;
if(k==15) {
cout<<"ERROR: unknown command\n";
return true;
}
if(k==14)return false;
if(k==13) {
for(int i=0;i<15;i++)cout<<names[i]<<' ';
cout<<'\n';
return true;
}
if(k!=9&&id<0) {
cout<<"ERROR: give ID first\n";
return true;
}
if(k>=9&&n<(k>=11?3:2)) {
cout<<"ERROR: missing value\n";
return true;
}
int x=0,y=0;
if(k==9||k==11||k==12) {
x=number(w[1]);
if(k>=11)y=number(w[2]);
if(x<0||y<0) {
cout<<"ERROR: bad number\n";
return true;
}
}
switch(k) {
case 9:if(x>999999)cout<<"ERROR: ID must be from 0 to 999999\n";
else {
id=x;
run(id,0);
}
break;
case 10:findCode(id,w[1]);
break;
case 11:testMap(id,x,y);
break;
case 12:testPipes(x,y);
break;
default:run(id,k);
}
return true;
}
// Start the control room and read commands until QUIT or EOF.
int main(){cout<<"KAREZ-26 by Syed Hussain Ali Hashmi, CMS ID 617022\n";
int id=-1;
char line[101];
while(cin.getline(line,101)) {
cout<<">> "<<line<<'\n';
if(!command(line,id))break;
}
return 0;
}

// Instructor's Demo:
// ID 314159
// SIGN
// QUIT

//               Commands:
// Command	                   Purpose
// ID 617022	     |       Set your CMS ID
// PARAMS	         |       Display Part 0
// PEOPLE	         |       Display Part 1
// SHARE	         |       Display Part 2
// TANKER	         |       Display Part 3
// MAP	             |       Display Part 4
// PIPES	         |       Display Part 5
// REPORT	         |       Display Part 6
// FIND code	     |       Search for a mohalla
// TESTMAP r c	     |       Test a custom terrain map
// TESTPIPES n m	 |       Test a custom pipe network
// ALL	             |       Display all parts and signatures
// SIGN	             |       Display only signatures
// HELP	             |       Display available commands
// QUIT	             |       Close the program
