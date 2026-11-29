#include <bits/stdc++.h>
using namespace std;

class DSU
{
    vector<int> parent;

public:
    DSU(int n)
    {
        parent.resize(n);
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
        return find(parent[x]);
    }

    void unite(int x, int y)
    {
        int x_parent = find(x);
        int y_parent = find(y);

        if (x_parent != y_parent)
        {
            parent[y_parent] = x_parent;
        }
    }

    void printparent()
    {
        for (int i : parent)
        {
            cout << i << " ";
        }
        cout << "\n";
    }
};

int main()
{
    int n = 10;
    DSU dsu(n);

    dsu.unite(0, 1);
    dsu.unite(1, 2);
    dsu.unite(2, 3);
    dsu.unite(3, 4);

    dsu.unite(5, 6);

    dsu.printparent();
}