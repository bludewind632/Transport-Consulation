#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include "my_vector.h"
#include "my_ChainList.h"
#include "TransMap.h"
#include <iomanip>
#include <limits>
#include <cmath>
using namespace std;

Time getTimebyMinute(int minute) {
    int day = minute / 1440;
    minute = minute % 1440;
    int hour = minute / 60;
    minute = minute % 60;
    return Time(hour, minute, day);
}
bool operator<(const Time& tl, const Time& tr) {
    return ((tl.day * 1440 + tl.hour * 60 + tl.minute) < (tr.day * 1440 + tr.hour * 60 + tr.minute));
}
Time operator-(Time tl, Time tr) {
    if (tl < tr) {
        throw invalid_argument("tl < tr, 相减为负数！");
    }
    Time res;
    res.minute = tl.minute - tr.minute;
    if (res.minute < 0) {
        res.minute += 60;
        tl.hour--;
    }
    res.hour = tl.hour - tr.hour;
    if (res.hour < 0) {
        res.hour += 24;
        tl.day--;
    }
    res.day = tl.day - tr.day;
    return res;
}
// 格式输入 hour:minute,+day
istream& operator>>(istream& in, Time& t) {
    char c1, c2, c3;
    int day, hour, minute;
    in >> hour >> c1 >> minute >> c2 >> c3 >> day;
    t.hour = hour;
    t.minute = minute;
    t.day = day;
    return in;
}
ostream& operator<<(ostream &out, const Time &time) {
    // 空白用'0'填充
    out.fill('0');
    out << setw(2) << setiosflags(ios_base::right) <<time.hour << ":" 
        << setw(2) << time.minute << resetiosflags(ios_base::right) 
        << "," << setiosflags(ios_base::showpos) << time.day << resetiosflags(ios_base::showpos);
    out.fill(' ');
    return out;
}
// bool operator == (const Time& tl, const Time& tr) {
//     return (tl.day == tr.day) && (tl.hour == tr.hour) && (tl.minute == tr.minute);
// }
// 直接内置到结构体中

// LineNode==重载（路线比较相等）
bool operator==(const LineNode& ll, const LineNode& lr) {
    return (ll.from == lr.from) && (ll.to == lr.to) && (ll.number == lr.number) && (ll.depart_time == lr.depart_time);
}
// 运算符'<<'重载以美化 LineNode 对象的输入
ostream& operator<<(ostream &out, const LineNode &line) {
    // cout << "出发城市|到达城市|班次名|出发时间|到达时间|路程用时|路程票价" << endl;
    out << setw(10) << line.from << " " <<  setw(10) << line.to 
        << " " << setw(6) << line.number << " ";
    out.fill('0');
    out << line.depart_time << " " << line.arrvial_time << " " << line.duration << " "
        << setiosflags(ios_base::showpoint) << line.cost << endl;
    out.fill(' ');
    return out;
}

// bool TransMap::exist(const string& city_name) {
//     for (int i = 0; i < cities.size(); i++) {
//         if (city_name == cities[i]) {
//             return true;
//         }
//     }
//     return false;
// }
// 查询城市编号，如果不存在返回-1
int TransMap::cityID(const string& city_name) {
    for (int i = 0; i < cities.size(); i++) {
        if (city_name == cities[i]) {
            return i;
        }
    }
    return -1;
}

void TransMap::addCityFromFile(const string& file_name) {
    cout << "开始从 " << file_name << " 中添加城市..." << endl;
    ifstream file(file_name);
    if (!file.is_open()) {
        throw runtime_error("文件打开失败！");
    }
    string line;
    while (getline(file, line)) {
        istringstream is(line);
        string name;
        if (is >> name) {
            addCity(name);
        }
    }
    cout << "从 " << file_name << " 中添加城市完毕！" << endl;
    file.close();
}

