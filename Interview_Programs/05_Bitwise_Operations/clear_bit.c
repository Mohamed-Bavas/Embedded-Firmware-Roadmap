#include <stdio.h>
int main()
{
    int num, pos;
    scanf("%d %d", &num, &pos);
    num = num & ~(1U << pos);
    printf("Result = %d", num);
    return 0;
}