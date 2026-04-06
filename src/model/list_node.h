#pragma once

#include <cstddef>
#include <string>

struct ListNode {
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* rand = nullptr;
    std::string data;
};

struct ListView {
    ListNode* head = nullptr;
    ListNode* tail = nullptr;
    std::size_t count = 0;
};
