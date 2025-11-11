#include <bits/stdc++.h>
using namespace std;

// Add edge between two courses
void addEdge(vector<vector<int>> &graph, int u, int v) {
    graph[u].push_back(v);
    graph[v].push_back(u);
}

// Greedy Coloring algorithm
void greedyColoring(vector<vector<int>> &graph, int numCourses, vector<string> &courseNames) {
    vector<int> result(numCourses, -1);
    result[0] = 0;

    vector<bool> available(numCourses, true);

    for (int u = 1; u < numCourses; u++) {
        fill(available.begin(), available.end(), true);

        for (int adj : graph[u]) {
            if (result[adj] != -1)
                available[result[adj]] = false;
        }

        int color;
        for (color = 0; color < numCourses; color++) {
            if (available[color])
                break;
        }
        result[u] = color;
    }

    cout << "\nExam Slot Assignment (Greedy Coloring):\n";
    for (int u = 0; u < numCourses; u++) {
        cout << courseNames[u] << " → Slot " << result[u] << endl;
    }

    int maxColor = *max_element(result.begin(), result.end());
    cout << "\nTotal Exam Slots Used: " << (maxColor + 1) << endl;
}

int main() {
    int numCourses;
    cout << "Enter number of courses: ";
    cin >> numCourses;

    vector<string> courseNames(numCourses);
    cout << "Enter course names:\n";
    cin.ignore(); 

    for (int i = 0; i < numCourses; i++) {
        getline(cin, courseNames[i]);
    }

    // Map course name → index
    unordered_map<string, int> courseIndex;
    for (int i = 0; i < numCourses; i++) {
        courseIndex[courseNames[i]] = i;
    }

    vector<vector<int>> graph(numCourses);

    int edges;
    cout << "Enter number of conflict pairs: ";
    cin >> edges;
    cin.ignore();

    cout << "Enter conflict pairs (course1 course2):\n";
    for (int i = 0; i < edges; i++) {
        string a, b;

        getline(cin, a, ' ');   // read course 1
        getline(cin, b);        // read course 2

        int u = courseIndex[a];
        int v = courseIndex[b];

        addEdge(graph, u, v);
    }

    greedyColoring(graph, numCourses, courseNames);

    return 0;
}
