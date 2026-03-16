#include <bits/stdc++.h>
using namespace std;

// -------------------- Fast IO --------------------
#define fastio() ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL)

// -------------------- Shortcuts --------------------
#define ll long long
#define ull unsigned long long
#define ld long double
#define endl '\n'
#define pb push_back
#define ppb pop_back
#define mp make_pair
#define ff first
#define ss second
#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())

// -------------------- Constants --------------------
const ll INF = 1e18;
const int MOD = 1e9 + 7;
const int N = 2e5 + 5;

// -------------------- Debug --------------------
#ifndef ONLINE_JUDGE
#define debug(x) cerr << #x << " = " << x << endl;
#else
#define debug(x)
#endif

// -------------------- Typedefs --------------------
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vll;

// ==================================================
// ================== MATH ==========================
// ==================================================

ll gcd(ll a, ll b) { return __gcd(a, b); }

ll lcm(ll a, ll b) { return (a / gcd(a, b)) * b; }

ll add(ll a, ll b) { return (a + b) % MOD; }
ll sub(ll a, ll b) { return (a - b + MOD) % MOD; }
ll mul(ll a, ll b) { return (a * b) % MOD; }

ll binpow(ll a, ll b) {
    ll res = 1;
    while (b) {
        if (b & 1) res = mul(res, a);
        a = mul(a, a);
        b >>= 1;
    }
    return res;
}

// ==================================================
// ================== DSU ===========================
// ==================================================

struct DSU {
    vector<int> parent, rank;

    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        iota(all(parent), 0);
    }

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return;

        if (rank[x] < rank[y])
            parent[x] = y;
        else if (rank[x] > rank[y])
            parent[y] = x;
        else {
            parent[y] = x;
            rank[x]++;
        }
    }
};

// ==================================================
// ================= Fenwick Tree ===================
// ==================================================

struct Fenwick {
    int n;
    vector<ll> bit;

    Fenwick(int n) {
        this->n = n;
        bit.assign(n + 1, 0);
    }

    void update(int idx, ll val) {
        for (++idx; idx <= n; idx += idx & -idx)
            bit[idx] += val;
    }

    ll query(int idx) {
        ll sum = 0;
        for (++idx; idx > 0; idx -= idx & -idx)
            sum += bit[idx];
        return sum;
    }

    ll rangeQuery(int l, int r) {
        return query(r) - query(l - 1);
    }
};

// ==================================================
// ================= Segment Tree ===================
// ==================================================

struct SegTree {
    int n;
    vector<ll> tree;

    SegTree(int size) {
        n = size;
        tree.assign(4 * n, 0);
    }

    void build(vector<ll> &arr, int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
        } else {
            int mid = (start + end) / 2;
            build(arr, 2 * node, start, mid);
            build(arr, 2 * node + 1, mid + 1, end);
            tree[node] = tree[2 * node] + tree[2 * node + 1];
        }
    }

    void update(int node, int start, int end, int idx, ll val) {
        if (start == end) {
            tree[node] = val;
        } else {
            int mid = (start + end) / 2;
            if (idx <= mid)
                update(2 * node, start, mid, idx, val);
            else
                update(2 * node + 1, mid + 1, end, idx, val);

            tree[node] = tree[2 * node] + tree[2 * node + 1];
        }
    }

    ll query(int node, int start, int end, int l, int r) {
        if (r < start || end < l) return 0;
        if (l <= start && end <= r) return tree[node];

        int mid = (start + end) / 2;
        return query(2 * node, start, mid, l, r) +
               query(2 * node + 1, mid + 1, end, l, r);
    }
};

// ==================================================
// ================= Graph Helpers ==================
// ==================================================

vector<int> adj[N];
bool visited[N];

void dfs(int u) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v])
            dfs(v);
    }
}

void bfs(int start) {
    queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}

// ==================================================
// ================ Direction Arrays =================
// ==================================================

int dx[4] = {1, -1, 0, 0};
int dy[4] = {0, 0, 1, -1};

int dx8[8] = {1,-1,0,0,1,1,-1,-1};
int dy8[8] = {0,0,1,-1,1,-1,1,-1};

// ==================================================
// ================== Solve =========================
// ==================================================

void solve() {
    int n;cin>>n;
    string s;
    cin>>s;
    /**
     if odd not possible
     even possible
     odd one  possible hai ?
     1110
     first 
     i=0;->1001
     i=3->0111
     i=0;0000
     yes
     so cnt of 1's odd ho and cnt of xero =1 ho possible hai
     /even even case 
     i thinkl
      only one case a=is true for odd one 
      111000?
      000011
      111110
      000000
      odd count fo zero possible
     */
    int cnt1=0;
    int cnt0=0;
    vector<int>one,zero;

    for(int i=0;i<n;i++){
        if(s[i]=='1'){
            cnt1++;
            one.push_back(i+1);
        }else{
           cnt0++;
           zero.push_back(i+1);
        }
    }
    
    
        if(cnt1%2==0){
            cout<<cnt1<<endl;
            for(auto x:one){
                cout<<x<<" ";
            }
            cout<<endl;
        } 
        else if(cnt0&1){
            cout<<cnt0<<endl;
            for(auto x:zero){
                cout<<x<<" ";
            }
            cout<<endl;
        }else {
            cout<<-1<<endl;
        }
        
    
    

}

// ==================================================
// ================== Main ==========================
// ==================================================

int main() {
    fastio();

    int t = 1;
    cin >> t;     
    while (t--) {
        solve();
    }

    return 0;
}
