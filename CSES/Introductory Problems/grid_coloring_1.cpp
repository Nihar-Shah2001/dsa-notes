#include<bits/stdc++.h>
using namespace std;

int n,m;

int main(){
    cin>>n;
    cin>>m;    
    vector<vector<char>> grid(n, vector<char>(m));
    char c;

    for(int i=0; i <n;i++){
        for(int j=0;j<m;j++){
            cin>>c;
            grid[i][j] = c;
        }
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            vector<char> v(4);
            if(grid[i][j] == 'A') v[0]=1;
            else if(grid[i][j] == 'B') v[1] = 1;
            else if(grid[i][j] == 'C') v[2] = 1;
            else if(grid[i][j] == 'D') v[3] = 1;
            if(i-1>=0){
                if(grid[i-1][j] == 'A') v[0]=1;
                else if(grid[i-1][j] == 'B') v[1] = 1;
                else if(grid[i-1][j] == 'C') v[2] = 1;
                else if(grid[i-1][j] == 'D') v[3] = 1;
            }
            if(j-1>=0){
                if(grid[i][j-1] == 'A') v[0]=1;
                else if(grid[i][j-1] == 'B') v[1] = 1;
                else if(grid[i][j-1] == 'C') v[2] = 1;
                else if(grid[i][j-1] == 'D') v[3] = 1;
            }
            for(int k=0;k<4;k++){
                if(v[k]!=1){
                    if(k==0){
                        grid[i][j] = 'A';
                        break;
                    }
                    else if(k==1){
                        grid[i][j] = 'B';
                        break;
                    }
                    else if(k==2){
                        grid[i][j] = 'C';
                        break;
                    }
                    else if(k==3){
                        grid[i][j] = 'D';
                        break;
                    }
                    cout<<"IMPOSSIBLE";
                    break;
                }
            }
        }
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cout<<grid[i][j];
        }
        cout<<"\n";
    }
    return 0;
}