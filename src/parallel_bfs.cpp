#include "graph.h"
#include <tbb/tbb.h>
#include <atomic>
#include <vector>
#include <iostream>

using namespace tbb;

std::vector<std::shared_ptr<Node>> 
parallel_bfs(const Graph *g, const std::shared_ptr<Node>& start, bool forceNoParallel) {
    std::vector<std::atomic<char>> visited(g->getNodesCount());
    for (size_t i = 0; i < g->getNodesCount(); ++i)
        visited[i].store(0);

    std::vector<size_t> frontier;
    frontier.push_back(start->getId());
    visited[start->getId()].store(1);
    std::vector<std::shared_ptr<Node>> order;
    order.reserve(g->getNodesCount());
    order.push_back(start);
    while (!frontier.empty()) {
        concurrent_vector<size_t> nextConcurrentNodes;
        if (forceNoParallel) {
            for (int u : frontier) {
                const std::shared_ptr<Node> &node = g->getNode(u);
                for (const auto &edge : node->getOutEdges()) {
                    size_t v = edge->getTarget()->getId();
                    if (visited[v].exchange(1) == 0) {
                        nextConcurrentNodes.push_back(v);
                    }
                }
            }
        } else {
            parallel_for(size_t(0), 
                        frontier.size(), 
                        [&](size_t idx) {
                            size_t u = frontier[idx];
                            const std::shared_ptr<Node>& node = g->getNode(u);
                            for (const auto& edge : node->getOutEdges()) {
                                size_t v = edge->getTarget()->getId();
                                if (visited[v].exchange(1) == 0) {
                                    nextConcurrentNodes.push_back(v);
                                }    
                            } 
                        });
        }
        frontier.clear();
        frontier.reserve(nextConcurrentNodes.size());
        for (int v : nextConcurrentNodes) {
            frontier.push_back(v);
            order.push_back(g->getNode(v));
        }
    }
    return order;
}
