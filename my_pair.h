#pragma once
#ifndef MY_PAIR_H
#define MY_PAIR_H

template<typename K, typename V>
class my_pair
{
public:
    K first;
    V second;

    my_pair() : first(), second() {}
    my_pair(const K& a, const V& b) : first(a), second(b) {}

    // 先比较 first，若两者等价，再比较 second
    bool operator<(const my_pair& other) const {
        if (first < other.first) return true;
        if (other.first < first) return false;
        return second < other.second;
    }
    bool operator>(const my_pair& other) const {
        return other < *this;
    }
    bool operator<=(const my_pair& other) const {
        return !(other < *this);
    }
    bool operator>=(const my_pair& other) const {
        return !(*this < other);
    }
    bool operator==(const my_pair& other) const {
        return first == other.first && second == other.second;
    }
    bool operator!=(const my_pair& other) const {
        return !(*this == other);
    }
};

#endif // MY_PAIR_H
