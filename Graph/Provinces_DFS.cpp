#include<vector>
using namespace std;

//time complexity -> O(V²)
//space complexity -> O(V)

void dfs(int node, vector<vector<int>>& isConnected, vector<int>& vis){
    vis[node] = 1;

    for(int k = 0; k < isConnected.size(); k++){
        if(!vis[k] && isConnected[node][k]){
            dfs(k, isConnected, vis);
        }
    }
}

int provinces(vector<vector<int>>& isConnected){
    int n = isConnected.size();

    int components = 0;
    vector<int> vis(n);

    for(int i = 0; i < n; i++){
        if(!vis[i]){
            components++;
            dfs(i, isConnected, vis);
        }
    }

    return components;
}


// All the important steps are correct:
// 1. Get the number of vertices using isConnected.size().
// 2. Initialize a visited array of size n.
// 3. Iterate through every vertex using the outer for loop.
// 4. If a vertex is unvisited, increment the component count.
// 5. Start DFS from that vertex.
// 6. Mark the current vertex as visited.
// 7. Iterate through all vertices in the adjacency matrix to find its connected neighbours.
// 8. If a neighbour is unvisited and isConnected[node][k] == 1, recursively visit it.
// 9. After