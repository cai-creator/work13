#ifndef RIP_H
#define RIP_H

#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

// 路由条目结构体
struct RouteEntry {
    int hop;       // 跳数
    string nextHop;// 下一跳
    RouteEntry() : hop(0), nextHop("") {}
    RouteEntry(int h, string nh) : hop(h), nextHop(nh) {}
};

// RIP更新函数
// 参数：originalTable 原路由表，neighborName 邻居路由器名称，neighborTable 邻居发来的路由表
map<string, RouteEntry> updateRIPTable(
    const map<string, RouteEntry>& originalTable,
    const string& neighborName,
    const map<string, int>& neighborTable
) {
    map<string, RouteEntry> newTable = originalTable;

    // 遍历邻居的每个路由条目
    for (const auto& entry : neighborTable) {
        string net = entry.first;
        int neighborHop = entry.second;
        int newHop = neighborHop + 1; // 跳数加1
        string newNextHop = neighborName;

        // 检查原表是否存在该网络
        if (newTable.find(net) == newTable.end()) {
            // 不存在，添加新条目
            newTable[net] = RouteEntry(newHop, newNextHop);
        }
        else {
            RouteEntry& oldEntry = newTable[net];
            if (oldEntry.nextHop == neighborName) {
                // 原下一跳就是该邻居，直接更新
                oldEntry.hop = newHop;
            }
            else {
                // 原下一跳不同，比较跳数
                if (newHop < oldEntry.hop) {
                    // 新路径更短，更新
                    oldEntry.hop = newHop;
                    oldEntry.nextHop = newNextHop;
                }
            }
        }
    }

    return newTable;
}

// 打印路由表
void printRouteTable(const map<string, RouteEntry>& table) {
    cout << left << setw(10) << "Network" << setw(10) << "Hop" << setw(15) << "NextHop" << endl;
    cout << "----------------------------------------" << endl;
    for (const auto& entry : table) {
        cout << left << setw(10) << entry.first
            << setw(10) << entry.second.hop
            << setw(15) << entry.second.nextHop << endl;
    }
}

// RIP程序入口
void runRIPProgram() {
    cout << "===== RIP Route Update Program =====" << endl;
    cout << "Please enter the number of original route entries: ";
    int originalCount;
    cin >> originalCount;

    map<string, RouteEntry> originalTable;
    cout << "Please enter original entries, each line: Network Hop NextHop" << endl;
    for (int i = 0; i < originalCount; i++) {
        string net, nextHop;
        int hop;
        cin >> net >> hop >> nextHop;
        originalTable[net] = RouteEntry(hop, nextHop);
    }

    cout << "Please enter the neighbor router's name: ";
    string neighborName;
    cin >> neighborName;

    cout << "Please enter the number of neighbor's route entries: ";
    int neighborCount;
    cin >> neighborCount;

    map<string, int> neighborTable;
    cout << "Please enter neighbor's entries, each line: Network NeighborHop" << endl;
    for (int i = 0; i < neighborCount; i++) {
        string net;
        int hop;
        cin >> net >> hop;
        neighborTable[net] = hop;
    }

    // 执行更新
    map<string, RouteEntry> newTable = updateRIPTable(originalTable, neighborName, neighborTable);

    cout << endl << "Updated Route Table:" << endl;
    printRouteTable(newTable);
}

#endif 