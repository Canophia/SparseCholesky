#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <random>
#include <set>
#include <utility>

using Edge = std::pair<int, int>;
using Graph = std::set<Edge>;

class DSU {
private:
  std::vector<int> parent;
public:
  DSU(int n) {
    parent.resize(n);
    std::iota(parent.begin(), parent.end(), 0); // Initialize: each node is its own parent
  }
  // Find with path compression
  int find(int i) {
    if (parent[i] == i)
      return i;
    return parent[i] = find(parent[i]);
  }
  // Union by rank/size (simplified for quick check)
  bool unite(int i, int j) {
    int root_i = find(i);
    int root_j = find(j);
    if (root_i != root_j) {
      parent[root_i] = root_j;
      return true; // Union successful
    }
    return false; // Already connected
  }
};

// Helper: Canonical representation (u < v)
Edge canonical_edge(int u, int v) {
  return (u < v) ? std::make_pair(u, v) : std::make_pair(v, u);
}

Graph generate_graph(int N, int M) {
  Graph graph;
    
  if (N < 2 || M < N - 1 || M > N * (N - 1) / 2) {
    std::cerr << "Error: Invalid constraints (N, M)." << std::endl;
    return graph;
  }

  std::random_device rd;
  std::mt19937 generator(rd());
  std::uniform_int_distribution<int> vertex_dist(0, N - 1);
    
  DSU dsu(N);
  int connected_edges = 0;
  int total_edges_needed = M;

  // Set of all possible edges, used to track which ones are NOT in the graph yet
  std::set<Edge> all_possible_edges;
  for (int i = 0; i < N; ++i) {
    for (int j = i + 1; j < N; ++j) {
      all_possible_edges.insert({i, j});
    }
  }
    
  // PHASE 1
    
  // Create a vector of all possible edges and shuffle it (Kruskal-like selection)
  std::vector<Edge> edge_pool(all_possible_edges.begin(), all_possible_edges.end());
  std::shuffle(edge_pool.begin(), edge_pool.end(), generator);
    
  // Iterate through the shuffled edge pool to select N-1 spanning edges
  int pool_index = 0;
  while (connected_edges < N - 1 && pool_index < edge_pool.size()) {
    Edge current_edge = edge_pool[pool_index++];
    int u = current_edge.first;
    int v = current_edge.second;

    if (dsu.unite(u, v)) {
      // Edge connects two different components -> accept it for spanning tree
      graph.insert(current_edge);
      connected_edges++;
    }
  }
    
  // Remove the edges we already used for the spanning tree from the pool
  // Note: We only added spanning edges to the graph, so we need to filter the remaining pool.
  std::vector<Edge> remaining_pool;
  for(size_t i = pool_index; i < edge_pool.size(); ++i) {
    remaining_pool.push_back(edge_pool[i]);
  }
    
  // PHASE 2
    
  int edges_to_add = total_edges_needed - connected_edges;
  if (edges_to_add > remaining_pool.size()) {
    edges_to_add = remaining_pool.size(); // Should not happen if M is valid
  }
    
  // Shuffle the remaining pool and take the first 'edges_to_add' elements
  std::shuffle(remaining_pool.begin(), remaining_pool.end(), generator);
    
  for (int i = 0; i < edges_to_add; ++i) {
    graph.insert(remaining_pool[i]);
  }

  return graph;
}



int main() {
  int N,M;
  std::cin>>N>>M;

  std::cout << N << " " << M << std::endl;
  Graph my_graph = generate_graph(N, M);
  for (const auto& edge : my_graph) {
    std::cout << edge.first+1 << " " << edge.second+1 << std::endl;
  }

  return 0;
}
