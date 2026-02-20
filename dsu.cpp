#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, size;
    stack<pair<int,int>> history;
    int components;

    DSU(int n) {
        parent.resize(n);
        size.resize(n,1);
        components = n;
        for(int i=0;i<n;i++) parent[i]=i;
    }

    int find(int x) {
        while(x != parent[x]) x = parent[x];
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if(a == b) {
            history.push({-1,-1});
            return;
        }
        if(size[a] < size[b]) swap(a,b);
        parent[b] = a;
        size[a] += size[b];
        history.push({b,size[b]});
        components--;
    }

    void rollback() {
        auto [b, sz] = history.top();
        history.pop();
        if(b == -1) return;

        int a = parent[b];
        size[a] -= sz;
        parent[b] = b;
        components++;
    }
};

struct Query {
    int type, u, v;
};

int n, q;
vector<vector<pair<int,int>>> seg;
vector<Query> queries;
vector<string> answers;

void add_edge(int node, int start, int end, int l, int r, pair<int,int> edge) {
    if(r < start || end < l) return;
    if(l <= start && end <= r) {
        seg[node].push_back(edge);
        return;
    }
    int mid = (start+end)/2;
    add_edge(2*node, start, mid, l, r, edge);
    add_edge(2*node+1, mid+1, end, l, r, edge);
}

void dfs(int node, int start, int end, DSU &dsu) {
    int before = dsu.history.size();

    for(auto &e : seg[node])
        dsu.unite(e.first, e.second);

    if(start == end) {
        if(queries[start].type == 3) {
            int u = queries[start].u;
            int v = queries[start].v;
            answers[start] = (dsu.find(u) == dsu.find(v) ? "YES" : "NO");
        }
    } else {
        int mid = (start+end)/2;
        dfs(2*node, start, mid, dsu);
        dfs(2*node+1, mid+1, end, dsu);
    }

    while(dsu.history.size() > before)
        dsu.rollback();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    queries.resize(q);
    seg.resize(4*q);
    answers.resize(q);

    map<pair<int,int>, int> last_add;

    for(int i=0;i<q;i++) {
        string t;
        cin >> t;
        if(t=="add") {
            queries[i].type = 1;
            cin >> queries[i].u >> queries[i].v;
            queries[i].u--; queries[i].v--;
            if(queries[i].u > queries[i].v)
                swap(queries[i].u, queries[i].v);
            last_add[{queries[i].u,queries[i].v}] = i;
        }
        else if(t=="remove") {
            queries[i].type = 2;
            cin >> queries[i].u >> queries[i].v;
            queries[i].u--; queries[i].v--;
            if(queries[i].u > queries[i].v)
                swap(queries[i].u, queries[i].v);
            int l = last_add[{queries[i].u,queries[i].v}];
            add_edge(1,0,q-1,l,i-1,{queries[i].u,queries[i].v});
            last_add.erase({queries[i].u,queries[i].v});
        }
        else {
            queries[i].type = 3;
            cin >> queries[i].u >> queries[i].v;
            queries[i].u--; queries[i].v--;
        }
    }

    for(auto &p : last_add) {
        add_edge(1,0,q-1,p.second,q-1,p.first);
    }

    DSU dsu(n);
    dfs(1,0,q-1,dsu);

    for(int i=0;i<q;i++)
        if(queries[i].type==3)
            cout << answers[i] << "\n";
}