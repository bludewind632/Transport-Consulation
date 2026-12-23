#include <iostream>
#include "TransMap.h"
using namespace std;

constexpr string ACCOUNT = "xucan";
constexpr string PASSWORD = "202500130106";

TransMap graphT;
TransMap graphF;

void AdminOp();
bool login();
void UserOp();

int main() {
    cout << "欢迎进入全国交通资讯系统！" << endl;
    cout << " __________ ________ __          ___     __ _______  ________ ________ ________ __________" << endl;
    cout << "/___  ____// ===== //  \\        / * |   / // _____/ /  ^_^  // ____  // ===== //___  ____/" << endl;
    cout << "   / /    /_=====_// /\\ \\      / /| |  / / \\ \\     /  _____// /   / //_=====_/    / /" << endl;
    cout << "  / /    / / \\    / /__\\ \\    / / | | / /   \\ \\   /  /     / / * / // / \\        / /" << endl;
    cout << " / /    / / \\ \\  / ______ \\  / /  | |/ /_____\\ \\ /  /     / /___/ // / \\ \\      / /" << endl;
    cout << "/_/    /_/   \\_\\/_/      \\_\\/_/   |___//_______//__/     /_______//_/   \\_\\    /_/" << endl;
    //  __________ ________ _____      ___     __ _________  ________ ________ ________ __________
    // /___   ___// ===== // __  |    / * |   / // _______/ /  ^_^  // ____  // ===== //___   ___/
    //    /  /   /_=====_// /  | |   / /| |  / / \ \       /  _____// /   / //_=====_/    /  /
    //   /  /   / / \    / /___| |  / / | | / /    \ \    /  /     / / * / // / \        /  /
    //  /  /   / / \ \  / _____  | / /  | |/ /_______\ \ /  /     / /___/ // / \ \      /  /
    // /__/   /_/   \_\/_/     |_|/_/   |___//_________//__/     /_______//_/   \_\    /__/
    int identity = 0;
    while (identity != -1) {
        cout << "请输入您的身份: " << endl;
        cout << "1.管理员(Admin)  2.用户(User)" << endl; // 管理员进行编辑，用户进行查询
        cout << "请输入数字(-1表示exit): ";
        cin >> identity; 
        if (identity == -1) {
            break;
        }
        switch(identity) {
            case 1:
            AdminOp();
            break;
            case 2:
            UserOp();
            break;
            default:
            cout << "输入不合法！请重新输入" << endl;
            break;
        }
    }
    cout << "您已退出全国交通咨询系统，感谢您的使用！" << endl;
    return 0;
}

