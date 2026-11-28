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