template <typename Key, typename Val>
struct Map {
    struct custom_hash {
        static uint64_t splitmix64(uint64_t x) {
            x += 0x9e3779b97f4a7c15;
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
            x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
            return x ^ (x >> 31);
        }
        template <class T>
        size_t operator()(const T& x) const {
            static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
            return splitmix64((uint64_t)x + FIXED_RANDOM);
        }
        template <class T1, class T2>
        size_t operator()(const pair<T1, T2>& p) const {
            static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
            uint64_t h1 = splitmix64((uint64_t)p.first + FIXED_RANDOM);
            uint64_t h2 = splitmix64((uint64_t)p.second + FIXED_RANDOM + 0x9e3779b9);
            return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
        }
    };

    struct Node {
        Key key;
        Val val;
        int next;
    };

    static const int M = 1000003;
    static const int MAX_N = 5e5 + 10;

    vector<Node> pool;
    vector<int> head;
    int tot;
    custom_hash hash_fn;

    Map(int n = 2e5 + 10) : tot(0) {
        head.assign(M, -1);
        pool.reserve(n + 5);
    }

    void clear() {
        fill(head.begin(), head.end(), -1);
        pool.clear();
        tot = 0;
    }

    Node* end() {
        return nullptr;
    }

    Node* find(const Key& key) {
        int h = hash_fn(key) % M;
        for (int i = head[h]; i != -1; i = pool[i].next) {
            if (pool[i].key == key) return &pool[i];
        }
        return nullptr;
    }

    void insert(const Key& key, const Val& val) {
        int h = hash_fn(key) % M;
        for (int i = head[h]; i != -1; i = pool[i].next) {
            if (pool[i].key == key) {
                pool[i].val = val;
                return;
            }
        }
        pool.push_back({key, val, head[h]});
        head[h] = tot++;
    }

    Val& operator[](const Key& key) {
        int h = hash_fn(key) % M;
        for (int i = head[h]; i != -1; i = pool[i].next) {
            if (pool[i].key == key) return pool[i].val;
        }
        pool.push_back({key, Val(), head[h]});
        head[h] = tot++;
        return pool.back().val;
    }
};