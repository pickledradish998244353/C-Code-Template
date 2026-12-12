namespace NTT {
const int MOD = 998244353;
const int G = 3;
const int Gi = 332748118;

long long qpow(long long a, long long b) {
    long long res = 1;
    while (b) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

long long get_inv(long long x) {
    return qpow(x, MOD - 2);
}

vector<int> rev;
void get_rev(int limit) {
    rev.resize(limit);
    for (int i = 0; i < limit; i++) {
        rev[i] = (rev[i >> 1] >> 1) | ((i & 1) ? (limit >> 1) : 0);
    }
}

void ntt(vector<int>& a, int limit, int type) {
    for (int i = 0; i < limit; i++) {
        if (i < rev[i]) swap(a[i], a[rev[i]]);
    }
    for (int mid = 1; mid < limit; mid <<= 1) {
        long long Wn = qpow(type == 1 ? G : Gi, (MOD - 1) / (mid << 1));
        for (int j = 0; j < limit; j += (mid << 1)) {
            long long w = 1;
            for (int k = 0; k < mid; k++, w = (w * Wn) % MOD) {
                int x = a[j + k];
                int y = w * a[j + mid + k] % MOD;
                a[j + k] = (x + y) % MOD;
                a[j + mid + k] = (x - y + MOD) % MOD;
            }
        }
    }
    if (type == -1) {
        long long inv = get_inv(limit);
        for (int i = 0; i < limit; i++) {
            a[i] = a[i] * inv % MOD;
        }
    }
}

vector<int> multiply(vector<int> A, vector<int> B) {
    int n = A.size(), m = B.size();
    int total_len = n + m - 1;
    int limit = 1;
    while (limit < total_len) limit <<= 1;

    get_rev(limit);
    A.resize(limit, 0);
    B.resize(limit, 0);

    ntt(A, limit, 1);
    ntt(B, limit, 1);

    for (int i = 0; i < limit; i++) {
        A[i] = 1LL * A[i] * B[i] % MOD;
    }

    ntt(A, limit, -1);
    A.resize(total_len);
    return A;
}
} // namespace NTT

namespace FFT {
using Complex = complex<double>;
const double PI = acos(-1.0);

vector<int> rev;
void get_rev(int limit) {
    rev.resize(limit);
    for (int i = 0; i < limit; i++) {
        rev[i] = (rev[i >> 1] >> 1) | ((i & 1) ? (limit >> 1) : 0);
    }
}

// type = 1 为正变换 (DFT), type = -1 为逆变换 (IDFT)
void fft(vector<Complex>& a, int limit, int type) {
    for (int i = 0; i < limit; i++) {
        if (i < rev[i]) swap(a[i], a[rev[i]]);
    }
    for (int mid = 1; mid < limit; mid <<= 1) {
        // 复数单位根
        Complex Wn(cos(PI / mid), type * sin(PI / mid));
        for (int j = 0; j < limit; j += (mid << 1)) {
            Complex w(1, 0);
            for (int k = 0; k < mid; k++, w *= Wn) {
                Complex x = a[j + k];
                Complex y = w * a[j + mid + k];
                a[j + k] = x + y;
                a[j + mid + k] = x - y;
            }
        }
    }
    if (type == -1) {
        for (int i = 0; i < limit; i++) {
            a[i] /= limit; // 逆变换最后除以长度
        }
    }
}

// 核心接口：计算实数/整数多项式乘法
vector<long long> multiply(const vector<int>& A, const vector<int>& B) {
    int n = A.size(), m = B.size();
    int total_len = n + m - 1;
    int limit = 1;
    while (limit < total_len) limit <<= 1;

    get_rev(limit);
    vector<Complex> cpA(limit), cpB(limit);
    for (int i = 0; i < n; i++) cpA[i] = Complex(A[i], 0);
    for (int i = 0; i < m; i++) cpB[i] = Complex(B[i], 0);

    fft(cpA, limit, 1);
    fft(cpB, limit, 1);

    for (int i = 0; i < limit; i++) {
        cpA[i] *= cpB[i];
    }

    fft(cpA, limit, -1);

    // 四舍五入还原为整数
    vector<long long> res(total_len);
    for (int i = 0; i < total_len; i++) {
        res[i] = (long long)(cpA[i].real() + 0.5);
    }
    return res;
}
} // namespace FFT