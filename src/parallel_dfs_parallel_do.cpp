#include "graph.h"
#include <tbb/tbb.h>
#include <atomic>
#include <mutex>
#include <vector>
#include <iostream>

using namespace tbb;

void dfs_task(const Graph *g,
              const std::shared_ptr<Node>& u,
              std::vector<std::atomic<char>>& visited,
              std::vector<std::shared_ptr<Node>>& result,
              std::mutex& result_mtx,
              tbb::task_group& tg)
{
    // record visit (optional)
    {
        std::lock_guard<std::mutex> lk(result_mtx);
        result.push_back(u);
    }

    for (const auto& edge : u->getOutEdges()) {
        std::shared_ptr<Node> v = edge->getTarget();
        if (visited[v->getId()].exchange(1) == 0) {
            // spawn a new task
            tg.run([&g, v, &visited, &result, &result_mtx, &tg](){
                dfs_task(g, v, visited, result, result_mtx, tg);
            });
        }
    }
}

std::vector<std::shared_ptr<Node>> 
parallel_dfs_parallel_do(const Graph *g, const std::shared_ptr<Node>& start) {
    std::vector<std::atomic<char>> visited(g->getNodesCount());
    for (size_t i = 0; i < g->getNodesCount(); ++i)
        visited[i].store(0);

    std::vector<std::shared_ptr<Node>> result; 
    result.reserve(g->getNodesCount());
    std::mutex result_mtx;

    visited[start->getId()].store(1);

    tbb::task_group tg;

    // Root task
    tg.run([&](){
        dfs_task(g, start, visited, result, result_mtx, tg);
    });

    tg.wait();  // wait for all tasks to finish
    return result;
}
