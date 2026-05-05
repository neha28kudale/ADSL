#include<iostream>
using namespace std;

#define MAX 10

class GraphDFS {
    int GAM[MAX][MAX];
    int visited[MAX];
    int n;
    string Landmark[MAX] = {"Admin","Canteen","Sports","Workshop","Library","Hostel","Gate","Parking","Lab","Auditorium"};

public:
    void initGraph() {
        for(int i=0;i<MAX;i++){
            visited[i]=0;
            for(int j=0;j<MAX;j++)
                GAM[i][j]=0;
        }
    }

    void createGraph() {
        int s,d,flag=1;
        cout<<"Enter number of nodes: ";
        cin>>n;
        while(flag){
            cout<<"Enter source (1 to "<<n<<"): ";
            cin>>s;
            cout<<"Enter destination (1 to "<<n<<"): ";
            cin>>d;

            GAM[s][d] = 1;

            cout<<"Add more edges? (1/0): ";
            cin>>flag;
        }
    }

    void displayMatrix() {
        cout<<"\nAdjacency Matrix:\n\t";
        for(int i=1;i<=n;i++)
            cout<<Landmark[i-1]<<"\t";

        for(int i=1;i<=n;i++){
            cout<<"\n"<<Landmark[i-1]<<"\t";
            for(int j=1;j<=n;j++)
                cout<<GAM[i][j]<<"\t";
        }
    }

    void DFS(int v) {
        visited[v]=1;
        cout<<Landmark[v-1]<<" -> ";

        for(int i=1;i<=n;i++){
            if(GAM[v][i]==1 && !visited[i]) 
                DFS(i);
        }
    }

    void resetVisited(){
        for(int i=0;i<MAX;i++)
            visited[i]=0;
    }
};

int main() {
    GraphDFS g;
    int ch=0, start;

    while(ch!=5){
        cout<<"\n\n--- DFS (Adjacency Matrix) ---";
        cout<<"\n1. Create Graph";
        cout<<"\n2. Display Matrix";
        cout<<"\n3. DFS Traversal";
        cout<<"\n4. Reset Visited";
        cout<<"\n5. Exit";
        cout<<"\nEnter choice: ";
        cin>>ch;

        switch(ch){
            case 1: g.initGraph(); g.createGraph(); break;
            case 2: g.displayMatrix(); break;
            case 3:
                cout<<"Enter starting vertex: ";
                cin>>start;
                g.resetVisited();
                cout<<"DFS: ";
                g.DFS(start);
                break;
            case 5: cout<<"Done\n"; break;
            default: cout<<"Invalid\n";
        }
    }
    return 0;
}