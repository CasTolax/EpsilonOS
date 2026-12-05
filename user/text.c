

/*
    By CasTolax 4/12/26
*/

#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/color.h"
#include "user.h"

#include "text.h"

void PickCharOne(char textone[], int size)
{
    int n = read(0, textone, size - 1);

    if (n > 0)
        textone[n] = '\0';
    else
        textone[0] = '\0';

    printf("INPUT: %s\n", textone);
}

void CNT(char text[])
{
   int length = strlen(text);
   printf("%d byte\n",length);
}

int main(void)
{   
    char input[250];
    
    printf("Print someting!\n\n");

    PickCharOne(input,sizeof(input));
    CNT(input);

    if(sizeof(input) == 250)
    {
        printf("250 byte is the barrier of memory!\n");
    }

    printf("Hello World! \n");

    exit(0);
}
