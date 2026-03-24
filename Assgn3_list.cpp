#include <iostream>
using namespace std;

class AL
{
    int v, e;
    string city;
    int fuel;
    AL *next;

public:
    void createList();
    void addList();
    void displayList();

} *head[100];

void AL::createList()
{
    cout << "Enter No. of Cities: ";
    cin >> v;

    for (int i = 0; i < v; i++)
    {
        head[i] = new AL;
        cout << "Enter City Name: ";
        cin >> head[i]->city;
        head[i]->next = NULL;
    }
}

void AL::addList()
{
    cout << "Enter No.of Flights: ";
    cin >> e;

    string s, d;
    int f;

    for (int i = 0; i < e; i++)
    {
        cout << "Enter Source Destination: ";
        cin >> s >> d;

        cout << "Enter Fuel: ";
        cin >> f;

        for (int j = 0; j < v; j++)
        {
            if (s == head[j]->city)
            {
                AL *newNode = new AL;
                newNode->city = d;
                newNode->fuel = f;
                newNode->next = NULL;

                AL *temp = head[j];
                while (temp->next != NULL)
                    temp = temp->next;

                temp->next = newNode;
                break;
            }
        }
    }
}

void AL::displayList()
{
    cout << "\nAdjacency List:\n";

    for (int i = 0; i < v; i++)
    {
        AL *temp = head[i];
        cout << "\n"
             << temp->city;

        temp = temp->next;

        while (temp != NULL)
        {
            cout << " -> " << temp->city << "(" << temp->fuel << ")";
            temp = temp->next;
        }
    }
}

int main()
{
    AL a;
    a.createList();
    a.addList();
    a.displayList();
}