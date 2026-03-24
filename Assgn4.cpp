#include <iostream>
using namespace std;

class AM
{
    string city[10];
    int v, e;
    int time;
    int Ad[10][10];
    int parent[10];
    int key[10];
    bool visited[10];

public:
    void create();
    void display();
    void mst();
    void mstdisplay();
};

void AM::create()
{
    cout << "How many cities are there: " << endl;
    cin >> v;
    cout << "Enter the names of the cities: " << endl;
    for (int i = 0; i < v; i++)
    {
        cin >> city[i];
    }
    for (int i = 0; i < v; i++)
    {
        for (int j = 0; j < v; j++)
        {
            if (i != j)
            {
                cout << "Enter the time From " << city[i] << " to " << city[j] << ": ";
                cin >> time;
                Ad[i][j] = time;
            }
            else
                Ad[i][j] = 0;
        }
    }
}
void AM::display()
{
    cout << " ";
    for (int i = 0; i < v; i++)
    {
        cout << "  " << city[i];
    }

    for (int i = 0; i < v; i++)
    {
        cout << endl
             << city[i];
        for (int j = 0; j < v; j++)
        {
            cout << "  " << Ad[i][j];
        }
    }
}

void AM ::mst()
{
    for (int i = 0; i < v; i++)
    {
        key[i] = 999;
        visited[i] = false;
    }
    key[0] = 0;
    parent[0] = -1;

    for (int c = 0; c < v - 1; c++)
    {
        int min = 999;
        int u;
        for (int i = 0; i < v; i++)
        {
            if (!visited[i] && key[i] < min)
            {
                min = key[i];
                u = i;
            }
        }
        visited[u] = true;
        for (int j = 0; j < v; j++)
        {
            if (!visited[j] && Ad[u][j] != 0 && Ad[u][j] < key[j])
            {
                key[j] = Ad[u][j];
                parent[j] = u;
            }
        }
    }
}

void AM ::mstdisplay()
{
    int sum = 0;

    for (int i = 1; i < v; i++)
    {
        sum += key[i];
    }
    cout << "\nMinimum Spanning Tree Weight : " << sum << endl;
    for (int i = 1; i < v; i++)
    {
        cout << city[parent[i]] << " -> " << city[i]<< "  Weight: " << key[i] << endl;
    }
}
int main()
{
    AM a;
    a.create();
    a.display();
    a.mst();
    a.mstdisplay();
    return 0;
}