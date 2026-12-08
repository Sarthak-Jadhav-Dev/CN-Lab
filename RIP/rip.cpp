#include <iostream>
#include <vector>

using namespace std;

#define INF 999999

void printRoutingTable(int source, int num_nodes, const vector<vector<int>>& dist, const vector<vector<int>>& nextHop) {
    cout << "\nRouting table for node " << source << ":\n";
    cout << "Dest\tNext Hop\tCost\n";

    for (int i = 0; i < num_nodes; ++i) {
        if (i == source) continue;

        cout << i << "\t";
        if (dist[source][i] == INF) {
            cout << "-\t\tINF\n";
        } else {
            cout << nextHop[source][i] << "\t\t" << dist[source][i] << "\n";
        }
    }
}

void ripDistanceVector(int num_nodes, vector<vector<int>>& dist, vector<vector<int>>& nextHop) {
    // Distance Vector (Bellman-Ford) update: at most num_nodes - 1 rounds
    for (int iter = 0; iter < num_nodes - 1; ++iter) {
        bool updated = false;
        for (int i = 0; i < num_nodes; ++i) {
            for (int j = 0; j < num_nodes; ++j) {
                for (int k = 0; k < num_nodes; ++k) {
                    if (dist[i][k] != INF && dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        nextHop[i][j] = nextHop[i][k];
                        updated = true;
                    }
                }
            }
        }
        if (!updated) break;
    }
}

int main() {
    int num_nodes, num_edges;
    cout << "Enter number of Routers: ";
    cin >> num_nodes;

    if (num_nodes <= 0) {
        cout << "Please enter positive number of Routers\n";
        return 1;
    }

    cout << "Enter number of edges: ";
    cin >> num_edges;

    vector<vector<int>> dist(num_nodes, vector<int>(num_nodes, INF));
    vector<vector<int>> nextHop(num_nodes, vector<int>(num_nodes, -1));

    for (int i = 0; i < num_nodes; ++i) {
        dist[i][i] = 0;
        nextHop[i][i] = i;
    }

    cout << "Enter edges and weights (u v w):\n";
    for (int i = 0; i < num_edges; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        if (u >= 0 && u < num_nodes && v >= 0 && v < num_nodes && w >= 0) {
            if (w < dist[u][v]) {
                dist[u][v] = w;
                nextHop[u][v] = v;
                dist[v][u] = w;
                nextHop[v][u] = u;
            }
        } else {
            cout << "Invalid edge, try again\n";
            --i;
        }
    }

    ripDistanceVector(num_nodes, dist, nextHop);

    int choice;
    cout << "\n1. Single node\n2. All nodes\nEnter choice: ";
    cin >> choice;

    if (choice == 1) {
        int source;
        cout << "Enter source node: ";
        cin >> source;
        if (source >= 0 && source < num_nodes) {
            printRoutingTable(source, num_nodes, dist, nextHop);
        } else {
            cout << "Invalid source!\n";
        }
    } else if (choice == 2) {
        for (int i = 0; i < num_nodes; ++i) {
            printRoutingTable(i, num_nodes, dist, nextHop);
        }
    } else {
        cout << "Invalid choice!\n";
    }

    return 0;
}
