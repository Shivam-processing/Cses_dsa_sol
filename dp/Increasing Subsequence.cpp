#include <bits/stdc++.h>
using namespace std;
 
//#define int long long
const int MOD = 1e9 + 7;
int solve( vector<int> &a ) {
    vector<int> sorted;
    for(int i=0;i<a.size();i++){
        auto it=lower_bound(sorted.begin(),sorted.end(),a[i]);
        
        if(it==sorted.end()){
            sorted.push_back(a[i]);
        }
        else {
            *it=a[i];
        }
    }
    return sorted.size();
}
 
 
signed main() {
	int n;
	cin>>n;
	vector<int>v(n) ;
	for(int i =0;i<n;i++) cin>> v[i];
 	
   cout<<solve(v);
 
}
 
