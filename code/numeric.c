bool nearly_equal(double a, double b,
                                double absolute_tolerance,
                                double relative_tolerance) {
    if (!isfinite(a) || !isfinite(b) || absolute_tolerance < 0 ||
        relative_tolerance < 0 || !isfinite(absolute_tolerance) ||
        !isfinite(relative_tolerance))
        abort();
    double delta = fabs(a - b);
    double scale = fmax(fabs(a), fabs(b));
    return delta <= fmax(absolute_tolerance, relative_tolerance * scale);
}

double round_digits(double value, int digits) {
    if (!isfinite(value) || digits < -15 || digits > 15)
        abort();
    double scale = pow(10.0, (double)digits);
    double scaled = value * scale;
    if (!isfinite(scaled)) abort();
    return round(scaled) / scale;
}

double bisect_root(double (*f)(double), double left,
                                 double right, double tolerance, int iterations) {
    if(!f || !isfinite(left) || !isfinite(right) || left>=right ||
       !isfinite(tolerance) || tolerance<=0 || iterations<=0)
        abort();
    double a=f(left), b=f(right);
    if(!isfinite(a) || !isfinite(b))
        abort();
    if(a==0) return left;
    if(b==0) return right;
    if((a<0)==(b<0))
        abort();
    for(int i=0;i<iterations && right-left>tolerance;++i) {
        double mid=left+(right-left)/2;
        if(mid==left || mid==right)break;
        double value=f(mid);
        if(!isfinite(value))abort();
        if(value==0)return mid;
        if((value<0)==(a<0)) { left=mid; a=value; }
        else { right=mid; b=value; }
    }
    return left+(right-left)/2;
}

int first_true_int(int begin, int end,
                                  bool (*predicate)(int)) {
    if (begin > end || !predicate)
        abort();
    int left = begin, right = end;
    while (left < right) {
        int middle = (int)((long long)left +
                           ((long long)right - left) / 2LL);
        if (predicate(middle)) right = middle;
        else left = middle + 1;
    }
    return left;
}

long long poly_eval_lls(const long long *coefficients,
                                      int count, long long x) {
    if(count<=0)abort();
    long long result=coefficients[count-1];
    for(int i=count-2;i>=0;--i) {
        long long product=result*x;
        result=product+coefficients[i];
    }
    return result;
}
