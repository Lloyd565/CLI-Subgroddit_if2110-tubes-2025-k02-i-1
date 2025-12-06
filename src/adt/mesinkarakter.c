#include <stdio.h>
#include "mesinkarakter.h"

char currentChar;
boolean EOP;
FILE *pita;
static int retval;

void START(){
    pita = stdin; /*gunakan input lewat terminal*/
    ADV();  /*baca karakter pertama*/
}

void ADV(){
    retval = fscanf(pita, "%c", &currentChar); /*membaca satu karakter*/
    if (retval == EOF)
    {   
        EOP = true;
        currentChar = MARK;
    }else{
            EOP = (currentChar == MARK);
    }
}

void START_FILE(FILE *file){
    pita = file; //membaca lewat file
    ADV();
}