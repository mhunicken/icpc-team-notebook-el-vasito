// Codeforces Broken Leg - AC
// https://codeforces.com/contest/2296/problem/B
#include <bits/stdc++.h>
#define fst first
#define snd second
#define fore(i,a,b) for(int i=a,ThxDem=b;i<ThxDem;++i)
#define pb push_back
#define ALL(s) s.begin(),s.end()
#define FIN ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0)
#define SZ(s) int(s.size())
using namespace std;
typedef long long ll;
typedef pair<int,int> ii;

const int MOD=1e9+7;

auto rnd=bind(uniform_int_distribution<long long>(1,MOD-1), mt19937(time(0)));

int add(int a, int b){a+=b;if(a>=MOD)a-=MOD;return a;}
int sub(int a, int b){a-=b;if(a<0)a+=MOD;return a;}
int mul(ll a, ll b){return a*b%MOD;}
int fpow(int a, ll b, ll p=MOD){
	int r=1;
	while(b){if(b&1)r=mul(r,a); b>>=1; a=mul(a,a);}
	return r;
}

// returns r with r*r % p == n, or -1 if n is a non-residue (i.e. fpow(n,(p-1)/2,p) is p-1).
// p must be prime. O(log(p)) when p%4=3 and O(log^2(p)) with low constant when p%4=1.
ll tonelli_shanks(ll n, ll p=MOD){
    n%=p; if(n<0)n+=p;
    if(n==0)return 0;
    if(p==2)return n;
    if(p%4==3){
        ll r=fpow(n,(p+1)/4,p);
        return r*r%p==n?r:-1;
    }
    ll s=__builtin_ctzll(p-1), q=(p-1)>>s, z=2;
    while(fpow(z,(p-1)/2,p)!=p-1)z++;
    ll c=fpow(z,q,p), r=fpow(n,(q+1)/2,p), t=fpow(n,q,p), m=s;
    while(t!=1){
        ll i=0, ts=t;
        while(ts!=1)ts=ts*ts%p,i++;
        if(i==m)return -1;
        ll b=c; fore(_,0,m-i-1)b=b*b%p;
        r=r*b%p; c=b*b%p; t=t*c%p; m=i;
    }
    return r;
}


int good(int a){
  return a==0 || fpow(a,(MOD-1)/2)==1;
}

const int MAXN=210;
int g[MAXN][MAXN];

int main(){FIN;
    int t; cin>>t;
    while(t--){
        int n; cin>>n;
        vector<int> a(n+1);
        fore(i,1,n+1) cin>>a[i];

        n++;
        fore(i,0,n) fore(j,0,n) g[i][j]=0;

        fore(i,0,n) fore(j,0,n) if(good(sub(a[j],a[i]))) g[i][j]=1;


        vector<int> ans={0};
        vector<int> did(n);
        did[0]=1;

        int bad=0;

        fore(it,0,n-1){
            int flag=0;
            
            fore(i,0,n) if(!did[i]){
                int lst=-1;
                fore(j,0,SZ(ans)) if(g[ans[j]][i]) lst=j;

                if(lst<0){
                    continue;
                }

                ans.insert(ans.begin()+lst+1, i);
                flag=1;
                did[i]=1;
                break;
            }

            if(!flag){
                bad=1;
                break;
            }
        }

        if(bad){
            cout<<"-1\n";
        }
        else{
            vector<int> vals;
            fore(i,1,n){
                int x=sub(a[ans[i]],a[ans[i-1]]);
                vals.pb(tonelli_shanks(x));
            }

            for(auto x:vals)cout<<x<<" ";cout<<"\n";
        }
    }
}
