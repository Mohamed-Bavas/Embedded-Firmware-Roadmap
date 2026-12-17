#include <stdio.h>
int main()
{
    unsigned int num;
    int pos;
    scanf("%u %d", &num, &pos);
    if(num & (1U << pos))
        printf("Bit is SET");
    else
        printf("Bit is CLEAR");
    return 0;
}