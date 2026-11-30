typedef struct { int x, y; } Point;

int bfs(int a[100][100], int n, int m, Point start, Point goal) {
    assert(n > 0 && n <= 100 && m > 0 && m <= 100);
    int dist[100][100];
    Point q[10000];
    int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) dist[i][j] = -1;
    if (a[start.x][start.y] || a[goal.x][goal.y]) return -1;
    int head = 0, tail = 0;
    q[tail++] = start;
    dist[start.x][start.y] = 0;
    while (head < tail) {
        Point p = q[head++];
        if (p.x == goal.x && p.y == goal.y) return dist[p.x][p.y];
        for (int k = 0; k < 4; ++k) {
            int x = p.x + dx[k], y = p.y + dy[k];
            if (x < 0 || x >= n || y < 0 || y >= m) continue;
            if (a[x][y] || dist[x][y] != -1) continue;
            dist[x][y] = dist[p.x][p.y] + 1;
            q[tail++] = (Point){x, y};
        }
    }
    return -1;
}
