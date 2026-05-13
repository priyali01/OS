#include<iostream>
#include<algorithm>

using namespace std;

// CSCAN
void cscan(int q[], int n, int head)
{
    int left[n], right[n];
    int l = 0, r = 0;

    // Separate requests
    for(int i=0; i<n; i++)
    {
        if(q[i] < head)
            left[l++] = q[i];
        else
            right[r++] = q[i];
    }

    // Add disk ends
    left[l++] = 0;
    right[r++] = 4999;

    // Sort arrays
    sort(left, left + l);
    sort(right, right + r);

    int seek = 0, curr = head;

    cout << "\nCSCAN Seek Sequence:\n";
    cout << curr;

    // Move towards higher cylinders first
    for(int i=0; i<r; i++)
    {
        seek += abs(curr - right[i]);

        curr = right[i];

        cout << " -> " << curr;
    }

    // Jump to beginning
    for(int i=0; i<l; i++)
    {
        seek += abs(curr - left[i]);

        curr = left[i];

        cout << " -> " << curr;
    }

    cout << "\nTotal Seek Time = " << seek << endl;
}

// CLOOK
void clook(int q[], int n, int head)
{
    int left[n], right[n];
    int l = 0, r = 0;

    // Separate requests
    for(int i=0; i<n; i++)
    {
        if(q[i] < head)
            left[l++] = q[i];
        else
            right[r++] = q[i];
    }

    // Sort arrays
    sort(left, left + l);
    sort(right, right + r);

    int seek = 0, curr = head;

    cout << "\nCLOOK Seek Sequence:\n";
    cout << curr;

    // Move right first
    for(int i=0; i<r; i++)
    {
        seek += abs(curr - right[i]);

        curr = right[i];

        cout << " -> " << curr;
    }

    // Circular jump to left requests
    for(int i=0; i<l; i++)
    {
        seek += abs(curr - left[i]);

        curr = left[i];

        cout << " -> " << curr;
    }

    cout << "\nTotal Seek Time = " << seek << endl;
}

int main()
{
    int q[] = {86, 1470, 913, 1774, 948, 1509, 1022, 1750, 130};

    int n = 9;

    int head = 143;

    cscan(q, n, head);

    clook(q, n, head);

    return 0;
}