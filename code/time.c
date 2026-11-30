typedef struct { int hour, minute, second; } Time;

bool time_valid(Time t) {
    return t.hour >= 0 && t.hour < 24 && t.minute >= 0 &&
           t.minute < 60 && t.second >= 0 && t.second < 60;
}

Time time_new(int h, int m, int s) {
    Time t = {h, m, s};
    assert(time_valid(t));
    return t;
}

Time time_read(void) {
    int h = read_int(), m = read_int(), s = read_int();
    return time_new(h, m, s);
}

int time_to_seconds(Time t) {
    assert(time_valid(t));
    return 3600*t.hour + 60*t.minute + t.second;
}

Time time_from_seconds(int seconds) {
    assert(seconds >= 0 && seconds < 86400);
    return (Time){seconds/3600, seconds/60%60, seconds%60};
}

int time_diff(Time a, Time b) {
    return time_to_seconds(b) - time_to_seconds(a);
}

Time time_add_seconds(Time t, int delta) {
    long long s = (long long)time_to_seconds(t) + delta;
    return time_from_seconds((int)((s % 86400 + 86400) % 86400));
}

Time time_next_second(Time t) {
    return time_add_seconds(t, 1);
}

Time time_next_minute(Time t) {
    return time_add_seconds(t, 60);
}

void time_print(Time t, const char *format, const char *end) {
    assert(time_valid(t));
    for (int i = 0; format[i]; ++i) {
        if (format[i] != '%') { putchar(format[i]); continue; }
        bool raw = format[++i] == '-';
        if (raw) ++i;
        switch (format[i]) {
        case 'H': printf("%0*d", raw ? 0 : 2, t.hour); break;
        case 'M': printf("%0*d", raw ? 0 : 2, t.minute); break;
        case 'S': printf("%0*d", raw ? 0 : 2, t.second); break;
        case '%': putchar('%'); break;
        default: abort();
        }
    }
    fputs(end, stdout);
}
