#include<bits/stdc++.h>
using namespace std;
int main(){
    vector<int> freq(26);
    string s;
    cin>>s;
    for (char c: s){
        freq[c-'A'] += 1;
    }
    int n = s.length();
    int k=-1;
    int max_freq = -1;
    bool tried = false;
    string result;

    for(int i=0; i < n ;i++){
        bool tried = false;
        for(int j=0;j<26;j++){
           if(freq[j]!=0 && j!=k){
                freq[j]-=1;
                max_freq = -1;
                for(int l=0;l<26;l++){
                    if(freq[l] > max_freq){
                        max_freq = freq[l];
                    }
                }
                if(max_freq > (n-i)/2){
                    freq[j] ++;
                    continue;
                }
                result += j + 'A';
                k=j;
                tried = true;
                break;
            }
        }
        if(!tried){
            cout<<"-1";
            exit(0);    
        }
    }
    cout<<result;

    return 0;
}