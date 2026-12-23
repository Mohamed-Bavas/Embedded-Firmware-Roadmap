#include <stdio.h>
#include <stdint.h>
int main()
{
    uint8_t REG = 0x00;
    REG |= (1U << 2);
    printf("Register = 0x%02X\n", REG);
    REG &= ~(1U << 2);
    printf("Register = 0x%02X\n", REG);
    return 0;
}