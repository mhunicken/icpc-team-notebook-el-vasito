// SPOJ HORRIBLE - AC
// http://www.spoj.com/problems/HORRIBLE/
// (Test usage as a segment tree with lazy)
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
	int pr,cnt;ll val;
	ll sum; // (paramters for range query)
	ll add; // (parameters for lazy prop)
	pitem l,r,f; // left child, right child, father
	item(ll val): pr(rand()),cnt(1),val(val),sum(val),add(0),l(0),r(0),f(0) {}
};
void push(pitem it){
	if(it){
		it->val+=it->add;it->sum+=it->cnt*it->add;
		if(it->l)it->l->add+=it->add;
		if(it->r)it->r->add+=it->add;
		it->add=0;
	}
}
int cnt(pitem t){return t?t->cnt:0;}
ll sum(pitem t){return t?push(t),t->sum:0;}
void upd_cnt(pitem t){
	if(t){
		t->cnt=cnt(t->l)+cnt(t->r)+1;
		if(t->l)t->l->f=t;
		if(t->r)t->r->f=t;
		t->sum=t->val+sum(t->l)+sum(t->r);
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
	output(t->l);printf(" %lld",t->val);output(t->r);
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

int main(){
	srand(time(0));
	int tn;
	scanf("%d",&tn);
	while(tn--){
		int n,q;
		scanf("%d%d",&n,&q);
		pitem t=0;
		fore(i,0,n)merge(t,t,new item(0));
		while(q--){
			int z,s,e;
			pitem t1,t2;
			scanf("%d%d%d",&z,&s,&e);s--;
			split(t,t,t2,e);
			split(t,t,t1,s);
			if(!z){
				int v;
				scanf("%d",&v);
				t1->add+=v;
			}
			else {
				printf("%lld\n",t1->sum);
			}
			merge(t,t,t1);
			merge(t,t,t2);
		}
	}
	return 0;
}
