#include <stdio.h>
int main()
{
    char str[200];
    int i, words = 0, in_word = 0;
    fgets(str, sizeof(str), stdin);
    for(i = 0; str[i] != '\0'; i++)
    {
        if(str[i] != ' ' && str[i] != '\n' && str[i] != '\t')
        {
            if(!in_word)
                words++;
            in_word = 1;
        }
        else
            in_word = 0;
    }
    printf("Words = %d", words);
    return 0;
}