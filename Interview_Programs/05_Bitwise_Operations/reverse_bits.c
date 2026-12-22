#include <stdio.h>
#include <limits.h>
int main()
{
    unsigned int num, rev = 0;
    int i;
    scanf("%u", &num);
    for(i = 0; i < sizeof(num) * CHAR_BIT; i++)
    {
        rev = (rev << 1) | (num & 1U);
        num >>= 1;
    }
    printf("Reversed Bits = %u", rev);
    return 0;
}