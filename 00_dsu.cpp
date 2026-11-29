#include <bits/stdc++.h>
using namespace std;

class DSU
{
    vector<int> parents;

public:
    DSU(int n)
    {
        parents.resize(n);
        for (int i = 0; i < n; i++)
        {
            parents[i] = i;
        }
    }

    int find(int x)
    {
        if (x == parents[x])
        {
            return x;
        }
        return find(parents[x]);
    }

    void unite(int x, int y)
    {
        int x_parent = find(x);
        int y_parent = find(y);

        if (x_parent != y_parent)
        {
            parents[y_parent] = x_parent;
        }
    }

    void printParents()
    {
        for (int i : parents)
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

    dsu.printParents();
}