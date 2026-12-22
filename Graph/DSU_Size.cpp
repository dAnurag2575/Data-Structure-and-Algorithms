#include<vector>
using namespace std;

vector<int> parent, sz;

int findUlPar(int u){
    if(parent[u] == u) return u;

    return parent[u] = findUlPar(parent[u]);
}

void unionBySize(int u, int v){
    int ulp_u = findUlPar(u);
    int ulp_v = findUlPar(v);

    if(ulp_u == ulp_v) return;

    if(sz[ulp_u] < sz[ulp_v]){
        parent[ulp_u] = ulp_v;
        sz[ulp_v] += sz[ulp_u];
    }
    else{
        parent[ulp_v] = ulp_u;
        sz[ulp_u] += sz[ulp_v];
    }
}

void makeSet(int n){
    parent.resize(n);
    sz.resize(n, 1);

    for(int i = 0; i < n; i++){
        parent[i] = i;
    }
}


// 4. Time and Space Complexity
// Operation	                        Complexity
// Initialization	                    O(N)
// Find with path compression	        O(α(N)) amortized
// Union by size	                    O(α(N)) amortized
// Space	                            O(N)


// All the important steps are correct:
// 1. Declare parent and sz vectors to store parent nodes and component sizes.
// 2. Implement findUlPar() to find the ultimate parent of a node.
// 3. Apply path compression by directly connecting each visited node to its ultimate parent.
// 4. Find the ultimate parents of both nodes before performing a union.
// 5. Check whether both nodes already belong to the same component. If yes, return.
// 6. Compare the sizes of both components using their ultimate parents.
// 7. If the first component is smaller, attach its ultimate parent under the second component's ultimate parent.
// 8. Update the size of the second component after merging.
// 9. Otherwise, attach the second component's ultimate parent under the first component's ultimate parent.
// 10. Update the size of the first component after merging.
// 11. Initialize parent and sz vectors using makeSet(n).
// 12. Initialize every node as its own parent.
// 13. Initialize the size of every component to 1.
// 14. Use Path Compression + Union by Size to achieve nearly constant amortized time complexity.
// 15. Time Complexity: O(α(N)) amortized for find and union operations.
// 16. Space Complexity: O(N).