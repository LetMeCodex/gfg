# [Bipartite Graph](https://www.geeksforgeeks.org/problems/bipartite-graph/1)

- **Platform**: GeeksforGeeks (Problem of the Day)
- **Difficulty**: Medium
- **Solved In**: 1 attempt(s)

---

## Problem Summary

A **Bipartite Graph** is a graph whose vertices can be divided into two disjoint and independent sets $U$ and $V$ such that every edge connects a vertex in $U$ to one in $V$. Alternatively, a graph is bipartite if and only if it can be colored using **two colors** such that no two adjacent vertices share the same color. 

Given an adjacency list `adj` of an undirected graph with $V$ vertices, the task is to determine whether the graph is bipartite or not.

---

## Intuition & Approach

To check if a graph is bipartite, we can try to color the graph using two colors (let's say color `0` and color `1`). 

1. **Color Array**: We maintain a `color` array of size $V$ initialized to `-1` (meaning unvisited).
2. **Graph Traversal (BFS)**: Since the graph may be disconnected, we iterate through all vertices. If a vertex is unvisited (`color == -1`), we start a Breadth-First Search (BFS) from it.
3. **Alternating Colors**: 
   - Assign the starting vertex an initial color, e.g., `0`.
   - For every neighbor `v` of the current vertex `u`:
     - If `v` is unvisited (`color[v] == -1`), assign it the opposite color: `1 - color[u]`, and push it into the queue.
     - If `v` is already visited and has the *same* color as `u` (`color[v] == color[u]`), a conflict arises, meaning there is an odd-length cycle, so the graph is **not bipartite** (return `false`).
4. If we successfully color all components without any conflicts, the graph is bipartite (return `true`).

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(V + E)$ where $V$ is the number of vertices and $E$ is the number of edges. Every vertex and edge is visited and processed at most once during the BFS traversal.
- **Space Complexity**: $\mathcal{O}(V)$ for the `color` array and the BFS queue, which can store at most $V$ vertices in the worst-case scenario.

---

## Solution Code

```cpp
#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    bool isBipartite(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<int> color(V, -1);

        for (int i = 0; i < V; ++i) {
            if (color[i] == -1) {
                // Start BFS for this component
                queue<int> q;
                q.push(i);
                color[i] = 0;

                while (!q.empty()) {
                    int u = q.front();
                    q.pop();

                    for (int v : adj[u]) {
                        if (color[v] == -1) {
                            color[v] = 1 - color[u];
                            q.push(v);
                        } else if (color[v] == color[u]) {
                            return false;
                        }
                    }
                }
            }
        }
        return true;
    }
};
```