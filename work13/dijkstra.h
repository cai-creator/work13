#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <queue>
#include <climits>
#include <algorithm>
#include <iomanip>

using namespace std;

pair<
    unordered_map<string, int>,
    unordered_map<string, string>
> dijkstra(
    const unordered_map<string, vector<pair<string, int>>>& graph,
    const string& source
) {
    unordered_map<string, int> dist;
    unordered_map<string, string> prev;

    // 初始化距离和前驱
    for (const auto& node : graph) {
        dist[node.first] = INT_MAX;
        prev[node.first] = "";
    }
    dist[source] = 0;

    // 小顶堆优先队列
    priority_queue<
        pair<int, string>,
        vector<pair<int, string>>,
        greater<pair<int, string>>
    > pq;
    pq.push({ 0, source });

    while (!pq.empty()) {
        auto current = pq.top();
        pq.pop();
        int currentDist = current.first;
        string u = current.second;

        if (currentDist > dist[u]) continue;

        // 遍历邻接节点
        for (const auto& neighbor : graph.at(u)) {
            string v = neighbor.first;
            int weight = neighbor.second;

            if (dist[u] != INT_MAX && dist[v] > dist[u] + weight) {
                dist[v] = dist[u] + weight;
                prev[v] = u;
                pq.push({ dist[v], v });
            }
        }
    }

    return make_pair(dist, prev);
}

// 回溯获取最短路径
vector<string> getPath(const unordered_map<string, string>& prev, const string& target) {
    vector<string> path;
    string current = target;
    while (!current.empty()) {
        path.push_back(current);
        current = prev.at(current);
    }
    reverse(path.begin(), path.end());
    return path;
}

void runDijkstraProgram() {
    cout << "===== Dijkstra Shortest Path Program =====" << endl;
    cout << "Please enter the number of edges in the graph: ";
    int edgeCount;
    cin >> edgeCount;

    unordered_map<string, vector<pair<string, int>>> graph;
    cout << "Please enter edge info, each line: Node1 Node2 Weight (Undirected)" << endl;
    for (int i = 0; i < edgeCount; i++) {
        string u, v;
        int weight;
        cin >> u >> v >> weight;
        graph[u].emplace_back(v, weight);
        graph[v].emplace_back(u, weight);
    }

    cout << "Please enter the source node: ";
    string source;
    cin >> source;

    if (graph.find(source) == graph.end()) {
        cout << "Error: Source node does not exist in the graph!" << endl;
        return;
    }

    auto result = dijkstra(graph, source);
    unordered_map<string, int> dist = result.first;
    unordered_map<string, string> prev = result.second;

    cout << endl << "Shortest paths from source node " << source << ":" << endl;
    cout << left << setw(12) << "Target Node" << setw(10) << "Distance" << setw(30) << "Path" << endl;
    cout << "--------------------------------------------------------" << endl;
    for (const auto& node : graph) {
        string target = node.first;
        if (dist[target] == INT_MAX) {
            cout << left << setw(12) << target
                << setw(10) << "Unreachable"
                << setw(30) << "None" << endl;
        }
        else {
            vector<string> path = getPath(prev, target);
            string pathStr;
            for (int i = 0; i < path.size(); i++) {
                if (i > 0) pathStr += " -> ";
                pathStr += path[i];
            }
            cout << left << setw(12) << target
                << setw(10) << dist[target]
                << setw(30) << pathStr << endl;
        }
    }
}

#endif // DIJKSTRA_H