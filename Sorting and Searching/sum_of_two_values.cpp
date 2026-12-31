#include<bits/stdc++.h>
using namespace std;
int main(){

    int n, x, val;
    cin >> n >> x;
    vector<int> v, orig;
    for(int i = 0; i < n; i++){
        cin >> val;
        v.push_back(val);
        orig.push_back(val);
    }

    sort(v.begin(),v.end());
    int i = 0;
    int j = upper_bound(v.begin()+1,v.end(),x-v[i]) - v.begin() - 1;
    int val1, val2;
    bool found = false;
    while(i<j){
        if(v[i] + v[j] == x){
            val1 = v[i];
            val2 = v[j];
            found = true;
            break;
        }
        else if(v[i] + v[j] < x){
            i++;
        }
        else{
            j--;
        }
    }
    int index1 = 0, index2 = 0;
    bool val1found = false, val2found = false;
    if(found){
        for (int i =0 ; i < n; i++){
            if(!val1found && orig[i] == val1){
                val1found = true;
                index1 = i + 1;
                continue;
            }
            if(!val2found && orig[i] == val2){
                val2found = true;
                index2 = i + 1;
                continue;
            }
            if(val1found && val2found){
                break;
            }
        }
        cout<< index1 << " " << index2;
    }
    else{
        cout << "IMPOSSIBLE";
    }

    return 0;
}