#include <vector>
using namespace std;

/**
 * @brief Recursively explores a graph using Depth First Search.
 *
 * @param node Current node being explored.
 * @param adj Adjacency list representing the graph.
 * @param vis Visited array to avoid revisiting nodes.
 * @param ans Stores nodes in DFS traversal order.
 *
 * @note Marks each node visited before exploring its neighbours.
 * @note Recursively explores all unvisited neighbours.
 *
 * @complexity Time: O(V + E)
 * @complexity Auxiliary Space: O(V) for recursion stack.
 */
void dfs(int node, vector<vector<int>>& adj, vector<int>& vis, vector<int>& ans) {

    // Mark current node as visited
    vis[node] = 1;

    // Add current node to traversal result
    ans.push_back(node);

    // Explore all unvisited neighbours
    for (int neighbour : adj[node]) {
        if (!vis[neighbour]) {
            dfs(neighbour, adj, vis, ans);
        }
    }
}

/**
 * @brief Performs DFS traversal of the entire graph.
 *
 * Handles both connected and disconnected graphs.
 *
 * @param n Total number of vertices in the graph.
 * @param adj Adjacency list representing the graph.
 * @return vector<int> containing nodes in DFS traversal order.
 *
 * @note Uses an outer loop to ensure all disconnected components
 *       are visited.
 *
 * @complexity Time: O(V + E)
 * @complexity Auxiliary Space: O(V) for visited array and recursion stack.
 */
vector<int> dfs(int n, vector<vector<int>>& adj) {

    vector<int> ans;
    vector<int> vis(n, 0);

    // Handle disconnected components
    for (int i = 0; i < n; i++) {
        if (!vis[i]) {
            dfs(i, adj, vis, ans);
        }
    }

    return ans;
}
