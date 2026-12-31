#include<bits/stdc++.h>
using namespace std;
int main(){
    int n;
    long long int row, col;
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>row;
        cin>>col;
        long long int mx = max(row, col);
        if(mx%2!=0){
            if(mx==row){
                cout<<(row-1) *(row-1) + col<<"\n";
            }
            else{
                cout<<col*col - row +1<<"\n";
            }
        }
        else{
            if(mx==row){
                cout<<row*row-col+1<<"\n";
            }
            else{
                cout<<(col-1)*(col-1) + row<<"\n";
            }
        }
    }
    return 0;
}