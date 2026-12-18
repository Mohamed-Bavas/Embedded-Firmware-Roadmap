#include <stdio.h>
int main()
{
    unsigned int num;
    int count = 0;
    scanf("%u", &num);
    while(num)
    {
        count += num & 1U;
        num >>= 1;
    }
    printf("Set Bits = %d", count);
    return 0;
}