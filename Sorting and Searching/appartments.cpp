#include<bits/stdc++.h>
using namespace std;
int main(){

    int n, m, k, val;
    cin >> n >> m >> k;
    vector<int> ap_size;
    vector<int> des_size;

    for(int i=0; i < n; i++){
        cin >> val;
        des_size.push_back(val);
    }

    for(int i=0; i < m; i++){
        cin >> val;
        ap_size.push_back(val);
    }

    sort(des_size.begin(), des_size.end());
    sort(ap_size.begin(), ap_size.end());

    int i = 0, j = 0, count = 0;
    while(i < m && j < n){
        if((ap_size[i] >= (des_size[j] - k)) && (ap_size[i] <= (des_size[j] + k))){
            count++;
            i++;
            j++;
        }
        else if (ap_size[i] < (des_size[j] - k)){
            i++;
        }
        else{
            j++;
        }
    }
    cout << count;

    return 0;
}