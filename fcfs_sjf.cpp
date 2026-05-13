#include<iostream>
#include<cmath>

using namespace std;

// FCFS
void fcfs(int q[], int n, int head)
{
    int seek = 0, curr = head;

    cout << "\nFCFS Seek Sequence:\n";
    cout << curr;

    for(int i=0; i<n; i++)
    {
        seek += abs(curr - q[i]);

        curr = q[i];

        cout << " -> " << curr;
    }

    cout << "\nTotal Seek Time = " << seek << endl;
}

// SSTF
void sstf(int q[], int n, int head)
{
    int visited[n] = {0};

    int seek = 0, curr = head;

    cout << "\nSSTF Seek Sequence:\n";
    cout << curr;

    for(int i=0; i<n; i++)
    {
        int mn = 9999;
        int idx = -1;

        // Find nearest request
        for(int j=0; j<n; j++)
        {
            if(!visited[j] && abs(curr - q[j]) < mn)
            {
                mn = abs(curr - q[j]);
                idx = j;
            }
        }

        // Add seek time
        seek += mn;

        // Move head
        curr = q[idx];

        // Mark visited
        visited[idx] = 1;

        cout << " -> " << curr;
    }

    cout << "\nTotal Seek Time = " << seek << endl;
}

int main()
{
    int q[] = {55, 58, 39, 18, 90, 160, 150, 38, 184};

    int n = 9;

    int head = 100;

    fcfs(q, n, head);

    sstf(q, n, head);

    return 0;
}