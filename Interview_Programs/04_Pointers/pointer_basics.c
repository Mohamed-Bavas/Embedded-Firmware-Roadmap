#include <stdio.h>
int main()
{
    int num = 10;
    int *ptr = &num;
    printf("Value = %d\n", num);
    printf("Address = %p\n", (void *)ptr);
    printf("Pointer Value = %d\n", *ptr);
    return 0;
}