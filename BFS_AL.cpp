#include<iostream>
using namespace std;

#define MAX 10

struct Node {
    int val;
    Node* next;
};

class Queue {
    int Q[MAX], front, rear;
public:
    Queue(){ front=rear=-1; }

    bool isEmpty(){ return front==-1; }

    void enqueue(int x){
        if(rear==MAX-1) return;
        if(front==-1) front=0;
        Q[++rear]=x;
    }

    int dequeue(){
        if(isEmpty()) return -1;
        int x=Q[front];
        if(front==rear) front=rear=-1;
        else front++;
        return x;
    }
};

class GraphBFS {
    Node* head[MAX];
    int visited[MAX];
    int n;
    string Landmark[MAX] = {"Admin","Canteen","Sports","Workshop","Library","Hostel","Gate","Parking","Lab","Auditorium"};

public:
    void initGraph(){
        for(int i=0;i<MAX;i++){
            head[i]=NULL;
            visited[i]=0;
        }
    }

    void createGraph(){
        int s,d,flag=1;
        cout<<"Enter number of nodes: ";
        cin>>n;

        while(flag){
            cout<<"Enter source (1 to "<<n<<"): ";
            cin>>s;
            cout<<"Enter destination (1 to "<<n<<"): ";
            cin>>d;

            Node* p = new Node;
            p->val = d;
            p->next = NULL;

            if(head[s]==NULL)
                head[s]=p;
            else{
                Node* cur=head[s];
                while(cur->next) cur=cur->next;
                cur->next=p;
            }

            cout<<"Add more edges? (1/0): ";
            cin>>flag;
        }
    }

    void displayList(){
        cout<<"\nAdjacency List:\n";
        for(int i=1;i<=n;i++){
            cout<<Landmark[i-1]<<" -> ";
            Node* cur=head[i];
            while(cur){
                cout<<Landmark[cur->val-1]<<" -> ";
                cur=cur->next;
            }
            cout<<"NULL\n";
        }
    }

    void BFS(int v){
        Queue q;
        q.enqueue(v);
        visited[v]=1;

        while(!q.isEmpty()){
            v=q.dequeue();
            cout<<Landmark[v-1]<<" -> ";

            Node* cur=head[v];
            while(cur){
                if(!visited[cur->val]){
                    q.enqueue(cur->val);
                    visited[cur->val]=1;
                }
                cur=cur->next;
            }
        }
    }

    void resetVisited(){
        for(int i=0;i<MAX;i++)
            visited[i]=0;
    }
};

int main(){
    GraphBFS g;
    int ch=0, start;

    while(ch!=5){
        cout<<"\n--- BFS (Adjacency List) ---";
        cout<<"\n1. Create Graph";
        cout<<"\n2. Display List";
        cout<<"\n3. BFS Traversal";
        cout<<"\n4. Reset Visited";
        cout<<"\n5. Exit";
        cout<<"\nEnter choice: ";
        cin>>ch;

        switch(ch){
            case 1: g.initGraph(); g.createGraph(); break;
            case 2: g.displayList(); break;
            case 3:
                cout<<"Enter starting vertex: ";
                cin>>start;
                g.resetVisited();
                cout<<"BFS: ";
                g.BFS(start);
                break;
            case 5: cout<<"Done\n"; break;
            default: cout<<"Invalid\n";
        }
    }
    return 0;
}