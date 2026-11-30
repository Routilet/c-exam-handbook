int linear_search_ints(const int *a, int n, int key) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) if (a[i] == key) return i;
    return -1;
}

int find_ints(const int *a, int n, int key) {
    return linear_search_ints(a, n, key);
}

int find_lls(const long long *a,int n,long long key) {
    assert(n >= 0);
    for(int i=0;i<n;++i)if(a[i]==key)return i;
    return -1;
}

int find_doubles(const double *a,int n,double key) {
    assert(n >= 0);
    for(int i=0;i<n;++i)if(a[i]==key)return i;
    return -1;
}

int count_ints(const int *a, int n, int key) {
    assert(n >= 0);
    int count = 0;
    for (int i = 0; i < n; ++i) if (a[i] == key) ++count;
    return count;
}

int count_lls(const long long *a, int n, long long key) {
    assert(n >= 0);
    int count = 0;
    for (int i = 0; i < n; ++i) if (a[i] == key) ++count;
    return count;
}

int count_doubles(const double *a, int n, double key) {
    assert(n >= 0);
    int count = 0;
    for (int i = 0; i < n; ++i) if (a[i] == key) ++count;
    return count;
}
