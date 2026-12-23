#pragma once
#ifndef TRANSMAP_H
#define TRANSMAP_H

#include <iostream>
#include <stdexcept>
#include "my_vector.h"
#include "my_minHeap.h"
#include "my_ChainList.h"
using namespace std;

struct Time {
    // 时间格式: hour:minute,+day
    // 示例: 20:00,+1 表示 第一天晚上20点
    int hour;
    int minute;
    int day;

    Time (const int h=0, const int min=0, const int d=0) : hour(h), minute(min), day(d) {}
    Time (const Time &obj) : hour(obj.hour), minute(obj.minute), day(obj.day) {}
    void swap (Time &lt, Time &rt) {
        std::swap (lt.day, rt.day);
        std::swap (lt.hour, rt.hour);
        std::swap (lt.minute, rt.minute);
    }
    Time& operator=(Time robj) {
        swap(*this, robj);
        return *this;
    }
    bool operator==(const Time& obj) const =default;
    int getTotalMinute () const {
        return this->day * 1440 + this->hour * 60 + this->minute;
    }
};
Time getTimebyMinute(int minute);
bool operator<(const Time& tl, const Time& tr);
Time operator-(Time tl, Time tr);
Time operator+(Time tl, Time tr);
istream& operator>>(istream& in, Time& t);
ostream& operator<<(ostream& out, const Time& t);

struct LineNode {
    int from; // 起始城市编号
    int to; // 目标到达城市编号
    string number; // 班次编号
    Time depart_time; // 出发时间
    Time arrival_time; // 到达时间
    Time duration; // 用时
    double cost; // 票价（花费）
};
bool operator==(const LineNode& ll, const LineNode& lr);
ostream& operator<<(ostream& out, const LineNode& line);

class TransMap
{
private:
    int city_num = 0;
    int line_num = 0;
    my_vector<ChainList<LineNode>> lineList;
    my_vector<string> cities; // cities[i] = "城市名称"
    // bool exist(const string& city_name);
    int cityID(const string& city_name);
    void printLine(LineNode& line) const;
    void dfs(const int& city_cur_id, const int& city_to_id, Time& arrival_time, my_vector<bool>& vis, my_vector<LineNode>& path, int& cnt);
public:
    void addCityFromFile(const string& file_name);
    void addCity(const string& city_name);
    void eraseCity(const string& city_name);
    
    void addLineFromFile(const string& file_name);
    void addLine();
    void eraseLine();

    void showAllCities();
    void showAllLines();
    void inquireLine(const string& city_from, const string& city_to);
    LineNode& inquireLine(const string& city_from, const string& city_to, const string& number);
    void modifyLine(const string& city_from, const string& city_to, const string& number);

    void shortestTimeLine(const string& city_from, const string& city_to);
    void minimalCostLine(const string& city_from, const string& city_to);
    void leastTransferLine(const string& city_from, const string& city_to);

};

#endif // TRANSMAP_H
