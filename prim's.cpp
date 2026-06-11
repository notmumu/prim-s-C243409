#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

int prims(int n, vector<vector<int>> edges, int start) {

    vector<vector<pair<int,int>>> adj(n + 1);

    for (int i = 0; i < edges.size(); i++) {

        int u = edges[i][0];
        int v = edges[i][1];
        int w = edges[i][2];

        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));
    }

    vector<int> key(n + 1, INT_MAX);
    vector<bool> inMST(n + 1, false);

    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;


    key[start] = 0;
    pq.push(make_pair(0, start));

    int result = 0;

    while (!pq.empty()) {

        int weight = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        if (inMST[node])
            continue;

        inMST[node] = true;

        result += weight;


        for (int i = 0; i < adj[node].size(); i++) {

            int next = adj[node][i].first;
            int edgeWeight = adj[node][i].second;


            if (!inMST[next] && edgeWeight < key[next]) {

                key[next] = edgeWeight;
                pq.push(make_pair(edgeWeight, next));
            }
        }
    }

    return result;
}


int main() {

    int n, m;
    cin >> n >> m;

    vector<vector<int>> edges;


    for (int i = 0; i < m; i++) {

        int u, v, w;
        cin >> u >> v >> w;

        edges.push_back({u, v, w});
    }


    int start;
    cin >> start;


    cout << prims(n, edges, start);


    return 0;
}
