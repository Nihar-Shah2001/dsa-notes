#include<bits/stdc++.h>
using namespace std;

int path_count = 0;
char c;
vector<char> dir = {'L', 'U', 'D', 'R'};
vector<char> v;
bool vis[7][7];
int xcoord = 0;
int ycoord = 0;

void search(int y){
    if (xcoord == 6 && ycoord == 0){
        if (y==48){
            path_count++;
        }
        return;
    }
    else if( (xcoord ==0 || vis[(xcoord -1)][ycoord]) && (xcoord == 6 || vis[xcoord +1][ycoord])
    && ycoord>0 && ycoord < 6 && !vis[xcoord][ycoord -1] && !vis[xcoord][ycoord +1 ]){
        return;
    }
    else if( (ycoord ==0 || vis[(xcoord)][ycoord -1]) && (ycoord == 6 || vis[(xcoord)][ycoord +1])
    && xcoord>0 && xcoord < 6 && !vis[(xcoord-1)][ycoord] && !vis[(xcoord+1)][ycoord]){
        return;
    }

    if(v[y]=='?'){
        for(int i=0;i<4;i++){
            if(dir[i]=='L'){
                if(ycoord-1 < 0 || vis[xcoord][ycoord-1] == 1){
                    continue;
                }
                ycoord -= 1;
                v[y]='L';
                vis[xcoord][ycoord] = 1;
            }
            else if(dir[i]=='U'){
                if(xcoord-1 < 0 || vis[xcoord-1][ycoord] == 1){
                    continue;
                }
                xcoord -= 1;
                v[y]='U';
                vis[xcoord][ycoord] =1;
            }
            else if(dir[i]=='D'){
                if(xcoord+1>6 || vis[xcoord+1][ycoord] == 1){
                    continue;
                }
                xcoord += 1;
                v[y]='D';
                vis[xcoord][ycoord] =1;
            }
            else if(dir[i]=='R'){
                if(ycoord+1>6 || vis[xcoord][ycoord+1] == 1){
                    continue;
                }
                ycoord += 1;
                v[y]='R';
                vis[xcoord][ycoord] = 1;
            }
            search(y+1);
            v[y]='?';
            if(dir[i]=='L'){
                vis[xcoord][ycoord] = 0;
                ycoord +=1;
            }
            else if(dir[i]=='U'){
                vis[xcoord][ycoord] = 0;
                xcoord +=1;
            }
            else if(dir[i]=='D'){
                vis[xcoord][ycoord] = 0;
                xcoord -=1;
            }
            else if(dir[i]=='R'){
                vis[xcoord][ycoord] = 0;
                ycoord -=1;
            }
        }
    }
    else{
        if(v[y]=='L')
        {   
            if(ycoord-1<0 || vis[xcoord][ycoord-1]==1){
                return;
            }
            ycoord -= 1;
            vis[xcoord][ycoord] =1;
            search(y+1);
            vis[xcoord][ycoord] = 0;
            ycoord +=1;
        }
        else if(v[y]=='U')
        {   
            if(xcoord-1 < 0 || vis[xcoord-1][ycoord] == 1){
                return;
            }
            xcoord -= 1;
            vis[xcoord][ycoord] =1;
            search(y+1);
            vis[xcoord][ycoord] = 0;
            xcoord +=1;

        }
        else if(v[y]=='D')
        {   
        
            if(xcoord+1>6 || vis[xcoord+1][ycoord] == 1){
                return;
            }
            xcoord += 1;
            vis[xcoord][ycoord] =1;
            search(y+1);
            vis[xcoord][ycoord] = 0;
            xcoord -=1;
        }
        else if(v[y]=='R')
        {   
            
            if(ycoord+1>6 || vis[xcoord][ycoord+1] == 1){
                return;
            }
            ycoord += 1;
            vis[xcoord][ycoord] =1;
            search(y+1);
            vis[xcoord][ycoord] = 0;
            ycoord-=1;
        }

    }
}


int main(){
    for(int i=0;i<48;i++){
        cin>>c;
        v.push_back(c);
    }

    memset(vis, 0, sizeof(vis));
    vis[0][0] = 1;
    
    search(0);

    cout<<path_count;

    return 0;
}