
#include <bits/stdc++.h>
using namespace std;

const int INF = 1000000;

struct Edge {
    int to, cap, next;
};

vector<int> head, level, it;
vector<Edge> edges;

void addEdge(int u, int v, int c) {
    edges.push_back({v, c, head[u]});
    head[u] = (int)edges.size() - 1;

    edges.push_back({u, 0, head[v]});
    head[v] = (int)edges.size() - 1;
}

bool bfs(int s, int t, int V) {
    fill(level.begin(), level.end(), -1);

    queue<int> q;
    level[s] = 0;
    q.push(s);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int e = head[u]; e != -1; e = edges[e].next) {
            int v = edges[e].to;

            if (edges[e].cap > 0 && level[v] < 0) {
                level[v] = level[u] + 1;
                q.push(v);
            }
        }
    }

    return level[t] >= 0;
}

int dfs(int u, int t, int f) {
    if (u == t)
        return f;

    for (int &e = it[u]; e != -1; e = edges[e].next) {
        int v = edges[e].to;

        if (edges[e].cap > 0 &&
            level[v] == level[u] + 1) {

            int d = dfs(v, t, min(f, edges[e].cap));

            if (d > 0) {
                edges[e].cap -= d;
                edges[e ^ 1].cap += d;
                return d;
            }
        }
    }

    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, S, D;
    cin >> N >> M >> S >> D;

    vector<int> res(N + 1);

    for (int i = 1; i <= N; i++) {
        cin >> res[i];
    }

    vector<array<int, 5>> roads(M);

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < 5; j++) {
            cin >> roads[i][j];
        }
    }

    vector<int> center(N + 1, 0);

    for (int i = 0; i < D; i++) {
        int z, c;
        cin >> z >> c;

        center[z] += c;
    }

    int H;
    cin >> H;

    int V = N * (H + 1) + 2;

    int src = V - 2;
    int snk = V - 1;

    head.assign(V, -1);
    level.resize(V);
    it.resize(V);

    // Time-expanded graph
    // Node ID: (z - 1) * (H + 1) + t

    for (int z = 1; z <= N; z++) {

        if (res[z] > 0) {
            addEdge(
                src,
                (z - 1) * (H + 1),
                res[z]
            );
        }

        // Waiting edges
        for (int t = 0; t < H; t++) {
            addEdge(
                (z - 1) * (H + 1) + t,
                (z - 1) * (H + 1) + t + 1,
                INF
            );
        }

        // Destination center edges
        if (center[z] > 0) {
            addEdge(
                (z - 1) * (H + 1) + H,
                snk,
                center[z]
            );
        }
    }

    // Road edges
    for (auto &r : roads) {

        int u = r[0];
        int v = r[1];
        int c = r[2];
        int tt = r[3];
        int k = r[4];

        for (int t = 0; t < k && t + tt <= H; t++) {

            addEdge(
                (u - 1) * (H + 1) + t,
                (v - 1) * (H + 1) + t + tt,
                c
            );
        }
    }

    // Dinic's Maximum Flow
    int flow = 0;

    while (bfs(src, snk, V)) {

        it = head;

        int f;

        while ((f = dfs(src, snk, INF)) > 0) {
            flow += f;
        }
    }

    cout << flow;

    return 0;
}
