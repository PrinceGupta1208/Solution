#include <bits/stdc++.h>
using namespace std;

int H, W, K;
int best = INT_MAX;

unordered_set<string> deadStates;

struct Cell {
    int x, y;
};

struct Shape {
    vector<Cell> cells;
    int width, height;
    string key;

    Shape(const vector<Cell>& list) {
        int minX = INT_MAX, minY = INT_MAX;
        int maxX = INT_MIN, maxY = INT_MIN;

        for (const Cell& c : list) {
            minX = min(minX, c.x);
            minY = min(minY, c.y);
            maxX = max(maxX, c.x);
            maxY = max(maxY, c.y);
        }

        for (const Cell& c : list) {
            cells.push_back({
                c.x - minX,
                c.y - minY
            });
        }

        width = maxX - minX + 1;
        height = maxY - minY + 1;

        sort(cells.begin(), cells.end(),
             [](const Cell& a, const Cell& b) {
            if (a.y != b.y)
                return a.y < b.y;

            return a.x < b.x;
        });

        for (const Cell& c : cells) {
            key += to_string(c.x) + ",";
            key += to_string(c.y) + ";";
        }
    }
};

vector<Shape> parseAndRotate(const string& line) {
    vector<Cell> vertices;

    int x = 0, y = 0;
    vertices.push_back({x, y});

    int i = 0;

    while (i < (int)line.size()) {
        while (i < (int)line.size() &&
               (isspace(line[i]) || line[i] == ',')) {
            i++;
        }

        if (i >= (int)line.size())
            break;

        char d = toupper(line[i++]);

        while (i < (int)line.size() &&
               isspace(line[i])) {
            i++;
        }

        int start = i;

        while (i < (int)line.size() &&
               isdigit(line[i])) {
            i++;
        }

        if (start == i)
            continue;

        int len = stoi(line.substr(start, i - start));

        if (d == 'N')
            y += len;
        else if (d == 'S')
            y -= len;
        else if (d == 'E')
            x += len;
        else if (d == 'W')
            x -= len;
        else
            return {};

        vertices.push_back({x, y});
    }

    if (x != 0 || y != 0 || vertices.size() < 4)
        return {};

    int minX = INT_MAX, maxX = INT_MIN;
    int minY = INT_MAX, maxY = INT_MIN;

    for (const Cell& p : vertices) {
        minX = min(minX, p.x);
        maxX = max(maxX, p.x);
        minY = min(minY, p.y);
        maxY = max(maxY, p.y);
    }

    vector<Cell> base;

    for (int cy = minY; cy < maxY; cy++) {
        for (int cx = minX; cx < maxX; cx++) {

            double px = cx + 0.5;
            double py = cy + 0.5;

            bool inside = false;

            int size = vertices.size();

            for (int a = 0, b = size - 1;
                 a < size; b = a++) {

                Cell p1 = vertices[a];
                Cell p2 = vertices[b];

                if ((p1.y > py) != (p2.y > py)) {

                    double crossX = p1.x +
                        (py - p1.y) *
                        (p2.x - p1.x) /
                        (double)(p2.y - p1.y);

                    if (px < crossX)
                        inside = !inside;
                }
            }

            if (inside)
                base.push_back({cx, cy});
        }
    }

    if (base.empty())
        return {};

    vector<Shape> orientations;
    unordered_set<string> seen;

    vector<Cell> current = base;

    for (int r = 0; r < 4; r++) {
        Shape s(current);

        if (s.width <= W &&
            s.height <= H &&
            seen.insert(s.key).second) {

            orientations.push_back(s);
        }

        vector<Cell> next;

        for (const Cell& c : current) {
            next.push_back({c.y, -c.x});
        }

        current = move(next);
    }

    return orientations;
}

int towerHeight(const vector<uint64_t>& board) {
    for (int r = H - 1; r >= 0; r--) {
        if (board[r] != 0)
            return r + 1;
    }

    return 0;
}

string stateKey(int index,
                const vector<uint64_t>& board) {

    string key = to_string(index) + ":";

    for (uint64_t row : board) {
        key += to_string(row) + ",";
    }

    return key;
}

void dfs(int index,
         const vector<uint64_t>& board,
         const vector<vector<Shape>>& blocks) {

    int currentHeight = towerHeight(board);

    if (currentHeight >= best)
        return;

    if (index == K) {
        best = min(best, currentHeight);
        return;
    }

    string state = stateKey(index, board);

    if (!deadStates.insert(state).second)
        return;

    unordered_set<string> nextBoards;

    for (const Shape& shape : blocks[index]) {

        if (shape.width > W || shape.height > H)
            continue;

        for (int left = 0;
             left + shape.width <= W; left++) {

            int bottom = H;

            while (bottom > 0) {
                int candidate = bottom - 1;
                bool collision = false;

                for (const Cell& c : shape.cells) {

                    int xx = left + c.x;
                    int yy = candidate + c.y;

                    if (yy < 0 ||
                        (yy < H &&
                         (board[yy] & (1ULL << xx)))) {

                        collision = true;
                        break;
                    }
                }

                if (collision)
                    break;

                bottom = candidate;
            }

            bool valid = true;
            vector<uint64_t> updated = board;

            for (const Cell& c : shape.cells) {

                int xx = left + c.x;
                int yy = bottom + c.y;

                if (xx < 0 || xx >= W ||
                    yy < 0 || yy >= H) {

                    valid = false;
                    break;
                }

                updated[yy] |= (1ULL << xx);
            }

            if (!valid)
                continue;

            string boardKey = stateKey(0, updated);

            if (!nextBoards.insert(boardKey).second)
                continue;

            dfs(index + 1, updated, blocks);
        }
    }
}

bool nextNonEmpty(string& line) {
    while (getline(cin, line)) {
        size_t start = line.find_first_not_of(" \t\r\n");

        if (start != string::npos) {
            size_t end = line.find_last_not_of(" \t\r\n");
            line = line.substr(start, end - start + 1);
            return true;
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;

    if (!nextNonEmpty(line))
        return 0;

    stringstream ss(line);
    ss >> H >> W;

    if (!nextNonEmpty(line))
        return 0;

    K = stoi(line);

    vector<vector<Shape>> blocks(K);

    for (int i = 0; i < K; i++) {

        if (!nextNonEmpty(line))
            return 0;

        blocks[i] = parseAndRotate(line);
    }

    vector<uint64_t> emptyBoard(H, 0);

    dfs(0, emptyBoard, blocks);

    if (best == INT_MAX)
        cout << "GAME OVER!";
    else
        cout << best;

    return 0;
}