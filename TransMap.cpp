#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include "my_vector.h"
#include "my_ChainList.h"
#include "TransMap.h"
#include <iomanip>
using namespace std;

Time getTimebyMinute(int minute) {
    int day = minute / 1440;
    minute = minute % 1440;
    int hour = minute / 60;
    minute = minute % 60;
    return Time(hour, minute, day);
}
bool operator < (const Time& tl, const Time& tr) {
    return ((tl.day * 1440 + tl.hour * 60 + tl.minute) < (tr.day * 1440 + tr.hour * 60 + tr.minute));
}
Time operator - (Time tl, Time tr) {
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
        res.hour += 60;
        tl.day--;
    }
    res.day = tl.day - tr.day;
    return res;
}
// 格式输入 hour:minute,+day
istream& operator >> (istream& in, Time& t) {
    char c1, c2, c3;
    int day, hour, minute;
    in >> hour >> c1 >> minute >> c2 >> c3 >> day;
    t.hour = hour;
    t.minute = minute;
    t.day = day;
    return in;
}
ostream& operator << (ostream &out, const Time &time) {
    // 空白用'0'填充
    cout.fill('0');
    out << setw(2) << setiosflags(ios_base::right) <<time.hour << ":" 
        << setw(2) << time.minute << resetiosflags(ios_base::right) 
        << "," << setiosflags(ios_base::showpos) << time.day << resetiosflags(ios_base::showpos);
    cout.fill(' ');
    return out;
} 

bool operator == (const LineNode& ll, const LineNode& lr) {
    
}

// 运算符'<<'重载以美化 LineNode 对象的输入
ostream& operator << (ostream &out, const LineNode &line) {
    cout << "出发城市|到达城市|班次名|出发时间|到达时间|路程用时|路程票价" << endl;
    cout << setw(10) << line.from << " " <<  setw(10) << line.to 
        << " " << setw(6) << line.number << " ";
    cout.fill('0');
    cout << line.depart_time << " " << line.arrvial_time << " " << line.duration << " "
        << setiosflags(ios_base::showpoint) << line.cost << endl;
    cout.fill(' ');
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
    cities[city_id] = ""; // 采用逻辑删除
    city_num--;
    line_num -= lineList[city_id].size();
    lineList[city_id].clear();
    cout << "城市 " << city_name << " 删除成功！" << endl;
}

void TransMap::addLineFromFile(const string& file_name) {
    cout << "开始从 " << file_name << " 中添加线路..." << endl;
    ifstream file(file_name);

    cout << "从 " << file_name << " 中添加线路完毕！" << endl;
}

void TransMap::addLine() {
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
    lineList[city_from_id].insert(0, LineNode(city_from_id, city_to_id, number, depart_time, arrival_time, duration, cost));
    line_num++;
}

void TransMap::eraseLine() {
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
    Time arrival_time;
    cout << "请输入起始时间（格式输入）: ";
    cin >> depart_time;
    cout << "请输入到达时间（格式输入）: ";
    cin >> arrival_time;
    Time duration = arrival_time - depart_time;
    double cost;
    cout << "请输入票价: ";
    cin >> cost;
    lineList[city_from_id].erase(LineNode(city_from_id, city_to_id, number, depart_time, arrival_time, duration, cost));
    line_num--;
}

void TransMap::showAllCities() {}
void TransMap::showAllLines() {}
void TransMap::shortestTimeLine() {}
void TransMap::minimalCostLine() {}
void TransMap::leastTransferLine() {}