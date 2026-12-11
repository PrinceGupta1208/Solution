#include <bits/stdc++.h>
using namespace std;

struct State {
    int time, r, c, oxygen, mask;

    bool operator>(const State& other) const {
        return time > other.time;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, B, K;
    cin >> N >> M >> B >> K;

    vector<string> grid(N);
    int sr = -1, sc = -1;

    for (int i = 0; i < N; i++) {
        cin >> grid[i];

        for (int j = 0; j < M; j++) {
            if (grid[i][j] == 'S') {
                sr = i;
                sc = j;
            }
        }
    }

    const int INF = INT_MAX;

    // dist[row][col][oxygen][switchMask]
    vector dist(
        N,
        vector(
            M,
            vector(
                B + 1,
                vector<int>(1 << K, INF)
            )
        )
    );

    priority_queue<
        State,
        vector<State>,
        greater<State>
    > pq;

    dist[sr][sc][B][0] = 0;
    pq.push({0, sr, sc, B, 0});

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!pq.empty()) {
        State cur = pq.top();
        pq.pop();

        int t = cur.time;
        int r = cur.r;
        int c = cur.c;
        int oxy = cur.oxygen;
        int mask = cur.mask;

        if (t != dist[r][c][oxy][mask])
            continue;

        if (grid[r][c] == 'X') {
            cout << t;
            return 0;
        }

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (nr < 0 || nr >= N ||
                nc < 0 || nc >= M)
                continue;

            char ch = grid[nr][nc];

            if (ch == '#')
                continue;

            int newOxy = oxy;
            int newMask = mask;
            int cost = 1;

            if (ch == 'M') {
                cost = 3;
            }
            else if (ch == 'F') {
                if (newOxy == 0)
                    continue;

                newOxy--;
                cost = 2;
            }
            else if (ch == 'O') {
                newOxy = B;
                cost = 1;
            }
            else if (ch >= 'a' && ch < 'a' + K) {
                int bit = ch - 'a';
                newMask |= (1 << bit);
            }
            else if (ch >= 'A' && ch < 'A' + K) {
                int bit = ch - 'A';

                if (!(newMask & (1 << bit)))
                    continue;
            }

            int newTime = t + cost;

            if (newTime < dist[nr][nc][newOxy][newMask]) {
                dist[nr][nc][newOxy][newMask] = newTime;

                pq.push({
                    newTime,
                    nr,
                    nc,
                    newOxy,
                    newMask
                });
            }
        }
    }

    cout << -1;

    return 0;
}