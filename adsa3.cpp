#include<iostream>
#include<queue>
#include<vector>
#include<stack>

using namespace std;
struct Node
{
int data;
Node *next;
};

class graph
{
private:
    int g[10][10];
    int n;
    Node *adj[10];

    string landmark[10]={
        "Admin","Gate","Lab","Canteen","Library","Hall","Ground","Sports","Parking","Mess"
    };
public:
    graph(){
        for(int i=0;i<10;i++)
        {
            adj[i]=NULL;
            for(int j=0;j<10;j++)
            {
                g[i][j]=0;
            }
        }
    }

    void initGraph()
    {
        for(int i=0;i<10;i++)
        {
            adj[i]=NULL;
            for(int j=0;j<10;j++)
            {
                g[i][j]=0;
            }
        }
    }

    void createGraph()
    {
        bool flag=true;
        int s,d;
        cout<<"\nEnter Number Of Nodes: ";
        cin>>n;

        while(flag){
            cout<<"Enter Source: ";
            cin>>s;

            cout<<"Enter Destination: ";
            cin>>d;

            g[s][d]=1;
            Node *temp=new Node;
            temp->data=d;
            temp->next=adj[s];
            adj[s]=temp;

            cout<<"\nDo you Want to Add more edges (1=yes/ 0=No): ";
            cin>>flag;
        }
    }

    void displayMatrix()
    {
        cout<<"\nAdjacency Matrix:\n\t";
        for(int i=1;i<=n;i++)
        {
            cout<<landmark[i-1]<<"\t";
        }

        for(int i=1;i<=n;i++)
        {
            cout<<"\n"<<landmark[i-1]<<"\t";
            for(int j=1;j<=n;j++)
            {
                cout<<g[i][j]<<"\t";
            }
        }
    }

    void displayList()
    {
      cout<<"\nAdjacency List:\n";
      for(int i=1;i<=n;i++)
      {
        cout<<landmark[i-1]<<"->";
        Node *curr=adj[i];

        while(curr!=NULL)
        {
            cout<<landmark[curr->data-1]<<" ";
            curr=curr->next;

        }
        cout<<endl;
      }

    }

    void bfs(int start)
    {
        vector<bool>visited(n+1,false);
        queue<int>q;

        q.push(start);
        visited[start]=true;

        cout<<"\nBFS Traversal:\n";

        while(!q.empty())
        {
            int node=q.front();
            q.pop();

            cout<<landmark[node-1]<<" -> ";

            Node *curr=adj[node];

            while(curr!=NULL)
            {
                if(!visited[curr->data])
                {
                    q.push(curr->data);
                    visited[curr->data]=true;
                }
                curr=curr->next;
            }
        }

    }

    void dfs(int start)
{
    cout << "\n";

    vector<bool> visited(n + 1, false);
    stack<int> st;

    st.push(start); // starting node

    while(!st.empty())
    {
        int node = st.top();
        st.pop();

        if(!visited[node])
        {
            visited[node] = true;
            cout << landmark[node-1] << " ";

            Node* curr = adj[node];

            while(curr != NULL)
            {
                if(!visited[curr->data])
                {
                    st.push(curr->data);
                }
                curr = curr->next;
            }
        }
    }
}

};



int main()
{
    graph g1;
    int choice=0, start;

    while(choice!=6)
    {
        cout<<"\n****GRAPH (COLLEGE MAP)****";
        cout<<"\n1. Create Graph";
        cout<<"\n2. Display Adjacency Matrix";
        cout<<"\n3. Display Adjacency List";
        cout<<"\n4. BFS Traversal";
        cout<<"\n5. DFS Traversal";
        cout<<"\n6. Exit";
        cout<<"\nEnter choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1:
                g1.initGraph();
                g1.createGraph();
                break;

            case 2:
                g1.displayMatrix();
                break;

            case 3:
                g1.displayList();
                break;

            case 4:
                cout<<"Enter starting landmark number: ";
                cin>>start;
                g1.bfs(start);
                break;

            case 5:
                cout<<"Enter starting landmark number: ";
                cin>>start;
                g1.dfs(start);
                break;
        }
    }

    return 0;
}