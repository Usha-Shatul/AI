#include<bits/stdc++.h>
using namespace std;

struct BFSResult {
    vector<char> visitedOrder;
    vector<char> pathToGoal;
};

BFSResult bfs(char start, char goal, unordered_map<char, vector<char>>& graph) {
    queue<vector<char>> q;
    set<char> visited;
    vector<char> visitedOrder;

    q.push({start});
    visited.insert(start);

    while (!q.empty()) {
        vector<char> path = q.front();
        q.pop();
        char current = path.back();

        visitedOrder.push_back(current);

        if (current == goal) {
            return {visitedOrder, path};
        }

        for (char neighbor : graph[current]) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                vector<char> newPath = path;
                newPath.push_back(neighbor);
                q.push(newPath);
            }
        }
    }

    return {visitedOrder, {}};
}

int main() {
    unordered_map<char, vector<char>> graph;

    cout << "Enter number of nodes with children: ";
    int n;
    cin >> n;

    cout << "Enter parent node followed by number of children and children nodes:" << endl;

    for (int i = 0; i < n; i++) {
        char parent;
        int childCount;
        cin >> parent >> childCount;
        vector<char> children;
        for (int j = 0; j < childCount; j++) {
            char child;
            cin >> child;
            children.push_back(child);
        }
        graph[parent] = children;
    }

    cout << "Enter number of nodes with no children: ";
    int m;
    cin >> m;
    for (int i = 0; i < m; i++) {
        char node;
        cin >> node;
        graph[node] = {};
    }


    char start, goal;
    cout << "Enter start node: ";
    cin >> start;
    cout << "Enter goal node: ";
    cin >> goal;

    BFSResult result = bfs(start, goal, graph);

    cout << "Sequence of visited nodes in BFS order: ";
    for (char c : result.visitedOrder) {
        cout << c << " ";
    }
    cout << endl;

    if (!result.pathToGoal.empty()) {
        cout << "Path from " << start << " to " << goal << ": ";
        for (char c : result.pathToGoal) {
            cout << c << " ";
        }
        cout << endl;
    } else {
        cout << "No path found from " << start << " to " << goal << endl;
    }

    return 0;
}
8
A 4 B C D E
B 2 F G
C 1 H
D 2 I J
G 2 K L
I 1 M
J 1 N
L 1 O
7
E
F
H
K
M
N
O
