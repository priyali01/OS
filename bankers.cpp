#include<iostream>
using namespace std;

void safeState(int max[], int alloc[], int need[], int n, int avail){

    int finish[10] = {0};
    int safe[10], k = 0;

    while(k < n){

        for(int i=0; i<n; i++){

            if(!finish[i] && need[i] <= avail){

                avail += alloc[i];
                safe[k++] = i;
                finish[i] = 1;
            }
        }
    }

    cout<<"Safe Sequence: ";

    for(int i=0; i<n; i++){
        cout<<"C"<<safe[i]<<" ";
    }
}

int main(){

    int n = 4;

    int max[4] = {40,30,50,20};
    int alloc[4] = {10,15,20,5};
    int need[4];

    int total = 100;

    for(int i=0; i<n; i++){
        need[i] = max[i] - alloc[i];
    }

    int sum = 0;

    for(int i=0; i<n; i++){
        sum += alloc[i];
    }

    int avail = total - sum;

    safeState(max, alloc, need, n, avail);

    int req = 10, c = 2;

    if(req <= need[c] && req <= avail){

        avail -= req;
        alloc[c] += req;
        need[c] -= req;

        cout<<"\nRequest Granted\n";

        safeState(max, alloc, need, n, avail);
    }

    else{
        cout<<"\nRequest Denied";
    }

    return 0;
}