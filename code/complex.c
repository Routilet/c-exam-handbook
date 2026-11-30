typedef struct { double re, im; } Complex;

Complex complex_new(double real, double imaginary) {
    Complex z = {real, imaginary};
    return z;
}

Complex complex_add(Complex a, Complex b) {
    return complex_new(a.re + b.re, a.im + b.im);
}

Complex complex_sub(Complex a, Complex b) {
    return complex_new(a.re - b.re, a.im - b.im);
}

Complex complex_mul(Complex a, Complex b) {
    return complex_new(a.re*b.re - a.im*b.im, a.re*b.im + a.im*b.re);
}

Complex complex_div(Complex a, Complex b) {
    if (b.re == 0 && b.im == 0) abort();
    if (fabs(b.re) >= fabs(b.im)) {
        double r = b.im / b.re;
        double den = b.re + b.im * r;
        return complex_new((a.re + a.im*r)/den, (a.im - a.re*r)/den);
    }
    double r = b.re / b.im;
    double den = b.im + b.re * r;
    return complex_new((a.re*r + a.im)/den, (a.im*r - a.re)/den);
}

double complex_abs(Complex z) {
    return hypot(z.re, z.im);
}

void complex_print(Complex z, int digits, const char *end) {
    assert(digits >= 0);
    print_double(z.re, digits, " ");
    print_double(z.im, digits, end);
}
