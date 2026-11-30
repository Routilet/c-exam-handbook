void swap_ints(int *array, int i, int j) {
    assert(i >= 0 && j >= 0);
    int temp = array[i]; array[i] = array[j]; array[j] = temp;
}

void reverse_ints(int *array, int n) {
    assert(n >= 0);
    for (int i = 0; i < n / 2; ++i) {
        int temp = array[i];
        array[i] = array[n-1-i];
        array[n-1-i] = temp;
    }
}

void reverse_lls(long long *a,int n) {
    assert(n >= 0);
    for(int i=0;i<n/2;++i) {
        long long t=a[i];a[i]=a[n-1-i];a[n-1-i]=t;
    }
}

void reverse_doubles(double *a,int n) {
    assert(n >= 0);
    for(int i=0;i<n/2;++i) {
        double t=a[i];a[i]=a[n-1-i];a[n-1-i]=t;
    }
}
