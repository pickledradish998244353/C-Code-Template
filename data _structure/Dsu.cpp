#include <bits/stdc++.h>

#define x first
#define y second
#define all(x) x.begin(), x.end()
#define vec1(T, name, n, val) vector<T> name(n, val)
#define vec2(T, name, n, m, val) vector<vector<T>> name(n, vector<T>(m, val))
#define vec3(T, name, n, m, k, val) vector<vector<vector<T>>> name(n, vector<vector<T>>(m, vector<T>(k, val)))
#define vec4(T, name, n, m, k, p, val) vector<vector<vector<vector<T>>>> name((n), vector<vector<vector<T>>>((m), vector<vector<T>>((k), vector<T>((p), (val)))))

using namespace std;
using i128 = __int128;
using u128 = unsigned __int128;
using LL = long long;
using LD = long double;
using ULL = unsigned long long;
using PII = pair<int, int>;
using PLL = pair<LL, LL>;
using PLD = pair<LD, LD>;

const int N = 1e5 + 10, MOD = 998244353;
const int INF = 1e9;
const LL LL_INF = 1e18;
const LD EPS = 1e-8;
const int dx4[] = {-1, 0, 1, 0}, dy4[] = {0, 1, 0, -1};
const int dx8[] = {-1, -1, -1, 0, 0, 1, 1, 1}, dy8[] = {-1, 0, 1, -1, 1, -1, 0, 1};

istream& operator>>(istream& is, i128& val) {
    string str;
    is >> str;
    val = 0;
    bool flag = false;
    if (str[0] == '-') flag = true, str = str.substr(1);
    for (char& c : str) val = val * 10 + c - '0';
    if (flag) val = -val;
    return is;
}

ostream& operator<<(ostream& os, i128 val) {
    if (val < 0) os << "-", val = -val;
    if (val > 9) os << val / 10;
    os << static_cast<char>(val % 10 + '0');
    return os;
}

bool cmp(LD a, LD b) {
    if (fabs(a - b) < EPS) return 1;
    return 0;
}

LL qpow(LL a, LL b) {
    LL ans = 1;
    a %= MOD;
    while (b) {
        if (b & 1) ans = ans * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return ans;
}

struct DSU {
    int n;
    vector<int> p;
    DSU(int _n) : n(_n), p(_n) {
        for (int i = 0; i < _n; ++i) {
            p[i] = i;
        }
    };
    DSU() {
    }
    void init(int _n) {
        n = _n;
        p.resize(_n);
        for (int i = 1; i < _n; ++i) {
            p[i] = i;
        }
    }

    int find(int x) {
        if (p[x] != x) return p[x] = find(p[x]);
        return p[x];
    }

    void merge(int x, int y) {
        int fa1 = find(x), fa2 = find(y);
        if (fa1 == fa2) return;
        p[fa2] = fa1;
    }
};

struct EDSU {
    int n;
    vector<int> p;
    vector<int> sz;
    EDSU(int _n) : n(_n), p(_n), sz(_n) {
        for (int i = 0; i < _n; ++i) {
            p[i] = i;
            sz[i] = 1;
        }
    };

    EDSU() {
    }
    void init(int _n) {
        n = _n;
        p.resize(_n);
        sz.resize(_n);
        for (int i = 1; i < _n; ++i) {
            p[i] = i;
            sz[i] = 1;
        }
    }
    int find(int x) {
        if (p[x] != x) return p[x] = find(p[x]);
        return p[x];
    }

    void merge(int x, int y) {
        int fa1 = find(x), fa2 = find(y);
        if (fa1 == fa2) return;
        p[fa2] = fa1;
        sz[fa1] += sz[fa2];
    }
};

void solve() {
/**/ #ifdef LOCAL
    cout << flush;
/**/ #endif
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int T = 1;
    while (T--) solve();
    cout << fixed << setprecision(15);

    return 0;
}