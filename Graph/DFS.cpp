#include<vector>
using namespace std;

//time complexity = O(V+E)
//space complexity = O(V)

void dfs(int node, vector<vector<int>>& adj, vector<int>& vis, vector<int>& ans){
    vis[node] = 1;
    ans.push_back(node);

    for(int neighbour : adj[node]){
        if(!vis[neighbour]){
            dfs(neighbour, adj, vis, ans);
        }
    }
}

vector<int> traversal(int n, vector<vector<int>>& adj){
    vector<int> vis(n);
    vector<int> ans;

    for(int i = 0; i < n; i++){
        if(!vis[i]){
            dfs(i, adj, vis, ans);
        }
    }

    return ans;
}

// All the important steps are correct:
// 1. Mark the current node as visited (vis[node] = 1).
// 2. Add the current node to the answer array (ans.push_back(node)).
// 3. Iterate through all the neighbours of the current node.
// 4. Recursively visit only unvisited neighbours.
// 5. Handle disconnected components using the outer for loop.
// 6. Return the final traversal order.