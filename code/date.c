typedef struct { int year, month, day; } Date;

bool date_is_leap(int year) {
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

int date_days_in_month(int year, int month) {
    const int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (year < 1 || year > 9999 || month < 1 || month > 12) return 0;
    return days[month] + (month == 2 && date_is_leap(year));
}

bool date_valid(Date x) {
    int days = date_days_in_month(x.year, x.month);
    return days && x.day >= 1 && x.day <= days;
}

Date date_new(int year, int month, int day) {
    Date x = {year, month, day};
    assert(date_valid(x));
    return x;
}

Date date_read(void) {
    int y = read_int(), m = read_int(), d = read_int();
    return date_new(y, m, d);
}

int date_day_of_year(Date x) {
    assert(date_valid(x));
    int n = x.day;
    for (int m = 1; m < x.month; ++m) n += date_days_in_month(x.year, m);
    return n;
}

int start_of_year(int year) {
    int y = year - 1;
    return 365*y + y/4 - y/100 + y/400;
}

int date_to_serial(Date x) {
    return start_of_year(x.year) + date_day_of_year(x) - 1;
}

Date date_from_serial(int serial) {
    if (serial < 0 || serial >= start_of_year(10000)) abort();
    int l = 1, r = 10000;
    while (l + 1 < r) {
        int m = l + (r - l) / 2;
        if (start_of_year(m) <= serial) l = m;
        else r = m;
    }
    int d = serial - start_of_year(l), m = 1;
    while (d >= date_days_in_month(l, m))
        d -= date_days_in_month(l, m++);
    return (Date){l, m, d + 1};
}

Date date_add_days(Date x, int delta) {
    long long s = (long long)date_to_serial(x) + delta;
    if (s < 0 || s >= start_of_year(10000)) abort();
    return date_from_serial((int)s);
}

int date_diff(Date a, Date b) {
    return date_to_serial(b) - date_to_serial(a);
}

int date_compare(Date a, Date b) {
    int x = date_to_serial(a), y = date_to_serial(b);
    return (x > y) - (x < y);
}

void date_print(Date x, const char *format, const char *end) {
    assert(date_valid(x));
    for (int i = 0; format[i]; ++i) {
        if (format[i] != '%') { putchar(format[i]); continue; }
        bool raw = format[++i] == '-';
        if (raw) ++i;
        switch (format[i]) {
        case 'Y': printf("%0*d", raw ? 0 : 4, x.year); break;
        case 'm': printf("%0*d", raw ? 0 : 2, x.month); break;
        case 'd': printf("%0*d", raw ? 0 : 2, x.day); break;
        case '%': putchar('%'); break;
        default: abort();
        }
    }
    fputs(end, stdout);
}
