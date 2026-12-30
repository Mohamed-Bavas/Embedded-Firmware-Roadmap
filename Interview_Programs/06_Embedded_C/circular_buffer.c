#include <stdio.h>
#define SIZE 5
int buffer[SIZE];
int head = 0, tail = 0;
int count = 0;
void enqueue(int data)
{
    if(count == SIZE)
    {
        printf("Buffer Full\n");
        return;
    }
    buffer[head] = data;
    head = (head + 1) % SIZE;
    count++;
}
void dequeue()
{
    if(count == 0)
    {
        printf("Buffer Empty\n");
        return;
    }
    printf("Removed = %d\n", buffer[tail]);
    tail = (tail + 1) % SIZE;
    count--;
}
int main()
{
    enqueue(10);
    enqueue(20);
    enqueue(30);
    dequeue();
    enqueue(40);
    dequeue();
    return 0;
}