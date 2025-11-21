# Sparse Cholesky Program: Fast, Sparse, and Simple

This project demonstrate the ``SparseCholesky`` algorithm introduced by [KS16].

``multigraph.h`` provides necessary classes for weighted undirected multigraphs.

```cpp
#include "multigraph.h"

...
    Multigraph G0; //generate an empty multigraph
	G0.add_edge(1,2,1.5); //add an undirected edge between vertex 1 and 2, weight 1.5
	G0.add_edge(1,2,2.5); //a multigraph can have multiple edges between a certain pair of vertices
	G0.add_edge(2,3,1.25);
	G0.add_edge(1,3,0.1);
	G0.remove_all_edges_of_vertex(2); //remove the vertex 2
	Multigraph G(G0); //construct a new multigraph G isomorphic to G0
	G.print_graph(); //print the graph G
...
```

``sparsecholesky.h`` implements the ``SparseCholesky`` algorithm, exactly as in [KS16].

```cpp
#include "sparsecholesky.h"

...
    Multigraph G;
	...
	CholeskyDecomposition Ans=SparseCholesky(G); //computes the approximate Cholesky decomposition of the laplacian of G
	// Ans.P stores the permutation in the Cholesky Decomposition
	// Ans.D stores the diagonal matrix in the Cholesky Decomposition
	// Ans.L stores the lower diagonal matrix, in the following manner:
	//   Ans.L[i] stores the i-th row of the matrix, each element in it corresponds to the unpermuted version of that row
...
```

``main.cpp`` implements the spanning tree counting algorithm using Kirchhoff's theorem. It reads the description of an undirected graph, and output the logarithm of the number of spanning trees, first by using the ``SparseCholesky`` algorithm, then by standard Gaussian elimination. The constant ``rho`` in ``main.cpp`` is exactly the parameter rho in [KS16].

``constructor.cpp`` constructs a random connected graph of N vertices, M edges. A sample output with N=3000, M=6000 is included as ``test.in``.
