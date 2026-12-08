#include <stdio.h>
int main()
{
    int num = 100;
    int *ptr = &num;
    int **pptr = &ptr;
    printf("Value = %d", **pptr);
    return 0;
}