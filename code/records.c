typedef struct {
    int id;
    double score;
} Student;

int cmp(const void *pa, const void *pb) {
    const Student *a = pa, *b = pb;
    return (a->id > b->id) - (a->id < b->id);
}

int find_records_by(const Student *a, int n, int id) {
    for (int i = 0; i < n; ++i)
        if (a[i].id == id) return i;
    return -1;
}

int binary_search_records_by(const Student *a, int n, int id) {
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m].id < id) l = m + 1;
        else r = m;
    }
    return l < n && a[l].id == id ? l : -1;
}
