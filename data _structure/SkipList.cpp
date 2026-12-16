#include <bits/stdc++.h>
using namespace std;

template <typename T, typename Compare = less<T>>
struct SkipList {
    struct Node {
        T val;
        vector<Node*> nxt;
        vector<int> span;
        Node() = default;
        Node(const T& v, int level) : val(v), nxt(level, nullptr), span(level, 0) {
        }
    };
    static const int MAX = 21;

    Node root;
    int cur_layer = 1;
    int sz = 0;
    T min_val, max_val;
    Compare cmp;
    mt19937 rng{(uint32_t)chrono::steady_clock::now().time_since_epoch().count()};

    // 初始化给定确定极小值和极大值哨兵
    SkipList(T min_v = T{}, T max_v = T{}, Compare c = Compare())
        : min_val(min_v), max_val(max_v), cmp(c) {
        root.nxt.resize(MAX, nullptr);
        root.span.resize(MAX, 0);
    }

    ~SkipList() {
        Node* p = root.nxt[0];
        while (p != nullptr) {
            Node* tmp = p->nxt[0];
            delete p;
            p = tmp;
        }
    }

    bool equal(const T& a, const T& b) const {
        return !cmp(a, b) && !cmp(b, a);
    }

    int get_layer() {
        int res = 1;
        while ((rng() & 1) && res < MAX) { res++; }
        return res;
    }

    void insert(const T& val) {
        array<Node*, MAX> upd;
        array<int, MAX> rk;

        auto p = &root;
        for (int i = cur_layer - 1; i >= 0; --i) {
            rk[i] = i == cur_layer - 1 ? 0 : rk[i + 1];
            while (p->nxt[i] != nullptr && cmp(p->nxt[i]->val, val)) {
                rk[i] += p->span[i];
                p = p->nxt[i];
            }
            upd[i] = p;
        }

        int lay = get_layer();
        if (lay > cur_layer) {
            for (int i = cur_layer; i < lay; ++i) {
                rk[i] = 0;
                upd[i] = &root;
                upd[i]->span[i] = sz;
            }
            cur_layer = lay;
        }

        Node* nw = new Node(val, lay);
        for (int i = 0; i < lay; ++i) {
            nw->nxt[i] = upd[i]->nxt[i];
            upd[i]->nxt[i] = nw;
            nw->span[i] = upd[i]->span[i] - (rk[0] - rk[i]);
            upd[i]->span[i] = (rk[0] - rk[i]) + 1;
        }

        for (int i = lay; i < cur_layer; ++i) {
            upd[i]->span[i]++;
        }
        sz++;
    }

    bool erase(const T& val) {
        array<Node*, MAX> upd;
        auto p = &root;
        for (int i = cur_layer - 1; i >= 0; --i) {
            while (p->nxt[i] != nullptr && cmp(p->nxt[i]->val, val)) {
                p = p->nxt[i];
            }
            upd[i] = p;
        }

        Node* del = upd[0]->nxt[0];
        if (del == nullptr || !equal(del->val, val)) return false;

        int lay = del->nxt.size();
        for (int i = 0; i < lay; ++i) {
            upd[i]->span[i] += del->span[i] - 1;
            upd[i]->nxt[i] = del->nxt[i];
        }
        for (int i = lay; i < cur_layer; ++i) {
            upd[i]->span[i]--;
        }

        delete del;
        sz--;

        while (cur_layer > 1 && root.nxt[cur_layer - 1] == nullptr) {
            cur_layer--;
        }
        return true;
    }

    bool modify(const T& old_val, const T& nw_val) {
        if (!erase(old_val)) return false;
        insert(nw_val);
        return true;
    }

    T kth(int k) const {
        auto p = &root;
        int sum = 0;
        for (int i = cur_layer - 1; i >= 0; --i) {
            while (p->nxt[i] != nullptr && sum + p->span[i] <= k) {
                sum += p->span[i];
                p = p->nxt[i];
            }
        }
        return p->val;
    }

    int get_rank(const T& val) const {
        auto p = &root;
        int sum = 0;
        for (int i = cur_layer - 1; i >= 0; --i) {
            while (p->nxt[i] != nullptr && cmp(p->nxt[i]->val, val)) {
                sum += p->span[i];
                p = p->nxt[i];
            }
        }
        return sum + 1;
    }

    // 前驱 不存在则返回指定的 min_val
    T prev_val(const T& val) const {
        auto p = &root;
        for (int i = cur_layer - 1; i >= 0; --i) {
            while (p->nxt[i] != nullptr && cmp(p->nxt[i]->val, val)) {
                p = p->nxt[i];
            }
        }
        return p == &root ? min_val : p->val;
    }

    // 后继 不存在则返回指定的 max_val
    T next_val(const T& val) const {
        auto p = &root;
        for (int i = cur_layer - 1; i >= 0; --i) {
            while (p->nxt[i] != nullptr && !cmp(val, p->nxt[i]->val)) {
                p = p->nxt[i];
            }
        }
        return p->nxt[0] != nullptr ? p->nxt[0]->val : max_val;
    }
};