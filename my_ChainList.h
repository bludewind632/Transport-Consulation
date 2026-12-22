#pragma once
#ifndef MY_CHAINLIST_H
#define MY_CHAINLIST_H

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

using namespace std;

// 链表节点
template <typename T>
struct ListNode
{
    T val;
    ListNode<T>* next;
    ListNode() : val(), next(nullptr) {}
    ListNode(const T& v, ListNode<T>* nxt = nullptr) : val(v), next(nxt) {}
};


// 合并
template <typename T>
ListNode<T>* merge(ListNode<T>* n1, ListNode<T>* n2) {
    ListNode<T>* dummy = new ListNode<T>(T{});
    ListNode<T>* cur = dummy;
    while (n1 && n2) {
        if (n1->val < n2->val) {
            cur->next = n1;  
            n1 = n1->next;
            cur = cur->next;
        } else{
            cur->next = n2;
            n2 = n2->next;
            cur = cur->next;
        }
    }

    if (!n1) {
        cur->next = n2;
    } else {
        cur->next = n1;
    }
    ListNode<T>* head = dummy->next;
    delete dummy;
    return head;
}
// Time : O(n), n为len(链表1)+len(链表2)
// Memo : O(1)

// 归并排序
template <typename T>
ListNode<T>* sortList(ListNode<T>* head) {
    if (!head || !head->next) {
        return head;
    }
    ListNode<T>* slow = head, *fast = head->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode<T>* mid = slow->next;
    slow->next = nullptr;
    ListNode<T>* left = sortList(head);
    ListNode<T>* right = sortList(mid);
    head = merge(left, right);
    return head;
}
// Time : O(nlogn)
// Memo : O(logn)

// 链表定义
template <typename T>
class ChainList
{
private:
    ListNode<T>* head;
    int listSize;
public:
    ChainList() : head(nullptr), listSize(0) {}
    ChainList(const T* arr, int n) : head(nullptr), listSize(n) {
        if (n < 0) {
            throw invalid_argument("the listSize must >= 0!");
        }
        if (n == 0) return;
        if (arr == nullptr) throw invalid_argument("数组指针不能为空！");

        try {
            head = new ListNode<T>(arr[0]);
            ListNode<T>* cur = head;
            for (int i = 1; i < n; i++) {
                cur->next = new ListNode<T>(arr[i]);
                cur = cur->next;
            }
        } catch (...) {
            // 构造失败时，释放已经创建的节点
            clear();
            throw;
        }
    }
    // 深拷贝
    ChainList(const ChainList& other) : head(nullptr), listSize(other.listSize) {
        if (other.head == nullptr) return;

        try {
            const ListNode<T>* copied = other.head;
            head = new ListNode<T>(copied->val);
            ListNode<T>* cur = head;
            copied = copied->next;
            while (copied) {
                cur->next = new ListNode<T>(copied->val);
                copied = copied->next;
                cur = cur->next;
            }
        } catch (...) {
            clear();
            throw;
        }
    }
    void swap(ChainList& other) noexcept {
        std::swap(head, other.head);
        std::swap(listSize, other.listSize);
    }
    // 拷贝赋值：先深拷贝，再交换，由 tmp 析构时释放原链表
    ChainList& operator=(const ChainList& other) {
        if (this == &other) return *this;
        ChainList tmp(other);
        swap(tmp);
        return *this;
    }
    // 移动构造
    ChainList(ChainList&& other) noexcept
        : head(nullptr), listSize(0) {
        swap(other);
    }
    // 移动赋值
    ChainList& operator=(ChainList&& other) noexcept {
        if (this == &other) return *this;

        clear();
        swap(other);

        return *this;
    }
    ~ChainList() {
        clear();
    }

    void insert(int idx, const T& val);
    bool erase(const T& val);
    void reverse();
    void sort();
    int find(const T& val) const;
    void output() const;
    int size() const { return listSize; }
    bool empty() const { return listSize == 0; }
    void clear();
    // 新增头插接口
    void push_front(const T& val) {
        insert(0, val);
    }
    T& front() {
        if (empty()) {
            throw domain_error("链表为空！");
        }
        return head->val;
    }
    const T& front() const {
        if (empty()) {
            throw domain_error("链表为空！");
        }
        return head->val;
    }
    
    class iterator;
    class const_iterator;
    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;
};

// 普通迭代器
template <typename T>
class ChainList<T>::iterator
{
private:
    ListNode<T>* node;
    void check() const {
        if (node == nullptr) throw out_of_range("链表迭代器已到达末尾！");
    }
public:
    iterator(ListNode<T>* node) : node(node) {}

    T& operator*() const {
        check();
        return node->val;
    }
    T* operator->() const {
        check();
        return &node->val;
    }