void TransMap::addCity(const string& city_name) {
    if (cityID(city_name) != -1) {
        cout << "城市 " << city_name << " 已存在，无需重复添加！" << endl;
        return;
    }
    cities.push_back(city_name);
    lineList.push_back(ChainList<LineNode>());
    city_num++;
    cout << "城市 " << city_name << " 添加成功！" << endl;
}

void TransMap::eraseCity(const string& city_name) {
    int city_id = cityID(city_name);
    if (city_id == -1) {
        cout << "城市 " << city_name << " 不存在，无需删除！" << endl;
        return;
    }
    // 删除出边
    line_num -= lineList[city_id].size();
    lineList[city_id].clear();
    // 删除入边
    for (int i = 0; i < lineList.size(); i++) {
        if (i == city_id) {
            continue;
        }
        auto& list = lineList[i];
        auto it = list.begin();
        while (it != list.end()) {
            if (it->to == city_id) {
                list.erase(*(it++));
                line_num--;
            }
            else {
                it++;
            }
        }
    }
    // 删除该城市
    cities[city_id] = ""; // 采用逻辑删除
    city_num--;
    cout << "城市 " << city_name << " 删除成功！" << endl;
}

void TransMap::addLineFromFile(const string& file_name) {
    cout << "开始从 " << file_name << " 中添加线路..." << endl;
    ifstream file(file_name);
    if (!file.is_open()) {
        throw runtime_error("文件打开失败！");
    }
    // 读取第一行目录 "出发城市|到达城市|班次名|出发时间|到达时间|路程用时|路程票价"
    string catalogue;
    getline(file, catalogue);

    string line;
    while (getline(file, line)) {
        string city_from, city_to;
        string number;
        Time depart_time, arrival_time;
        Time duration;
        double cost;
        cin >> city_from >> city_to >> number >> depart_time >> arrival_time >> duration >> cost;
        int city_from_id = cityID(city_from);
        if (city_from_id == -1) {
            cout << "城市 " << city_from << " 不存在，请先添加该城市！" << endl;
            return;
        }
        int city_to_id = cityID(city_to);
        if (city_to_id == -1) {
            cout << "城市 " << city_to << " 不存在，请先添加该城市！" << endl;
            return;
        }
        // 如果重复添加同一条线路怎么办？
        lineList[city_from_id].push_front(LineNode(city_from_id, city_to_id, number, depart_time, arrival_time, duration, cost));
        line_num++;
    }
    cout << "从 " << file_name << " 中添加线路完毕！" << endl;
    file.close();
}

void TransMap::addLine() {
    cout << "正在添加路线..." << endl;
    string city_from;
    cout << "请输入起始城市: ";
    cin >> city_from;
    int city_from_id = cityID(city_from);
    if (city_from_id == -1) {
        cout << "城市 " << city_from << " 不存在，请先添加该城市！" << endl;
        return;
    }
    string city_to;
    cout << "请输入目标城市: ";    
    cin >> city_to;
    int city_to_id = cityID(city_to);
    if (city_to_id == -1) {
        cout << "城市 " << city_to << " 不存在，请先添加该城市！" << endl;
        return;
    }
    string number;
    cout << "请输入班次: ";
    cin >> number;
    Time depart_time;
    Time arrival_time;
    cout << "请输入起始时间（格式输入）: ";
    cin >> depart_time;
    cout << "请输入到达时间（格式输入）: ";
    cin >> arrival_time;
    Time duration = arrival_time - depart_time;
    double cost;
    cout << "请输入票价: ";
    cin >> cost;
    lineList[city_from_id].push_front(LineNode(city_from_id, city_to_id, number, depart_time, arrival_time, duration, cost));
    line_num++;
    cout << "该路线添加成功！" << endl; 
}

