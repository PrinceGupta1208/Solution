#include <bits/stdc++.h>
using namespace std;

class Fenwick {
public:
    int n;
    vector<int> bit;

    Fenwick(int size) {
        n = size;
        bit.assign(n + 1, 0);
    }

    void add(int i, int d) {
        i++;

        while (i <= n) {
            bit[i] += d;
            i += i & -i;
        }
    }

    int pref(int i) {
        if (i < 0)
            return 0;

        int sum = 0;
        i++;

        while (i > 0) {
            sum += bit[i];
            i -= i & -i;
        }

        return sum;
    }

    int kth(int k) {
        int idx = 0;
        int pw = 1;

        while (pw <= n)
            pw <<= 1;

        while (pw > 0) {
            int t = idx + pw;

            if (t <= n && bit[t] < k) {
                idx = t;
                k -= bit[t];
            }

            pw >>= 1;
        }

        return idx;
    }
};

struct Record {
    string kind;
    int first, second;
    vector<int> deleted;
};

void solve() {
    int n;

    while (cin >> n) {
        if (n == 0) {
            cout << '\n';
            break;
        }

        vector<char> ch;
        vector<bool> prot, alive, isMark;
        vector<int> markers;
        vector<Record> hist;

        Fenwick aliveFT(n + 5);
        Fenwick eligFT(n + 5);

        auto segStart = [&]() -> int {
            return markers.empty() ? 0 : markers.back() + 1;
        };

        auto rightmost = [&](Fenwick &ft) -> int {
            int s = segStart();
            int before = ft.pref(s - 1);
            int total = ft.pref((int)ch.size() - 1);

            if (total - before <= 0)
                return -1;

            return ft.kth(total);
        };

        auto kill = [&](int i) {
            if (!alive[i])
                return;

            alive[i] = false;

            if (!isMark[i]) {
                aliveFT.add(i, -1);

                if (!prot[i])
                    eligFT.add(i, -1);
            }
        };

        auto revive = [&](int i) {
            if (alive[i])
                return;

            alive[i] = true;

            if (!isMark[i]) {
                aliveFT.add(i, 1);

                if (!prot[i])
                    eligFT.add(i, 1);
            }
        };

        auto toggle = [&](int i) {
            prot[i] = !prot[i];

            if (alive[i] && !isMark[i])
                eligFT.add(i, prot[i] ? -1 : 1);
        };

        auto appendChar = [&](char c, bool mark) -> int {
            int idx = ch.size();

            ch.push_back(c);
            prot.push_back(false);
            alive.push_back(true);
            isMark.push_back(mark);

            if (mark) {
                markers.push_back(idx);
            } else {
                aliveFT.add(idx, 1);
                eligFT.add(idx, 1);
            }

            return idx;
        };

        for (int j = 0; j < n; j++) {
            string cmd;

            if (!(cin >> cmd))
                break;

            if (cmd == "PRINT") {
                char c;
                cin >> c;

                if (c == '#') {
                    int idx = appendChar('#', true);
                    hist.push_back({"marker", idx, -1, {}});
                }

                else if (c == '~') {
                    int i = rightmost(eligFT);

                    if (i != -1) {
                        kill(i);
                        hist.push_back({"del", i, -1, {}});
                    }
                }

                else if (c >= 'A' && c <= 'Z') {
                    int i = rightmost(eligFT);

                    if (i != -1)
                        kill(i);

                    int idx = appendChar(c, false);
                    hist.push_back({"uprint", i, idx, {}});
                }

                else {
                    int idx = appendChar(c, false);
                    hist.push_back({"print", idx, -1, {}});
                }
            }

            else if (cmd == "BACKSPACE") {
                int i = rightmost(eligFT);

                if (i != -1) {
                    kill(i);
                    hist.push_back({"del", i, -1, {}});
                }
            }

            else if (cmd == "LOCK") {
                int i = rightmost(aliveFT);

                if (i != -1) {
                    toggle(i);
                    hist.push_back({"lock", i, -1, {}});
                }
            }

            else if (cmd == "ERASE") {
                int k;
                cin >> k;

                vector<int> deleted;

                for (int j = 0; j < k; j++) {
                    int i = rightmost(eligFT);

                    if (i == -1)
                        break;

                    kill(i);
                    deleted.push_back(i);
                }

                if (!deleted.empty()) {
                    hist.push_back({
                        "erase", -1, -1, move(deleted)
                    });
                }
            }

            else if (cmd == "UNDO") {
                if (hist.empty())
                    continue;

                Record rec = move(hist.back());
                hist.pop_back();

                if (rec.kind == "print") {
                    kill(rec.first);
                }

                else if (rec.kind == "marker") {
                    alive[rec.first] = false;
                    markers.pop_back();
                }

                else if (rec.kind == "del") {
                    revive(rec.first);
                }

                else if (rec.kind == "uprint") {
                    kill(rec.second);

                    if (rec.first != -1)
                        revive(rec.first);
                }

                else if (rec.kind == "lock") {
                    toggle(rec.first);
                }

                else if (rec.kind == "erase") {
                    for (int i : rec.deleted)
                        revive(i);
                }
            }
        }

        string answer;

        for (int i = 0; i < (int)ch.size(); i++) {
            if (alive[i] && !isMark[i])
                answer.push_back(ch[i]);
        }

        cout << answer;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}