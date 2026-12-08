#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define INF 999999

struct Edge {
    int target;
    int weight;
};

void dijkstra(int num_nodes, const vector<vector<Edge>>& graph, int source) {
    vector<int> dist(num_nodes, INF);
    vector<int> prev(num_nodes, -1);
    
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    
    dist[source] = 0;
    pq.push({0, source});
    
    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();
        
        if (d > dist[u]) continue;
        
        for (const auto& edge : graph[u]) {
            int v = edge.target;
            int weight = edge.weight;
            
            if (dist[u] != INF && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                prev[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    
    cout << "\nRouting table for node " << source << ":\n";
    cout << "Dest\tNext Hop\tCost\n";
    
    for (int i = 0; i < num_nodes; ++i) {
        if(i == source) continue;
        
        cout << i << "\t";
        
        if(dist[i] == INF){
            cout << "-\t\tINF\n";
        }else{
            int next_hop = i;
            while(prev[next_hop] != source && prev[next_hop] != -1) {
                next_hop = prev[next_hop];
            }
            
            if(prev[next_hop] == -1){
                cout << "-\t\t" << dist[i] << "\n"; 
            }else {
                cout << next_hop << "\t\t" << dist[i] << "\n";
            }
        }
    }
}

int main() {
    int num_nodes, num_edges;
    cout << "Enter number of Routers: ";
    cin >> num_nodes;
    
    if (num_nodes <= 0) {
        cout << "PLease enter positive number of Routers";
        return 1;
    }

    cout<<"Enter number of edges: ";
    cin>>num_edges;

    vector<vector<Edge>> graph(num_nodes);

    cout << "Enter edges and weights:\n"<<endl;
    for (int i=0;i<num_edges;++i) {
        int u,v,w;
        cin >> u >> v >> w;
        if (u>=0 && u<num_nodes && v>=0 && v<num_nodes && w>=0){
            graph[u].push_back({v, w});
            graph[v].push_back({u, w});
        }else{
            cout << "wrong output"<<endl;
            --i;
        }
    }
    
    int choice;
    cout <<"\n1. Single node\n2. All nodes\nEnter choice: ";
    cin>>choice;
    
    if (choice == 1) {
        int source;
        cout<<"Enter source node: ";
        cin>>source;
        if(source >= 0 && source < num_nodes){
            dijkstra(num_nodes, graph, source);
        }else{
            cout <<"Invalid source!"<<endl;
        }
    }else if(choice == 2){
        for(int i = 0; i < num_nodes; ++i) {
            dijkstra(num_nodes, graph, i);
        }
    }else{
        cout <<"Invalid choice!"<<endl;
    }

    return 0;
}
