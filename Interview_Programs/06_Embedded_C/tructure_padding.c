#include <stdio.h>
struct Data
{
    char a;
    int b;
    char c;
};
int main()
{
    struct Data d;
    printf("Structure Size = %zu", sizeof(d));
    return 0;
}