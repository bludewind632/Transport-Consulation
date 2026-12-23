#include <iostream>
#include <cmath>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include "my_vector.h"
#include "my_pair.h"
#include "my_ChainList.h"
#include "TransMap.h"
#include <iomanip>
#include <limits>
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
bool operator>(const Time& tl, const Time& tr) {
    return ((tl.day * 1440 + tl.hour * 60 + tl.minute) > (tr.day * 1440 + tr.hour * 60 + tr.minute));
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
Time operator+(Time tl, Time tr) {
    Time res;
    res.minute = tl.minute + tr.minute;
    if (res.minute >= 60) {
        res.minute -= 60;
        tl.hour++;
    }
    res.hour = tl.hour + tr.hour;
    if (res.hour >= 24) {
        res.hour -= 24;
        tl.day++;
    }
    res.day = tl.day + tr.day;
    return res;
}
// 格式输入 hour:minute,+day
istream& operator>>(istream& in, Time& t) {
    char c1, c2, c3;
    int day, hour, minute;
    if (!(in >> hour >> c1 >> minute >> c2 >> c3 >> day)) return in;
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
    out << line.depart_time << " " << line.arrival_time << " " << line.duration << " "
        << setiosflags(ios_base::showpoint) << line.cost << endl;
    out.fill(' ');
    return out;
}
// <<重载存在问题，line.from只能打印城市编号不能打印城市名称，所以我们不用重载了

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
// O(n), n为cities.size()

// 打印线路信息
void TransMap::printLine(LineNode& line) const {
    // cout << "出发城市|到达城市|班次名|出发时间|到达时间|路程用时|路程票价" << endl;
    cout << setw(10) << cities[line.from] << " " <<  setw(10) << cities[line.to]
        << " " << setw(6) << line.number << " ";
    cout.fill('0');
    cout << line.depart_time << " " << line.arrival_time << " " << line.duration << " "
        << setiosflags(ios_base::showpoint) << line.cost << endl;
    cout.fill(' ');
}

void TransMap::dfs(const int& city_cur_id, const int& city_to_id, Time& arrival_time, my_vector<bool>& vis, my_vector<LineNode>& path, int& cnt) {
    if (city_cur_id == city_to_id) {
        cout << "方案" << ++cnt << ": " << endl;
        double total_cost = 0;
        for (LineNode& line : path) {
            printLine(line);
            total_cost += line.cost;
        }
        cout << "总花费: " << total_cost << endl;
        cout << "总耗时: " << path.back().arrival_time - path.front().depart_time << endl;
        cout << endl;
        return;
    }
    for (LineNode& line : lineList[city_cur_id]) {
        if (vis[line.to] || line.depart_time < arrival_time) {
            continue;
        }
        vis[line.to] = true;
        path.push_back(line);
        dfs(line.to, city_to_id, line.arrival_time, vis, path, cnt);
        path.pop_back();
        vis[line.to] = false;
    }
}
// O(V + E), V = city_num每座城市只访问一次, 递归深度不超过E = line_num每条边也只遍历一次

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
// O(1)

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
// O(n + V + E * E), n是lineList[city_id]链表大小, E是lineList存储的所有边的个数, erase删除又会有时间复杂度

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
        istringstream is(line);
        string city_from, city_to;
        string number;
        Time depart_time, arrival_time;
        Time duration;
        double cost;
        is >> city_from >> city_to >> number >> depart_time >> arrival_time >> duration >> cost;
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
    // 线路信息输入的安全性检查不完善 
}
// O(V), 查找城市ID需要遍历V个城市节点, 头插时间复杂度为O(1)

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
    Time depart_time;
    cout << "请输入起始时间（格式输入）: ";
    cin >> depart_time;
    // Time arrival_time;
    // cout << "请输入到达时间（格式输入）: ";
    // cin >> arrival_time;
    // Time duration = arrival_time - depart_time;
    // double cost;
    // cout << "请输入票价: ";
    // cin >> cost;
    // 只需要起点城市、终点城市、班次和起始时间即可
    LineNode tar;
    tar.from = city_from_id;
    tar.to = city_to_id;
    tar.number = number;
    tar.depart_time = depart_time;
    if (lineList[city_from_id].erase(tar)) {
        line_num--;
        cout << "该线路删除成功！" << endl;
    } else {
        cout << "该线路不存在，删除无效！" << endl;
    }
}
// O(V + n), V为城市节点个数, n为lineList[city_from_id]链表长度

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
        // auto& list = lineList[i];
        // auto it = list.begin();
        // while (it != list.end()) {
        //     cout << *it++ << endl;
        // }
        for (LineNode& line : lineList[i]) {
            printLine(line);
        }
    }
    cout << "总共" << line_num << "条线路，打印完毕！" << endl;
}

