int n, path[100];
bool used[100];

void dfs(int depth) {
    if (depth == n) {
        for (int i = 0; i < n; ++i)
            printf("%s%d", i ? " " : "", path[i]);
        putchar('\n');
        return;
    }
    for (int i = 0; i < n; ++i) {
        if (used[i]) continue;
        used[i] = true;
        path[depth] = i;
        dfs(depth + 1);
        used[i] = false;
    }
}
