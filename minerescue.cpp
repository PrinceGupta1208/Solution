#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <unordered_map>
#include <algorithm>
#include <cstdint>

using namespace std;

struct Edge {
    int to;
    long long time;
    long long ox;
    int col_id;
};

struct State {
    long long t;
    long long ox;
    int u;
    int wmask;
    int cmask;
    bool operator>(const State& o) const {
        if (t != o.t) return t > o.t;
        return ox < o.ox;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    long long B;
    if (!(cin >> N >> M >> B >> K)) return 0;

    struct RawEdge {
        int u, v;
        long long t, o;
    };
    vector<RawEdge> raw_edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> raw_edges[i].u >> raw_edges[i].v >> raw_edges[i].t >> raw_edges[i].o;
        raw_edges[i].u--;
        raw_edges[i].v--;
    }

    vector<int> worker_id(N, -1);
    for (int i = 0; i < K; ++i) {
        int w;
        cin >> w;
        worker_id[w - 1] = i;
    }

    int R;
    cin >> R;
    vector<char> is_refill(N, 0);
    for (int i = 0; i < R; ++i) {
        int r;
        cin >> r;
        is_refill[r - 1] = 1;
    }

    int C;
    cin >> C;
    map<pair<int, int>, int> col_map;
    for (int i = 0; i < C; ++i) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        if (u > v) swap(u, v);
        col_map[{u, v}] = i;
    }

    int S, D;
    cin >> S >> D;
    S--;
    D--;

    vector<vector<Edge>> adj(N);
    for (const auto& e : raw_edges) {
        int a = min(e.u, e.v);
        int b = max(e.u, e.v);
        int cid = -1;
        auto it = col_map.find({a, b});
        if (it != col_map.end()) cid = it->second;
        adj[e.u].push_back({e.v, e.t, e.o, cid});
        adj[e.v].push_back({e.u, e.t, e.o, cid});
    }

    int full_wmask = (1 << K) - 1;
    int start_wmask = 0;
    if (worker_id[S] != -1) start_wmask |= (1 << worker_id[S]);

    bool use_vec = false;
    uint64_t total_states = 0;
    if (K + C <= 22) {
        total_states = static_cast<uint64_t>(N) << (K + C);
        if (total_states <= 4000000ULL) use_vec = true;
    }

    vector<long long> best_ox_vec;
    unordered_map<uint64_t, long long> best_ox_map;
    if (use_vec) {
        best_ox_vec.assign(total_states, -1);
    } else {
        best_ox_map.reserve(1 << 16);
    }

    auto encode = [&](int u, int wmask, int cmask) -> uint64_t {
        return (((static_cast<uint64_t>(u) << K) | static_cast<uint64_t>(wmask)) << C) | static_cast<uint64_t>(cmask);
    };

    auto get_best = [&](uint64_t key) -> long long {
        if (use_vec) return best_ox_vec[key];
        auto it = best_ox_map.find(key);
        return it == best_ox_map.end() ? -1 : it->second;
    };

    auto set_best = [&](uint64_t key, long long val) {
        if (use_vec) {
            best_ox_vec[key] = val;
        } else {
            best_ox_map[key] = val;
        }
    };

    priority_queue<State, vector<State>, greater<State>> pq;
    pq.push({0, B, S, start_wmask, 0});

    while (!pq.empty()) {
        State cur = pq.top();
        pq.pop();

        uint64_t key = encode(cur.u, cur.wmask, cur.cmask);
        if (cur.ox <= get_best(key)) continue;
        set_best(key, cur.ox);

        if (cur.u == D && cur.wmask == full_wmask) {
            cout << cur.t;
            return 0;
        }

        for (const auto& e : adj[cur.u]) {
            if (e.col_id != -1 && (cur.cmask & (1 << e.col_id))) continue;
            if (cur.ox < e.ox) continue;

            long long nt = cur.t + e.time;
            long long nox = cur.ox - e.ox;
            if (is_refill[e.to]) nox = B;

            int nwmask = cur.wmask;
            if (worker_id[e.to] != -1) nwmask |= (1 << worker_id[e.to]);

            int ncmask = cur.cmask;
            if (e.col_id != -1) ncmask |= (1 << e.col_id);

            uint64_t nkey = encode(e.to, nwmask, ncmask);
            if (nox > get_best(nkey)) {
                pq.push({nt, nox, e.to, nwmask, ncmask});
            }
        }
    }

    cout << -1;
    return 0;
}