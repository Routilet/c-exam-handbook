#define EXAM_BIGINT_CAP 2048

typedef struct {
    int sign, len;
    unsigned char d[EXAM_BIGINT_CAP];
} BigInt;

void bigint_zero(BigInt *out) {
    assert(out);
    memset(out, 0, sizeof(*out));
    out->len = 1;
}

void bigint_normalize(BigInt *a) {
    while (a->len > 1 && !a->d[a->len-1]) --a->len;
    if (a->len == 1 && !a->d[0]) a->sign = 0;
    else if (!a->sign) a->sign = 1;
}

int bigint_cmp_abs(const BigInt *a, const BigInt *b) {
    if (a->len != b->len) return (a->len > b->len) ? 1 : -1;
    for (int i = a->len - 1; i >= 0; --i)
        if (a->d[i] != b->d[i]) return (a->d[i] > b->d[i]) ? 1 : -1;
    return 0;
}

void bigint_add_abs(BigInt *out, const BigInt *a,
                                       const BigInt *b) {
    bigint_zero(out);
    int n = a->len > b->len ? a->len : b->len;
    int carry = 0;
    for (int i = 0; i < n; ++i) {
        int value = (i < a->len ? a->d[i] : 0) +
                    (i < b->len ? b->d[i] : 0) + carry;
        out->d[i] = (unsigned char)(value % 10);
        carry = value / 10;
    }
    out->len = n;
    if (carry) {
        if (n >= EXAM_BIGINT_CAP) abort();
        out->d[out->len++] = (unsigned char)carry;
    }
    out->sign = 1;
    bigint_normalize(out);
}

void bigint_sub_abs(BigInt *out, const BigInt *a,
                                       const BigInt *b) {
    bigint_zero(out);
    out->len = a->len;
    int borrow = 0;
    for (int i = 0; i < a->len; ++i) {
        int value = a->d[i] - (i < b->len ? b->d[i] : 0) - borrow;
        borrow = value < 0;
        if (borrow) value += 10;
        out->d[i] = (unsigned char)value;
    }
    out->sign = 1;
    bigint_normalize(out);
}

void bigint_sub_abs_inplace(BigInt *a, const BigInt *b) {
    int borrow = 0;
    for (int i = 0; i < a->len; ++i) {
        int value = a->d[i] - (i < b->len ? b->d[i] : 0) - borrow;
        borrow = value < 0;
        if (borrow) value += 10;
        a->d[i] = (unsigned char)value;
    }
    bigint_normalize(a);
}

void bigint_from_str(BigInt *out, const char *text) {
    if (!text || !out) abort();
    bool negative = false;
    if (*text == '+' || *text == '-') { negative = *text == '-'; ++text; }
    if (!*text) abort();
    size_t len = strlen(text);
    if (len > EXAM_BIGINT_CAP) abort();
    BigInt temp;
    bigint_zero(&temp);
    temp.len = (int)len;
    temp.sign = negative ? -1 : 1;
    for (size_t i = 0; i < len; ++i) {
        char c = text[len-1-i];
        if (c < '0' || c > '9') abort();
        temp.d[i] = (unsigned char)(c-'0');
    }
    bigint_normalize(&temp);
    *out = temp;
}

void bigint_from_ll(BigInt *out, long long value) {
    assert(out);
    BigInt temp;
    bigint_zero(&temp);
    unsigned long long x = value < 0 ? 0ULL-(unsigned long long)value :
                                              (unsigned long long)value;
    int n = 0;
    do {
        if (n >= EXAM_BIGINT_CAP) abort();
        temp.d[n++] = (unsigned char)(x % 10ULL);
        x /= 10ULL;
    } while (x);
    temp.len = n;
    temp.sign = value == 0 ? 0 : (value < 0 ? -1 : 1);
    *out = temp;
}

void bigint_to_str(const BigInt *a, char *out,
                                      size_t capacity) {
    if (!a || !out) abort();
    size_t required = (size_t)a->len + (a->sign < 0 ? 1U : 0U) + 1U;
    if (required > capacity) abort();
    size_t pos = 0;
    if (a->sign < 0) out[pos++] = '-';
    for (int i = a->len - 1; i >= 0; --i) out[pos++] = (char)('0'+a->d[i]);
    out[pos] = '\0';
}

void bigint_print(const BigInt *a, const char *end) {
    if (!a || !end) abort();
    if (a->sign < 0) putchar('-');
    for (int i = a->len - 1; i >= 0; --i)
        putchar('0' + a->d[i]);
    fputs(end, stdout);
}

int bigint_compare(const BigInt *a, const BigInt *b) {
    if (a->sign != b->sign) return (a->sign > b->sign) ? 1 : -1;
    if (!a->sign) return 0;
    int cmp = bigint_cmp_abs(a, b);
    return a->sign > 0 ? cmp : -cmp;
}

