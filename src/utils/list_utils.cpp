#include "list_utils.h"

#include <unordered_map>

std::vector<ListNode*> collectNodesInOrder(const ListView& list) {
    std::vector<ListNode*> nodes;
    nodes.reserve(list.count);
    // проход по next гарантирует правильный порядок, даже если rand создаёт сложные связи
    for (ListNode* cur = list.head; cur != nullptr; cur = cur->next) {
        nodes.push_back(cur);
    }
    return nodes;
}

bool areListsEquivalent(const ListView& a, const ListView& b) {
    if (a.count != b.count) {
        return false;
    }

    const auto nodesA = collectNodesInOrder(a);
    const auto nodesB = collectNodesInOrder(b);

    //строим map node* -> index для каждого списка
    std::unordered_map<const ListNode*, std::size_t> idxA, idxB;
    for (std::size_t i = 0; i < nodesA.size(); ++i) idxA[nodesA[i]] = i;
    for (std::size_t i = 0; i < nodesB.size(); ++i) idxB[nodesB[i]] = i;

    for (std::size_t i = 0; i < nodesA.size(); ++i) {
        if (nodesA[i]->data != nodesB[i]->data) {
            return false;
        }

        //сравниваем rand как индексы (не как адреса)
        const bool aRandNull = (nodesA[i]->rand == nullptr);
        const bool bRandNull = (nodesB[i]->rand == nullptr);
        if (aRandNull != bRandNull) {
            return false;
        }
        if (!aRandNull) {
            if (idxA.at(nodesA[i]->rand) != idxB.at(nodesB[i]->rand)) {
                return false;
            }
        }
    }

    return true;
}

void freeList(ListView& list) {
    ListNode* cur = list.head;
    while (cur != nullptr) {
        ListNode* next = cur->next;
        delete cur;
        cur = next;
    }
    list.head  = nullptr;
    list.tail  = nullptr;
    list.count = 0;
}
