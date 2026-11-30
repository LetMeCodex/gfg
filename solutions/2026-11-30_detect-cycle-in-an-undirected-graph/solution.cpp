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