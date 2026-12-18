// Codeforces gym 101481F - AC
// https://codeforces.com/gym/101481/problem/F
#include <bits/stdc++.h>
#ifdef DEMETRIO
#define deb(...) fprintf(stderr,__VA_ARGS__)
#define deb1(x) cerr << #x << " = " << x << endl
#else
#define deb(...) 0
#define deb1(x) 0
#endif
#define pb push_back
#define mp make_pair
#define fst first
#define snd second
#define fore(i,a,b) for(int i=a,ThxDem=b;i<ThxDem;++i)
#define SZ(x) ((int)(x).size())
#define mset(a,v) memset(a,v,sizeof(a))
#define mcpy(a,b) memcpy(a,b,sizeof(a))
using namespace std;
typedef long long ll;

int randd(){return abs((rand()<<15)^rand());}

typedef struct item *pitem;
struct item {
	int pr,cnt;bool rev;
	pitem l,r,f; // left child, right child, father
	item():pr(randd()),cnt(1),rev(0),l(0),r(0),f(0){}
};
void push(pitem it){
	if(it){
		if(it->rev){
			swap(it->l,it->r);
			if(it->l)it->l->rev^=true;
			if(it->r)it->r->rev^=true;
			it->rev=false;
		}
	}
}
int cnt(pitem t){return t?t->cnt:0;}
void upd_cnt(pitem t){
	if(t){
		t->cnt=cnt(t->l)+cnt(t->r)+1;
		if(t->l)t->l->f=t;
		if(t->r)t->r->f=t;
	}
}
void merge(pitem& t, pitem l, pitem r){
	push(l);push(r);
	if(!l||!r)t=l?l:r;
	else if(l->pr>r->pr)merge(l->r,l->r,r),t=l;
	else merge(r->l,l,r->l),t=r;
	upd_cnt(t);if(t)t->f=0;
}
void split(pitem t, pitem& l, pitem& r, int sz){ // sz:desired size of l
	if(!t){l=r=0;return;}
	push(t);
	if(sz<=cnt(t->l))split(t->l,l,t->l,sz),r=t;
	else split(t->r,t->r,r,sz-1-cnt(t->l)),l=t;
	upd_cnt(t);
	if(l)l->f=0;if(r)r->f=0;
}
pitem root(pitem v){while(v->f)v=v->f;return v;}
void push_path(pitem v){
	if(!v)return;
	push_path(v->f);
	push(v);
}
int pos(pitem v){
	push_path(v);
	int k=cnt(v->l);
	for(;v->f;v=v->f)if(v->f->r==v)k+=cnt(v->f->l)+1;
	return k;
}
// use merge and split for range updates and queries
// node father is useful to keep track of the chain of each node
// alternative: splay tree

int n,m,c,q;
map<pair<int,int>,int> w; // owner

pitem t[105][8005];

bool join(int k, int x, int y){
	int a=pos(t[k][x]),b=pos(t[k][y]);
	pitem r0=root(t[k][x]),r1=root(t[k][y]);
	if(a&&a<cnt(r0)-1||b&&b<cnt(r1)-1){puts("Forbidden: monopoly.");return false;}
	if(r0==r1){puts("Forbidden: redundant.");return false;}
	if(a==0)r0->rev^=1;
	if(b!=0)r1->rev^=1;
	pitem _;
	merge(_,r0,r1);
	return true;
}

void disjoin(int k, int x, int y){
	int a=pos(t[k][x]),b=pos(t[k][y]);
	pitem r0=root(t[k][x]),r1=root(t[k][y]);
	assert(r0==r1);assert(abs(a-b)==1);
	pitem _,__;
	split(r0,_,__,max(a,b));
}

int main(){
	fore(i,0,105)fore(j,0,8005)t[i][j]=new item();
	while(scanf("%d%d%d%d",&n,&m,&c,&q),n){
		fore(i,0,c)fore(j,0,n)*t[i][j]=item();
		w.clear();
		fore(i,0,m){
			int x,y,k;
			scanf("%d%d%d",&x,&y,&k);x--;y--;k--;
			w[{x,y}]=k;
			assert(join(k,x,y));
		}
		while(q--){
			int x,y,k;
			scanf("%d%d%d",&x,&y,&k);x--;y--;k--;
			if(!w.count({x,y})){puts("No such cable.");continue;}
			int kk=w[{x,y}];
			if(kk==k){puts("Already owned.");continue;}
			if(join(k,x,y)){
				w[{x,y}]=k;
				disjoin(kk,x,y);
				puts("Sold.");
			}
		}
		puts("");
	}
	return 0;
}
