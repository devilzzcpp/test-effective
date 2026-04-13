#include "list_builder.h"

#include <memory>
#include <stdexcept>

ListView buildListFromParsed(const std::vector<ParsedNode>& parsedNodes) {
    if (parsedNodes.empty()) {
        return ListView{};
    }

    const std::size_t n = parsedNodes.size();

    //используем unique_ptr для защиты от утечек при исключениях в процессе построения. 
    //после успешной сборки передаём владение наружу через raw ptr.
    std::vector<std::unique_ptr<ListNode>> owned;
    owned.reserve(n);
    std::vector<ListNode*> nodes(n);

    //проход 1: создать узлы и связать prev/next
    for (std::size_t i = 0; i < n; ++i) {
        owned.push_back(std::make_unique<ListNode>());
        nodes[i] = owned.back().get();
        nodes[i]->data = parsedNodes[i].data;
    }
    for (std::size_t i = 0; i < n; ++i) {
        if (i > 0)     nodes[i]->prev = nodes[i - 1];
        if (i < n - 1) nodes[i]->next = nodes[i + 1];
    }

    //валидация randIndex и проход 2: проставить rand
    for (std::size_t i = 0; i < n; ++i) {
        const int32_t idx = parsedNodes[i].randIndex;
        if (idx == -1) {
            nodes[i]->rand = nullptr;
        } else if (idx < 0 || static_cast<std::size_t>(idx) >= n) {
            throw std::runtime_error(
                "node " + std::to_string(i) + ": rand_index " +
                std::to_string(idx) + " is out of range [0, " +
                std::to_string(n - 1) + "]");
        } else {
            nodes[i]->rand = nodes[static_cast<std::size_t>(idx)];
        }
    }

    //передаём владение вызывающему коду через raw pointers
    for (auto& ptr : owned) {
        ptr.release();
    }

    return ListView{nodes.front(), nodes.back(), n};
}
