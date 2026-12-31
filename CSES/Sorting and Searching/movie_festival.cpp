#include<bits/stdc++.h>
using namespace std;
int main(){
    int n, val1, val2;
    cin >> n;
    multimap<int,int> events;
    for(int i = 0; i < n; i++){
        cin >> val1 >> val2;
        events.insert({val2, val1});
    }

    int max_events = 0;
    int end_time = 0;
    for(auto it=events.begin(); it!=events.end();it++){
        if(end_time <= it->second){
            end_time = it->first;
            max_events++;
        }
    }

    cout<<max_events;
    return 0;
}