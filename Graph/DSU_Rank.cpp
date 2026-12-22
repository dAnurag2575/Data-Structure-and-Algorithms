#include<vector>
using namespace std;

vector<int> parent, rnk;

int findUlPar(int u){
    if(parent[u] == u) return u;

    return parent[u] = findUlPar(parent[u]);
}

void unionByRank(int u, int v){
    int ulp_u = findUlPar(u);
    int ulp_v = findUlPar(v);

    if(ulp_u == ulp_v) return;

    if(rnk[ulp_u] < rnk[ulp_v]){
        parent[ulp_u] = ulp_v;
    }
    else if(rnk[ulp_v] < rnk[ulp_u]){
        parent[ulp_v] = ulp_u;
    }
    else{
        parent[ulp_v] = ulp_u;
        rnk[ulp_u]++;
    }
}

void makeSet(int n){
    parent.resize(n);
    rnk.resize(n, 0);

    for(int i = 0; i < n; i++){
        parent[i] = i;
    }
}

// All the important steps are correct:
// 1. Declare parent and rnk vectors to store parent nodes and component ranks.
// 2. Implement findUlPar() to find the ultimate parent of a node.
// 3. Apply path compression by directly connecting each visited node to its ultimate parent.
// 4. Find the ultimate parents of both nodes before performing a union.
// 5. Check whether both nodes already belong to the same component. If yes, return.
// 6. Compare the ranks of both components using their ultimate parents.
// 7. If the first component has a smaller rnk, attach its ultimate parent under the second component's ultimate parent.
// 8. If the second component has a smaller rnk, attach its ultimate parent under the first component's ultimate parent.
// 9. If both components have equal ranks, attach the second component under the first component.
// 10. Increase the rnk of the first component by 1 when both ranks are equal.
// 11. Initialize parent and rnk vectors using makeSet(n).
// 12. Initialize every node as its own parent.
// 13. Initialize the rnk of every node to 0.
// 14. Use Path Compression + Union by Rnk to achieve nearly constant amortized time complexity.


//Time and space complexity
// Operation	                            Complexity
// Initialization (makeSet)	                O(N)
// Find with path compression	            O(α(N)) amortized
// Union by rnk	                        O(α(N)) amortized
// Space complexity	                        O(N)