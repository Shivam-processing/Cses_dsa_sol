
// #include<bits/stdc++.h>
// using namespace std;
// using pll = pair<long long, long long>;

// const int mod = 1e9 +7;
// void help(int a,int b,vector<int> &tel){
//     int temp=a;
//     while(b--){
//         if(temp==tel[temp]) break;
//         temp=tel[temp];
//     }
//     cout<<endl<<temp;
// }

// void call(int n, int m) {
// 	vector<int> tel(n + 1,0);

// 	for (int i = 1; i <=n; i++) {
// 		long long a;
// 		cin >> a ;
// 		tel[i]=a;
// 	}

	
// 	for (int i = 0; i < m; i++) {
// 		long long a,b;
// 		cin >> a>>b ;
// 		help(a,b,tel);
// 	}

// }

// int main() {
// 	ios::sync_with_stdio(false);
// 	cin.tie(NULL);
// 	int n, m;
// 	cin >> n >> m;
// 	call(n, m);
// 	return 0;
// }


//TLE IN ABOVE SOLUTION DUE TO  BRUTE FORCE


#include<bits/stdc++.h>
using namespace std;
using pll = pair<long long, long long>;
vector<vector<int>>dp;
const int LOG = 30;// enough for k upto 1e9 //(2^30>1e9)
vector<vector<int>> up; //up[i][j] planet after 2^i jumps from j
void build(vector<int> &parent){
    int n=parent.size();  
    up.assign(LOG,vector<int>(n));//up[0][i]=p[i];- where do you land after 2^0 =1 jumps from i
    
    //base case 2^0=1 jumps
    for(int i=0;i<n;i++){
        up[0][i]=parent[i];
    }
    
    //fill binary lifting table
    for(int i=1;i<LOG;i++){
        for(int j=0;j<n;j++){
            up[i][j]=up[i-1][up[i-1][j]];//this means to find 2^ith jump from node j;
               // first jump 2^(i-1) from j, then again jump 2^(i-1) again from that location 
               // thus we compute  up[1][i]= 2 jump from i;
               //                  up[2][i]=4 jumps from i;
        }
    }
}


void query(int start,int jump){
    int cur=start;
    for(int i=0;i<LOG;i++){
        if(jump &( 1<<i)){//if ith bit is set
            cur=up[i][cur];
        }
    }
    cout<<endl<<cur+1;//convert to one based indexing again
}
void call(int n,int q){
    vector<int> parent(n);
    for(int i=0;i<n;i++){
        cin>>parent[i];
        parent[i]--;//convert to zero based indexing 
    }
    build(parent);
    while(q--){
        int a,k;
        cin>>a>>k;
        a--;
        query(a,k);
    }
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	int n, m;
	cin >> n >> m;
	call(n, m);
	return 0;
}

