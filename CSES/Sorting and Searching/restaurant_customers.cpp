#include<bits/stdc++.h>
using namespace std;
int main(){

    int n, val;
    cin >> n;
    multimap<int,char> customers;
    for(int i=0; i<n;i++){
        cin>>val;
        customers.insert({val, 'A'});
        cin >> val;
        customers.insert({val, 'L'});
    }

    int num_customers = 0, max_cust = 0;
    for(auto ele: customers){
        if(ele.second == 'A'){
            num_customers++;
        }
        else{
            num_customers--;
        }
        if(max_cust < num_customers){
            max_cust = num_customers;
        }
    }

    cout << max_cust;

    return 0;
}