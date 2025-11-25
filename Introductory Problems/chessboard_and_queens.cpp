#include<bits/stdc++.h>
using namespace std;

bool reserved[8][8] = {0};
bool cols[8] = {0};
bool diag1[15] = {0}, diag2[15] = {0};
int path_count=0;

void search(int y){
    if(y==8){
        path_count+=1;
        return;
    }
    for(int i=0;i<8;i++){
        if(reserved[i][y] == 1 || cols[i]==1 || diag1[i+y] == 1 || diag2[i-y+7] == 1){
            continue;
        }
        cols[i] = 1;
        diag1[i+y] = 1;
        diag2[i-y+7] = 1;
        search(y+1);
        cols[i] = 0;
        diag1[i+y] = 0;
        diag2[i-y+7] = 0;
    }
}



int main(){

    char c;
    for(int i=0;i<8;i++){
        for(int j=0; j<8;j++)
        {
            cin>>c;
            if(c == '*')
            {
                reserved[i][j] =1; 
            }
        }
    }

    // for(int i=0;i<8;i++){
    //     cout<<rows[i] << " " << cols[i] << "\n";
    // }

    search(0);

    cout<<path_count;

    return 0;
}