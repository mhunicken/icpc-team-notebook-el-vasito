// SPOJ CERC07S - AC
// http://www.spoj.com/problems/CERC07S/
// (yet another example...)
#include <bits/stdc++.h>
#define pb push_back
#define mp make_pair
#define fst first
#define snd second
#define fore(i,a,b) for(int i=a,ThxDem=b;i<ThxDem;++i)
using namespace std;
typedef long long ll;

typedef struct item *pitem;
struct item {
	int pr,cnt,val;
	int mn; // (paramters for range query)
	bool rev; // (parameters for lazy prop)
	pitem l,r,f; // left child, right child, father
	item(int val): pr(rand()),cnt(1),val(val),mn(val),rev(0),l(0),r(0),f(0) {}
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
int mn(pitem t){return t?t->mn:1<<30;}
void upd_cnt(pitem t){
	if(t){
		t->cnt=cnt(t->l)+cnt(t->r)+1;
		if(t->l)t->l->f=t;
		if(t->r)t->r->f=t;
		t->mn=min(t->val,min(mn(t->l),mn(t->r)));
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
void output(pitem t){ // useful for debugging
	if(!t)return;
	push(t);
	output(t->l);printf(" %d",t->val);output(t->r);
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

int find_min(pitem t){
	push(t);
	if(t->mn==t->val)return cnt(t->l);
	else if(t->l&&t->l->mn==t->mn)return find_min(t->l);
	else return cnt(t->l)+1+find_min(t->r);
}

pair<int,int> w[100005];
int x[100005];
int n;

int main(){
	while(scanf("%d",&n),n){
		fore(i,0,n){
			int x;
			scanf("%d",&x);
			w[i]={x,i};
		}
		sort(w,w+n);
		fore(i,0,n)x[w[i].snd]=i;
		pitem t=0;
		fore(i,0,n)merge(t,t,new item(x[i]));
		fore(i,0,n){
			if(i)putchar(' ');
			int k=find_min(t);
			pitem t1,t2;
			split(t,t,t2,k+1);
			split(t,t,t1,k);
			if(t)t->rev^=true;
			merge(t,t,t2);
			printf("%d",i+k+1);
		}
		puts("");
	}
	return 0;
}