void TransMap::inquireLine(const string& city_from, const string& city_to) {
    int city_from_id = cityID(city_from), city_to_id = cityID(city_to);
    if (city_from_id == -1 || city_to_id == -1) {
        cout << "起始城市或目标城市不存在！" << endl;
        return;
    }
    if (city_from_id == city_to_id) {
        cout << "起点和终点相同，查询无效！" << endl;
        return;
    }
    int n = cities.size();
    Time start_time(0, 0, 0);
    my_vector<bool> vis(n);
    vis[city_from_id] = true;
    my_vector<LineNode> path;
    int cnt = 0;
    dfs(city_from_id, city_to_id, start_time, vis, path, cnt);
    if (!cnt) {
        cout << "不存在从城市 " << city_from << " 到城市 " << city_to << " 的路径！" << endl;
    } else {
        cout << "查询完毕，总共有" << cnt << "条路径！" << endl;
    }
}

LineNode& TransMap::inquireLine(const string& city_from, const string& city_to, const string& number) {
    int city_from_id = cityID(city_from), city_to_id = cityID(city_to);
    if (city_from_id == -1 || city_to_id == -1) {
        throw invalid_argument("起始城市或目标城市不存在！");
    }
    if (city_from_id == city_to_id) {
        throw invalid_argument("起点和终点相同，查询无效！");
    }
    for (LineNode& line : lineList[city_from_id]) {
        if (line.to == city_to_id && line.number == number) {
            printLine(line);
            cout << "查询成功！" << endl;
            return line;
        }
    }
    throw runtime_error("查询失败，该路线不存在！");
}

void TransMap::modifyLine(const string& city_from, const string& city_to, const string& number) {
    LineNode& modify_line = inquireLine(city_from, city_to, number);
    cout << "修改从城市 " << city_from << " 到城市 " << city_to << " 的班次为 " << number << " 的路线..." << endl;
    cout << "输入你想要修改的选项: " << endl;
    cout << "a. 修改起始时间（depart_time）" << endl; // 路线耗时不变，arrival_time平移
    cout << "b. 修改到达时间（arrival_time）" << endl; // 修改路线耗时
    cout << "c. 修改票价（cost）" << endl;
    char choice;
    cout << "请输入: ";
    cin >> choice;
    Time depart_time, arrival_time;
    Time old_duration;
    double cost = 0;
    switch (choice) {
    case 'a':
    cout << "您已选择修改起始时间！" << endl; 
    cout << "请输入起始时间（depart_time）: ";
    cin >> depart_time;
    modify_line.depart_time = depart_time;
    modify_line.arrival_time = depart_time + modify_line.duration;
    cout << "起始时间修改成功！" << endl;
    break;
    case 'b':
    cout << "您已选择修改到达时间！" << endl; 
    cout << "请输入到达时间（arrival_time）: ";
    cin >> arrival_time;
    modify_line.arrival_time = arrival_time;
    old_duration = modify_line.duration;
    modify_line.duration = modify_line.arrival_time - modify_line.depart_time;
    cout << "到达时间修改成功！" << endl;
    cout << "路线总耗时从 " << old_duration << " 变为 " << modify_line.duration << endl;
    break;
    case 'c':
    cout << "请输入修改后的票价: ";
    cin >> cost;
    modify_line.cost = cost;
    cout << "票价修改成功！" << endl;
    break;
    default:
    cout << "输入有误，修改失败！" << endl;
    cin.clear();
    break;
    }
}

