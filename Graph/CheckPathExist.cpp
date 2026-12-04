#include <vector>
#include <queue>
using namespace std;

/**
 * @brief Checks whether a destination node is reachable using DFS.
 *
 * @param node Current node being explored.
 * @param dest Destination node.
 * @param adj Adjacency list representing the graph.
 * @param vis Visited array to avoid revisiting nodes.
 * @return true if destination is reachable, false otherwise.
 */
bool dfs(int node, int dest, vector<vector<int>>& adj, vector<int>& vis) {

    // Destination reached
    if (node == dest) return true;

    // Mark current node as visited
    vis[node] = 1;

    // Explore all unvisited neighbours
    for (int neighbour : adj[node]) {
        if (!vis[neighbour]) {
            if (dfs(neighbour, dest, adj, vis)) {
                return true;
            }
        }
    }

    return false;
}

/**
 * @brief Checks whether a destination node is reachable using BFS.
 *
 * @param adj Adjacency list representing the graph.
 * @param src Starting node.
 * @param dest Destination node.
 * @param vis Visited array to avoid revisiting nodes.
 * @return true if destination is reachable, false otherwise.
 */
bool bfs(vector<vector<int>>& adj, int src, int dest, vector<int>& vis) {

    queue<int> q;

    // Initialize BFS with the source node
    q.push(src);
    vis[src] = 1;

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        // Destination reached
        if (node == dest) return true;

        // Explore all unvisited neighbours
        for (int neighbour : adj[node]) {
            if (!vis[neighbour]) {
                q.push(neighbour);
                vis[neighbour] = 1;
            }
        }
    }

    return false;
}

/**
 * @brief Determines whether a valid path exists between two vertices.
 *
 * @param n Total number of vertices in the graph.
 * @param adj Adjacency list representing the graph.
 * @param src Source vertex.
 * @param dest Destination vertex.
 * @return true if a path exists, false otherwise.
 *
 * @note Uses DFS by default. BFS can be used as an alternative.
 *
 * @complexity Time: O(V + E)
 * @complexity Auxiliary Space: O(V)
 */
bool hasPath(int n, vector<vector<int>>& adj, int src, int dest) {

    vector<int> vis(n, 0);

    return dfs(src, dest, adj, vis);

    // Alternative: BFS
    // return bfs(adj, src, dest, vis);
}
