#include "graph.h"
#include <vector>
#include <memory>

// from gpu_bfs.cu
extern "C" void gpuBFS(const int*, const int*, int, int, int*);

std::vector<std::shared_ptr<Node>>
bfsFromGraphGPU(const std::vector<int>& rowPtr,const std::vector<int>& colIdx, const Graph& g, unsigned startId)
{
    size_t N = g.getNodesCount();

    // ---- Run GPU BFS ----
    std::vector<int> visited(N, 0);
    gpuBFS(rowPtr.data(), colIdx.data(), N, startId, visited.data());

    // ---- Convert back to real Node* ----
    std::vector<std::shared_ptr<Node>> result;
    for (size_t i = 0; i < N; i++) {
        if (visited[i])
            result.push_back(g.getNode(i));
    }
    return result;
}
