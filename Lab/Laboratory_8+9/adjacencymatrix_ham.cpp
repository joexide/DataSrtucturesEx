#include <stdio.h>
#include <iostream>
#include <queue>
#include <stack>
using namespace std;
// http://www.cplusplus.com/reference/queue/queue/

template<typename TnodeInfo, typename TedgeInfo>
class Graph {
    public:
        int N;
        char **A;
        TnodeInfo *nodeInfo;
        TedgeInfo **edgeInfo;

        Graph(int numNodes) {
            int i, j;

            N = numNodes;

            // allocate the adjacency matrix
            A = new char*[N]; // array for pointers
            for (i = 0; i < N; i++)
                A[i] = new char[N]; // array for each line
			for (i = 0; i < N; i++)
                for (j = 0; j < N; j++) A[i][j] = 0;

            // allocate the array with node information
            nodeInfo = new TnodeInfo[N];

            // allocate the matrix of edge information
            edgeInfo = new TedgeInfo*[N];
            for (i = 0; i < N; i++)
                edgeInfo[i] = new TedgeInfo[N];
        }

        void setNodeInfo(int i, TnodeInfo info) {
            nodeInfo[i] = info;
        }

        TnodeInfo getNodeInfo(int i) {
            return nodeInfo[i];
        }

        void addEdge(int i, int j) {
            A[i][j] = A[j][i] = 1;
        }
        void removeEdge(int i, int j) {
            A[i][j] = A[j][i] = 0; }

        void setEdgeInfo(int i, int j, TedgeInfo info) {
            edgeInfo[i][j] = edgeInfo[j][i] = info; }

        TedgeInfo getEdgeInfo(int i, int j) {
            return edgeInfo[i][j]; }

        ~Graph() {
            int i;
            for (i = 0; i < N; i++) {
                delete[] A[i];
                delete[] edgeInfo[i];
            }
            delete[] A;
            delete[] edgeInfo;
            delete[] nodeInfo;
        }
};
Graph<int, int> g(5);
char* visited;

void dfs(int x) {
    int y;
    printf("%d\n", x);
    visited[x] = 1;

    for (y = 0; y < g.N; y++)
        if (g.A[x][y] && !visited[y])
            dfs(y);
}
void bfs(int S) {
    std::queue<int> Q;
    int x, y;

    Q.push(S);
    visited[S] = 1;

    while (!Q.empty()) {
        x = Q.front();
		Q.pop();
        printf("%d\n", x);
        for (y = 0; y < g.N; y++)
            if (g.A[x][y] && !visited[y]) {
                visited[y] = 1;
               Q.push(y);
            }
    }
}

//ex3

void findEulerPath(int n){
    int a[100];
    int ii=0;

    stack<int> St;
    St.push(n);

    while(!St.empty()){
        int V=St.top();
    

    int d=0;
    int q=-1;
    for(int i=0; i<g.N;i++){
        if(g.A[V][i]){
            d++;
            q=i;
            break;
        }
    }

    if(d==0){
       a[ii++]=V;
       St.pop();
    } else{
        g.removeEdge(V, q);
        St.push(q);
    }
 } 

 cout<<"Euler Path nodes: ";
 for(int i=0; i<ii; i++){
    cout<<a[i];
    if(i<ii-1){
        cout<<" - ";
    }

 }
 cout<<endl;
}
int main() {
    

    int i;
    g.addEdge(0, 1);    
    g.addEdge(2, 4);
    g.addEdge(1, 2);    
    g.addEdge(3, 4);
    g.addEdge(1, 3);

    visited = new char[g.N];
    for (i = 0; i < g.N; i++)
        visited[i] = 0;
    int nc=0;
    cout<<"EX1"<<endl<<endl;
    for(int i=0; i<g.N; i++){
        if(!visited[i]){
            nc++;
            cout<<"The component: "<<nc;
            dfs(i);
            cout<<endl;
        }
    }
 
    cout<<"Total number of the connex components of their number is: "<<nc<<endl<<endl;


    printf("DFS:\n");
    

    for (i = 0; i < g.N; i++)
        visited[i] = 0;
   printf("BFS:\n");
    bfs(3);
    
    cout<<endl;
    cout<<"EX 2"<<endl<<endl;

    bool isHamiltonian = true;
    for(int i = 0; i < g.N; i++){
        int degree = 0;
        for(int j = 0; j < g.N; j++)
            degree += g.A[i][j];

        if(degree < g.N/2.0){
            isHamiltonian = false;
            break;
        }
    }
    if(isHamiltonian == true)
        cout<<"The graph is Hamiltonian";
    else cout<<"The graph is not Hamiltonian";
   
   cout<<endl<<endl;
   cout<<"Ex3"<<endl<<endl;
 

   for(int i=0; i<g.N; i++)
        for(int j=0; j<g.N; j++) g.A[i][j] = 0;

    g.addEdge(0, 1); 
    g.addEdge(0, 2); 
    g.addEdge(0, 4);
    g.addEdge(1, 2); 
    g.addEdge(1, 4);
    g.addEdge(2, 3); 
    g.addEdge(2, 4);
    g.addEdge(3, 4);

    
    findEulerPath(0); 

    cout<<endl;

    return 0;
}





