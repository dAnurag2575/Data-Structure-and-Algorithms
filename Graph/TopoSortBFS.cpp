#include<vector>
#include<queue>
using namespace std;

//time complexity = O(V+E)
//space complexity = O(V)


bool canSort(int n, vector<vector<int>>& adj){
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

    return nodeCnt == n;
}

// All the important steps are now correct:
// 1. Initialize the indegree array with zero.
// 2. Calculate the indegree of every vertex by iterating through the adjacency list.
// 3. Insert all vertices with indeg[i] == 0 into the queue.
// 4. Process the queue level by level.
// 5. Remove the front vertex from the queue using q.pop().
// 6. Increment nodeCnt for every processed vertex.
// 7. Visit all neighbours of the current vertex and decrement their indegrees.
// 8. If a neighbour's indegree becomes zero, insert it into the queue.
// 9. After processing all possible vertices, check whether nodeCnt == n.