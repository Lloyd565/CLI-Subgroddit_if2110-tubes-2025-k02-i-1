#ifndef SUBGRODDIT_CONTROLLER_H
#define SUBGRODDIT_CONTROLLER_H

#include "../adt/subgroddit.h"
#include "../adt/ListPost.h"
#include "../adt/ListSubGroddit.h"
#include "../adt/post.h"

extern ListSubGroddit *subgroddits;
extern int SubGrodditBiggestID;

//sesuai nama fitur di spek
void VIEW_SUBGRODDIT(char subgrodditname[], char mode[],char order[]);
void CREATE_SUBGRODDIT(char subgrodditname[]);

#endif