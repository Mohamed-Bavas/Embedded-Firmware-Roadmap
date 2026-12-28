#include <stdio.h>
#include <stdint.h>
int main()
{
    volatile uint8_t simulated_register = 0;
    simulated_register = 0x55;
    printf("Register Value = 0x%02X",
           simulated_register);
    return 0;
}