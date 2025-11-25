#include<bits/stdc++.h>
using namespace std;
int main(){
    int n;
    cin >> n;
    vector<vector<int>> dist(n, vector<int> (n,-1));
    queue<pair<int,int>> Q;
    int dx[8] = {2, 2, 1, -1, -2, -2, 1, -1};
    int dy[8] = {1, -1, 2, 2, 1, -1, -2, -2};

    dist[0][0] = 0;
    int x=0,y=0, nx, ny;
    Q.push({x,y});

    while(!Q.empty()){
        x = Q.front().first;
        y = Q.front().second;
        Q.pop();
        for(int i=0;i<8;i++){
            nx = x + dx[i];
            ny = y + dy[i];
            if(nx < 0 || nx >= n || ny < 0 || ny >= n){
                continue;
            }
            else if(dist[nx][ny] == -1){
                Q.push({nx,ny});
                dist[nx][ny] = dist[x][y] + 1;
            }
            else{
                if(dist[nx][ny] > (dist[x][y] + 1)){
                    dist[nx][ny] = dist[x][y] + 1;
                }
            }
        }
    }

    for (int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cout<<dist[i][j]<< " ";
        }
        cout<<"\n";
    }
    return 0;
}