void TransMap::eraseLine() {
    cout << "正在删除路线..." << endl;
    string city_from;
    cout << "请输入起始城市: ";
    cin >> city_from;
    int city_from_id = cityID(city_from);
    if (city_from_id == -1) {
        cout << "城市 " << city_from << " 不存在，删除无效！" << endl;
        return;
    }
    string city_to;
    cout << "请输入目标城市: ";    
    cin >> city_to;
    int city_to_id = cityID(city_to);
    if (city_to_id == -1) {
        cout << "城市 " << city_to << " 不存在，删除无效！" << endl;
        return;
    }
    string number;
    cout << "请输入班次: ";
    cin >> number;
    // Time depart_time;
    // Time arrival_time;
    // cout << "请输入起始时间（格式输入）: ";
    // cin >> depart_time;
    // cout << "请输入到达时间（格式输入）: ";
    // cin >> arrival_time;
    // Time duration = arrival_time - depart_time;
    // double cost;
    // cout << "请输入票价: ";
    // cin >> cost;
    // 只需要起点城市、终点城市和班次即可
    LineNode tar;
    tar.from = city_from_id;
    tar.to = city_to_id;
    tar.number = number;
    if (lineList[city_from_id].erase(tar)) {
        line_num--;
        cout << "该线路删除成功！" << endl;
    } else {
        cout << "该线路不存在，删除无效！" << endl;
    }
}

void TransMap::showAllCities() {
    if (city_num == 0) {
        cout << "当前交通图中没有城市！" << endl;
        return;
    }
    cout << "城市信息表: " << endl;
    cout << "城市编号|城市名称|出发线路数量" << endl;
    for (int i = 0; i < cities.size(); i++) {
        if (!cities[i].empty()) {
            cout << setw(7) << i << setw(10) << cities[i]  << setw(10) << lineList[i].size() << endl;
        }
    }
    cout << "总共" << city_num << "个城市，打印完毕！" << endl;
}
void TransMap::showAllLines() {
    if (line_num == 0) {
        cout << "当前交通图中没有线路！" << endl;
        return;
    }
    cout << "交通线路信息表: " << endl;
    cout << "出发城市|到达城市|班次名|出发时间|到达时间|路程用时|路程票价" << endl;
    for (int i = 0; i < lineList.size(); i++) {
        auto& list = lineList[i];
        auto it = list.begin();
        while (it != list.end()) {
            cout << *it++ << endl;
        }
        cout << endl;
    }
    cout << "总共" << line_num << "个城市，打印完毕！" << endl;
}

void TransMap::inquireLine(const string& from_city, const string& to_city, const string& number) {}
void TransMap::shortestTimeLine(const string& city_from, const string& city_to) {

}

struct PathNode {
    int city_pre = -1;
    LineNode line;
};
struct HeapNode {

};

void TransMap::minimalCostLine(const string& city_from, const string& city_to) {
    int city_from_id = cityID(city_from);
    int city_to_id = cityID(city_to);
    if (city_from_id == -1 || city_to_id == -1) {
        cout << "起始城市或目标城市不存在！" << endl;
        return;
    }
    if (city_from_id == city_to_id) {
        cout << "起点和终点相同，无需乘车！" << endl;
        return;
    }

    int n = cities.size();
    my_vector<double> dist(n, numeric_limits<double>::infinity());
    my_vector<bool> vis(n);
    my_vector<int> pre(n);
    minHeap<pair<double, int>> hp;
    dist[city_from_id] = 0;
    hp.push_heap({0, city_from_id});
    while (!hp.empty()) {
        auto [cost, id] = hp.top();
        hp.pop_heap();
        if (vis[id]) continue;
        vis[id] = true;
        if (id == city_to_id) break;

        for (const auto& line : lineList[id]) {
            int to = line.to;
            double new_cost = cost + line.cost;
            if (new_cost < dist[to]) {
                dist[to] = new_cost;
                pre[to] = {id, line};
                hp.push_heap({new_cost, to});
            }
        }
    }

    
}
void TransMap::leastTransferLine(const string& city_from, const string& city_to) {

}
