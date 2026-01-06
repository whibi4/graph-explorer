#include <cuda_runtime.h>
#include <vector>

extern "C" {

// GPU kernel
__global__
void bfs_kernel(const int* rowPtr, const int* colIdx,
                int* frontier, int* nextFrontier,
                int* visited, int numNodes, bool* done)
{
    int u = blockIdx.x * blockDim.x + threadIdx.x;
    if (u >= numNodes) return;

    if (frontier[u]) {
        frontier[u] = 0;

        int start = rowPtr[u];
        int end   = rowPtr[u+1];

        for (int i = start; i < end; i++) {
            int v = colIdx[i];
            if (!visited[v]) {
                visited[v] = 1;
                nextFrontier[v] = 1;
                *done = false;
            }
        }
    }
}

// Host-callable BFS
void gpuBFS(const int* rowPtr, const int* colIdx,
            int numNodes, int startNode,
            int* visitedOut)
{
    int *d_rowPtr, *d_colIdx;
    int *d_frontier, *d_nextFrontier, *d_visited;
    bool *d_done;

    cudaMalloc(&d_rowPtr, (numNodes + 1) * sizeof(int));
    cudaMalloc(&d_colIdx, rowPtr[numNodes] * sizeof(int));
    cudaMalloc(&d_frontier, numNodes * sizeof(int));
    cudaMalloc(&d_nextFrontier, numNodes * sizeof(int));
    cudaMalloc(&d_visited, numNodes * sizeof(int));
    cudaMalloc(&d_done, sizeof(bool));

    cudaMemcpy(d_rowPtr, rowPtr, (numNodes + 1) * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_colIdx, colIdx, rowPtr[numNodes] * sizeof(int), cudaMemcpyHostToDevice);

    std::vector<int> frontier(numNodes, 0);
    std::vector<int> visited(numNodes, 0);

    frontier[startNode] = 1;
    visited[startNode] = 1;

    cudaMemcpy(d_frontier, frontier.data(), numNodes * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_visited, visited.data(), numNodes * sizeof(int), cudaMemcpyHostToDevice);

    dim3 block(256);
    dim3 grid((numNodes + block.x - 1) / block.x);

    bool done;
    do {
        done = true;
        cudaMemcpy(d_done, &done, sizeof(bool), cudaMemcpyHostToDevice);
        cudaMemset(d_nextFrontier, 0, numNodes * sizeof(int));

        bfs_kernel<<<grid, block>>>(d_rowPtr, d_colIdx,
                                    d_frontier, d_nextFrontier,
                                    d_visited, numNodes, d_done);
        cudaDeviceSynchronize();

        cudaMemcpy(&done, d_done, sizeof(bool), cudaMemcpyDeviceToHost);

        std::swap(d_frontier, d_nextFrontier);
    } while (!done);

    cudaMemcpy(visitedOut, d_visited, numNodes * sizeof(int), cudaMemcpyDeviceToHost);

    cudaFree(d_rowPtr);
    cudaFree(d_colIdx);
    cudaFree(d_frontier);
    cudaFree(d_nextFrontier);
    cudaFree(d_visited);
    cudaFree(d_done);
}

}
