#include<vector>
using namespace std;

//time complexity = O(V+E)
//space complexity = O(V)

bool dfs(int node, vector<vector<int>>& adj, vector<int>& vis, vector<int>& path){
    vis[node] = 1;
    path[node] = 1;

    for(int neighbour : adj[node]){
        if(!vis[neighbour]){
            if(dfs(neighbour, adj, vis, path)) return true;
        }
        else if(path[neighbour]){
            return true;
        }
    }

    path[node] = 0;
    return false;
}

bool hasCycle(int n, vector<vector<int>>& adj){
    vector<int> vis(n);
    vector<int> path(n);

    for(int i = 0; i < n; i++){
        if(!vis[i]){
            if(dfs(i, adj, vis, path)) return true;
        }
    }

    return false;
}

// All the important steps are correct:
// 1. Mark the current node as visited (vis[node] = 1).
// 2. Mark the current node as part of the active recursion path (path[node] = 1).
// 3. Iterate through all neighbours of the current node.
// 4. If a neighbour is unvisited, recursively explore it.
// 5. If the recursive call detects a cycle, immediately return true.
// 6. If a neighbour is already visited and is also present in the current recursion path (path[neighbour] == 1), a cycle exists.
// 7. Once all neighbours are processed, remove the current node from the recursion path (path[node] = 0).
// 8. Handle disconnected components using the outer for loop.
// 9. If no cycle is found, return false.