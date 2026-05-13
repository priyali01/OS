//sum_avg
#include<iostream>
#include<pthread.h>
#include<chrono>

using namespace std;
using namespace chrono;

struct Data{
    int *a;
    long long sum=0;
    int s,e;
};

void* work(void* arg){

    Data* d=(Data*)arg;

    for(int i=d->s; i<d->e; i++){
        d->sum += d->a[i];
    }

    return NULL;
}

int main(){

    int n=10000000;
    int t=4;

    int *a = new int[n];

    for(int i=0; i<n; i++){
        a[i]=1;
    }

    pthread_t th[t];
    Data d[t];

    int part=n/t;

    auto st = high_resolution_clock::now();

    for(int i=0; i<t; i++){

        d[i].a=a;
        d[i].s=i*part;
        d[i].e=(i==t-1)?n:(i+1)*part;

        pthread_create(&th[i],NULL,work,&d[i]);
    }

    long long total=0;

    for(int i=0; i<t; i++){
        pthread_join(th[i],NULL);
        total += d[i].sum;
    }

    double avg=(double)total/n;

    auto en = high_resolution_clock::now();

    auto tm = duration_cast<milliseconds>(en-st);

    cout<<"Total = "<<total<<endl;
    cout<<"Average = "<<avg<<endl;
    cout<<"Time = "<<tm.count()<<" ms"<<endl;
}

//prime count 
#include<iostream>
#include<pthread.h>
#include<cmath>
#include<chrono>

using namespace std;
using namespace chrono;

struct Data{
    int s,e,cnt=0;
};

bool prime(int n){

    if(n<2) return false;

    for(int i=2; i<=sqrt(n); i++){
        if(n%i==0) return false;
    }

    return true;
}

void* work(void* arg){

    Data* d=(Data*)arg;

    for(int i=d->s; i<=d->e; i++){

        if(prime(i)){
            d->cnt++;
        }
    }

    return NULL;
}

int main(){

    int n=500000;
    int t=4;

    pthread_t th[t];
    Data d[t];

    int part=n/t;

    auto st = high_resolution_clock::now();

    for(int i=0; i<t; i++){

        d[i].s=i*part+1;
        d[i].e=(i==t-1)?n:(i+1)*part;

        pthread_create(&th[i],NULL,work,&d[i]);
    }

    int total=0;

    for(int i=0; i<t; i++){
        pthread_join(th[i],NULL);
        total += d[i].cnt;
    }

    auto en = high_resolution_clock::now();

    auto tm = duration_cast<milliseconds>(en-st);

    cout<<"Prime Count = "<<total<<endl;
    cout<<"Time = "<<tm.count()<<" ms"<<endl;
}

//atm
#include<iostream>
#include<pthread.h>
#include<chrono>

using namespace std;
using namespace chrono;

struct Data{
    int *bal;
    int s,e,amt;
};

void* work(void* arg){

    Data* d=(Data*)arg;

    for(int i=d->s; i<d->e; i++){

        if(d->bal[i] >= d->amt){
            d->bal[i] -= d->amt;
        }
    }

    return NULL;
}

int main(){

    int n=1000000;
    int t=4;

    int *bal = new int[n];

    for(int i=0; i<n; i++){
        bal[i]=10000;
    }

    pthread_t th[t];
    Data d[t];

    int part=n/t;

    auto st = high_resolution_clock::now();

    for(int i=0; i<t; i++){

        d[i].bal=bal;
        d[i].s=i*part;
        d[i].e=(i==t-1)?n:(i+1)*part;
        d[i].amt=100;

        pthread_create(&th[i],NULL,work,&d[i]);
    }

    for(int i=0; i<t; i++){
        pthread_join(th[i],NULL);
    }

    auto en = high_resolution_clock::now();

    auto tm = duration_cast<milliseconds>(en-st);

    cout<<"Done"<<endl;
    cout<<"Time = "<<tm.count()<<" ms"<<endl;
}

//upi transaction 
#include<iostream>
#include<pthread.h>
#include<atomic>
#include<chrono>

using namespace std;
using namespace chrono;

atomic<int> tx(0);

struct Data{
    int cnt;
};

void* work(void* arg){

    Data* d=(Data*)arg;

    for(int i=0; i<d->cnt; i++){
        tx++;
    }

    return NULL;
}

int main(){

    int total=1000000;
    int t=4;

    pthread_t th[t];
    Data d[t];

    int part=total/t;

    auto st = high_resolution_clock::now();

    for(int i=0; i<t; i++){

        d[i].cnt=part;

        pthread_create(&th[i],NULL,work,&d[i]);
    }

    for(int i=0; i<t; i++){
        pthread_join(th[i],NULL);
    }

    auto en = high_resolution_clock::now();

    auto tm = duration_cast<milliseconds>(en-st);

    cout<<"Transactions = "<<tx<<endl;
    cout<<"Time = "<<tm.count()<<" ms"<<endl;
}