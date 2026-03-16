#include <iostream>
#include <fstream>
using namespace std;

//最大空洞数（编译期常量）
const int MAX_HOLES = 1000;

//空洞结构体
struct Hole {
    int x, y, z;
};

//DFS辅助函数
void dfs(int curr, int n, int h, int r, const Hole holes[],
    bool connect[][MAX_HOLES], bool visited[], bool& can_escape) {
    if (can_escape) return;
    if (holes[curr].z >= h - r) {
        can_escape = true;
        return;
    }
    for (int j = 0; j < n; ++j) {
        if (connect[curr][j] && !visited[j]) {
            visited[j] = true;
            dfs(j, n, h, r, holes, connect, visited, can_escape);
            if (can_escape) return;
        }
    }
}

//核心求解函数
bool solveEscape(int n, int h, int r, const Hole holes[]) {
    bool connect[MAX_HOLES][MAX_HOLES];

    //初始化为 false
    for (int i = 0; i < MAX_HOLES; ++i) {
        for (int j = 0; j < MAX_HOLES; ++j) {
            connect[i][j] = false;
        }
    }

    //构建邻接关系
    long long r2 = 4LL * r * r;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            long long dx = (long long)holes[i].x - holes[j].x;
            long long dy = (long long)holes[i].y - holes[j].y;
            long long dz = (long long)holes[i].z - holes[j].z;
            long long dist_sq = dx * dx + dy * dy + dz * dz;
            if (dist_sq <= r2) {
                connect[i][j] = true;
                connect[j][i] = true;
            }
        }
    }

    bool visited[MAX_HOLES];
    for (int i = 0; i < MAX_HOLES; ++i) {
        visited[i] = false;
    }

    bool can_escape = false;

    for (int i = 0; i < n; ++i) {
        if (holes[i].z <= r) {
            if (!visited[i]) {
                visited[i] = true;
                dfs(i, n, h, r, holes, connect, visited, can_escape);
                if (can_escape) break;
            }
        }
    }

    return can_escape;
}

int main() {
    ifstream ifile("Jerry.in.txt");
    if (!ifile.is_open()) {
        cerr << "无法打开 Jerry.in" << endl;
        return 1;
    }

    int T;
    ifile >> T;

    while (T--) {
        int n, h, r;
        ifile >> n >> h >> r;

        Hole holes[MAX_HOLES];
        for (int i = 0; i < n; ++i) {
            ifile >> holes[i].x >> holes[i].y >> holes[i].z;
        }

        bool result = solveEscape(n, h, r, holes);
        cout << (result ? "Yes" : "No") << endl;
    }

    ifile.close();
    return 0;
}