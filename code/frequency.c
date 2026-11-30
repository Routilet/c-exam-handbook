void frequency_ints(const int *values, int n,
                                       int *frequency, int max_value,
                                       size_t capacity) {
    if(n<0 || max_value<0 || (size_t)max_value>=capacity)
        abort();
    for(int x=0;x<=max_value;++x)frequency[x]=0;
    for(int i=0;i<n;++i) {
        int x=values[i];
        if(x<0 || x>max_value)
            abort();
        
        ++frequency[x];
    }
}
