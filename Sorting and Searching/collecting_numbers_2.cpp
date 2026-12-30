#include<bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, val;
    cin >> n >> m;
    map<int, int> v;
    for(int i=0; i < n; i++){
        cin >> val;
        v[val] = i;
    }
    
    int rounds, loc1, loc2;
    int index1, index2;
    rounds = 1;
    for(int i = 1; i < n; i++){
        if(v[i + 1] < v[i]){
            rounds++;
        }
        else{continue;}
    }

    for (int j = 0; j < m ;j++){
        bool set1 = false, set2 = false;
        cin >> index1 >> index2;
        for(int k=1; k<=n ;k++){
            if(v[k] == index1-1){
                loc1 = k;
                set1 =true;
                v[k] = index2-1;
            }
            else if(v[k] == index2-1){
                loc2 = k;
                set2 = true;
                v[k] = index1-1;
            }
            if( set1 && set2){
                break;
            }
        }
        if(loc1!=n && v[loc1+1] < v[loc1]){
            rounds++;
        }
        else{
            rounds--;
        }

        if(loc1!=1 && v[loc1] )

        cout << rounds << "\n";

    }


    return 0;
}