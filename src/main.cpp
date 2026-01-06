#include "graph.h"
#include "gpu_bfs.h"
#include <iostream>
#include <chrono>

std::vector<std::shared_ptr<Node>>
parallel_bfs(const Graph *g, const std::shared_ptr<Node> &start, bool forceNoParallel = false);
std::vector<std::shared_ptr<Node>>
parallel_dfs_parallel_do(const Graph *g, const std::shared_ptr<Node> &start);

std::vector<std::shared_ptr<Node>> 
bfsFromGraphGPU(const std::vector<int>& rowPtr, const std::vector<int>& colIdx, const Graph& g, unsigned startId);

int main() {
    const char* dataset_name = std::getenv("DATASET_PATH");
    if (dataset_name == nullptr) {
        std::cerr << "[ERR]: DATASET_PATH is not set\n";
        return 1;
    } else {
        std::cout << "[INFO]: DATASET_PATH is set to \""<<dataset_name<<"\"\n";
    }
    Graph *graph;
    {
        auto t0 = std::chrono::steady_clock::now();
        graph = Graph::createFromDataset(dataset_name);
        auto t1 = std::chrono::steady_clock::now();
        std::cout << "[INFO]: Graph created in " << std::chrono::duration<double>(t1 - t0).count() << "s\n";
    }
    {
        auto t0 = std::chrono::steady_clock::now();
        graph->printGraphStats();
        auto t1 = std::chrono::steady_clock::now();
        std::cout << "[INFO]: Graph stats printed in " << std::chrono::duration<double>(t1 - t0).count() << "s\n";
    }
    {
        std::cout << "== Graph gpu  bfs ==\n";
        
        size_t maxConeSize = 0;
        size_t minConeSize = std::numeric_limits<size_t>::max();
        size_t avgConeSize = 0;
        // ---- Convert your Graph to CSR ----
        size_t N = graph->getNodesCount();
        std::vector<int> rowPtr(N + 1, 0);
        std::vector<int> colIdx;

        for (size_t u = 0; u < N; u++)
        {
            const auto &outEdges = graph->getNode(u)->getOutEdges();
            rowPtr[u] = colIdx.size();
            for (auto &e : outEdges)
            {
                colIdx.push_back(e->getTarget()->getId());
            }
        }
        rowPtr[N] = colIdx.size();
        auto t0 = std::chrono::steady_clock::now();
        bool onlyOnce = false;
        for (const auto& node : graph->getNodes()) {
            if (node->getInEdges().size() == 0) {
                onlyOnce = true;
                size_t coneSize =  bfsFromGraphGPU(rowPtr, colIdx, *graph, node->getId()).size();
                maxConeSize = std::max(maxConeSize, coneSize);
                minConeSize = std::min(minConeSize, coneSize);
                avgConeSize += coneSize;
            }
            if (onlyOnce) break;
        }
        avgConeSize /= graph->getNodesCount();
        std::cout << "| Max cone size: " << maxConeSize << "\n";
        std::cout << "| Min cone size: " << minConeSize << "\n";
        std::cout << "| Avg cone size: " << avgConeSize << "\n";
        auto t1 = std::chrono::steady_clock::now();
        std::cout << "[INFO]: Graph gpu bfs printed in " << std::chrono::duration<double>(t1 - t0).count() << "s\n";
    }
    {
        std::cout << "== Graph dfs parallel do ==\n";
        auto t0 = std::chrono::steady_clock::now();
        size_t maxConeSize = 0;
        size_t minConeSize = std::numeric_limits<size_t>::max();
        size_t avgConeSize = 0;
        bool onlyOnce = false;
        for (const auto& node : graph->getNodes()) {
            if (node->getInEdges().size() == 0) {
                onlyOnce = true;
                size_t coneSize =  parallel_dfs_parallel_do(graph, node).size();
                maxConeSize = std::max(maxConeSize, coneSize);
                minConeSize = std::min(minConeSize, coneSize);
                avgConeSize += coneSize;
            }
            if (onlyOnce) break;
        }
        avgConeSize /= graph->getNodesCount();
        std::cout << "| Max cone size: " << maxConeSize << "\n";
        std::cout << "| Min cone size: " << minConeSize << "\n";
        std::cout << "| Avg cone size: " << avgConeSize << "\n";
        auto t1 = std::chrono::steady_clock::now();
        std::cout << "[INFO]: Graph dfs paralelel do printed in " << std::chrono::duration<double>(t1 - t0).count() << "s\n";
    }
    {
        std::cout << "== Graph bfs parallel ==\n";
        auto t0 = std::chrono::steady_clock::now();
        size_t maxConeSize = 0;
        size_t minConeSize = std::numeric_limits<size_t>::max();
        size_t avgConeSize = 0;
        bool onlyOnce = false;
        for (const auto& node : graph->getNodes()) {
            if (node->getInEdges().size() == 0) {
                onlyOnce = true;
                size_t coneSize =  parallel_bfs(graph, node).size();
                maxConeSize = std::max(maxConeSize, coneSize);
                minConeSize = std::min(minConeSize, coneSize);
                avgConeSize += coneSize;
            }
            if (onlyOnce) break;
        }
        avgConeSize /= graph->getNodesCount();
        std::cout << "| Max cone size: " << maxConeSize << "\n";
        std::cout << "| Min cone size: " << minConeSize << "\n";
        std::cout << "| Avg cone size: " << avgConeSize << "\n";
        auto t1 = std::chrono::steady_clock::now();
        std::cout << "[INFO]: Graph bfs paralelel printed in " << std::chrono::duration<double>(t1 - t0).count() << "s\n";
    }
    {
        std::cout << "== Graph bfs sequential ==\n";
        auto t0 = std::chrono::steady_clock::now();
        size_t maxConeSize = 0;
        size_t minConeSize = std::numeric_limits<size_t>::max();
        size_t avgConeSize = 0;
        bool onlyOnce = false;
        for (const auto& node : graph->getNodes()) {
            if (node->getInEdges().size() == 0) {
                onlyOnce = true;
                size_t coneSize = parallel_bfs(graph, node, true).size();
                maxConeSize = std::max(maxConeSize, coneSize);
                minConeSize = std::min(minConeSize, coneSize);
                avgConeSize += coneSize;
            }
            if (onlyOnce) break;
        }
        avgConeSize /= graph->getNodesCount();
        std::cout << "| Max cone size: " << maxConeSize << "\n";
        std::cout << "| Min cone size: " << minConeSize << "\n";
        std::cout << "| Avg cone size: " << avgConeSize << "\n";
        auto t1 = std::chrono::steady_clock::now();
        std::cout << "[INFO]: Graph bfs sequential printed in " << std::chrono::duration<double>(t1 - t0).count() << "s\n";
    }

    return 0;
}
