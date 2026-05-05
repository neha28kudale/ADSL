/*Use the map of the area around the college as the graph.
Identify the prominent land marks as nodes.
Represent a given graph using adjacency matrix/list 
to perform DFS 
and using adjacency list to perform BFS.
INPUT: Graph G
OUTPUT:DFS / BFS travesals
*/
#include<iostream>
#include<limits>
using namespace std;

#define MAX 20

typedef struct Node{
    int val;
    struct Node *next;
}NODE;

class Queue{
    int Q[MAX];
    int front,rear;
public:
    Queue(){ front=rear=-1; }

    bool isEmpty(){ return front==-1; }
    bool isFull(){ return rear==MAX-1; }

    void enqueue(int val){
        if(!isFull()){
            if(rear==-1){
                front=rear=0;
                Q[rear]=val;
            }else
                Q[++rear]=val;
        }
    }

    int dequeue(){
        if(!isEmpty()){
            int val=Q[front];
            if(front==rear)
                front=rear=-1;
            else
                front++;
            return val;
        }
        return -1;
    }
};

class GraphLandmarks{
    int GAM[10][10];
    int n;
    int VISITED[10];
    NODE HeaderGAL[10];
    string Landmark[10]={"Admin","Canteen","Sports","Workshop"};

public:
    GraphLandmarks(){
        initGraph();
    }
    void initGraph(){
        for(int i=0;i<10;i++)
            for(int j=0;j<10;j++)
                GAM[i][j]=0;
        for(int i=1;i<10;i++){
            VISITED[i]=0;
            HeaderGAL[i].val=i;
            HeaderGAL[i].next=NULL;
        }
    }

    void createGraph(){
        int s,d,flag=1;
        NODE *p,*cur;
        cout<<"\nEnter number of nodes:: ";
        cin>>n;
        while(flag){
            cout<<"\nEnter source:: ";
            cin>>s;
            cout<<"Enter destination:: ";
            cin>>d;
            GAM[s][d]=1;
            p=new NODE;
            p->val=d;
            p->next=NULL;
            if(HeaderGAL[s].next==NULL)
                HeaderGAL[s].next=p;
            else{
                cur=HeaderGAL[s].next;
                while(cur->next)
                    cur=cur->next;
                cur->next=p;
            }
            cout<<"\nAdd more edges? (1/0):: ";
            cin>>flag;
        }
    }

    void displayGAM(){
        cout<<"\n\nAdjacency Matrix:\n\t";
        for(int i=1;i<=n;i++)
            cout<<Landmark[i-1]<<"\t";

        for(int i=1;i<=n;i++){
            cout<<"\n"<<Landmark[i-1]<<"\t";
            for(int j=1;j<=n;j++)
                cout<<GAM[i][j]<<"\t";
        }
    }

    void displayGAL(){
        NODE *cur;
        cout<<"\n\nAdjacency List:\n";

        for(int i=1;i<=n;i++){
            cout<<"\n"<<Landmark[i-1]<<" -> ";
            cur=HeaderGAL[i].next;
            while(cur){
                cout<<Landmark[cur->val-1]<<" -> ";
                cur=cur->next;
            }
            cout<<"NULL";
        }
    }

    void initVisited(){
        for(int i=1;i<10;i++)
            VISITED[i]=0;
    }

    void DFS(int v){
        VISITED[v]=1;
        cout<<Landmark[v-1]<<" -> ";

        for(int i=1;i<=n;i++){
            if(GAM[v][i]==1 && VISITED[i]==0)
                DFS(i);
        }
    }

    void BFS(int v){
        Queue q;
        NODE *cur;

        q.enqueue(v);
        VISITED[v]=1;

        while(!q.isEmpty()){
            v=q.dequeue();
            cout<<Landmark[v-1]<<" -> ";

            cur=HeaderGAL[v].next;
            while(cur){
                if(!VISITED[cur->val]){
                    q.enqueue(cur->val);
                    VISITED[cur->val]=1;
                }
                cur=cur->next;
            }
        }
    }
};

int main(){
    GraphLandmarks G;
    int choice=0,s;

    while(choice!=6){
        cout<<"\n--------Graph Operations--------";
        cout<<"\n1. Create Graph";
        cout<<"\n2. Display Adjacency Matrix";
        cout<<"\n3. Display Adjacency List";
        cout<<"\n4. DFS Traversal";
        cout<<"\n5. BFS Traversal";
        cout<<"\n6. Exit";
        cout<<"\nEnter your choice:: ";
        cin>>choice;

        switch(choice){
            case 1:
                G.initGraph();
                G.createGraph();
                break;

            case 2:
                G.displayGAM();
                break;

            case 3:
                G.displayGAL();
                break;

            case 4:
                cout<<"\nEnter starting vertex:: ";
                cin>>s;
                G.initVisited();
                cout<<"\nDFS Traversal:: ";
                G.DFS(s);
                break;

            case 5:
                cout<<"\nEnter starting vertex:: ";
                cin>>s;
                G.initVisited();
                cout<<"\nBFS Traversal:: ";
                G.BFS(s);
                break;

            case 6:
                cout<<"\nThank You for using Application!";
                break;

            default:
                cout<<"\nInvalid Choice!";
        }
    }
    return 0;
}