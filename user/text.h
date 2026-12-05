/*
    Write something... 
    By CasTolax 4-5/12/26
*/

#ifndef TEXT_H
#define TEXT_H

#define MAX_BUFFER 500
static char buffer[MAX_BUFFER];

#define FILE_NAME 30
static char FileName[FILE_NAME];

void PickCharOne(char textone[], int size);
// optional...
void PickCharTwo(char texttwo[],int _size);
// Calculate The char of Numbers
void CTN(int length, int text); 
// This is the coding editor
int editor(void);

#endif // TEXT_H