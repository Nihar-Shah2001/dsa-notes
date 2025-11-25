#include<bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, val;
    cin >> n >> m;
    map<int, int> ticket_price;
    // vector<int> max_price;

    for(int i=0; i < n; i++){
        cin >> val;
        ticket_price[val]++;
    }

    for(int j = 0; j < m; j++){
        cin >> val;
        auto it = ticket_price.upper_bound(val);
        if (it == ticket_price.begin()){
            cout << "-1"<<"\n";
        }
        else{
            it--;
            cout<< it->first<<"\n";
            (it->second)--;
            if(it->second == 0){
                ticket_price.erase(it);
            }
        }

    }
    return 0;
}   