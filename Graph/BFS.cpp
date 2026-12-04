#include <vector>
#include <queue>
using namespace std;

/**
 * @brief Performs Breadth First Search traversal of a graph.
 *
 * Handles both connected and disconnected graphs.
 *
 * @param n Total number of vertices in the graph.
 * @param adj Adjacency list representing the graph.
 * @return vector<int> containing nodes in BFS traversal order.
 *
 * @note Uses a queue to explore nodes level by level.
 * @note Each node is marked visited when pushed into the queue
 *       to avoid duplicate insertions.
 *
 * @complexity Time: O(V + E)
 * @complexity Auxiliary Space: O(V)
 */
vector<int> bfs(int n, vector<vector<int>>& adj) {

    vector<int> ans;
    vector<int> vis(n, 0);

    queue<int> q;

    // Handle disconnected components
    for (int i = 0; i < n; i++) {

        if (!vis[i]) {

            // Initialize BFS for a new component
            q.push(i);
            vis[i] = 1;

            while (!q.empty()) {

                int node = q.front();
                q.pop();

                // Add current node to traversal result
                ans.push_back(node);

                // Explore all unvisited neighbours
                for (int neighbour : adj[node]) {
                    if (!vis[neighbour]) {
                        q.push(neighbour);
                        vis[neighbour] = 1;
                    }
                }
            }
        }
    }

    return ans;
}
