#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main(){
    
    string s;
    cin>>s;

    int r = 0,t;
    for(int i=0; i<s.length()-1; i++){
        for(int j=i+1; j<s.length(); j++){
            t = 0;
            while(s[i+t]==s[j+t]) t++;
            if(t>r) r = t;
        }
    }
    cout<<r<<endl;
    return 0;
}