void AdminOp() {
    cout << "欢迎进入管理员界面！" << endl;
    cout << "请先登录" << endl;
    while (!login()) {
        cout << "账户或密码不正确，请重新输入" << endl;
    }
    cout << "登录成功！" << endl;
    // 此处存在bug， 登录界面不能回退，可能陷入死循环
    int option = 0;
    while (option != -1) {
        cout << "请选择操作(option): " << endl;
        cout << "1. 编辑城市信息（火车）" << endl;
        cout << "2. 编辑列车时刻表信息" << endl;
        cout << "3. 查询列车信息" << endl;
        cout << "4. 编辑城市信息（飞机）" << endl;
        cout << "5. 编辑航班信息" << endl;
        cout << "6. 查询航班信息" << endl;
        cout << "请输入数字(-1表示exit): ";
        cin >> option;
        if (option == -1) {
            break;
        }
        int choice = 0;
        // 7. 8. 添加: 文件输入或键盘输入
        // 9. 删除
        // 10. 显示所有城市 11. 显示所有路线
        // 12. 查询耗时最短路径 13.查询花费最少路径 14. 查询中转次数最少路径
        // 15. 查询路线（所有） 16. 修改线路信息
        // 17. 查询线路（按班次）
        string number;
        string file_name = "";
        string city_name = "";
        string city_from = "", city_to = "";
        switch(option) {
            case 1:
            cout << "7. 从文件添加城市" << endl;
            cout << "8. 手动输入添加城市" << endl;
            cout << "9. 删除城市" << endl;
            cout << "请选择: ";
            cin >> choice;
            switch(choice) {
                case 7:
                cout << "您已选择从文件添加城市，请输入文件名: ";
                cin >> file_name;
                graphT.addCityFromFile(file_name);
                break;
                case 8:
                cout << "您已选择手动输入添加城市， 请输入要添加的城市名: ";
                cin >> city_name;
                graphT.addCity(city_name);
                break;
                case 9:
                cout << "您已选择删除城市， 请输入要删除的城市名: ";
                cin >> city_name;
                graphT.eraseCity(city_name);
                break;
                default:
                cout << "输入错误！请重新输入！" << endl;
                cin.clear();
                break;
            }
            // 7. 从文件添加城市
            // 8. 手动输入添加城市
            // 9. 删除城市
            break;
            case 2:
            cout << "7. 从文件添加线路" << endl;
            cout << "8. 手动输入添加线路" << endl;
            cout << "9. 删除线路" << endl;
            cout << "请选择: ";
            cin >> choice;
            switch(choice) {
                case 7:
                cout << "您已选择从文件添加列车线路，请输入文件名: ";
                cin >> file_name;
                graphT.addLineFromFile(file_name);
                break;
                case 8:
                cout << "您已选择手动输入添加列车线路";
                graphT.addLine();
                break;
                case 9:
                cout << "您已选择删除列车线路";
                graphT.eraseLine();
                break;
                default:
                cout << "输入错误！请重新输入！" << endl;
                cin.clear();
                break;
            }
            // 7. 从文件添加列车线路
            // 8. 手动输入添加列车线路
            // 9. 删除列车线路
            break;
            case 3:
            cout << "10. 显示所有城市" << endl;
            cout << "11. 显示所有线路" << endl;
            cout << "12. 查询耗时最短列车线路" << endl;
            cout << "13. 查询最少花费列车线路" << endl;
            cout << "14. 查询中转最少列车线路" << endl;
            cout << "15. 查询路线（所有）" << endl;
            cout << "16. 修改线路信息" << endl;
            cout << "17. 查询线路（按班次）" << endl;
            cout << "请选择: ";
            cin >> choice;
            switch(choice) {
                case 10:
                graphT.showAllCities();
                break;
                case 11:
                graphT.showAllLines();
                break;
                case 12:
                cout << "您已选择查询耗时最短线路" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphT.shortestTimeLine(city_from, city_to);
                break;
                case 13:
                cout << "您已选择查询花费最少线路" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphT.minimalCostLine(city_from, city_to);
                break;
                case 14:
                cout << "您已选择查询中转最少线路" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphT.leastTransferLine(city_from, city_to);
                break;
                case 15:
                cout << "您已选择查询路线（所有）" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphT.inquireLine(city_from, city_to);
                break;
                case 16:
                cout << "您已选择修改路线信息" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                cout << "请输入班次: ";
                cin >> number;
                graphT.modifyLine(city_from, city_to, number);
                break;
                case 17:
                cout << "您已选择查询线路（按班次）" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                cout << "请输入班次: ";
                cin >> number;
                try {
                    graphT.inquireLine(city_from, city_to, number);
                } catch (const exception& e) {
                    cout << e.what() << endl;
                }
                break;
                default:
                cout << "输入错误！请重新输入！" << endl;
                cin.clear();
                break;
            }
            // 10. 显示所有城市
            // 11. 显示所有路线
            // 12. 查询耗时最短列车线路
            // 13. 查询花费最少列车线路
            // 14. 查询中转次数最少列车线路
            break;
            case 4:
            cout << "7. 从文件添加城市" << endl;
            cout << "8. 手动输入添加城市" << endl;
            cout << "9. 删除城市" << endl;
            cout << "请选择: ";
            cin >> choice;
            switch(choice) {
                case 7:
                cout << "您已选择从文件添加城市，请输入文件名: ";
                cin >> file_name;
                graphF.addCityFromFile(file_name);
                break;
                case 8:
                cout << "您已选择手动输入添加城市， 请输入要添加的城市名: ";
                cin >> city_name;
                graphF.addCity(city_name);
                break;
                case 9:
                cout << "您已选择删除城市， 请输入要删除的城市名: ";
                cin >> city_name;
                graphF.eraseCity(city_name);
                break;
                default:
                cout << "输入错误！请重新输入！" << endl;
                cin.clear();
                break;
            }
            // 7. 从文件添加城市
            // 8. 手动输入添加城市
            // 9. 删除城市
            break;
            case 5:
            cout << "7. 从文件添加航线" << endl;
            cout << "8. 手动输入添加航线" << endl;
            cout << "9. 删除航线" << endl;
            cout << "请选择: ";
            cin >> choice;
            switch(choice) {
                case 7:
                cout << "您已选择从文件添加航线，请输入文件名: ";
                cin >> file_name;
                graphF.addLineFromFile(file_name);
                break;
                case 8:
                cout << "您已选择手动输入添加航线";
                graphF.addLine();
                break;
                case 9:
                cout << "您已选择删除航线";
                graphF.eraseLine();
                break;
                default:
                cout << "输入错误！请重新输入！" << endl;
                cin.clear();
                break;
            }
            // 7. 从文件添加航线
            // 8. 手动输入添加航线
            // 9. 删除航线
            break;
            case 6:
            cout << "10. 显示所有城市" << endl;
            cout << "11. 显示所有航线" << endl;
            cout << "12. 查询耗时最短航线" << endl;
            cout << "13. 查询最少花费航线" << endl;
            cout << "14. 查询中转最少航线" << endl;
            cout << "15. 查询路线（所有）" << endl;
            cout << "16. 修改线路信息" << endl;
            cout << "17. 查询线路（按班次）" << endl;
            cout << "请选择: ";
            cin >> choice;
            switch(choice) {
                case 10:
                graphF.showAllCities();
                break;
                case 11:
                graphF.showAllLines();
                break;
                case 12:
                cout << "您已选择查询耗时最短线路" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphF.shortestTimeLine(city_from, city_to);
                break;
                case 13:
                cout << "您已选择查询花费最少线路" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphF.minimalCostLine(city_from, city_to);
                break;
                case 14:
                cout << "您已选择查询中转最少线路" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphF.leastTransferLine(city_from, city_to);
                break;
                case 15:
                cout << "您已选择查询路线（所有）" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphF.inquireLine(city_from, city_to);
                break;
                case 16:
                cout << "您已选择修改路线信息" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                cout << "请输入班次: ";
                cin >> number;
                graphF.modifyLine(city_from, city_to, number);
                break;
                case 17:
                cout << "您已选择查询航线（按班次）" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                cout << "请输入班次: ";
                cin >> number;
                try {
                    graphF.inquireLine(city_from, city_to, number);
                } catch (const exception& e) {
                    cout << e.what() << endl;
                }
                break;
                default:
                cout << "输入错误！请重新输入！" << endl;
                cin.clear();
                break;
            }
            // 10. 显示所有城市
            // 11. 显示所有航线
            // 12. 查询耗时最短航线
            // 13. 查询花费最少航线
            // 14. 查询中转次数最少航线
            break;
            default:
            cout << "输入无效，请重新输入！" << endl;
            cin.clear();
            break;
        }
    }

}