void TransMap::shortestTimeLine(const string& city_from, const string& city_to) {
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
    // lines: 临时线路编号表, adj: 邻接表，adj[i]存储从城市i出发的线路编号
    my_vector<LineNode> lines;
    my_vector<ChainList<int>> adj(n);
    for (int i = 0; i < n; i++) {
        if (cities[i].empty()) {
            continue;
        }
        for (LineNode& line : lineList[i]) {
            int id = lines.size();
            lines.push_back(line);
            adj[i].push_front(id);
        }
    }
    int m = lines.size();
    my_vector<int> dist(m, INT_MAX); // dist[线路编号], 表示通过该指定线路到达这条线路终点的最短耗时（分钟）
    my_vector<bool> vis(m); // vis[线路编号], 表示当前线路已经访问
    my_vector<int> pre(m, -1); // pre[线路编号], 表示到达当前线路的上一条线路
    // Time start_time(0, 0, 0);
    minHeap<my_pair<double, int>> hp;
    for (int id : adj[city_from_id]) {
        LineNode& line = lines[id];
        // if (line.depart_time < start_time) {
        //     continue;
        // }
        double spend = line.duration.getTotalMinute();
        // 线路入堆
        hp.push_heap({spend, id});
        // 更新dist[id]
        dist[id] = spend;
    }
    int end_id = -1; // 最后一条线路的编号
    while (!hp.empty()) {
        auto [cur_spend, cur_id] = hp.top();
        hp.pop_heap();
        if (vis[cur_id]) {
            continue;
        }
        vis[cur_id] = true;
        LineNode& cur_line = lines[cur_id];
        if (cur_line.to == city_to_id) {
            end_id = cur_id;
            break;
        }
        for (int nxt_id : adj[cur_line.to]) {
            LineNode& nxt_line = lines[nxt_id];
            if (nxt_line.depart_time < cur_line.arrival_time) {
                continue;
            }
            int wait_time = (nxt_line.depart_time - cur_line.arrival_time).getTotalMinute();
            double new_spend = dist[cur_id] + wait_time + nxt_line.duration.getTotalMinute();
            // double new_cost = dist[cur_id] + nxt_line.arrival_time.getTotalMinute() - cur_line.arrival_time.getTotalMinute();
            if (new_spend < dist[nxt_id]) {
                dist[nxt_id] = new_spend;
                pre[nxt_id] = cur_id;
                hp.push_heap({new_spend, nxt_id});
            }
        }
    }
    if (end_id == -1) {
        cout << "目标城市 " << city_to << " 不可达！" << endl;
        return;
    }
    // 路径还原
    ChainList<int> path;
    for (int i = end_id; i != -1; i = pre[i]) {
        path.push_front(i);
    }
    cout << "从城市 " << city_from << " 到城市 " << city_to << "的耗时最短方案: " << endl;
    for (int i : path) {
        printLine(lines[i]);
        // cout << lines[i];
    }
    cout << "总耗时：" << dist[end_id] << " 分钟" << endl;
    cout << "总耗时: " << getTimebyMinute(dist[end_id]) << endl;
}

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
    // lines: 临时线路编号表, adj: 邻接表，adj[i]存储从城市i出发的线路编号
    my_vector<LineNode> lines;
    my_vector<ChainList<int>> adj(n);
    for (int i = 0; i < n; i++) {
        if (cities[i].empty()) {
            continue;
        }
        for (LineNode& line : lineList[i]) {
            int id = lines.size();
            lines.push_back(line);
            adj[i].push_front(id);
        }
    }
    int m = lines.size();
    my_vector<double> dist(m, numeric_limits<double>::infinity()); // dist[线路编号], 表示通过该指定线路到达这条线路终点的最小花费
    my_vector<bool> vis(m); // vis[线路编号], 表示当前线路已经访问
    my_vector<int> pre(m, -1); // pre[线路编号], 表示到达当前线路的上一条线路
    Time start_time(0, 0, 0);
    minHeap<my_pair<double, int>> hp;
    for (int id : adj[city_from_id]) {
        LineNode& line = lines[id];
        if (line.depart_time < start_time) {
            continue;
        }
        double cost = line.cost;
        // 线路入堆
        hp.push_heap({cost, id});
        // 更新dist[id]
        dist[id] = cost;
    }
    int end_id = -1; // 最后一条线路的编号
    while (!hp.empty()) {
        auto [cur_cost, cur_id] = hp.top();
        hp.pop_heap();
        if (vis[cur_id]) {
            continue;
        }
        vis[cur_id] = true;
        LineNode& cur_line = lines[cur_id];
        if (cur_line.to == city_to_id) {
            end_id = cur_id;
            break;
        }
        for (int nxt_id : adj[cur_line.to]) {
            LineNode& nxt_line = lines[nxt_id];
            if (nxt_line.depart_time < cur_line.arrival_time) {
                continue;
            }
            double new_cost = dist[cur_id] + nxt_line.cost;
            if (new_cost < dist[nxt_id]) {
                dist[nxt_id] = new_cost;
                pre[nxt_id] = cur_id;
                hp.push_heap({new_cost, nxt_id});
            }
        }
    }
    if (end_id == -1) {
        cout << "目标城市 " << city_to << " 不可达！" << endl;
        return;
    }
    // 路径还原
    ChainList<int> path;
    for (int i = end_id; i != -1; i = pre[i]) {
        path.push_front(i);
    }
    cout << "从城市 " << city_from << " 到城市 " << city_to << "的最少花费方案: " << endl;
    // double total_cost = 0;
    for (int i : path) {
        printLine(lines[i]);
        // cout << lines[i];
        // total_cost += lines[i].cost;
    }
    cout << "总花费为 " << dist[end_id] << " 元" << endl;
}
// O((2V) + (V + E)+ (3E) + (ElogE) + E*E), E为总的线路数量, 堆操作是ElogE, Dijsktra可能得到E*E

