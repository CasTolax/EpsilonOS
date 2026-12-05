

/*
    By CasTolax 4-5/12/26
*/

#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/color.h"
#include "user.h"

#include "text.h"

// Read the user input
void PickCharOne(char textone[], int size)
{
    int n = read(0, textone, size - 1);

    if (n > 0)
        textone[n] = '\0';
    else
        textone[0] = '\0';

    printf("INPUT: %s\n", textone);
}

// Calculating char bytes
void CNT(char text[])
{
   int length = strlen(text);
   printf("%d byte\n",length);
}

int editor(void)
{   
    int n = read(0,FileName,1);

    if (n > 0)
        FileName[n] = '\0';
    else
        FileName[0] = '\0';

    printf("print the file name: \n\n");
    PickCharOne(FileName,sizeof(FileName));

    // Debug
    CNT(FileName);
    printf("DEBUG: %s",FileName);
    exit(0);
}

int main(void)
{  
    editor();

    printf("Print someting!\n\n");
    PickCharOne(buffer,sizeof(buffer));
    CNT(buffer);

    exit(0);
}
