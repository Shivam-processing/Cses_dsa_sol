#include <iostream>
#include<bits/stdc++.h>
using namespace std;

int find(int a,vector<int> &parent) {
    if(parent[a]==a) return a;
    else {
        return parent[a]=find(parent[a],parent);
    }
}

void unite(int a, int b, vector<int>& parent, vector<int>& rnk) {
    int a_par = find(a, parent);
    int b_par = find(b, parent);
    if(a_par == b_par) return;

    if(rnk[a_par] > rnk[b_par])
        parent[b_par] = a_par;
    else if(rnk[b_par] > rnk[a_par])
        parent[a_par] = b_par;
    else {
        parent[a_par] = b_par;
        rnk[b_par]++;
    }
}

void call(int n,int m) {
    vector<int> parent(n+1);
    vector<int> rnk(n+1,0);

    for(int i=1; i<=n; i++) parent[i] = i;

    for(int i=0; i<m; i++) {
        int a,b;
        cin>>a>>b;
        unite(a,b,parent,rnk);   // 🔥 removed -1
    }

    int count=0;
    set<int>s;

    for(int i=1; i<=n; i++) {
        int temp=find(i,parent);
    }

    for(int i=1; i<=n; i++) {
        if(find(i,parent)==i) {
            rnk[i]=1;
            count++;
            s.insert(i);
        }
        else {
            rnk[i]=0;
        }
    }

    auto it = s.begin();
    int prev = *it;
    it++;
    cout<<count-1<<endl;

    while (it != s.end()) {
        cout << prev << " " << *it << endl;
        prev = *it;
        it++;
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