#include<bits/stdc++.h>
using namespace std;


string binary_val(int i, int n){

    int count = 0;
    string s;
    while(i!=0){
        if(i%2 !=0){
            s.push_back('1');
        }
        else{
            s.push_back('0');
        }
        i /= 2;
        count++;
    }

    for(int i=count;i<n;i++){
        s.push_back('0');
    }
    
    reverse(s.begin(),s.end());
    return s;
}

int main(){

    int n, val;
    string str;
    cin>>n;
    vector<int> v;
    for (int i=0;i<n;i++)
    {
        cin>>val;
        v.push_back(val);
    }

    long long int sum1=0, sum2 = 0;
    long long int diff=20e9;
    for(int i=0; i< (1<<n); i++){
        str = binary_val(i, n);
        sum1=0;
        sum2=0;
        for(int j=0;j<n;j++){
            if (str[j]=='0'){
                sum1+=v[j];
            }
            else{
                sum2+=v[j];
            }
        }
        if (abs(sum1-sum2) < diff){
            diff = abs(sum1 - sum2);
        }   
    }
    cout<<diff;


    return 0;
}