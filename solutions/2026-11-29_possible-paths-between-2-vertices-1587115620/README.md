# [Count Paths Between Two Vertices](https://www.geeksforgeeks.org/problems/possible-paths-between-2-vertices-1587115620/1)
- **Platform**: GeeksforGeeks (Problem of the Day)
- **Difficulty**: Medium
- **Solved In**: 1 attempt(s)

## Problem Summary

The problem asks us to find the total number of distinct paths from a source vertex `u` to a destination vertex `v` in a directed acyclic graph (DAG). The graph is represented by an adjacency list. The number of paths can be very large, so we need to return the result modulo $10^9 + 7$.

## Intuition & Approach

The core idea to solve this problem efficiently is to leverage dynamic programming on a Directed Acyclic Graph (DAG). Since we are counting paths, and the graph is acyclic, we can think about how the number of paths to a node depends on the number of paths to its predecessors.

Let `dp[i]` be the number of distinct paths from the source vertex `u` to vertex `i`.
Our goal is to find `dp[v]`.

The base case is `dp[u] = 1`, as there is one path from the source `u` to itself (the path of length zero). For all other vertices `i` (where `i != u`), `dp[i]` is initially 0.

Now, consider a vertex `curr`. If we know the number of paths from `u` to `curr` (i.e., `dp[curr]`), then for every neighbor `neighbor` of `curr`, we can extend these paths to `neighbor`. This means that the number of paths to `neighbor` increases by `dp[curr]`.
So, the recurrence relation becomes:
`dp[neighbor] = (dp[neighbor] + dp[curr]) % mod`

To ensure that we are always using the correct `dp` values (i.e., `dp[curr]` is finalized before we use it to update its neighbors), we need to process the vertices in a specific order. This order is a **topological sort** of the DAG. A topological sort provides a linear ordering of vertices such that for every directed edge `(x, y)`, vertex `x` comes before vertex `y` in the ordering.

**Algorithm using Topological Sort (Kahn's Algorithm):**

1.  **Initialization**:
    *   Create a `dp` array of size `n` (number of vertices), initialized to 0.
    *   Set `dp[u] = 1` (base case: one path from `u` to `u`).
    *   Calculate the in-degree for each vertex. The in-degree of a vertex is the number of incoming edges.
    *   Initialize a queue for Kahn's algorithm. Add all vertices with an in-degree of 0 to the queue.

2.  **Topological Sort and DP Calculation**:
    *   While the queue is not empty:
        *   Dequeue a vertex `curr`.
        *   If `curr` is the destination vertex `v`, we can stop processing further from `v` because we are only interested in paths *to* `v`. However, to correctly count paths that might pass *through* `v` to other nodes (if `v` had outgoing edges and we were interested in paths to nodes beyond `v`), we would continue. In this specific problem, we only need paths *to* `v`, so we can optimize by continuing if `curr == v`.
        *   For each `neighbor` of `curr` (i.e., for each edge `(curr, neighbor)`):
            *   Update `dp[neighbor] = (dp[neighbor] + dp[curr]) % mod`. This adds the number of paths reaching `curr` to the count of paths reaching `neighbor`.
            *   Decrement the in-degree of `neighbor`.
            *   If the in-degree of `neighbor` becomes 0, enqueue `neighbor`.

3.  **Result**:
    *   After the topological sort is complete, `dp[v]` will contain the total number of distinct paths from `u` to `v` modulo $10^9 + 7$.

**Why this works for DAGs:**
In a DAG, when we process a node `curr` in topological order, all its predecessors have already been processed. This means `dp[curr]` has accumulated the total number of paths from `u` to `curr` from all possible preceding paths. By propagating `dp[curr]` to its neighbors, we correctly account for all paths that extend through `curr`.

The modulo operation is applied at each addition to prevent integer overflow.

## Complexity Analysis

-   **Time Complexity**: $O(V + E)$
    *   Calculating in-degrees: $O(V + E)$, where V is the number of vertices and E is the number of edges. We iterate through the adjacency list once.
    *   Initializing the queue: $O(V)$.
    *   Kahn's algorithm (topological sort and DP update): Each vertex is enqueued and dequeued at most once. For each vertex, we iterate through its outgoing edges. Thus, this part takes $O(V + E)$.
    *   Overall, the time complexity is dominated by $O(V + E)$.

-   **Space Complexity**: $O(V)$
    *   `dp` array: $O(V)$ to store the number of paths to each vertex.
    *   `in_degree` array: $O(V)$ to store the in-degree of each vertex.
    *   Queue: In the worst case, the queue can hold all vertices, so $O(V)$.
    *   Adjacency list: This is given as input, so we don't count it as extra space if we consider it part of the input. If we were to build it, it would be $O(V+E)$.
    *   Overall, the space complexity is $O(V)$.

## Solution Code

```cpp
#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    /**
     * @brief Counts the number of distinct paths from a source vertex u to a destination vertex v in a directed acyclic graph (DAG).
     *
     * @param adj The adjacency list representation of the graph. adj[i] contains a list of vertices reachable from vertex i.
     * @param u The source vertex.
     * @param v The destination vertex.
     * @return The number of distinct paths from u to v, modulo 10^9 + 7.
     */
    int countPaths(vector<vector<int>>& adj, int u, int v) {
        int n = adj.size(); // Number of vertices
        long long mod = 1e9 + 7; // Modulo value

        // dp[i] will store the number of paths from source 'u' to vertex 'i'.
        vector<long long> dp(n, 0);
        dp[u] = 1; // Base case: there is one path from 'u' to itself.

        // Calculate in-degrees for all vertices.
        // in_degree[i] stores the number of incoming edges to vertex i.
        vector<int> in_degree(n, 0);
        for (int i = 0; i < n; ++i) {
            for (int neighbor : adj[i]) {
                in_degree[neighbor]++;
            }
        }

        // Initialize a queue for topological sort (Kahn's algorithm).
        // Add all vertices with an in-degree of 0 to the queue.
        queue<int> q;
        for (int i = 0; i < n; ++i) {
            if (in_degree[i] == 0) {
                q.push(i);
            }
        }

        // Process nodes in topological order.
        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            // If we have reached the destination vertex 'v', we don't need to propagate
            // paths further from 'v' for the purpose of counting paths *to* 'v'.
            // This is an optimization specific to this problem's goal.
            if (curr == v) {
                continue;
            }

            // For each neighbor of the current vertex:
            for (int neighbor : adj[curr]) {
                // Update the number of paths to the neighbor.
                // The number of paths to 'neighbor' increases by the number of paths to 'curr'.
                dp[neighbor] = (dp[neighbor] + dp[curr]) % mod;

                // Decrement the in-degree of the neighbor.
                in_degree[neighbor]--;

                // If the in-degree of the neighbor becomes 0, it means all its predecessors
                // have been processed, so we can add it to the queue.
                if (in_degree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        // The final answer is the number of paths stored in dp[v].
        return dp[v];
    }
};
```