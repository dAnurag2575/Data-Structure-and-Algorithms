#include<vector>
#include<queue>
using namespace std;

//time complexity = O(V+E)
//space complexity = O(V)


bool hasCycle(int n, vector<vector<int>>& adj){
    queue<int> q;
    vector<int> indeg(n, 0);
    int nodeCnt = 0;

    for(int i = 0; i < n; i++){
        for(int neighbour : adj[i]){
            indeg[neighbour]++;
        }
    }

    // Include zero-indegree vertices from ALL components
    for(int i = 0; i < n; i++){
        if(indeg[i] == 0){
            q.push(i);
        }
    }

    while(!q.empty()){
        int node = q.front();
        q.pop();

        nodeCnt++;

        for(int neighbour : adj[node]){
            indeg[neighbour]--;

            if(indeg[neighbour] == 0){
                q.push(neighbour);
            }
        }
    }

    return nodeCnt != n;
}

// All the important steps are correct:
// 1. Initialize the indegree array with zero.
// 2. Calculate the indegree of every vertex using the adjacency list.
// 3. Insert all vertices with indeg[i] == 0 into the queue, including vertices from disconnected components.
// 4. Process vertices using BFS until the queue becomes empty.
// 5. Remove the front vertex from the queue and increment nodeCnt.
// 6. Visit all neighbours of the current vertex and decrement their indegrees.
// 7. If a neighbour's indegree becomes zero, insert it into the queue.
// 8. After BFS completes, check whether nodeCnt != n.
// 9. If some vertices remain unprocessed, a cycle exists; otherwise, the graph is acyclic.