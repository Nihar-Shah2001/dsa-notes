#include<bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, val;
    cin >> n;
    map<int, int> v;
    for(int i=0; i < n; i++){
        cin >> val;
        v[val] = i;
    }

    int rounds = 1;
    for(int i = 1; i < n; i++){
        if(v[i + 1] < v[i]){
            rounds++;
        }
        else{continue;}
    }

    cout << rounds;


    return 0;
}