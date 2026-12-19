#include <stdio.h>
int main()
{
    unsigned int num;
    scanf("%u", &num);
    if(num != 0 && (num & (num - 1)) == 0)
        printf("Power of Two");
    else
        printf("Not Power of Two");
    return 0;
}