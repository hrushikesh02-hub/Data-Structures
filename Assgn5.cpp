#include<iostream>
using namespace std;

class SSSP{
    int v;
    int e;
    int dis[10];
    bool visited[10];
    int parent[10];
    string names[10];
    int ad[10][10]={0};
public :
    void create();
    void display();
    void sssp();
    void sdisplay();
};

void SSSP :: create(){
    cout<<"Enter No. of Cities : ";
    cin>>v;
    cout<<"Enter Names : ";
    for(int i=0;i<v;i++){
        cin>>names[i];
    }
    for(int i=0;i<v;i++){
        for(int j=0;j<i;j++){
            if(i!=j){
                cout<<"Enter Distance "<<names[i]<<" to "<<names[j]<<" : ";
                cin>>e;
                ad[i][j]=e;
                ad[j][i]=e;
            }
        }
    }
}

// void SSSP :: display(){
//     cout<<"   ";
//     for(int i=0;i<v;i++){
//         cout<<names[i]<<" ";
//     }
//     cout<<endl;
//     for(int i=0;i<v;i++){
//         cout<<" "<<names[i]<<" ";
//         for(int j=0;j<v;j++){
//             cout<<ad[i][j]<<" ";
//         }
//         cout<<endl;
//     }
// }

void SSSP :: sssp(){
    for(int i=0;i<v;i++){
        dis[i]=999;
        parent[i]=-1;
        visited[i]=false;
    }
    dis[0]=0;
    for(int i=0;i<v;i++){
        int min=999;
        int u=-1;
        for(int j=0;j<v;j++){
            if(!visited[j] && dis[j]<min){
                min=dis[j];
                u=j;
            }
        }
        visited[u]=true;
        for(int k=0;k<v;k++){
            if(!visited[k] && ad[u][k]!=0 && dis[u]+ad[u][k]<dis[k]){
                dis[k] = dis[u]+ad[u][k];
                parent[k] = u;
            }
        }
    }
}

void SSSP :: sdisplay(){
    cout<<"Single Source Shortest Path are :"<<endl;
    for(int i=1;i<v;i++){
        cout<<names[0]<<" -> "<<names[i]<<" = "<<dis[i]<<endl;
    }
    cout<<"Paths are : "<<endl;
    for(int i=1;i<v;i++){
        if(names[0]==names[parent[i]]){
            cout<<names[parent[i]]<<" -> "<<names[i]<<endl;
        }else{
            cout<<names[0]<<" -> "<<names[parent[i]]<<" -> "<<names[i]<<endl;
        }
    }
}


int main(){
    SSSP s;
    s.create();
    // s.display();
    s.sssp();
    s.sdisplay();
}





