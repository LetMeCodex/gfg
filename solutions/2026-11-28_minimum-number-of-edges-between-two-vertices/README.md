# [Minimum Edges Between Two Vertices](https://www.geeksforg eeks.org/problems/minimum-number-of-edges-between-two-vertices/1)
- **Platform**: GeeksforGeeks (Problem of the Day)
- **Difficulty**: Easy
- **Solved In**: 2 attempt(s)

## Problem Summary

The problem asks us to find the minimum number of edges required to travel from a starting vertex `u` to a target vertex `v` in a given undirected graph. The graph is represented by an adjacency list `adj`.

**Key requirements:**
1. If `u` and `v` are the same vertex, the minimum edges should be 0.
2. If there is no path from `u` to `v`, return -1.
3. The graph is unweighted, meaning all edges have a weight of 1.

## Intuition & Approach

The problem asks for the *minimum number of edges* in an *unweighted graph*. This is a classic scenario where **Breadth-First Search (BFS)** is the optimal algorithm.

**Why BFS?**
BFS explores a graph layer by layer. It starts from the source node, visits all its direct neighbors (distance 1), then all their unvisited neighbors (distance 2), and so on. This layer-by-layer expansion guarantees that the first time a node is reached, it is reached via the shortest path in terms of the number of edges.

**Approach:**

1.  **Initialization:**
    *   Get the total number of vertices, `n`, from `adj.size()`.
    *   **Base Case:** If the starting vertex `u` is the same as the target vertex `v`, the distance is 0. Return 0 immediately.
    *   Create a `dist` array (or vector) of size `n`. `dist[i]` will store the minimum number of edges from `u` to vertex `i`. Initialize all entries to -1, signifying that no vertex has been visited yet.
    *   Create a `queue` to manage the BFS traversal.

2.  **Start BFS:**
    *   Push the starting vertex `u` into the queue.
    *   Set `dist[u] = 0`, as the distance from `u` to itself is 0.

3.  **Traversal:**
    *   While the queue is not empty:
        *   Dequeue the `curr_node` from the front of the queue.
        *   **Early Exit Optimization:** If `curr_node` is equal to the target vertex `v`, we have found the shortest path to `v`. Since BFS guarantees the shortest path, we can immediately return `dist[v]`.
        *   For each `neighbor` of `curr_node` (iterating through `adj[curr_node]`):
            *   If `neighbor` has not been visited yet (i.e., `dist[neighbor] == -1`):
                *   Update its distance: `dist[neighbor] = dist[curr_node] + 1` (one more edge than the path to `curr_node`).
                *   Enqueue `neighbor` to visit its neighbors later.

4.  **No Path Found:**
    *   If the BFS loop completes and the target vertex `v` was never reached (meaning the `if (curr_node == v)` condition was never met), it implies there is no path from `u` to `v`. In this case, `dist[v]` will still be -1 (its initial value), which is the correct value to return as per the problem statement.

This approach efficiently finds the shortest path in an unweighted graph by systematically exploring vertices layer by layer.

## Complexity Analysis

Let $V$ be the number of vertices and $E$ be the number of edges in the graph. In this problem, `n` represents $V$.

*   **Time Complexity**: $O(V + E)$
    *   BFS visits each vertex and each edge at most once.
    *   Initializing the `dist` array takes $O(V)$ time.
    *   The `while` loop processes each vertex once when it's dequeued.
    *   Inside the loop, iterating through the neighbors of a vertex `curr_node` takes `degree(curr_node)` time. Summing this over all vertices gives $2E$ for an undirected graph.
    *   Therefore, the total time complexity is $O(V + E)$.

*   **Space Complexity**: $O(V)$
    *   `dist` array: Stores distance for each vertex, requiring $O(V)$ space.
    *   `queue`: In the worst case (e.g., a complete graph or a star graph), the queue can hold up to $O(V)$ vertices.
    *   The input adjacency list `adj` itself takes $O(V + E)$ space. However, when analyzing the space complexity of an algorithm, we typically refer to the *auxiliary space* used by the algorithm beyond the input storage. Thus, the auxiliary space complexity is $O(V)$.

## Solution Code

```cpp
#include <vector> // Required for std::vector
#include <queue>  // Required for std::queue

// The problem asks for the solution inside a class Solution.
class Solution {
public:
    // Function to find the minimum number of edges between two vertices u and v.
    // adj: Adjacency list representation of the graph.
    // u: Starting vertex.
    // v: Target vertex.
    // Returns the minimum number of edges, or -1 if no path exists.
    // Renamed function from 'minEdge' to 'minEdges' to match the expected signature
    // as per the compilation error message.
    int minEdges(std::vector<std::vector<int>> adj, int u, int v) {
        // Get the number of vertices in the graph.
        int n = adj.size();

        // If the start and target vertices are the same, the distance is 0.
        if (u == v) {
            return 0;
        }

        // Initialize a distance array. dist[i] will store the minimum number of edges
        // from 'u' to 'i'. Initialize all distances to -1 to mark them as unvisited.
        std::vector<int> dist(n, -1);

        // Create a queue for Breadth-First Search (BFS).
        // The queue will store vertices to visit.
        std::queue<int> q;

        // Start BFS from vertex 'u'.
        // Set its distance to 0 and add it to the queue.
        q.push(u);
        dist[u] = 0;

        // Perform BFS until the queue is empty.
        while (!q.empty()) {
            // Get the current vertex from the front of the queue.
            int curr_node = q.front();
            q.pop();

            // If the current node is the target vertex 'v', we have found the
            // shortest path (since BFS explores layer by layer). Return its distance.
            // This check is crucial for early exit and efficiency.
            if (curr_node == v) {
                return dist[v];
            }

            // Explore all neighbors of the current node.
            for (int neighbor : adj[curr_node]) {
                // If the neighbor has not been visited yet (its distance is -1).
                if (dist[neighbor] == -1) {
                    // Update the neighbor's distance: it's one more than the current node's distance.
                    dist[neighbor] = dist[curr_node] + 1;
                    // Add the neighbor to the queue to visit it later.
                    q.push(neighbor);
                }
            }
        }

        // If the BFS completes and the target vertex 'v' was not reached,
        // it means there is no path from 'u' to 'v'.
        // In this case, dist[v] will still be -1, which is the correct return value.
        return dist[v];
    }
};
```