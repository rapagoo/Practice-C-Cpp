#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void swap(float *a, float *b)
{
    float temp = 0;
    temp = *a;
    *a = *b;
    *b = temp;
}

int main(void)
{
    float a, b, c;
    scanf("%f %f %f", &a, &b, &c);
    if(a < b) swap(&a, &b);
    if(b < c) swap(&b, &c);
    if(a < b) swap(&a, &b);
    printf("sorted: %.1f, %.1f, %.1f",a, b, c);
    return 0;
}
