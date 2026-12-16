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
using ll = long long;
using LD = long double;
using ULL = unsigned long long;
using PII = pair<int, int>;
using PLL = pair<ll, ll>;
using PLD = pair<LD, LD>;

const int N = 1e5 + 10, MOD = 998244353;
const int INF = 1e9;
const ll LL_INF = 1e18;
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

struct Fenwick {
    int n;
    vector<ll> tr;

    Fenwick() : n(0) {
    }

    // 带参构造:
    Fenwick(int _n) {
        init(_n);
    }

    // 初始化函数: 支持延迟初始化
    void init(int _n) {
        n = _n + 1;
        tr.assign(n, 0);
    }

    int lowbit(int x) {
        return x & -x;
    }

    void add(int u, ll x) {
        if (u <= 0) return;
        for (int i = u; i < n; i += lowbit(i)) tr[i] += x;
    }

    ll query(int u) {
        if (u <= 0) return 0;
        u = min(u, n - 1);
        ll ans = 0;
        for (int i = u; i; i -= lowbit(i)) ans += tr[i];
        return ans;
    }

    ll query(int a, int b) {
        if (a > b) return 0;
        return query(b) - query(a - 1);
    }

    // 第k个1在哪
    ll kth(ll k) {
        int lg = 31 - __builtin_clz(n);
        int up = 1 << lg;
        int x = 0;
        for (int p = up; p; p >>= 1) {
            if (x + p < n && tr[x + p] < k) {
                k -= tr[x + p];
                x += p;
            }
        }
        return x + 1;
    }
};

struct MinFenwick {
    int n;
    vector<ll> tr;

    MinFenwick(int _n) : n(_n + 1), tr(_n + 1, LL_INF) {
    }

    int lowbit(int x) {
        return x & -x;
    }

    void update(int u, ll x) {
        if (u <= 0) return;
        for (int i = u; i < n; i += lowbit(i))
            tr[i] = min(tr[i], x);
    }

    ll query(int u) {
        u = min(u, n - 1);
        ll ans = LL_INF;
        for (int i = u; i; i -= lowbit(i))
            ans = min(ans, tr[i]);
        return ans;
    }
};

ll qpow(ll a, ll b) {
    ll ans = 1;
    a %= MOD;
    while (b) {
        if (b & 1) ans = ans * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return ans;
}

void solve() {
#ifdef LOCAL
    cout << flush;
#endif
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int T = 1;
    while (T--) solve();
    cout << fixed << setprecision(15);

    return 0;
}