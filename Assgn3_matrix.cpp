#include <iostream>
using namespace std;

class AM{
    string city[10];
    int v,e;
    int time;
    int Ad[10][10];
    public:
    void create();
    void display();
};

void AM::create(){
    cout<<"How many cities are there: "<<endl;
    cin>>v;
    cout<<"Enter the names of the cities: "<<endl;
    for (int i = 0; i < v; i++)
    {
       cin>>city[i];
    }
    for (int i = 0; i < v; i++)
    {
        for (int j = 0; j < v; j++)
        {   if(i!=j){
             cout<<"Enter the time From "<<city[i]<<" to "<<city[j]<<": ";
             cin>>time;
             Ad[i][j]=time;
        }
        else Ad[i][j]=0;
    }
    }
    
    
}
void AM::display(){
    cout<<" ";
    for (int i = 0; i < v; i++)
    {
        cout<<"  "<<city[i];
    }
 
    for (int i = 0; i < v; i++)
    {
        cout<<endl<<city[i];
        for (int j = 0; j < v; j++)
        { 
            cout<<"  "<<Ad[i][j];
    }
    }
}

int main(){
    AM a;
    a.create();
    a.display();
    return 0;
}