// 还存在一个问题: 同一班车不同日期发车
// line1. 北京到济南G101 day01
// line2. 济南到郑州G101 day01
// line3. 北京到济南G101 day02
// line4. 济南到上海G101 day02
// 中转次数最少会统计成1次，这显然是不对的
// 仅通过number判断是否换乘，可能存在错误
void TransMap::leastTransferLine(const string& city_from, const string& city_to) {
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
    // lines: 临时线路编号表, adj: 邻接表，adj[i]存储从城市i出发的线路编号
    my_vector<LineNode> lines;
    my_vector<ChainList<int>> adj(n);
    for (int i = 0; i < n; i++) {
        if (cities[i].empty()) {
            continue;
        }
        for (LineNode& line : lineList[i]) {
            int id = lines.size();
            lines.push_back(line);
            adj[i].push_front(id);
        }
    }
    int m = lines.size();
    my_vector<int> dist(m, INT_MAX); // dist[线路编号], 表示通过该指定线路到达这条线路终点的最少中转次数
    my_vector<bool> vis(m); // vis[线路编号], 表示当前线路已经访问
    my_vector<int> pre(m, -1); // pre[线路编号], 表示到达当前线路的上一条线路
    Time start_time(0, 0, 0);
    minHeap<my_pair<int, int>> hp; // my_pair<int, int> = 中转次数，线路编号
    for (int id : adj[city_from_id]) {
        LineNode& line = lines[id];
        if (line.depart_time < start_time) {
            continue;
        }
        int shift = 0;
        // 线路入堆
        hp.push_heap({shift, id});
        // 更新dist[id]
        dist[id] = shift;
    }
    int end_id = -1; // 最后一条线路的编号
    while (!hp.empty()) {
        auto [cur_shift, cur_id] = hp.top();
        hp.pop_heap();
        if (vis[cur_id]) {
            continue;
        }
        vis[cur_id] = true;
        LineNode& cur_line = lines[cur_id];
        if (cur_line.to == city_to_id) {
            end_id = cur_id;
            break;
        }
        for (int nxt_id : adj[cur_line.to]) {
            LineNode& nxt_line = lines[nxt_id];
            if (nxt_line.depart_time < cur_line.arrival_time) {
                continue;
            }
            int new_shift = cur_shift + (cur_line.number == nxt_line.number ? 0 : 1);
            if (new_shift < dist[nxt_id]) {
                dist[nxt_id] = new_shift;
                pre[nxt_id] = cur_id;
                hp.push_heap({new_shift, nxt_id});
            }
        }
    }
    if (end_id == -1) {
        cout << "目标城市 " << city_to << " 不可达！" << endl;
        return;
    }
    // 路径还原
    ChainList<int> path;
    for (int i = end_id; i != -1; i = pre[i]) {
        path.push_front(i);
    }
    cout << "从城市 " << city_from << " 到城市 " << city_to << "的中转最少方案: " << endl;
    for (int i : path) {
        printLine(lines[i]);
        // cout << lines[i];
    }
    cout << "总中转次数为 " << dist[end_id] << " 次" << endl;
}
