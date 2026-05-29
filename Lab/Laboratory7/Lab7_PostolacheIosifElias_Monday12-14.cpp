#include <stdio.h>
#include <iostream>
#include <queue>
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
                delete A[i];
                delete edgeInfo[i];
            }
            delete[] A;
            delete[] edgeInfo;
            delete[] nodeInfo;
        }
};
Graph<int, int> g(8);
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

void findfriends(int sn, int md){

    int dist[g.N];
    for(int i=0; i<g.N; i++){
        dist[i]=-1;
    }
    std::queue<int> q;
    dist[sn]=0;
    q.push(sn);
    while(!q.empty()){
        int u=q.front();
        q.pop();
    for(int v=0;v<g.N; v++ ){
      if(g.A[u][v]== 1 && dist[v]==-1){
        dist[v]=dist[u]+1;
        if(dist[v]<=md){
            cout<<v<<" "<<dist[v]<<endl;
            q.push(v);
        }
        }
       
    }
}
}

bool isBipartite() {
    int c[10];
    for (int i = 0; i < 10; i++) c[i] = -1;
    for (int sn = 1; sn <= 9; sn++) {
        if (c[sn] == -1) {
            std::queue<int> q;
            c[sn] = 0; 
            q.push(sn);

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                for (int v = 1; v <= 9; v++) {
                    if (g.A[u][v] == 1) {
                        if (c[v] == -1) {
                            c[v] = 1 - c[u];
                            q.push(v);
                        }
                        else if (c[v] == c[u]) {
                            return false;
                        }
                    }
                }
            }
        }
    }

    cout << "The graph is bipartite!" << endl;
    
    cout << "set A: ";
    for (int i = 1; i <= 9; i++) {
        if (c[i] == 0) cout << i << " ";
    }
     cout<<endl;
    cout << "set B: ";
    for (int i = 1; i <= 9; i++) {
        if (c[i] == 1) cout << i << " ";
    }
    cout << endl;

    return true;
}

int main() {
    int i;
    g.addEdge(1, 3);    g.addEdge(7, 4);
    g.addEdge(3, 7);    g.addEdge(5, 6);
    g.addEdge(7, 5);
    g.addEdge(6,4);
    g.addEdge(4,0);
    g.addEdge(4,2);

    visited = new char[g.N];
    for (i = 0; i < g.N; i++)
        visited[i] = 0;
    printf("DFS:\n");
    dfs(4);

    for (i = 0; i < g.N; i++)
        visited[i] = 0;
   printf("BFS:\n");
    bfs(4);


    bool isHamiltonian = true;
    for(int i = 0; i < g.N; i++){
        int degree = 0;
        for(int j = 0; j < g.N; j++)
            degree += g.A[i][j];
        if(degree < g.N/2){
            isHamiltonian = false;
            break;
        }
    }
    if(isHamiltonian == true)
        cout<<"The graph is Hamiltonian";
    else cout<<"The graph is not Hamiltonian"<<endl;
   
    int sp, md;
    cout<<"enter the starting person ";
    cin>>sp;
    cout<<"enter the maximum degree of friendships: ";
    cin>>md;
    findfriends(sp,md);

    if (isBipartite()) {
        cout << " Graful G1 este bipartit!" << endl;
    } else {
        cout << "Rezultat: Graful G1 NU este bipartit!" << endl;
    }
   
    return 0;


}

