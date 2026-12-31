#include<bits/stdc++.h>
using namespace std;
int main(){
    int n, x, val, j, gondolas = 0;
    cin >> n >> x;
    vector<int> weights;
    vector<int> visited(n);

    for(int i = 0; i < n; i++){
        cin >> val;
        weights.push_back(val);
    }

    sort(weights.begin(), weights.end());
    j = n - 1;
    for(int i = 0; i < n; i++){
        if(visited[i] == 1){
            continue;
        }
        else{
            visited[i] = 1;
            gondolas++;
        }
        while (j > i){
            if(weights[i] + weights[j] <= x){
                visited[j] = 1;
                j--;
                break;
            }
            else{
                j--;
            }
        }
    }
    cout << gondolas;
    
    return 0;

}