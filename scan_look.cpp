#include<iostream>
#include<algorithm>

using namespace std;

void scan(int q[], int n, int head){

    int left[n], right[n];
    int l=0, r=0;

    for(int i=0; i<n; i++){
        if(q[i]<head){
            left[l++]=q[i];
        }
        else{
            right[r++]=q[i];
        }
    }

    left[l++]=0;

    sort(left, left + l);
    sort(right, right + r);

    int seek=0, curr=head;

    cout << curr;

    for(int i=l-1; i>=0; i-- ){
        seek += abs(curr - left[i]);

        curr=left[i];
        
        cout << " -> " << curr;
    }

    for(int i=0; i<r; i++){
        seek += abs(curr - right[i]);

        curr=right[i];
        
        cout << " -> " << curr;
    }
    
    cout << "\nTotal Seek Time = " << seek << endl;
}

int main()
{
    int q[] = {55, 58, 39, 18, 90, 160, 150, 38, 184};
    int n = 9;
    int head = 100;

    scan(q, n, head);
   // look(q, n, head);

    return 0;
}



/*FOR LOOK


#include<iostream>
#include<algorithm>

using namespace std;

void look(int q[], int n, int head){

    int left[n], right[n];
    int l=0, r=0;

    // Separate requests
    for(int i=0; i<n; i++){

        if(q[i] < head){
            left[l++] = q[i];
        }
        else{
            right[r++] = q[i];
        }
    }

    // Sort both sides
    sort(left, left + l);
    sort(right, right + r);

    int seek = 0, curr = head;

    cout << curr;

    // Move left first
    for(int i=l-1; i>=0; i--){

        seek += abs(curr - left[i]);

        curr = left[i];

        cout << " -> " << curr;
    }

    // Then move right
    for(int i=0; i<r; i++){

        seek += abs(curr - right[i]);

        curr = right[i];

        cout << " -> " << curr;
    }

    cout << "\nTotal Seek Time = " << seek << endl;
}

int main()
{
    int q[] = {55, 58, 39, 18, 90, 160, 150, 38, 184};

    int n = 9;

    int head = 100;

    look(q, n, head);

    return 0;
}
*/