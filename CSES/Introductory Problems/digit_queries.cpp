#include<bits/stdc++.h>
using namespace std;
int main(){

    int q;
    long long int digits;
    long long int val, sum;
    cin>>q;
    vector<long long int> v(q);
    for(int i=0;i<q;i++){
        cin>>val;
        v.at(i) = val;
    }
    for(int i=0;i<q;i++){
        val = 9;
        digits = 1;
        sum=0;
        while(v.at(i)>val * digits){
            v.at(i) = v.at(i)-val*digits;
            sum+=val;
            val=val*10;
            digits++;
        }
        val/=10;
        if((v.at(i) % digits) == 0)
        {
            cout<<to_string(sum + (v.at(i)/digits))[digits - 1]<<"\n";
        }
        else{
            cout<<to_string(sum + (v.at(i)/digits)+1)[(v.at(i)%digits) - 1]<<"\n";
        }
        
    }


    return 0;
}