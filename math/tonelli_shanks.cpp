// returns r with r*r % p == n, or -1 if n is a non-residue (i.e. fpow(n,(p-1)/2,p) is p-1).
// p must be prime. O(log(p)) when p%4=3 and O(log^2(p)) with low constant when p%4=1.
ll tonelli_shanks(ll n, ll p){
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