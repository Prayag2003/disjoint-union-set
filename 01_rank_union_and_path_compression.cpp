#include <bits/stdc++.h>
using namespace std;

class DSU
{
    vector<int> parent;
    vector<int> rank;

public:
    DSU(int n)
    {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++)
        {
            parent[i] = i;
        }
    }

    int find(int x)
    {
        if (x == parent[x])
        {
            return x;
        }
        return parent[x] = find(parent[x]);
    }

    void unionByRank(int x, int y)
    {
        int x_par = find(x);
        int y_par = find(y);

        if (x_par == y_par)
            return;

        if (rank[x_par] > rank[y_par])
        {
            parent[y_par] = x_par;
        }
        else if (rank[y_par] > rank[x_par])
        {
            parent[x_par] = y_par;
        }
        else
        {
            parent[y_par] = x_par;
            rank[x_par]++;
        }
    }

    bool connected(int x, int y)
    {
        return find(x) == find(y);
    }
};

int main()
{
    int n = 7;
    DSU dsu(n);

    dsu.unionByRank(0, 1);
    dsu.unionByRank(2, 3);
    dsu.unionByRank(4, 5);
    dsu.unionByRank(0, 2);
    dsu.unionByRank(0, 4);

    cout << dsu.connected(1, 5) << "\n";
    cout << dsu.connected(1, 6) << "\n";
}