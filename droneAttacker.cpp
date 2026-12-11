
#include <bits/stdc++.h>
using namespace std;

const int INF = INT_MAX / 2;

struct State {
    int time, r, c, oxygen, mask;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C;
    cin >> R >> C;

    vector<string> g(R);
    int gr = 0, gc = 0;

    for (int i = 0; i < R; i++) {
        cin >> g[i];
        for (int j = 0; j < C; j++) {
            if (g[i][j] == '+') {
                gr = i;
                gc = j;
            }
        }
    }

    string names[] = {
        "N", "NE", "E", "SE", "S", "SW", "W", "NW"
    };

    int drow[] = {-1, -1, 0, 1, 1, 1, 0, -1};
    int dcol[] = {0, 1, 1, 1, 0, -1, -1, -1};

    string sd;
    cin >> sd;

    int initDir = 0;
    for (int i = 0; i < 8; i++) {
        if (names[i] == sd) {
            initDir = i;
        }
    }

    int K;
    cin >> K;

    vector<int> ar(K), ac(K), vr(K), vc(K);

    for (int i = 0; i < K; i++) {
        cin >> ar[i] >> ac[i] >> vr[i] >> vc[i];
    }

    int D;
    cin >> D;

    vector<int> pre(K, 0);

    for (int i = 0; i < D; i++) {
        int a, b;
        cin >> a >> b;

        --a;
        --b;

        pre[b] |= (1 << a);
    }

    int rot, fire, cool;
    cin >> rot >> fire >> cool;

    int DL;
    cin >> DL;

    // Visibility calculations
    vector<vector<int>> visDir(K, vector<int>(DL + 1, -1));
    vector<vector<int>> visDist(K, vector<int>(DL + 1, 0));

    for (int k = 0; k < K; k++) {
        int r = ar[k], c = ac[k];
        int vR = vr[k], vC = vc[k];

        for (int t = 0; t <= DL; t++) {

            if (t > 0) {
                int p = r + vR;

                if (R == 1) {
                    p = 0;
                }
                else if (p < 0) {
                    p = -p;
                    vR = -vR;
                }
                else if (p > R - 1) {
                    p = 2 * (R - 1) - p;
                    vR = -vR;
                }

                r = p;

                int q = c + vC;

                if (C == 1) {
                    q = 0;
                }
                else if (q < 0) {
                    q = -q;
                    vC = -vC;
                }
                else if (q > C - 1) {
                    q = 2 * (C - 1) - q;
                    vC = -vC;
                }

                c = q;
            }

            visDir[k][t] = -1;

            int dr = r - gr;
            int dc = c - gc;

            if (dr == 0 && dc == 0) {
                continue;
            }

            if (!(dr == 0 || dc == 0 ||
                  abs(dr) == abs(dc))) {
                continue;
            }

            int dist = max(abs(dr), abs(dc));

            int sr = (dr > 0) - (dr < 0);
            int scc = (dc > 0) - (dc < 0);

            bool ok = true;

            for (int i = 1; i < dist; i++) {
                if (g[gr + i * sr][gc + i * scc] == '#') {
                    ok = false;
                    break;
                }
            }

            if (!ok) {
                continue;
            }

            for (int d = 0; d < 8; d++) {
                if (drow[d] == sr && dcol[d] == scc) {
                    visDir[k][t] = d;
                }
            }

            visDist[k][t] = dist;
        }
    }

    // Dynamic Programming
    int T = DL + 1;

    int full = (1 << K) - 1;

    vector<int> dp((1 << K) * 8 * T, INF);

    dp[(0 * 8 + initDir) * T] = 0;

    int ans = INF;

    for (int mask = 0; mask < full; mask++) {

        for (int t = 0; t <= DL; t++) {

            for (int d = 0; d < 8; d++) {

                int idx = (mask * 8 + d) * T + t;

                int cost = dp[idx];

                if (cost >= INF) {
                    continue;
                }

                // Wait or rotate
                if (t < DL) {

                    // Wait
                    int i1 = (mask * 8 + d) * T + t + 1;

                    dp[i1] = min(dp[i1], cost);

                    // Rotate clockwise
                    int d1 = (d + 1) % 8;

                    int i2 = (mask * 8 + d1) * T + t + 1;

                    dp[i2] = min(dp[i2], cost + rot);

                    // Rotate anticlockwise
                    int d2 = (d + 7) % 8;

                    int i3 = (mask * 8 + d2) * T + t + 1;

                    dp[i3] = min(dp[i3], cost + rot);
                }

                // Fire at targets
                for (int k = 0; k < K; k++) {

                    if (mask & (1 << k)) {
                        continue;
                    }

                    // Check dependencies
                    if ((pre[k] & mask) != pre[k]) {
                        continue;
                    }

                    // Check visibility and direction
                    if (visDir[k][t] != d) {
                        continue;
                    }

                    int nc = cost + visDist[k][t] * fire;

                    int nm = mask | (1 << k);

                    if (nm == full) {
                        ans = min(ans, nc);
                    }
                    else {
                        long long nt = (long long)t + cool;

                        if (nt <= DL) {
                            int newIdx = (nm * 8 + d) * T + (int)nt;

                            dp[newIdx] = min(dp[newIdx], nc);
                        }
                    }
                }
            }
        }
    }

    if (ans >= INF)
    cout << -1;
else
    cout << ans;

    return 0;
}
