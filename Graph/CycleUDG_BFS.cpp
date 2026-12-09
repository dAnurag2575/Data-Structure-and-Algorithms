#include<vector>
#include<queue>
using namespace std;

//time complexity = O(V+E)
//space complexity = O(V)

bool hasCycle(int n, vector<vector<int>>& adj){
    vector<int> vis(n);
    queue<pair<int, int>> q;

    for(int i = 0; i < n; i++){
        if(!vis[i]){
            q.push({i, -1});
            vis[i] = 1;

            while(!q.empty()){
                auto [node, parent] = q.front();
                q.pop();

                for(int neighbour : adj[node]){
                    if(!vis[neighbour]){
                        q.push({neighbour, node});
                        vis[neighbour] = 1;
                    }else{
                        if(neighbour != parent) return true;
                    }
                }
            }
        }
    }

    return false;
}

// One important conceptual difference: 
// in directed graphs, encountering an already visited node doesn't automatically mean there's a cycle. 
// You'll need to track nodes currently in the recursion path.
// Because in a directed graph, 
// an edge pointing to an already visited node doesn't necessarily create a cycle.
// The reason is that directed edges have a specific direction. 
// Unlike undirected graphs, you cannot automatically travel backwards.