#ifndef __MESIN_KAR_FILE_H__
#define __MESIN_KAR_FILE_H__

#include <stdio.h>
#include "boolean.h"

#define MARK_FILE '\n'

extern char currentCharFile;
extern boolean EOPFile;
extern FILE *pita;

void STARTFILE(char *filename);
void ADVFILE();
void CLOSEFILE();

#endif
