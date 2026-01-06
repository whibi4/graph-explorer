#pragma once
#include "graph.h"
#include <vector>
#include <cuda_runtime.h>
#include <algorithm>

void buildCSR(const Graph& g, std::vector<int>& rowPtr, std::vector<int>& colIdx);

void bfs_gpu(int start, int n, const std::vector<int>& rowPtr, const std::vector<int>& colIdx);

void bfsFromGraph(const Graph& g, int start);
