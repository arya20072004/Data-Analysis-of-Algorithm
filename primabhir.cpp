#include <iostream>
using namespace std;

void prims(int cost[][100], int n, int start_v)
{
    int near[100];
    int t[100][2];
    int total = 0;

    near[start_v] = -1;

    for (int i = 0; i < n; i++)
    {
        if (i != start_v)
        {
            near[i] = start_v;
        }
    }

    int r = 0;
    while (r < n - 1)
    {
        int min = 999; // Minimum cost of the edge
        int u, v;

        // Find the edge with the minimum cost
        for (int i = 0; i < n; i++)
        {
            if (near[i] != -1 && cost[i][near[i]] < min)
            {
                v = near[i];
                u = i;
                min = cost[i][near[i]];
            }
        }

        // Add the edge to the minimum spanning tree
        t[r][0] = u;
        t[r][1] = v;
        r++;

        // Update the nearest vertex for the vertex u
        near[u] = -1;
        total = total + min;

        // Update the nearest vertex for all other vertices
        for (int i = 0; i < n; i++)
        {
            if (near[i] != -1 && cost[i][u] < cost[i][near[i]])
            {
                near[i] = u;
            }
        }
    }

    cout << "Minimum Spanning Tree Edges:\n";
    for (int i = 0; i < n - 1; i++)
    {
        cout << "(" << t[i][0] << ", " << t[i][1] << ") " << endl;
    }
    cout << "Minimum Cost of Spanning Tree: " << total << endl;
}

void displayMatrix(int cost[][100], int n)
{
    cout << "Adjacency Matrix:\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (cost[i][j] == 999)
                cout << "∞" << "\t"; // Display infinity symbol for no edge
            else
                cout << cost[i][j] << "\t";
        }
        cout << endl;
    }
}

int main()
{
    int n;
    cout << "Enter the number of vertices: ";
    cin >> n;

    int cost[100][100];
    cout << "\nEnter the cost matrix (Enter 999 to represent no edge):\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << "Enter cost of ( " << i << " , " << j << " ) : ";
            cin >> cost[i][j];
        }
    }
    displayMatrix(cost, n);
    int start_vertex;
    cout << "\nEnter the starting vertex: ";
    cin >> start_vertex;
    prims(cost, n, start_vertex);

    return 0;
}