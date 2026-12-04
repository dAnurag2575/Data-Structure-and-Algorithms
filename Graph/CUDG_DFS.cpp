#include <vector>
using namespace std;

/**
 * @brief Performs DFS to detect a cycle in a directed graph.
 *
 * Uses a recursion-path array to identify back edges.
 *
 * @param node Current node being explored.
 * @param adj Adjacency list representing the directed graph.
 * @param vis Tracks nodes that have already been visited.
 * @param path Tracks nodes currently present in the DFS recursion path.
 *
 * @return true if a cycle is detected, false otherwise.
 *
 * @note Time Complexity: O(V + E)
 * @note Auxiliary Space: O(V) including recursion stack.
 */
bool dfs(int node, vector<vector<int>>& adj,
         vector<int>& vis, vector<int>& path) {

    vis[node] = 1;
    path[node] = 1;

    for (int neighbour : adj[node]) {

        // Back edge found: neighbour is in the current DFS path.
        if (path[neighbour] == 1)
            return true;

        // Explore unvisited neighbours.
        if (!vis[neighbour]) {
            if (dfs(neighbour, adj, vis, path))
                return true;
        }
    }

    // Remove node from the current DFS recursion path.
    path[node] = 0;

    return false;
}

/**
 * @brief Checks whether a directed graph contains a cycle.
 *
 * Iterates through all vertices to handle disconnected components.
 *
 * @param n Number of vertices in the graph.
 * @param adj Adjacency list representing the directed graph.
 *
 * @return true if the graph contains a cycle, false otherwise.
 *
 * @note Time Complexity: O(V + E)
 * @note Auxiliary Space: O(V)
 */
bool hasCycle(int n, vector<vector<int>>& adj) {

    vector<int> vis(n, 0);
    vector<int> path(n, 0);

    // Check every disconnected component.
    for (int i = 0; i < n; i++) {

        if (!vis[i]) {
            if (dfs(i, adj, vis, path))
                return true;
        }
    }

    return false;
}
