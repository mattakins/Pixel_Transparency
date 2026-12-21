// LCD Grid v2 – Integral Coefficients
// Adapted from lcd-cgwg/lcd-grid-v2.slang.
// GLSL ES 1.00 has no array initialisers, so each polynomial is written out
// term by term in the original summation order.

// integral of (1 - x^2 - x^4 + x^6)^2
float intsmear_func_x(float z)
{
    float z2 = z*z;
    float zn = z;
    float ret = 0.0;
    ret += zn*1.0;       zn *= z2;
    ret += zn*(-2.0/3.0); zn *= z2;
    ret += zn*(-1.0/5.0); zn *= z2;
    ret += zn*(4.0/7.0);  zn *= z2;
    ret += zn*(-1.0/9.0); zn *= z2;
    ret += zn*(-2.0/11.0); zn *= z2;
    ret += zn*(1.0/13.0);
    return ret;
}

// integral of (1 - 2x^4 + x^6)^2
float intsmear_func_y(float z)
{
    float z2 = z*z;
    float zn = z;
    float ret = 0.0;
    ret += zn*1.0;        zn *= z2;
    ret += zn*0.0;        zn *= z2;
    ret += zn*(-4.0/5.0); zn *= z2;
    ret += zn*(2.0/7.0);  zn *= z2;
    ret += zn*(4.0/9.0);  zn *= z2;
    ret += zn*(-4.0/11.0); zn *= z2;
    ret += zn*(1.0/13.0);
    return ret;
}

float intsmear_x(float x, float dx, float d)
{
    float zl = clamp((x-dx*0.5)/d,-1.0,1.0);
    float zh = clamp((x+dx*0.5)/d,-1.0,1.0);
    return d * ( intsmear_func_x(zh) - intsmear_func_x(zl) )/dx;
}

float intsmear_y(float x, float dx, float d)
{
    float zl = clamp((x-dx*0.5)/d,-1.0,1.0);
    float zh = clamp((x+dx*0.5)/d,-1.0,1.0);
    return d * ( intsmear_func_y(zh) - intsmear_func_y(zl) )/dx;
}
