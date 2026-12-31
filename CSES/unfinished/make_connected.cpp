#include<bits/stdc++.h>
using namespace std;


int main(){

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t, n;
    cin >> t;
    char c;

    while(t){
        t--;
        cin >> n;
        int black_cells = 0;
        vector<vector<int>> board(n ,vector<int>(n));
        for(int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                if (c == '.'){
                    board[i][j] = 0;
                }
                else{
                    black_cells++;
                    board[i][j] = 1;
                }
            }
        }

        if (black_cells == 0 || black_cells == 1){
            cout << "YES";
            continue;
        }
        
    }

    return 0;
}