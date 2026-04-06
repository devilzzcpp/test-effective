#pragma once

#include "../model/list_node.h"

#include <vector>

std::vector<ListNode*> collectNodesInOrder(const ListView& list);
bool areListsEquivalent(const ListView& a, const ListView& b);
void freeList(ListView& list);
