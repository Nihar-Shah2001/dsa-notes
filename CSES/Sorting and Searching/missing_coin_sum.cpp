#include<bits/stdc++.h>
using namespace std;
int main(){

    int n, coinval;
    cin >> n;
    vector<int> coins;
    for(int i = 0; i < n; i++){
        cin >> coinval;
        coins.push_back(coinval);
    }

    bool found = false;

    long long int sum = 0;
    sort(coins.begin(), coins.end());
    for(int i=0; i < n; i++){
        if(coins[i] > sum + 1){
            found = true;
            cout << sum + 1;
            break;
        }
        else{sum +=  coins[i];}
    }
    if(!found){
        cout << sum + 1;
    }
    return 0;
}