#include<iostream>
using namespace std;

void safeState(int alloc[][3], int need[][3], int n, int avail[]){

    int finish[10] = {0};
    int safe[10], k = 0;

    while(k < n){

        for(int i=0; i<n; i++){

            if(!finish[i] &&
               need[i][0] <= avail[0] &&
               need[i][1] <= avail[1] &&
               need[i][2] <= avail[2]){

                avail[0] += alloc[i][0];
                avail[1] += alloc[i][1];
                avail[2] += alloc[i][2];

                safe[k++] = i;
                finish[i] = 1;
            }
        }
    }

    cout<<"Safe Sequence: ";

    for(int i=0; i<n; i++){
        cout<<"P"<<safe[i]<<" ";
    }
}

int main(){

    int n = 4;

    int max[4][3] = {
        {6,5,7},
        {4,2,3},
        {7,5,6},
        {3,3,3}
    };

    int alloc[4][3] = {
        {2,1,1},
        {1,1,1},
        {3,2,2},
        {1,1,2}
    };

    int need[4][3];

    int total[3] = {10,20,30};

    for(int i=0; i<n; i++){

        for(int j=0; j<3; j++){

            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    int sum[3] = {0};

    for(int i=0; i<n; i++){

        for(int j=0; j<3; j++){

            sum[j] += alloc[i][j];
        }
    }

    int avail[3];

    for(int i=0; i<3; i++){

        avail[i] = total[i] - sum[i];
    }

    safeState(alloc, need, n, avail);

    int req[3] = {1,0,1};
    int p = 1;

    if(req[0] <= need[p][0] && req[0] <= avail[0] &&
       req[1] <= need[p][1] && req[1] <= avail[1] &&
       req[2] <= need[p][2] && req[2] <= avail[2]){

        for(int i=0; i<3; i++){

            avail[i] -= req[i];
            alloc[p][i] += req[i];
            need[p][i] -= req[i];
        }

        cout<<"\nRequest Granted\n";

        safeState(alloc, need, n, avail);
    }

    else{

        cout<<"\nRequest Denied";
    }

    return 0;
}