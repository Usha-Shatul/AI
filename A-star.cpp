
#include <bits/stdc++.h>
using namespace std;

struct Node {
    char name;
    int g;
    int f;
    vector<char> path;

    bool operator>(const Node& other) const {
        return f > other.f;
    }
};

vector<char> aStar(char start, char goal,
                   unordered_map<char, vector<pair<char, int>>>& graph,
                   unordered_map<char, int>& heuristic) {

    priority_queue<Node, vector<Node>, greater<Node>> pq;
    unordered_map<char, int> costSoFar;
    set<char> visited;

    pq.push({start, 0, heuristic[start], {start}});
    costSoFar[start] = 0;

    while (!pq.empty()) {
        Node current = pq.top();
        pq.pop();

        if (current.name == goal) {
            return current.path;
        }

        if (visited.count(current.name)) continue;
        visited.insert(current.name);

        for (auto& neighbor : graph[current.name]) {
            char next = neighbor.first;
            int cost = neighbor.second;
            int newG = current.g + cost;

            if (!costSoFar.count(next) || newG < costSoFar[next]) {
                costSoFar[next] = newG;
                int newF = newG + heuristic[next];
                vector<char> newPath = current.path;
                newPath.push_back(next);
                pq.push({next, newG, newF, newPath});
            }
        }
    }

    return {};
}
int main() {
    unordered_map<char, vector<pair<char, int>>> graph;
    unordered_map<char, int> heuristic;

    int edges;
    cout << "Enter number of edges: ";
    cin >> edges;

    cout << "Enter each edge  From To Cost :\n";
    for (int i = 0; i < edges; ++i) {
        char u, v;
        int cost;
        cin >> u >> v >> cost;
        graph[u].push_back({v, cost});
        graph[v];
    }

    int hn;
    cout << "Enter number of heuristic nodes : ";
    cin >> hn;

    cout << "Enter each  Node HeuristicValue :\n";
    for (int i = 0; i < hn; ++i) {
        char node;
        int h;
        cin >> node >> h;
        heuristic[node] = h;
    }

    char start, goal;
    cout << "Enter start node: ";
    cin >> start;
    cout << "Enter goal node: ";
    cin >> goal;

    vector<char> result = aStar(start, goal, graph, heuristic);

    if (!result.empty()) {
        cout << "A* Path: ";
        for (char node : result)
            cout << node << " ";
        cout << endl;
    } else {
        cout << "No path found.\n";
    }

    return 0;
}
