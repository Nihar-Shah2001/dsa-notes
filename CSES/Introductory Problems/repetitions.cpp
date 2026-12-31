#include<iostream>
#include<bits/stdc++.h>
using namespace std;
int main()
{
    char x;
    vector<char> v;
    while(cin>>x){
        v.push_back(x);
    }
    int max=1,best=1;
    for(auto it=v.begin()+1; it<v.end(); it++){
        if((*it == *(it-1))){ 
            best+=1;
            if (best>max){
                max=best;
            }
        }
        else{
            best=1;
        }
        
    }
    cout<<max;
    return 0;
}