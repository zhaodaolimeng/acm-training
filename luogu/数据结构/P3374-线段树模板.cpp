#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

const int MAX_LEN = 500002;

class BinaryIndexTree {

    int n;
    std::vector<int> a;
    std::vector<int> c;

    int lowbit(int x) {
        // x 的二进制中，最低位的 1 以及后面所有 0 组成的数．
        return x & -x;
    }

    public:

    BinaryIndexTree(int _n, const std::vector<int>& _a): n(_n),a(_a),c(_n+1) {
        build();
    }

    int query(int x) {
        int ans = 0;
        while (x > 0) {  // a[1]..a[x]的和
            ans = ans + c[x];
            x = x - lowbit(x);
        }
        return ans;
    }

    int query(int l, int r){
        return query(r) - query(l-1);
    }

    void modify(int x, int k) {
        while (x <= n) {  // 不能越界
            c[x] = c[x] + k;
            x = x + lowbit(x);
        }
    }

    void build(){
        // n次单点修改
        for(int i=1;i<n+1;i++)
            modify(i,a[i]);
    }

    void print_state(){
        std::cout<<"\n";
        std::cout<<"------\n"<<"a=";
        for(int i=0;i<n+1;i++) std::cout<<"\t"<<(int)a[i];
        std::cout<<"\n";
        std::cout<<"c=";
        for(int i=0;i<n+1;i++) std::cout<<"\t"<<(int)c[i];
        std::cout<<"\n";
    }

};


int main() {

    std::ios::sync_with_stdio(false), std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    vector<int> a(n+1,0);
    for(int i=1;i<n+1;i++) cin>>a[i];
    // for(int i=0;i<n+1;i++) std::cout<<"\t"<<(int)a[i];

    BinaryIndexTree bit(n, a);

    for (; m; --m) {
        int op;
        std::cin >> op;
        if (op == 1) {
            int x,k;
            std::cin >> x >> k;
            bit.modify(x, k);
            // bit.print_state();
        } else if (op == 2) {
            int x,y;
            std::cin >> x >> y;
            std::cout<<bit.query(x, y)<<"\n";
            // bit.print_state();
        }
    }
    return 0;
}