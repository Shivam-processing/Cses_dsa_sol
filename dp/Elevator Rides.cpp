#include <bits/stdc++.h>
using namespace std;
 
//#define int long long
const int MOD = 1e9 + 7;
int solve( int m ,vector<int> &a ) {
    int i=0,j=a.size()-1;
    int count=0;
    while(i!=j){
        int cur=a[i];
        //cout<<i<<" ";
        while(cur<m){
            if(cur+a[j]<=m){
                //cout<<j<<" ";
                j--;
                cur+=a[j];
                if(j==i){
                    return 1+count;
                }
            }
            else break;
        }
        //cout<<endl;
        i++;
        count++;
    }
    return count;
}
 
signed main() {
	int n,m;
	cin>>n>>m;
	vector<int>v(n) ;
	for(int i =0;i<n;i++) cin>> v[i];
 	sort(v.rbegin(),v.rend());
   cout<<solve(m,v);
 
}
// 0   1  2  3  4  5  6  7  8 9 
// 53 48 36 33 32 25 16 11 7 2 
// 53 2 7 11 16 =89
// 48 25
 
