#include<bits/stdc++.h>
using namespace std;



int main(){
    int n;
    long long int sum=0;
    cin>>n;
    sum = (n*(n+1))/2;
    vector<int> v(n,0);
    
    if(sum%2==0){
        cout<<"YES"<<"\n";
        if(n%4==0){
            for(int i=0;i<n/4;i++){
                v.at(i)=1;
                v.at(n-i-1)=1;
            }
        }  
        else{
            v.at(n-1)=1;
            for(int i=1;i<(n+1)/4;i++){
                v.at(i-1)=1;
                v.at(n-i-1)=1;
            }
        }
        cout<<count(v.begin(),v.end(),1)<<"\n";
        for(int i=0;i<n;i++){
            if(v.at(i)==1){
                cout<<i+1<<" ";
            }
        }
        cout<<"\n";
        cout<<count(v.begin(),v.end(),0)<<"\n";
        for(int i=0;i<n;i++){
            if(v.at(i)==0){
                cout<<i+1<<" ";
            }
        }
        
    }
    else{
        cout<<"NO";
    }
    return 0;
}