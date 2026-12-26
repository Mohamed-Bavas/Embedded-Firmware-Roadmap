#include <stdio.h>
int main()
{
    volatile int flag = 0;
    flag = 1;
    if(flag)
        printf("Flag is SET");
    return 0;
}