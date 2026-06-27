
#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;
using ll=long long ;
using vll = vector<ll>;
using vii = vector<int>;
int mod=1e9+7;
ll call(ll i,vll &parent){
    // vector<int> timer(parent.size(),-1);
    set<ll> s;
    ll temp=i;
    ll t=0;
    s.insert(i);
   // cout<<"i= "<<i<<endl;
    while(true){
        t++;
        temp=parent[temp];
  //      cout<<"temp= "<<temp<<"  ";
        if(s.find(temp)!=s.end()){
            break;
        }
        s.insert(temp);
    }
//    cout<<endl;
    return t;
}
void help(vll &parent) {

	ll n=parent.size();
	vll count(n,-1);
	for(ll i=1;i<n;i++){
	    if(parent[i]==i) count[i]=1;
	    else {
	        count[i]=call(i,parent);
	    }
	}
	for(ll i=1;i<n;i++){
	    cout<<count[i]<<" ";
	}

}

void call(ll n) {
	vll parent(n+1);
	for (ll i = 1; i <= n; i++) {
		ll a;
		cin >> a ;
		parent[i]=a;
	}
	
	help(parent);

}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	ll n;
	cin >> n;
	call(n);
	return 0;
}