bool login() {
    string account, password;
    cout << "请输入账户: ";
    cin >> account;
    cout << "请输入密码: ";
    cin >> password;
    if (account == ACCOUNT && password == PASSWORD) {
        return true;
    }
    return false;
}

void UserOp() {
    cout << "欢迎进入用户界面！" << endl;
    int option = 0;
    while (option != -1) {
        cout << "请选择操作(option): " << endl;
        cout << "1. 查询列车信息" << endl;
        cout << "2. 查询航班信息" << endl;
        cout << "请输入数字(-1表示exit): ";
        cin >> option;
        if (option == -1) {
            break;
        }
        int choice = 0; // 二级选择
        // 3. 显示所有城市 4. 显示所有路线 5. 查询路线（按照班次）
        // 6. 查询耗时最短路径 7. 查询花费最少路径 8. 查询中转次数最少路径
        // 9. 查询路线（所有） 10. 修改线路信息
        string file_name = "";
        string city_from = "";
        string city_to = "";
        string number = "";
        switch(option) {
            case 1:
            cout << "3. 显示所有城市" << endl; 
            cout << "4. 显示所有路线" << endl;
            cout << "5. 查询路线（按照班次）" << endl;
            cout << "6. 查询耗时最短列车线路" << endl;
            cout << "7. 查询花费最少列车线路" << endl;
            cout << "8. 查询中转次数最少列车线路" << endl;
            cout << "9. 查询路线（所有）" << endl;
            cout << "10. 修改线路信息" << endl;
            cout << "请输入:";
            cin >> choice;
            switch(choice) {
                case 3:
                cout << "您已选择显示所有城市" << endl;
                graphT.showAllCities();
                break;
                case 4:
                cout << "您已选择显示所有线路" << endl;
                graphT.showAllLines();
                break;
                case 5:
                cout << "您已选择查询线路" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                cout << "请输入班次: ";
                cin >> number;
                graphT.inquireLine(city_from, city_to, number);
                break;
                case 6:
                cout << "您已选择查询耗时最短线路" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphT.shortestTimeLine(city_from, city_to);
                break;
                case 7:
                cout << "您已选择查询花费最少线路" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphT.minimalCostLine(city_from, city_to);
                break;
                case 8:
                cout << "您已选择查询中转最少线路" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphT.leastTransferLine(city_from, city_to);
                break;
                case 9:
                cout << "您已选择查询路线（所有）" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphT.inquireLine(city_from, city_to);
                break;
                case 10:
                cout << "您已选择修改路线信息" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                cout << "请输入班次: ";
                cin >> number;
                graphT.modifyLine(city_from, city_to, number);
                break;
                default:
                cout << "输入错误！请重新输入！" << endl;
                cin.clear();
                break;
            }
            // 3. 显示所有城市
            // 4. 显示所有列车线路
            // 5. 查询耗时最短列车线路 
            // 6. 查询花费最少列车线路
            // 7. 查询中转次数最少列车线路
            break;

            case 2:
            cout << "3. 显示所有城市" << endl; 
            cout << "4. 显示所有航线" << endl;
            cout << "5. 查询航线（按照班次）" << endl;
            cout << "6. 查询耗时最短航线" << endl;
            cout << "7. 查询花费最少航线" << endl;
            cout << "8. 查询中转次数最少航线" << endl;
            cout << "9. 查询路线（所有）" << endl;
            cout << "10. 修改线路信息" << endl;
            cout << "请输入:";
            cin >> choice;
            switch(choice) {
                case 3:
                cout << "您已选择显示所有城市" << endl;
                graphF.showAllCities();
                break;
                case 4:
                cout << "您已选择显示所有航线" << endl;
                graphF.showAllLines();
                break;
                case 5:
                cout << "您已选择查询航线" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                cout << "请输入班次: ";
                cin >> number;
                graphF.inquireLine(city_from, city_to, number);
                break;
                case 6:
                cout << "您已选择查询耗时最短航线" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphF.shortestTimeLine(city_from, city_to);
                break;
                case 7:
                cout << "您已选择查询花费最少航线" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphF.minimalCostLine(city_from, city_to);
                break;
                case 8:
                cout << "您已选择查询花费最少航线" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphF.leastTransferLine(city_from, city_to);
                break;
                case 9:
                cout << "您已选择查询路线（所有）" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                graphF.inquireLine(city_from, city_to);
                break;
                case 10:
                cout << "您已选择修改路线信息" << endl;
                cout << "请输入起始城市名: ";
                cin >> city_from;
                cout << "请输入目标城市名: ";
                cin >> city_to;
                cout << "请输入班次: ";
                cin >> number;
                graphF.modifyLine(city_from, city_to, number);
                break;
                default:
                cout << "输入错误！请重新输入！" << endl;
                cin.clear();
                break;
            }
            // 3. 显示所有城市
            // 4. 显示所有航线
            // 5. 查询耗时最短航线 
            // 6. 查询花费最少航线 
            // 7. 查询中转次数最少航线
            break;
       
            default:
            cout << "输入无效，请重新输入！" << endl;
            cin.clear();
            break;
        }
    }
}
