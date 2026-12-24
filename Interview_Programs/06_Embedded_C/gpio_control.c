#include <stdio.h>
#include <stdint.h>
#define GPIO_PIN 2
int main()
{
    uint8_t GPIO_PORT = 0x00;
    GPIO_PORT |= (1U << GPIO_PIN);
    printf("LED ON: 0x%02X\n", GPIO_PORT);
    GPIO_PORT &= ~(1U << GPIO_PIN);
    printf("LED OFF: 0x%02X\n", GPIO_PORT);
    return 0;
}