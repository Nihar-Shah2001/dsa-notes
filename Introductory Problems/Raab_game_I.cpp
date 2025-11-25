#include<bits/stdc++.h>
using namespace std;

int main(){
    int t;
    cin>>t;
    vector<int> a(t),b(t), n(t), dw(t);
    for(int i = 0; i < t; i++){
        cin>>n.at(i);
        cin>>a.at(i);
        cin>>b.at(i);
        dw.at(i) = n.at(i) - a.at(i) - b.at(i);
    }
    

    for(int i=0; i < t; i++){
        if(a.at(i) + b.at(i) > n.at(i) || (a.at(i)==0 && b.at(i)!=0) || (a.at(i)!=0 && b.at(i)==0)){
            cout<<"NO"<<"\n";
        }
        else{
            vector<int> p1;
            vector<int> p2;
            cout<<"YES"<<"\n";
            for(int j=0;j<dw.at(i);j++){
                p1.push_back(j+1);
                p2.push_back(j+1);
            }
            if(a.at(i) >= b.at(i)){
                for(int k=0;k<a.at(i);k++){
                    p1.push_back(dw.at(i)+b.at(i)+k+1);
                    p2.push_back(dw.at(i)+k+1);
                }
                for(int k=0;k<b.at(i); k++){
                    p1.push_back(dw.at(i)+k+1);
                    p2.push_back(n.at(i) - b.at(i) + k + 1);
                }
            }
            else{
                for(int k=0;k<b.at(i);k++){
                    p1.push_back(dw.at(i)+k+1);
                    p2.push_back(dw.at(i)+a.at(i)+k+1);
                }
                for(int k=0;k<a.at(i); k++){
                    p1.push_back(n.at(i)-a.at(i) + k + 1);
                    p2.push_back(dw.at(i) +k+1);
                }
            }
            for(int l=0;l<n.at(i);l++) cout<<p1.at(l)<<" ";
            cout<<"\n";
            for(int l=0;l<n.at(i);l++) cout<<p2.at(l)<<" ";
            cout<<"\n";

        }
    }
    return 0;
}