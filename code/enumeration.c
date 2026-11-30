#define EXAM_ENUM_CAP 64

typedef struct {
    int n, r, started, finished;
    int indices[EXAM_ENUM_CAP];
} Combination;

Combination combination_new(int n, int r) {
    if (n < 0 || n > EXAM_ENUM_CAP || r < 0 || r > n)
        abort();
    Combination it = {0};
    it.n = n; it.r = r;
    for (int i = 0; i < r; ++i) it.indices[i] = i;
    return it;
}

bool combination_next(Combination *it) {
    assert(it);
    if (it->finished) return false;
    if (!it->started) { it->started = 1; return true; }
    int i = it->r - 1;
    while (i >= 0 && it->indices[i] == it->n - it->r + i) --i;
    if (i < 0) { it->finished = 1; return false; }
    ++it->indices[i];
    for (int j = i + 1; j < it->r; ++j)
        it->indices[j] = it->indices[j-1] + 1;
    return true;
}

typedef struct {
    int n, r, started, finished;
    int indices[EXAM_ENUM_CAP];
    int pool[EXAM_ENUM_CAP], cycles[EXAM_ENUM_CAP];
} Permutation;

Permutation permutation_new(int n, int r) {
    if (n < 0 || n > EXAM_ENUM_CAP || r < 0 || r > n)
        abort();
    Permutation it = {0};
    it.n = n; it.r = r;
    for (int i = 0; i < n; ++i) it.pool[i] = i;
    for (int i = 0; i < r; ++i) it.cycles[i] = n - i;
    return it;
}

bool permutation_next(Permutation *it) {
    assert(it);
    if (it->finished) return false;
    if (!it->started) {
        it->started = 1;
        for (int i = 0; i < it->r; ++i) it->indices[i] = it->pool[i];
        return true;
    }
    for (int i = it->r - 1; i >= 0; --i) {
        --it->cycles[i];
        if (it->cycles[i] == 0) {
            int first = it->pool[i];
            for (int j = i; j < it->n - 1; ++j) it->pool[j] = it->pool[j+1];
            it->pool[it->n-1] = first;
            it->cycles[i] = it->n - i;
        } else {
            int j = it->n - it->cycles[i];
            int tmp = it->pool[i]; it->pool[i] = it->pool[j]; it->pool[j] = tmp;
            for (int k = 0; k < it->r; ++k) it->indices[k] = it->pool[k];
            return true;
        }
    }
    it->finished = 1;
    return false;
}
