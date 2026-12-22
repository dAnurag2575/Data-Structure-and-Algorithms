#include<vector>
using namespace std;

vector<int> parent, sz;

int findUlPar(int u){
    if(parent[u] == u) return u;

    return parent[u] = findUlPar(parent[u]);
}

void unionBySize(int u, int v){
    int ulp_u = findUlPar(u);
    int ulp_v = findUlPar(v);

    if(ulp_u == ulp_v) return;

    if(sz[ulp_u] < sz[ulp_v]){
        parent[ulp_u] = ulp_v;
        sz[ulp_v] += sz[ulp_u];
    }
    else{
        parent[ulp_v] = ulp_u;
        sz[ulp_u] += sz[ulp_v];
    }
}

bool hasCycle(int V, vector<vector<int>>& edges){
    parent.resize(V);
    sz.resize(V, 1);

    for(int i = 0; i < V; i++){
        parent[i] = i;
    }

    for(auto& edge : edges){
        int u = edge[0];
        int v = edge[1];

        int ulp_u = findUlPar(u);
        int ulp_v = findUlPar(v);

        
        //both vertices already belong to the same component
        if(ulp_u == ulp_v) return true;

        //merge their component
        unionBySize(u, v);
    }

    return false;
}

// Your implementation is correct for detecting cycles in an undirected graph using DSU.
// 1. Path Compression: Correct. You recursively find the ultimate parent and update the parent of each visited node to the ultimate parent.
// 2. Union by Size: Correct. You attach the smaller component to the larger component and update the size of the new component.
// 3. Initialization: Correct. You initialize the parent array using parent.resize(V) and initialize the size array using sz.resize(V, 1). One improvement: use sz.assign(V, 1) to ensure all sizes are reset to 1, even if the function is called multiple times.
// 4. Parent Initialization: Correct. Every vertex initially belongs to its own component, as indicated by parent[i] = i.
// 5. Finding Ultimate Parents: Correct. You find the ultimate parents of both endpoints of every edge before checking for a cycle.
// 6. Cycle Detection: Correct. Your condition if(ulp_u == ulp_v) return true; checks whether both vertices already belong to the same connected component. If they do, adding an edge between them creates a cycle.
// 7. Union Operation: Correct. When both vertices belong to different components, you merge them using union by size.
// 8. Final Return: Correct. If no cycle is detected after processing all edges, you return false.

// Time Complexity:
// - DSU initialization: O(V)
// - Processing all edges: O(E × α(V))
// - Overall: O(V + E × α(V))
// Space Complexity: O(V) for the parent and size arrays.