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


/**
 * 目前来讲最核心的三个操作:
 * 1. 查询最少花费路径
 * 花费最少需要考虑时间上的可行性
 * 比如北京-->济南-->上海，可能G101花费少于G102花费，但是G101抵达时间为20:00，G102抵达时间为15:00，济南-->上海的花费最少班次为K307，是16:00发车，如果你坐G101就赶不上了
 * 2. 查询耗时最短路径
 * 未明确出发时间，从全局中找最短耗时路径
 * 可能要两天后才发车类似
 * 3. 查询中转最少路径
 * 
 */