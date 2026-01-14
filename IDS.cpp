
#include <bits/stdc++.h>
using namespace std;

struct DLSResult {
    vector<char> visitedOrder;
    vector<char> pathToGoal;
    bool foundGoal = false;
};

void dlsUtil(char current, char goal, unordered_map<char, vector<char>>& graph,
             set<char>& visited, vector<char>& path, DLSResult& result, int depth, int limit) {
    if (result.foundGoal || depth > limit) return;

    visited.insert(current);
    result.visitedOrder.push_back(current);
    path.push_back(current);

    if (current == goal) {
        result.pathToGoal = path;
        result.foundGoal = true;
        return;
    }

    for (char neighbor : graph[current]) {
        if (visited.find(neighbor) == visited.end()) {
            dlsUtil(neighbor, goal, graph, visited, path, result, depth + 1, limit);
            if (result.foundGoal) return;
        }
    }

    path.pop_back();
}

DLSResult dls(char start, char goal, unordered_map<char, vector<char>>& graph, int limit) {
    DLSResult result;
    set<char> visited;
    vector<char> path;
    dlsUtil(start, goal, graph, visited, path, result, 0, limit);
    return result;
}

DLSResult ids(char start, char goal, unordered_map<char, vector<char>>& graph, int maxDepth) {
    vector<char> totalVisited;
    for (int depth = 0; depth <= maxDepth; ++depth) {
        DLSResult result = dls(start, goal, graph, depth);
        totalVisited.insert(totalVisited.end(), result.visitedOrder.begin(), result.visitedOrder.end());

        if (result.foundGoal) {
            result.visitedOrder = totalVisited; 
            return result;
        }
    }


    return {totalVisited, {}, false};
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

    int maxDepth;
    cout << "Enter maximum depth to search (e.g., 5): ";
    cin >> maxDepth;

    DLSResult result = ids(start, goal, graph, maxDepth);

    cout << "Sequence of visited nodes in IDS (up to depth " << maxDepth << "): ";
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
        cout << "No path found within depth " << maxDepth << "." << endl;
    }

    return 0;
}
