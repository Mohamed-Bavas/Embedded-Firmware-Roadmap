#include <stdio.h>
int main()
{
    unsigned int reg = 0x00;
    reg |= (1U << 0);
    printf("Set Bit: %X\n", reg);
    reg &= ~(1U << 0);
    printf("Clear Bit: %X\n", reg);
    reg ^= (1U << 1);
    printf("Toggle Bit: %X\n", reg);
    return 0;
}