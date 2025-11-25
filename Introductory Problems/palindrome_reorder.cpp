#include<bits/stdc++.h>
using namespace std;
int main(){
    string s,res,evenstr;
    vector<int> v(26,0);
    cin>>s;
    for(char c:s){
        v.at(c-'A') += 1;
    }

    char evenchar;

    int odd=0;
    for(int i=0;i<26;i++){
        if(v.at(i)%2!=0){
            odd+=1;
            if(odd==2){
                cout<<"NO SOLUTION";
                return 0;
            }
            for(int k=0;k<v.at(i);k++){
                evenstr.push_back('A'+i);
            }
        }
        else{
            for(int j=0;j<v.at(i)/2;j++){
                res.push_back('A'+i);
            }
        }
    }
    cout<<res;
    if(odd==1){
        cout<<evenstr;
    }
    reverse(res.begin(),res.end());
    cout<<res;

    return 0;
}