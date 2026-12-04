#include <queue>
#include <vector>
using namespace std;

/**
 * @brief Detects a cycle in an undirected graph using BFS.
 *
 * Uses a visited array and a parent array to identify
 * back edges that do not lead to the parent node.
 *
 * Handles disconnected components by starting BFS
 * from every unvisited vertex.
 *
 * @param n Number of vertices in the graph.
 * @param adj Adjacency list representing the undirected graph.
 *
 * @return true if a cycle exists, false otherwise.
 *
 * @note Time Complexity: O(V + E)
 * @note Auxiliary Space: O(V) for the visited array,
 * parent array, and BFS queue.
 *
 * @warning Assumes a simple undirected graph (no self-loops
 * or parallel edges).
 */
bool hasCycle(int n, vector<vector<int>>& adj) {

    vector<int> vis(n, 0);
    vector<int> parent(n, -1);

    queue<int> q;

    // Check all connected components.
    for(int i = 0; i < n; i++) {

        if(!vis[i]) {

            q.push(i);
            vis[i] = 1;
            parent[i] = -1;

            while(!q.empty()) {

                int node = q.front();
                q.pop();

                for(int neighbour : adj[node]) {

                    // Visited neighbour that is not the parent.
                    if(vis[neighbour] && neighbour != parent[node])
                        return true;

                    // Visit unvisited neighbour.
                    if(!vis[neighbour]) {
                        q.push(neighbour);
                        vis[neighbour] = 1;
                        parent[neighbour] = node;
                    }
                }
            }
        }
    }

    return false;
}
