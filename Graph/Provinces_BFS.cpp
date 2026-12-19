#include<vector>
#include<queue>
using namespace std;

//time complexity -> O(V²)
//space complexity -> O(V)

int provinces(vector<vector<int>>& isConnected){
    int n = isConnected.size();
    vector<int> vis(n);
    queue<int> q;
    int components = 0;

    for(int i = 0; i < n; i++){
        if(!vis[i]){
            q.push(i);
            vis[i] = 1;
            components++;

            while(!q.empty()){
                int node = q.front();
                q.pop();

                for(int k = 0; k < n; k++){
                    if(!vis[k] && isConnected[node][k]){
                        q.push(k);
                        vis[k] = 1;
                    }
                }
            }
        }
    }

    return components;
}


// All the important steps are correct:
// 1. Get the number of vertices using isConnected.size().
// 2. Initialize a visited array, queue and component counter.
// 3. Iterate through every vertex using the outer for loop.
// 4. If a vertex is unvisited, push it into the queue.
// 5. Mark it as visited immediately when inserting it into the queue.
// 6. Increment the component counter because a new province has been discovered.
// 7. Process the queue until it becomes empty.
// 8. Remove the front vertex from the queue.
// 9. Iterate through all vertices in its adjacency matrix row.
// 10. If a vertex is connected and unvisited, mark it visited and push it into the queue.
// 11. Repeat until the entire connected component is explored.
// 12. Return the total number of components.