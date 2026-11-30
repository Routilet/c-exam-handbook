#include <limits.h>

int digit_value(int c) {
    if (c >= '0' && c <= '9') return c-'0';
    if (c >= 'a' && c <= 'z') return c-'a'+10;
    if (c >= 'A' && c <= 'Z') return c-'A'+10;
    return -1;
}

long long base_to_int(const char *s, int base) {
    if (base < 2 || base > 36) abort();
    bool negative = false;
    if (*s == '+' || *s == '-') { negative = (*s == '-'); ++s; }
    if (!*s) abort();
    unsigned long long magnitude = 0;
    unsigned long long limit = (unsigned long long)LLONG_MAX + (negative ? 1ULL : 0ULL);
    for (; *s; ++s) {
        int digit = digit_value((unsigned char)*s);
        if (digit < 0 || digit >= base) abort();
        if (magnitude > (limit - (unsigned long long)digit)/(unsigned)base)
            abort();
        magnitude = magnitude*(unsigned)base + (unsigned)digit;
    }
    if (negative) {
        if (magnitude == (unsigned long long)LLONG_MAX+1ULL) return LLONG_MIN;
        return -(long long)magnitude;
    }
    return (long long)magnitude;
}

void int_to_base(long long value, int base,
                                    char *out, size_t capacity) {
    static const char digits[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    if (base < 2 || base > 36 || !out || !capacity)
        abort();
    char reversed[70];
    size_t len = 0;
    bool negative = value < 0;
    unsigned long long magnitude = negative
        ? 0ULL - (unsigned long long)value : (unsigned long long)value;
    do {
        reversed[len++] = digits[magnitude % (unsigned)base];
        magnitude /= (unsigned)base;
    } while (magnitude);
    if (negative) reversed[len++] = '-';
    if (len >= capacity) abort();
    for (size_t i = 0; i < len; ++i) out[i] = reversed[len-1-i];
    out[len] = '\0';
}

int int_digit_count(long long n, int base) {
    if (base < 2 || base > 36) abort();
    unsigned long long x = n < 0 ? 0ULL-(unsigned long long)n : (unsigned long long)n;
    int count = 1;
    while (x >= (unsigned)base) { x /= (unsigned)base; ++count; }
    return count;
}

int int_digit_sum(long long n, int base) {
    if (base < 2 || base > 36) abort();
    unsigned long long x = n < 0 ? 0ULL-(unsigned long long)n : (unsigned long long)n;
    int total = 0;
    do { total += (int)(x % (unsigned)base); x /= (unsigned)base; } while (x);
    return total;
}

int int_digit_at(long long n, int base, int position) {
    if (base < 2 || base > 36 || position < 0)
        abort();
    unsigned long long x = n < 0 ? 0ULL-(unsigned long long)n : (unsigned long long)n;
    while (position-- && x) x /= (unsigned)base;
    return (int)(x % (unsigned)base);
}

int int_to_digits(long long value,int base,
                                      int *out,size_t capacity) {
    if(base<2 || base>36)abort();
    unsigned long long x=value<0?0ULL-(unsigned long long)value:(unsigned long
        long)value;
    int reversed[64],n=0;
    do {
        reversed[n++]=(int)(x%(unsigned)base);
        x/=(unsigned)base;
    }while(x);
    if((size_t)n>capacity)abort();
    for(int i=0;i<n;++i)out[i]=reversed[n-1-i];
    return n;
}

long long digits_to_int(const int *digits,int n,int base) {
    if(base<2 || base>36 || n<=0)abort();
    unsigned long long value=0;
    for(int i=0;i<n;++i) {
        if(digits[i]<0 || digits[i]>=base)
            abort();
        if(value>((unsigned long long)LLONG_MAX-(unsigned)digits[i])/(unsigned)base)
            abort();
        value=value*(unsigned)base+(unsigned)digits[i];
    }
    return (long long)value;
}

long long int_reverse_digits(long long n) {
    bool negative=n<0;
    unsigned long long x=negative?0ULL-(unsigned long long)n:(unsigned long long)n;
    unsigned long long limit=(unsigned long long)LLONG_MAX+(negative?1ULL:0ULL);
    unsigned long long result=0;
    do {
        unsigned long long digit=x%10ULL;
        if(result>(limit-digit)/10ULL)
            abort();
        result=result*10ULL+digit;
        x/=10ULL;
    }while(x);
    if(negative && result==(unsigned long long)LLONG_MAX+1ULL)return LLONG_MIN;
    return negative?-(long long)result:(long long)result;
}
