// suffix array, O(n). s[i] in [0,up)
vector<int> constructSA(vector<int>& s, int up){
	int n=SZ(s);
	if(n<2)return vector<int>(n,0);
	vector<int> sa(n),sl(up+1),ss(up+1),lms,b(up+1),lm(n+1,-1);
	vector<bool> ls(n);
	for(int i=n-2;i>=0;--i)ls[i]=s[i]==s[i+1]?ls[i+1]:s[i]<s[i+1];
	fore(i,0,n)ls[i]?sl[s[i]+1]++:ss[s[i]]++;
	fore(i,0,up)ss[i]+=sl[i],sl[i+1]+=ss[i];
	int m=0;
	fore(i,1,n)if(!ls[i-1]&&ls[i])lm[i]=m++,lms.pb(i);
	auto ind=[&](vector<int>& v){
		fill(ALL(sa),-1);b=ss;
		for(int d:v)sa[b[s[d]]++]=d;
		b=sl;sa[b[s[n-1]]++]=n-1;
		fore(i,0,n){
			int v=sa[i];
			if(v>0&&!ls[v-1])sa[b[s[v-1]]++]=v-1;
		}
		b=sl;
		for(int i=n-1;i>=0;--i){
			int v=sa[i];
			if(v>0&&ls[v-1])sa[--b[s[v-1]+1]]=v-1;
		}
	};
	ind(lms);
	if(m){
		vector<int> sl2,rs(m);
		for(int v:sa)if(lm[v]>=0)sl2.pb(v);
		int ru=0;
		fore(i,1,m){
			int l=sl2[i-1],r=sl2[i];
			int el=lm[l]+1<m?lms[lm[l]+1]:n,er=lm[r]+1<m?lms[lm[r]+1]:n;
			bool eq=el-l==er-r;
			for(;eq&&l<el;l++,r++)if(s[l]!=s[r])eq=false;
			if(eq&&(l==n||s[l]!=s[r]))eq=false;
			rs[lm[sl2[i]]]=ru+=!eq;
		}
		vector<int> rsa=constructSA(rs,ru+1);
		fore(i,0,m)sl2[i]=lms[rsa[i]];
		ind(sl2);
	}
	return sa;
}

vector<int> constructSA(string& s){
	vector<int> v(SZ(s));
	fore(i,0,SZ(s))v[i]=(unsigned char)s[i];
	return constructSA(v,256);
}