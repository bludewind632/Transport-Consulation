#pragma once
#ifndef MY_VECTOR_H
#define MY_VECTOR_H

#include <stdexcept>
#include <utility>
#include <climits>

using namespace std;

template <typename T>
class my_vector
{
private:
    T* arr;
    int arrSize;     // 当前元素个数，下标从0开始
    int arrCapacity; // 数组容量

    void expand() {
        if (arrCapacity > INT_MAX / 2) throw length_error("数组容量过大！");
        int newCapacity = (arrCapacity == 0) ? 1 : arrCapacity * 2;
        my_vector<T> tmp(newCapacity);
        for (int i = 0; i < arrSize; i++) {
            tmp.arr[i] = move(arr[i]);
        }
        tmp.arrSize = arrSize;
        swap(tmp); // 交换后，tmp 析构时释放旧数组
    }

public:
    // 默认空容器，预留50个位置
    my_vector() : arrSize(0), arrCapacity(50) {
        arr = new T[arrCapacity];
    }

    // 创建 n 个元素，数字初始化为0，bool初始化为false
    explicit my_vector(int n) : arrSize(n), arrCapacity(n) {
        if (n < 0) throw invalid_argument("元素个数不能为负数！");
        arr = new T[n]{};
    }

    my_vector(int n, const T& val) : my_vector(n) {
        for (int i = 0; i < n; i++) {
            arr[i] = val;
        }
    }

    // 拷贝构造：申请独立的数组，逐个复制元素
    my_vector(const my_vector<T>& other) : my_vector(other.arrCapacity) {
        for (int i = 0; i < other.arrSize; i++) {
            arr[i] = other.arr[i];
        }
        arrSize = other.arrSize;
    }

    ~my_vector() {
        delete[] arr;
    }

    void swap(my_vector<T>& other) {
        std::swap(arr, other.arr);
        std::swap(arrSize, other.arrSize);
        std::swap(arrCapacity, other.arrCapacity);
    }

    my_vector<T>& operator=(const my_vector<T>& other) {
        if (this == &other) return *this;
        my_vector<T> tmp(other);
        swap(tmp);
        return *this;
    }

    void push_back(T val);
    void pop_back();
    void insert(int idx, T val);
    void erase(int idx);

    T& operator[](int idx) {
        if (idx < 0 || idx >= arrSize) throw out_of_range("数组下标越界！");
        return arr[idx];
    }
    const T& operator[](int idx) const {
        if (idx < 0 || idx >= arrSize) throw out_of_range("数组下标越界！");
        return arr[idx];
    }
    T& front() { return (*this)[0]; }
    const T& front() const { return (*this)[0]; }
    T& back() { return (*this)[arrSize - 1]; }
    const T& back() const { return (*this)[arrSize - 1]; }

    T* begin() { return arr; }
    T* end() { return arr + arrSize; }
    const T* begin() const { return arr; }
    const T* end() const { return arr + arrSize; }

    bool empty() const { return arrSize == 0; }
    int size() const { return arrSize; }
    int capacity() const { return arrCapacity; }
    void clear() {
        while (arrSize > 0) pop_back();
    }
};

template <typename T>
void my_vector<T>::push_back(T val) {
    if (arrSize == arrCapacity) expand();
    arr[arrSize] = move(val);
    arrSize++;
}

template <typename T>
void my_vector<T>::pop_back() {
    if (arrSize == 0) throw domain_error("数组内没有元素！");
    arr[arrSize - 1] = T(); // 重置末尾元素，保留数组空间
    arrSize--;
}

template <typename T>
void my_vector<T>::insert(int idx, T val) {
    if (idx < 0 || idx > arrSize) throw out_of_range("插入位置越界！");
    if (arrSize == arrCapacity) expand();

    // 从后往前移，给新元素腾出位置
    for (int i = arrSize; i > idx; i--) {
        arr[i] = move(arr[i - 1]);
    }
    arr[idx] = move(val);
    arrSize++;
}

template <typename T>
void my_vector<T>::erase(int idx) {
    if (idx < 0 || idx >= arrSize) throw out_of_range("删除位置越界！");

    // 从前往后移，覆盖被删除的元素
    for (int i = idx; i < arrSize - 1; i++) {
        arr[i] = move(arr[i + 1]);
    }
    pop_back();
}

#endif // MY_VECTOR_H
