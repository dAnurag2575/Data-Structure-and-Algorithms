#include<vector>
#include<queue>
using namespace std;

//time complexity = O(V+E)
//space complexity = O(V)

vector<int> traversal(int n, vector<vector<int>>& adj){
    queue<int> q;
    vector<int> vis(n);
    vector<int> ans;

    for(int i = 0; i < n; i++){
        if(!vis[i]){
            q.push(i);
            vis[i] = 1;
            ans.push_back(i);

            while(!q.empty()){
                int node = q.front();
                q.pop();

                for(int neighbour : adj[node]){
                    if(!vis[neighbour]){
                        q.push(neighbour);
                        vis[neighbour] = 1;
                        ans.push_back(neighbour);
                    }
                }
            }
        }
    }

    return ans;
}

// All the important steps are correct:
// 1. Initialize a queue, visited array and answer array.
// 2. Iterate through all vertices using the outer for loop to handle disconnected components.
// 3. If a vertex is unvisited, push it into the queue.
// 4. Mark the vertex as visited immediately when inserting it into the queue.
// 5. Add the starting vertex to the answer array.
// 6. Process the queue until it becomes empty.
// 7. Remove the front element from the queue and explore all its neighbours.
// 8. If a neighbour is unvisited, mark it visited, push it into the queue and add it to the answer array.
// 9. Repeat until all reachable vertices are processed.


// Why mark visited when pushing into the queue rather than when popping?
// Because the same vertex could be discovered by multiple neighbouring vertices.
// Marking it immediately prevents duplicate insertions into the queue.

// If the problem guarantees a connected graph, 
// you can simplify it by removing the outer for loop 
// and starting BFS from node 0.