    iterator& operator++() {
        check();
        node = node->next;
        return *this;
    }
    iterator operator++(int) {
        auto old = *this;
        ++(*this);
        return old;
    }

    bool operator==(const iterator& other) const {
        return node == other.node;
    }
    bool operator!=(const iterator& other) const {
        return node != other.node;
    }
};

// 常量迭代器，只能读取元素
template <typename T>
class ChainList<T>::const_iterator
{
private:
    const ListNode<T>* node;
    void check() const {
        if (node == nullptr) throw out_of_range("链表迭代器已到达末尾！");
    }
public:
    const_iterator(const ListNode<T>* node) : node(node) {}

    const T& operator*() const {
        check();
        return node->val;
    }
    const T* operator->() const {
        check();
        return &node->val;
    }

    const_iterator& operator++() {
        check();
        node = node->next;
        return *this;
    }
    const_iterator operator++(int) {
        auto old = *this;
        ++(*this);
        return old;
    }

    bool operator==(const const_iterator& other) const {
        return node == other.node;
    }
    bool operator!=(const const_iterator& other) const {
        return node != other.node;
    }
};

template <typename T>
typename ChainList<T>::iterator ChainList<T>::begin() {
    return head;
}
template <typename T>
typename ChainList<T>::iterator ChainList<T>::end() {
    return nullptr;
}
template <typename T>
typename ChainList<T>::const_iterator ChainList<T>::begin() const {
    return head;
}
template <typename T>
typename ChainList<T>::const_iterator ChainList<T>::end() const {
    return nullptr;
}

// int operator-(const ChainList::iterator& a, const ChainList::iterator& b) {
//     if (a == b) return 0;
//     int dist = 0;
//     auto it = b;
//     while (it != a && it != ChainList::iterator(nullptr)) {
//         it++;
//         dist++;
//     }
//     if (dist == 0) {
//         throw invalid_argument("Not valid!");
//     }
//     return dist;
// }

// ChainList::iterator operator+(ChainList::iterator a, int dist) {
//     if (dist == 0) {
//         return a;
//     }
//     for (int i = 0; i < dist; i++) {
//         a.node = a.node->next;
//     }
//     return a;
// }


// 插入
template <typename T>
void ChainList<T>::insert(int idx, const T& val) {
    // 范围判断
    if (idx < 0 || idx > listSize) {
        ostringstream os;
        os << "The idx must be >= 0 && <= " << listSize << endl;
        throw invalid_argument(os.str());
    }

    if (idx == 0) {
        ListNode<T>* newNode = new ListNode<T>(val, head);
        head = newNode;
        listSize++;
        return;
    }
    ListNode<T>* pre = nullptr;
    ListNode<T>* cur = head;
    for (int i = 0; i < idx; i++) {
        pre = cur;
        cur = cur->next;
    }
    ListNode<T>* newNode = new ListNode<T>(val, cur);
    pre->next = newNode;
    listSize++;
}

// 删除
template <typename T>
bool ChainList<T>::erase(const T& val) {
    // 这个检查链表是否为空的逻辑其实没必要
    if (listSize == 0) {
        return false;
    }
    // 头节点单独判断
    if (head->val == val) {
        ListNode<T>* old = head;
        head = head->next;
        // 记得删除旧节点
        delete old;
        listSize--;
        return true;
    }
    
    ListNode<T>* pre = nullptr;
    ListNode<T>* cur = head;
    while (cur && cur->val != val) {
        pre = cur;
        cur = cur->next;
    }
    
    if (!cur) {
        return false;
    }
    pre->next = cur->next;
    delete cur;
    listSize--;
    return true;
}

// 反转
template <typename T>
void ChainList<T>::reverse() {
    if (listSize <= 1) return;
    ListNode<T>* pre = nullptr;
    ListNode<T>* cur = head;

    while (cur) {
        ListNode<T>* tmp = cur->next;
        cur->next = pre;
        pre = cur;
        cur = tmp;
    }

    head = pre;
}

// 查找
template <typename T>
int ChainList<T>::find(const T& val) const {
    ListNode<T>* cur = head;
    int idx = 0;
    while (cur && cur->val != val) {
        cur = cur->next;
        idx++;
    }
    if (idx == listSize) return -1;
    return idx;
}

// 输出
template <typename T>
void ChainList<T>::output() const {
    ListNode<T>* cur = head;
    while (cur) {
        cout << cur->val << " ";
        cur = cur->next;
    }
    cout << endl;
}


// 清空
template <typename T>
void ChainList<T>::clear() {
    ListNode<T>* cur = head;
    while (cur) {
        ListNode<T>* tmp = cur->next;
        delete cur;
        cur = tmp;
    }
    head = nullptr;
    listSize = 0;
}

// 排序
template <typename T>
void ChainList<T>::sort() {
    head = sortList(head);
}

#endif // MY_CHAINLIST_H
