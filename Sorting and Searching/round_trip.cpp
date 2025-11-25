#include<bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    int R0, X, D, n;
    string s;
    int rated_rounds = 0;

    cin >> t;
    while(t){

        cin >> R0 >> X >> D >> n;
        cin >> s;
        rated_rounds = 0;
        for (int i = 0; i < n; i++){
            if(s[i] == '1'){
                rated_rounds++;
                if(R0-D < 0){
                    R0 = 0;
                }
                else{
                    R0 -= D;
                }
            }
            else if (R0 < X){
                rated_rounds++;
                if (R0 - D < 0){
                    R0 = 0;
                }
                else{
                    R0 -= D;
                }
            }
        }
        cout << rated_rounds<<"\n";
        t--;
    }
    return 0;
}