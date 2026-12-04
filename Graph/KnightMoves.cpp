#include <vector>
#include <queue>
using namespace std;

vector<int> dx = {-1, -2, -2, -1, 1, 2, 2, 1};
vector<int> dy = {-2, -1, 1, 2, 2, 1, -1, -2};

/**
 * @brief Checks whether a position is within the chessboard.
 *
 * @param i Row index.
 * @param j Column index.
 * @param n Size of the chessboard.
 * @return true if the position is valid, false otherwise.
 */
bool isValid(int i, int j, int n)
{
    return i >= 0 && j >= 0 && i < n && j < n;
}

/**
 * @brief Finds the minimum number of knight moves required to reach the target.
 *
 * @param knightPos Starting position of the knight (1-based indexing).
 * @param targetPos Target position (1-based indexing).
 * @param n Size of the chessboard.
 * @return Minimum number of moves required to reach the target.
 *
 * @note Uses BFS with level-order traversal to find the shortest path.
 * @note Converts 1-based coordinates into 0-based coordinates.
 *
 * @complexity Time: O(n^2)
 * @complexity Auxiliary Space: O(n^2)
 */
int minStepToReachTarget(vector<int> &knightPos,
                         vector<int> &targetPos, int n)
{

    // Convert starting position to 0-based indexing
    int sx = knightPos[0] - 1;
    int sy = knightPos[1] - 1;

    // Convert target position to 0-based indexing
    int destX = targetPos[0] - 1;
    int destY = targetPos[1] - 1;

    queue<pair<int, int>> q;
    vector<vector<int>> vis(n, vector<int>(n, 0));

    // Initialize BFS with the starting position
    q.push({sx, sy});
    vis[sx][sy] = 1;

    int steps = 0;

    while (!q.empty())
    {

        // Number of positions at the current BFS level
        int s = q.size();

        for (int i = 0; i < s; i++)
        {

            auto coord = q.front();
            q.pop();

            int x = coord.first;
            int y = coord.second;

            // Destination reached
            if (x == destX && y == destY)
            {
                return steps;
            }

            // Explore all 8 possible knight moves
            for (int i = 0; i < 8; i++)
            {

                int nx = x + dx[i];
                int ny = y + dy[i];

                // Visit valid and unvisited positions
                if (isValid(nx, ny, n) && !vis[nx][ny])
                {
                    q.push({nx, ny});
                    vis[nx][ny] = 1;
                }
            }
        }

        // Move to the next BFS level
        steps++;
    }

    return -1;
}