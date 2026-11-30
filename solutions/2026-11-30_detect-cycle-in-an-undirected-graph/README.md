# [Undirected Graph Cycle](https://www.geeksforgreeks.org/problems/detect-cycle-in-an-undirected-graph/1)
- **Platform**: GeeksforGeeks (Problem of the Day)
- **Difficulty**: Medium
- **Solved In**: 1 attempt(s)

## Problem Summary

The problem asks us to determine if a given undirected graph contains a cycle. We are provided with the graph's structure using an adjacency list representation. The graph can have multiple connected components. We need to return `true` if any cycle exists in the graph, and `false` otherwise.

## Intuition & Approach

The most common and efficient way to detect cycles in a graph is by using Depth First Search (DFS) or Breadth First Search (BFS). For an undirected graph, DFS is particularly intuitive.

### Intuition

In an undirected graph, if we traverse an edge from vertex `u` to vertex `v`, then `v` will naturally have an edge back to `u`. This "back edge" to the immediate parent in the DFS tree should not be considered a cycle. A true cycle exists if, during a DFS traversal from `u` to `v`, we encounter a `v` that has already been visited *and* `v` is not the immediate parent of `u`. This indicates that `v` is an ancestor of `u` (or part of another branch that has already been explored and is still active in the current path) in the DFS tree, and we've found a back-edge forming a cycle.

### Approach (DFS)

1.  **Initialization**:
    *   We need a `visited` array (or set) to keep track of vertices that have already been explored. Initialize all vertices as unvisited.
    *   The graph might consist of multiple disconnected components. To handle this, we'll iterate through all vertices. If a vertex `i` hasn't been visited, it means it belongs to a new, unexplored connected component. We initiate a DFS traversal from `i`.

2.  **DFS Helper Function (`dfs(u, parent, adj, visited)`)**:
    *   This function takes the current vertex `u`, its `parent` in the DFS tree, the adjacency list `adj`, and the `visited` array.
    *   Mark `u` as visited: `visited[u] = true`.
    *   Iterate through all neighbors `v` of `u`:
        *   **Ignore Parent**: If `v` is the `parent` of `u`, it means we are traversing the edge that brought us to `u`. This is not a cycle, so we `continue`.
        *   **Cycle Detection**: If `v` is already `visited` (and it's not the parent), it implies that we have found a back-edge to an already visited node. This forms a cycle. In this case, immediately return `true`.
        *   **Recurse**: If `v` has not been `visited`, recursively call `dfs(v, u, adj, visited)`. If this recursive call returns `true` (meaning a cycle was found in the subtree rooted at `v`), then propagate `true` upwards immediately.
    *   If the loop finishes and no cycle is detected from `u` or its descendants, return `false`.

3.  **Main `isCycle` Function**:
    *   Get the number of vertices, `numVertices`.
    *   Initialize `visited` array of size `numVertices` to all `false`.
    *   Loop from `i = 0` to `numVertices - 1`:
        *   If `visited[i]` is `false`:
            *   This means `i` is the root of a new connected component. Start a DFS from `i`. The initial `parent` for `i` can be a sentinel value like `-1` (since no real vertex can have index -1).
            *   If `dfs(i, -1, adj, visited)` returns `true`, it means a cycle was found in this component. Immediately return `true` from `isCycle`.
    *   If the loop completes without finding any cycles, return `false`.

This approach correctly handles disconnected graphs and distinguishes between a true cycle and merely traversing back to the immediate parent in the DFS tree.

## Complexity Analysis

*   **Time Complexity**: $O(V + E)$
    *   Where $V$ is the number of vertices and $E$ is the number of edges.
    *   Each vertex is visited exactly once.
    *   For each vertex, we iterate through its adjacency list. In an undirected graph, each edge `(u, v)` is represented twice (once in `adj[u]` and once in `adj[v]`). Therefore, the total time spent iterating through adjacency lists is proportional to $2E$.
    *   Combining these, the total time complexity is $O(V + E)$.

*   **Space Complexity**: $O(V)$
    *   `visited` array: $O(V)$ to store the visited status of each vertex.
    *   Recursion stack: In the worst case (e.g., a graph that is a long path or a line graph), the DFS recursion depth can go up to $V$. This contributes $O(V)$ to the space complexity.
    *   The adjacency list `adj` is part of the input and not counted as auxiliary space.

## Solution Code

```cpp
#include <vector>
// No other standard library headers are strictly necessary for this DFS approach.

class Solution {
private:
    // Helper DFS function to detect a cycle in a connected component.
    // u: The current vertex being visited.
    // parent: The parent of 'u' in the DFS tree. This is crucial for undirected graphs
    //         to distinguish between a back-edge (cycle) and the edge we just came from.
    // adj: The adjacency list representation of the graph.
    // visited: A boolean array to keep track of visited vertices.
    bool dfs(int u, int parent, const std::vector<std::vector<int>>& adj, std::vector<bool>& visited) {
        visited[u] = true; // Mark the current vertex 'u' as visited.

        // Iterate through all neighbors 'v' of the current vertex 'u'.
        for (int v : adj[u]) {
            // If 'v' is the parent of 'u', it means we are traversing the edge
            // that brought us to 'u'. We ignore this to avoid false cycle detection.
            if (v == parent) {
                continue;
            }

            // If 'v' is already visited and it's not the parent of 'u',
            // then we have found a back-edge to an already visited node.
            // This indicates the presence of a cycle.
            if (visited[v]) {
                return true; // Cycle detected.
            }

            // If 'v' has not been visited, recursively call DFS on 'v'.
            // If the recursive call finds a cycle, propagate 'true' upwards immediately.
            if (dfs(v, u, adj, visited)) {
                return true; // Cycle found in the subtree rooted at 'v'.
            }
        }
        // If no cycle is found in the subtree rooted at 'u' (and its descendants),
        // return false.
        return false;
    }

public:
    // Main function to detect if the undirected graph contains a cycle.
    // adj: The adjacency list representing the graph.
    //      The number of vertices V is implicitly adj.size().
    bool isCycle(std::vector<std::vector<int>>& adj) {
        int numVertices = adj.size(); // Get the total number of vertices in the graph.
        std::vector<bool> visited(numVertices, false); // Initialize all vertices as not visited.

        // Iterate through all vertices to handle graphs with multiple connected components.
        // If a vertex 'i' has not been visited, it means it belongs to a new, unvisited
        // connected component. We start a DFS from this vertex.
        for (int i = 0; i < numVertices; ++i) {
            if (!visited[i]) { // If vertex 'i' has not been visited yet.
                // Start a DFS from 'i'. The initial parent is -1 (or any other sentinel value)
                // because 'i' is the root of a new DFS tree.
                if (dfs(i, -1, adj, visited)) {
                    return true; // A cycle was found in this connected component.
                }
            }
        }
        // If the loop completes and no cycle was found in any connected component,
        // then the entire graph is acyclic.
        return false;
    }
};
```