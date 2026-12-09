#include<vector>
using namespace std;

//time complexity = O(V+E)
//space complexity = O(V)

bool dfs(int node, int parent, vector<vector<int>>& adj, vector<int>& vis){
    vis[node] = 1;

    for(int neighbour : adj[node]){
        if(!vis[neighbour]){
            if(dfs(neighbour, node, adj, vis)) return true;
        }else{
            if(neighbour != parent) return true;
        }
    }

    return false;
}

bool hasCycle(int n, vector<vector<int>>& adj){
    vector<int> vis(n);

    for(int i = 0; i < n; i++){
        if(!vis[i]){
            if(dfs(i, -1, adj, vis)) return true;
        }
    }

    return false;
}

// All the important steps are correct:
// 1. Mark the current node as visited (vis[node] = 1).
// 2. Iterate through all neighbours of the current node.
// 3. If a neighbour is unvisited, recursively explore it while passing the current node as its parent.
// 4. If the recursive call detects a cycle, immediately return true.
// 5. If a neighbour is already visited and is not the parent, a cycle exists.
// 6. Handle disconnected components using the outer for loop.
// 7. If no cycle is found in any component, return false.