void bigint_add(BigInt *out, const BigInt *a,
                               const BigInt *b) {
    assert(out && a && b);
    BigInt result;
    if (!a->sign) result = *b;
    else if (!b->sign) result = *a;
    else if (a->sign == b->sign) {
        bigint_add_abs(&result, a, b);
        if (result.sign) result.sign = a->sign;
    } else {
        int cmp = bigint_cmp_abs(a, b);
        if (cmp == 0) bigint_zero(&result);
        else if (cmp > 0) {
            bigint_sub_abs(&result, a, b);
            result.sign = a->sign;
        } else {
            bigint_sub_abs(&result, b, a);
            result.sign = b->sign;
        }
    }
    *out = result;
}

void bigint_sub(BigInt *out, const BigInt *a,
                               const BigInt *b) {
    assert(out && a && b);
    BigInt inverted = *b;
    inverted.sign = -inverted.sign;
    bigint_add(out, a, &inverted);
}

void bigint_mul(BigInt *out, const BigInt *a,
                               const BigInt *b) {
    assert(out && a && b);
    BigInt result;
    bigint_zero(&result);
    if (!a->sign || !b->sign) { *out = result; return; }
    if (a->len + b->len - 1 > EXAM_BIGINT_CAP)
        abort();
    for (int i = 0; i < a->len; ++i) {
        int carry = 0, j = 0;
        for (; j < b->len || carry; ++j) {
            int position = i+j;
            if (position >= EXAM_BIGINT_CAP) abort();
            int value = result.d[position] + carry +
                (j < b->len ? a->d[i] * b->d[j] : 0);
            result.d[position] = (unsigned char)(value % 10);
            carry = value / 10;
        }
    }
    int size = a->len+b->len;
    result.len = size <= EXAM_BIGINT_CAP ? size : EXAM_BIGINT_CAP;
    result.sign = a->sign*b->sign;
    bigint_normalize(&result);
    *out = result;
}

void bigint_mul_small(BigInt *out, const BigInt *a, int factor) {
    if (!out || !a) abort();
    if (factor == 0 || !a->sign) { bigint_zero(out); return; }
    unsigned long long x = factor < 0 ? 0ULL-(unsigned long long)factor :
        (unsigned)factor;
    BigInt result;
    bigint_zero(&result);
    unsigned long long carry = 0;
    int i = 0;
    for (; i < a->len || carry; ++i) {
        if (i >= EXAM_BIGINT_CAP) abort();
        unsigned long long value = carry +
            (i < a->len ? (unsigned long long)a->d[i]*x : 0ULL);
        result.d[i] = (unsigned char)(value%10ULL);
        carry = value/10ULL;
    }
    result.len = i;
    result.sign = a->sign * (factor < 0 ? -1 : 1);
    bigint_normalize(&result);
    *out = result;
}

void bigint_div_small(BigInt *quotient, int *remainder,
                                    const BigInt *a, int divisor) {
    if (!quotient || !remainder || !a || divisor == 0)
        abort();
    unsigned long long x = divisor < 0 ? 0ULL-(unsigned long long)divisor :
        (unsigned)divisor;
    BigInt result;
    bigint_zero(&result);
    result.len = a->len;
    unsigned long long carry = 0;
    for (int i = a->len-1; i >= 0; --i) {
        unsigned long long current = carry*10ULL + a->d[i];
        result.d[i] = (unsigned char)(current/x);
        carry = current%x;
    }
    result.sign = a->sign*(divisor < 0 ? -1 : 1);
    bigint_normalize(&result);
    *quotient = result;
    *remainder = (int)carry*(a->sign < 0 ? -1 : 1);
}

void bigint_divmod(BigInt *quotient, BigInt *remainder,
                                 const BigInt *a, const BigInt *b) {
    if (!quotient || !remainder || !a || !b || quotient == remainder)
        abort();
    if (!b->sign) abort();
    BigInt q, r;
    bigint_zero(&q);
    bigint_zero(&r);
    q.len = a->len;
    for (int i = a->len-1; i >= 0; --i) {
        if (r.len == EXAM_BIGINT_CAP && r.sign)
            abort();
        if (r.sign) {
            for (int j = r.len; j > 0; --j) r.d[j] = r.d[j-1];
            ++r.len;
        }
        r.d[0] = a->d[i];
        r.sign = 1;
        bigint_normalize(&r);
        int digit = 0;
        while (bigint_cmp_abs(&r, b) >= 0) {
            bigint_sub_abs_inplace(&r, b);
            ++digit;
            if (digit > 9) abort();
        }
        q.d[i] = (unsigned char)digit;
    }
    q.sign = a->sign * b->sign;
    r.sign = a->sign;
    bigint_normalize(&q);
    bigint_normalize(&r);
    *quotient = q;
    *remainder = r;
}

void bigint_factorial(BigInt *out, int n) {
    if (!out || n < 0) abort();
    BigInt result;
    bigint_zero(&result);
    result.d[0] = 1;
    result.sign = 1;
    for (int i = 2; i <= n; ++i)
        bigint_mul_small(&result, &result, i);
    *out = result;
}

bool try_read_bigint(BigInt *out) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) return false;
    ungetc(c, stdin);
    char s[EXAM_BIGINT_CAP + 2];
    read_word(s, sizeof s);
    bigint_from_str(out, s);
    return true;
}

void read_bigint(BigInt *out) {
    char s[EXAM_BIGINT_CAP + 2];
    read_word(s, sizeof s);
    bigint_from_str(out, s);
}
