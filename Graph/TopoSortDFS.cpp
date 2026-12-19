#include<vector>
#include<stack>
using namespace std;


//time complexity = O(V+E)
//space complexity = O(V)

void dfs(int node, stack<int>& st, vector<vector<int>>& adj, vector<int>& vis){
    vis[node] = 1;
    for(int neighbour : adj[node]){
        if(!vis[neighbour]){
            dfs(neighbour, st, adj, vis);
        }
    }
    st.push(node);
}

vector<int> topoSort(int n, vector<vector<int>>& adj){
    stack<int> st;
    vector<int> ans;
    vector<int> vis(n);

    for(int i = 0; i < n; i++){
        if(!vis[i]){
            dfs(i, st, adj, vis);
        }
    }

    while(!st.empty()){
        ans.push_back(st.top());
        st.pop();
    }

    return ans;
}

// All the important steps are now correct:
// 1. Mark the current node as visited.
// 2. Explore all unvisited neighbours recursively.
// 3. Push the current node into the stack after exploring its neighbours.
// 4. Pop elements from the stack to obtain the topological ordering.
// 5. Handle disconnected components using the outer for loop.