
#include <bits/stdc++.h>
using namespace std;

bool isConsistent(char region, const string& color, const map<char, vector<char>>& constraints,
                  const map<char, string>& assignment) {
    for (char neighbor : constraints.at(region)) {
        if (assignment.count(neighbor) && assignment.at(neighbor) == color)
            return false;
    }
    return true;
}

bool backtrack(map<char, string>& assignment, const vector<char>& variables,
               const vector<string>& domain, const map<char, vector<char>>& constraints) {

    if (assignment.size() == variables.size())
        return true;


    char var;
    for (char v : variables) {
        if (!assignment.count(v)) {
            var = v;
            break;
        }
    }


    for (const string& color : domain) {
        if (isConsistent(var, color, constraints, assignment)) {
            assignment[var] = color;

            if (backtrack(assignment, variables, domain, constraints))
                return true;

            assignment.erase(var);
        }
    }

    return false;
}

int main() {

    vector<char> variables;
    map<char, vector<char>> constraints;
    vector<string> domain;

    int n;
    cout << "Enter number of regions : ";
    cin >> n;

    cout << "Enter region names : ";
    for (int i = 0; i < n; ++i) {
        char region;
        cin >> region;
        variables.push_back(region);
        constraints[region] = {};
    }

    int edges;
    cout << "Enter number of constraints : ";
    cin >> edges;

    cout << "Enter each adjacent constraint :" << endl;
    for (int i = 0; i < edges; ++i) {
        char a, b;
        cin >> a >> b;
        constraints[a].push_back(b);
        constraints[b].push_back(a);
    }

    int c;
    cout << "Enter number of colors : ";
    cin >> c;

    cout << "Enter color names : ";
    for (int i = 0; i < c; ++i) {
        string color;
        cin >> color;
        domain.push_back(color);
    }

    map<char, string> assignment;

    bool solved = backtrack(assignment, variables, domain, constraints);

    if (solved) {
        cout << "\nMap Coloring Solution:\n";
        for (char var : variables) {
            cout << var << " => " << assignment[var] << endl;
        }
    } else {
        cout << "\nNo solution found for given constraints and colors.\n";
    }

    return 0;
}
