// Name: Avishkar Jijabhau Jadhav
// PRN: 123B1F032
// Date: 11/8/2025

#include <bits/stdc++.h>
using namespace std;

// Dijkstra Algorithm to find shortest paths
void dijkstra(int source, vector<vector<pair<int, int>>> &graph,
              vector<int> &dist, vector<int> &parent) {
    int V = graph.size();
    dist.assign(V, INT_MAX);
    parent.assign(V, -1);

    dist[source] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;
    pq.push({0, source});

    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (d > dist[u])
            continue;

        for (auto &edge : graph[u]) {
            int v = edge.first;
            int w = edge.second;  // weight already adjusted for traffic

            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
}

// Function to print the path from source to target
vector<int> reconstruct_path(int target, vector<int> &parent) {
    vector<int> path;
    while (target != -1) {
        path.push_back(target);
        target = parent[target];
    }
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    int V, E;
    cout << "Enter number of intersections (vertices): ";
    cin >> V;
    cout << "Enter number of roads (edges): ";
    cin >> E;

    vector<vector<pair<int, int>>> graph(V);

    cout << "\nEnter edges in format: u v time trafficLevel\n";
    cout << "(trafficLevel: 0 = low, 1 = medium (+20%), 2 = heavy (+50%))\n\n";

    for (int i = 0; i < E; i++) {
        int u, v, w, t;
        cin >> u >> v >> w >> t;

        // Adjust weight based on traffic
        int adjustedWeight = w;

        if (t == 1)
            adjustedWeight = w + (w * 20 / 100); // +20%
        else if (t == 2)
            adjustedWeight = w + (w * 50 / 100); // +50%

        // Add edges (undirected graph)
        graph[u].push_back({v, adjustedWeight});
        graph[v].push_back({u, adjustedWeight});
    }

    int source;
    cout << "\nEnter ambulance start location (source): ";
    cin >> source;

    int H;
    cout << "Enter number of hospitals: ";
    cin >> H;

    vector<int> hospitals(H);
    cout << "Enter hospital nodes: ";
    for (int i = 0; i < H; i++) {
        cin >> hospitals[i];
    }

    vector<int> dist, parent;
    dijkstra(source, graph, dist, parent);

    int minTime = INT_MAX, nearestHospital = -1;

    for (int h : hospitals) {
        if (dist[h] < minTime) {
            minTime = dist[h];
            nearestHospital = h;
        }
    }

    if (nearestHospital == -1) {
        cout << "\nNo hospital reachable.\n";
    } else {
        cout << "\n🚑 Nearest hospital found!\n";
        cout << "Hospital Node: " << nearestHospital << endl;
        cout << "Minimum Travel Time (with traffic): " << minTime << " minutes\n";

        // Reconstruct path
        vector<int> path = reconstruct_path(nearestHospital, parent);
        cout << "Optimal Route: ";
        for (int i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i != path.size() - 1)
                cout << " → ";
        }
        cout << "\n";
    }

    return 0;
}
