struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    static uint64_t get_random() {
        // 混合 steady_clock 与栈地址（ASLR），防止粗粒度时钟环境被预测，且全局只初始化一次
        static const uint64_t FIXED_RANDOM = []() {
            int tmp = 0;
            return splitmix64(
                (uint64_t)chrono::steady_clock::now().time_since_epoch().count() ^
                (uint64_t)(uintptr_t)&tmp);
        }();
        return FIXED_RANDOM;
    }

    // 非线性顺序敏感混合：避免 {1, 2} 与 {2, 1} 碰撞，也避开 mod 2^64 多项式的 Thue-Morse 攻击
    static uint64_t hash_mix(uint64_t h, uint64_t v) {
        return splitmix64(h ^ (v + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2)));
    }

    // 按 8 字节分块哈希字符串：比逐字节调用快约 8 倍，且不依赖 libstdc++ 固定种子的 std::hash<string>
    static uint64_t hash_bytes(const char* s, size_t len) {
        uint64_t h = splitmix64(get_random() ^ len);
        size_t i = 0;
        for (; i + 8 <= len; i += 8) {
            uint64_t v;
            memcpy(&v, s + i, 8);
            h = hash_mix(h, v);
        }
        if (i < len) {
            uint64_t v = 0;
            memcpy(&v, s + i, len - i);
            h = hash_mix(h, v);
        }
        return h;
    }

    template <class T>
    struct is_pair : false_type {};
    template <class T1, class T2>
    struct is_pair<pair<T1, T2>> : true_type {};

    template <class T>
    struct is_tuple : false_type {};
    template <class... Ts>
    struct is_tuple<tuple<Ts...>> : true_type {};

    template <class T, class = void>
    struct is_iterable : false_type {};
    template <class...>
    struct make_void {
        using type = void;
    };
    template <class... Ts>
    using my_void_t = typename make_void<Ts...>::type;
    template <class T, class = void>
    struct is_iterable : false_type {};
    template <class T>
    struct is_iterable<T, my_void_t<decltype(std::begin(declval<const T&>())), decltype(std::end(declval<const T&>()))>> : true_type {};
    template <class T, class = void>
    struct has_member_hash : false_type {};
    template <class T>
    struct has_member_hash<T, my_void_t<decltype(declval<const T&>().hash())>> : true_type {};
    template <class T, class = void>
    struct has_std_hash : false_type {};
    template <class T>
    struct has_std_hash<T, my_void_t<decltype(std::hash<T>{}(declval<const T&>()))>> : true_type {};
    template <class T>
    struct always_false : false_type {};
    template <class T>
    static uint64_t hash_val(const T& x) {
        // 用 remove_cv_t<remove_reference_t<T>> 而不是 decay_t，避免 int[N] 退化成指针后去哈希地址
        using U = remove_cv_t<remove_reference_t<T>>;
        if constexpr (has_member_hash<U>::value) {
            return splitmix64((uint64_t)x.hash() + get_random());
        }
        else if constexpr (is_same_v<U, string> || is_same_v<U, string_view>) {
            return hash_bytes(x.data(), x.size());
        }
        else if constexpr (is_same_v<U, const char*> || is_same_v<U, char*>) {
            if (!x) return splitmix64(get_random());
            string_view sv(x);
            return hash_bytes(sv.data(), sv.size());
        }
        else if constexpr (is_array_v<U> && rank_v<U> == 1 && is_same_v<remove_cv_t<remove_extent_t<U>>, char>) {
            string_view sv(x);
            return hash_bytes(sv.data(), sv.size());
#ifdef __SIZEOF_INT128__
        }
        else if constexpr (is_same_v<U, __int128> || is_same_v<U, unsigned __int128>) {
            unsigned __int128 v = (unsigned __int128)x;
            uint64_t lo = (uint64_t)v;
            uint64_t hi = (uint64_t)(v >> 64);
            return hash_mix(splitmix64(lo + get_random()), splitmix64(hi + get_random() + 0x9e3779b97f4a7c15ULL));
#endif
        }
        else if constexpr (is_integral_v<U>) {
            return splitmix64((uint64_t)x + get_random());
        }
        else if constexpr (is_enum_v<U>) {
            return splitmix64((uint64_t)static_cast<underlying_type_t<U>>(x) + get_random());
        }
        else if constexpr (is_floating_point_v<U>) {
            if (x == 0) return splitmix64(get_random()); // 保证 +0.0 和 -0.0 哈希值一致
            if constexpr (sizeof(U) == 4) {
                uint32_t b = 0;
                memcpy(&b, &x, 4);
                return splitmix64(b + get_random());
            }
            else if constexpr (sizeof(U) == 8) {
                uint64_t b = 0;
                memcpy(&b, &x, 8);
                return splitmix64(b + get_random());
            }
            else {
                // long double 在 x86-64 上含未初始化填充字节，回退到 std::hash
                return splitmix64((uint64_t)std::hash<U>{}(x) + get_random());
            }
        }
        else if constexpr (is_pointer_v<U>) {
            return splitmix64((uint64_t)(uintptr_t)x + get_random());
        }
        else if constexpr (is_pair<U>::value) {
            uint64_t h = hash_val(x.first);
            return hash_mix(h, hash_val(x.second));
        }
        else if constexpr (is_tuple<U>::value) {
            uint64_t h = splitmix64(get_random());
            std::apply([&h](const auto&... elems) {
                ((h = hash_mix(h, hash_val(elems))), ...);
            },
                       x);
            return h;
        }
        else if constexpr (is_same_v<U, vector<bool>>) {
            uint64_t h = splitmix64(get_random());
            for (bool b : x) h = hash_mix(h, (uint64_t)b);
            return hash_mix(h, x.size());
        }
        else if constexpr (is_iterable<U>::value) {
            uint64_t h = splitmix64(get_random());
            size_t len = 0;
            for (const auto& elem : x) {
                h = hash_mix(h, hash_val(elem));
                ++len;
            }
            return hash_mix(h, len);
        }
        else if constexpr (has_std_hash<U>::value) {
            return splitmix64((uint64_t)std::hash<U>{}(x) + get_random());
        }
        else {
            static_assert(always_false<U>::value, "Type is not hashable: add hash() or specialize std::hash");
        }
    }
    template <class... Ts>
    static uint64_t hash_all(const Ts&... args) {
        uint64_t h = splitmix64(get_random());
        ((h = hash_mix(h, hash_val(args))), ...);
        return h;
    }
    template <class T>
    size_t operator()(const T& x) const {
        return static_cast<size_t>(hash_val(x));
    }
};