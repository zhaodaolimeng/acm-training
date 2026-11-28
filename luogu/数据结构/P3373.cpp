#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

// 同时有乘法和加法操作

int m;

// Interval length and sum of elements.
struct Info {
    long long len, sum;

    Info(long long _len = 0, long long _sum = 0) : len(_len), sum(_sum) {}

    Info operator+(const Info& o) const { return Info(len + o.len, (sum + o.sum)%m); }

    Info& operator+=(const Info& o) { return *this = *this + o; }
};

// Range add.
struct Transform {
    int a, b;  // a记录乘法lazy，b记录加法lazy

    Transform(int _a = 1, int _b = 0) : a(_a), b(_b) {}

    explicit operator bool() const { return a != 1 || b != 0; }

    Transform operator+(const Transform& o) const { 
        return Transform((long long)a * o.a % m, ((long long)o.a*b + o.b)%m);
    }

    Transform& operator+=(const Transform& o) { return *this = *this + o; }

    Info operator()(const Info& x) const {
        return Info(x.len, ((long long)a*x.sum + (long long)b * x.len)%m);
    }
};


// Segment tree.
class SegmentTree {
    int rt, id, L, R;
    std::vector<int> lc,rc;       // 左右指针
    std::vector<Info> val;        // 真实值
    std::vector<Transform> lazy;  // 变换标记


    void push_up(int cr) { val[cr] = val[lc[cr]] + val[rc[cr]]; }

    // Build the tree based on info stored in vec (0-indexed).
    void build(int cr, int ll, int rr, const std::vector<Info>& vec) {
        if (ll == rr) return (void)(val[cr] = vec[ll - L]);
        int mm = ll + ((rr - ll) >> 1);
        build(lc[cr] = ++id, ll, mm, vec);
        build(rc[cr] = ++id, mm + 1, rr, vec);
        push_up(cr);
    }

    void build(int l, int r, const std::vector<Info>& vec) {
        rt = 1, id = 0, L = l, R = r;
        int n = R - L + 1;
        lc.resize(n << 1), rc.resize(n << 1);
        val.resize(n << 1), lazy.resize(n << 1);
        build(rt = ++id, L, R, vec);
    }

    // Lazy update.
    void lazy_update(int cr, const Transform& f) {
        val[cr] = f(val[cr]);
        lazy[cr] += f;
    }

    // Push down lazy tag.
    void push_down(int cr) {
        if (!lazy[cr]) return;
        lazy_update(lc[cr], lazy[cr]);
        lazy_update(rc[cr], lazy[cr]);
        lazy[cr] = Transform();
    }

    // Apply transformation f to the range [l, r].
    void modify(int cr, int ll, int rr, int tl, int tr, const Transform& f) {
        // 当前区间在目标区间内，更新当前区间
        if (tl <= ll && rr <= tr)
            return lazy_update(cr, f);
        
        push_down(cr);  // 继续更新前，需要对已有的lazy标记进行更新

        // 递归更新
        int mm = ll + ((rr - ll) >> 1);
        if (tl <= mm) modify(lc[cr], ll, mm, tl, tr, f);
        if (mm < tr) modify(rc[cr], mm + 1, rr, tl, tr, f);
        push_up(cr);
    }

    // Query info in [l, r].
    Info query(int cr, int ll, int rr, int tl, int tr) {
        if (tl <= ll && rr <= tr) return val[cr];
        push_down(cr);  // 继续查询前，需要对已有的lazy标记进行更新
        int mm = ll + ((rr - ll) >> 1);
        Info res;
        if (tl <= mm) res = query(lc[cr], ll, mm, tl, tr);
        if (mm < tr) res += query(rc[cr], mm + 1, rr, tl, tr);
        return res;
    }

    public:
    SegmentTree(int n, const std::vector<Info>& vec)
        : rt(0), id(0), L(0), R(n - 1), lc(n << 1), rc(n << 1), val(n << 1) {
        build(1, n, vec);
    }

    void modify(int l, int r, const Transform& f) { modify(rt, L, R, l, r, f); }

    Info query(int l, int r) { return query(rt, L, R, l, r); }
};


int main() {

    std::ios::sync_with_stdio(false), std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q >> m;
    std::vector<Info> vec(n);
    for (auto& v : vec) {
        long long x;
        std::cin >> x;
        v = Info(1, x);
    }
    SegmentTree seg(n, vec);

    for (; q; --q) {
        int op;
        std::cin >> op;
        if (op == 1) {
            long long l,r,x;
            std::cin >> l >> r >> x;
            seg.modify(l, r, Transform(x,0));
        } else if (op == 2) {
            long long l,r,x;
            std::cin >> l >> r >> x;
            seg.modify(l, r, Transform(1,x));
        } else if (op == 3) {
            int l,r;
            std::cin >> l >> r;
            std::cout << seg.query(l, r).sum << '\n';
        }
    }
    return 0;
}