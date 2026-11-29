#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    int countPaths(vector<vector<int>>& adj, int u, int v) {
        int n = adj.size();
        long long mod = 1e9 + 7;

        vector<long long> dp(n, 0);
        dp[u] = 1;

        // Calculate in-degrees for topological sort
        vector<int> in_degree(n, 0);
        for (int i = 0; i < n; ++i) {
            for (int neighbor : adj[i]) {
                in_degree[neighbor]++;
            }
        }

        // Topological sort using Kahn's algorithm
        queue<int> q;
        for (int i = 0; i < n; ++i) {
            if (in_degree[i] == 0) {
                q.push(i);
            }
        }

        // Process nodes in topological order
        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            // If we have reached the target node, we don't need to propagate further from it
            if (curr == v) continue;

            for (int neighbor : adj[curr]) {
                dp[neighbor] = (dp[neighbor] + dp[curr]) % mod;
                in_degree[neighbor]--;
                if (in_degree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        return dp[v];
    }
};