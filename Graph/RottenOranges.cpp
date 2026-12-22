#include<queue>
#include<vector>
using namespace std;

vector<int> dr = {-1, 0, 1, 0};
vector<int> dc = {0, 1, 0, -1};

bool isValid(int r, int c, int n, int m){
    return r >= 0 && r < n && c >= 0 && c < m;
}

int orangesRotting(vector<vector<int>>& grid){
    int n = grid.size();
    int m = grid[0].size();

    int fresh = 0;
    queue<pair<int, int>> q;
    
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            if(grid[i][j] == 1) fresh++;
            else if(grid[i][j] == 2){
                q.push({i, j});
            }
        }
    }

    if(fresh == 0) return 0;

    int time = 0;

    while(!q.empty() && fresh > 0){
        int s = q.size();

        while(s--){
            auto [r, c] = q.front();
            q.pop();

            for(int i = 0; i < 4; i++){
                int nr = r + dr[i];
                int nc = c + dc[i];

                if(isValid(nr, nc, n, m) && grid[nr][nc] == 1){
                    grid[nr][nc] = 2;
                    q.push({nr, nc});
                    fresh--;
                }
            }
        }

        time++;
    }

    return (fresh == 0) ? time : -1;
}

// Code review
// 1. Direction vectors: Correctly represent all four adjacent directions.
// 2. Boundary checking: isValid() correctly prevents out-of-bounds access.
// 3. Multi-source BFS: You correctly insert all initially rotten oranges into the queue.
// 4. Fresh orange counting: You count all fresh oranges before starting BFS.
// 5. Edge case: if(fresh == 0) return 0; correctly handles grids with no fresh oranges.
// 6. BFS termination: while(!q.empty() && fresh > 0) stops when there are no more fresh oranges or no more rotten oranges to spread infection.
// 7. Level-order traversal: int s = q.size() ensures that you process one minute at a time.
// 8. Visited handling: grid[nr][nc] = 2 before pushing prevents duplicate queue insertions.
// 9. Time calculation: Incrementing time after processing an entire level correctly accounts for each minute.
// 10. Final answer: Returning -1 when fresh oranges remain correctly handles unreachable oranges.


// Complexity analysis
// - Time: O(N x M) — each cell is processed at most once.
// - Space: O(N x M) — queue in the worst case.