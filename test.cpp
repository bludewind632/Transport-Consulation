// 全国交通咨询模拟
/**
 * 全国城市交通图(Transport Map): 邻接链表
 * 边(line), 点(city)
 * 列车时刻表(Train Schedule): 
 * 飞机航班表(Flight Schedule): starting station and departure time, terminal station and arrival time,
 * 
 */

#include <iostream>
#include <iomanip>
using namespace std;
int main() {
    cout << "出发城市|到达城市|班次名|出发时间|到达时间|路程用时|路程票价" << endl;
    cout << setw(10) << "上海" << setw(10) << "北京" << setw(6) << "K108" << endl;
    cout << "xucanxucanxucan" << endl;
    cout << "城市编号|城市名称|出发线路数量" << endl;
    cout << setw(7) << 5 << setw(10) << "济南"  << setw(10) << 33 << endl;
    return 0;
}