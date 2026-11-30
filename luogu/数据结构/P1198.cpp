#include <algorithm>
#include <iostream>
#include <vector>

long long D;

// max.
struct Info {
    long long sum;

    Info(long long x = 0) : sum(x) {}

    Info operator+(const Info& o) const { 
        return Info(sum > o.sum ? sum : o.sum); 
    }

    Info& operator+=(const Info& o) { return *this = *this + o; }
};

// Segment tree.
class SegmentTree {
    int rt, id, L, R;
    std::vector<int> lc, rc;
    std::vector<Info> val;

    void push_up(int cr) { val[cr] = val[lc[cr]] + val[rc[cr]]; }

    void build(int cr, int ll, int rr, const std::vector<Info>& vec) {
        if (ll == rr) return (void)(val[cr] = Info(vec[ll - L]));
        int mm = ll + ((rr - ll) >> 1);
        build(lc[cr] = ++id, ll, mm, vec);
        build(rc[cr] = ++id, mm + 1, rr, vec);
        push_up(cr);
    }

    void modify(int cr, int ll, int rr, int x, int v) {
        
        // std::cout<<"cr="<<cr<<",ll="<<ll<<",rr="<<rr<<",x="<<x<<",v="<<v<<"\n";

        if (ll == rr) {
            return (void)(val[cr] += Info(v));
        }
        int mm = ll + ((rr - ll) >> 1);
        if (x <= mm) modify(lc[cr], ll, mm, x, v);
        else modify(rc[cr], mm + 1, rr, x, v);
        push_up(cr);
    }

    Info query(int cr, int ll, int rr, int tl, int tr) {
        if (tl <= ll && rr <= tr) return val[cr];
        int mm = ll + ((rr - ll) >> 1);
        Info res;
        if (tl <= mm) res = query(lc[cr], ll, mm, tl, tr);
        if (mm < tr) res += query(rc[cr], mm + 1, rr, tl, tr);
        return res;
    }

    public:
    SegmentTree(int n, const std::vector<Info>& vec)
        : rt(0), id(0), L(0), R(n - 1), lc(n << 1), rc(n << 1), val(n << 1) {
        build(rt = ++id, L, R, vec);
    }

    void modify(int x, int v) { modify(rt, L, R, x, v); }

    Info query(int l, int r) { return query(rt, L, R, l, r); }

    void show_seg(){
        for(auto & v : val){ std::cout<<v.sum<<" "; }
        std::cout<<"\n";
    }
};

int main() {
    std::ios::sync_with_stdio(false), std::cin.tie(nullptr);
    int M;
    long long t = 0;
    std::cin >> M >> D;
    std::vector<Info> vec(M);
    // for (auto& v : vec) { v = Info(); }
    SegmentTree seg(M, vec);

    for (int i=0,j=0; i<M; i++) {
        char op;
        std::cin >> op;
        if (op == 'A') {
            long long n;
            std::cin >> n;
            seg.modify(j++, ((t+n)%D + D)%D);
        } else if (op == 'Q') {
            int L;
            std::cin >> L;
            t = seg.query(j - L, j - 1).sum;
            std::cout << t << '\n';
        }
        // seg.show_seg();
        // for (auto& v : vec) {
        //     std::cout << v.sum << " ";
        // }
        // std::cout<< "\n";
    }
    return 0;
}