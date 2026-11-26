#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false), cin.tie(nullptr);

    int q;
    cin >> q;

    while(q--){
        int n;
        cin >> n;
        string s1,s2;
        cin >> s1 >> s2;

        // vis[i][r]: 水能否以行 r 进入第 i 列(1-indexed)，起点 vis[0][0]
        vector<vector<bool>> vis(n+1, vector<bool>(2, false));
        vis[0][0] = true;

        for(int i=1;i<=n;i++){
            bool a = s1[i-1] < '3';  // 直管(1/2)：可转成左右直通
            bool b = s2[i-1] < '3';  // 弯管(3-6)：可转成 下+左 / 上+右
            if(vis[i-1][0] && a)
                vis[i][0] = true;
            if(vis[i-1][1] && b)
                vis[i][1] = true;
            if(vis[i-1][0] && !a && !b)  // 两根都是弯管才能列内换行
                vis[i][1] = true;
            if(vis[i-1][1] && !a && !b)
                vis[i][0] = true;
        }
        if(vis[n][1]) cout<<"YES"<<endl;
        else cout<<"NO"<<endl;
    }
    return 0;
}