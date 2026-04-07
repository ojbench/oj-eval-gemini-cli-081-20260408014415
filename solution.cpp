#include <iostream>
#include <vector>
#include <random>
#include <map>

using namespace std;

const int MAXN = 3005;
vector<pair<int, int>> adj[MAXN];
int dfn[MAXN], low[MAXN], timer;
vector<int> st;
uint64_t h1_arr[MAXN], h2_arr[MAXN];
mt19937_64 rng(1337);

long long n1 = 0, n2 = 0, n3 = 0;

struct DSU {
    vector<int> parent, size;
    DSU(int n) {
        parent.resize(n + 1);
        size.resize(n + 1, 1);
        for (int i = 1; i <= n; ++i) parent[i] = i;
    }
    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }
    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            parent[root_i] = root_j;
            size[root_j] += size[root_i];
        }
    }
};

void dfs(int u, int p_edge, int removed_edge) {
    dfn[u] = low[u] = ++timer;
    st.push_back(u);
    for (auto& edge : adj[u]) {
        int v = edge.first;
        int id = edge.second;
        if (id == p_edge || id == removed_edge) continue;
        if (dfn[v]) {
            low[u] = min(low[u], dfn[v]);
        } else {
            dfs(v, id, removed_edge);
            low[u] = min(low[u], low[v]);
        }
    }
    if (low[u] == dfn[u]) {
        uint64_t r1 = rng(), r2 = rng();
        long long c = 0;
        while (true) {
            int v = st.back();
            st.pop_back();
            h1_arr[v] ^= r1;
            h2_arr[v] ^= r2;
            c++;
            if (v == u) break;
        }
        if (removed_edge == -1) {
            n2 += c * (c - 1) / 2;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    
    vector<pair<int, int>> edges(m);
    DSU dsu(n);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].first >> edges[i].second;
        adj[edges[i].first].push_back({edges[i].second, i});
        adj[edges[i].second].push_back({edges[i].first, i});
        dsu.unite(edges[i].first, edges[i].second);
    }
    
    for (int i = 1; i <= n; ++i) {
        if (dsu.parent[i] == i) {
            long long s = dsu.size[i];
            n1 += s * (s - 1) / 2;
        }
    }
    
    for (int i = 1; i <= n; ++i) {
        h1_arr[i] = 0;
        h2_arr[i] = 0;
    }
    
    for (int e = -1; e < m; ++e) {
        timer = 0;
        for (int i = 1; i <= n; ++i) dfn[i] = 0;
        st.clear();
        for (int i = 1; i <= n; ++i) {
            if (!dfn[i]) dfs(i, -1, e);
        }
    }
    
    map<pair<uint64_t, uint64_t>, long long> counts;
    for (int i = 1; i <= n; ++i) {
        counts[{h1_arr[i], h2_arr[i]}]++;
    }
    
    for (auto& kv : counts) {
        long long c = kv.second;
        n3 += c * (c - 1) / 2;
    }
    
    cout << n1 + n2 + n3 << "\n";
    return 0;
}
