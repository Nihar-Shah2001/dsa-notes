#include<bits/stdc++.h>
using namespace std;
int main(){

    int n;
    cin >> n;
    vector<vector<int>> board(n, vector<int>(n,0));

    for(int i=0; i < n; i++){
        for(int j=0; j <n ; j++){
            if(i==j || (i==0 && j!=0) || (i!=0 && j==0)){
                board[i][j] = abs(i-j);
            }
            else{
                vector<int> v(i+j+1);
                for(int r=0;r<i;r++){
                    v[board[r][j]] = 1;
                }
                for(int l=0;l<j;l++){
                    v[board[i][l]] = 1;
                }
                for(int k=0;k<i+j+1;k++){
                    if(v[k] == 0){
                        board[i][j] = k;
                        break;
                    }
                }
            }
        }
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cout<<board[i][j]<<" ";
        }
        cout<<"\n";
    }
    return 0;
}