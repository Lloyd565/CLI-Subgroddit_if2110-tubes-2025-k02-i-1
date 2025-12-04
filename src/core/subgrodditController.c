#include "subgrodditController.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>

ListSubGroddit subgroddits;
int SubGrodditBiggestID=0;
void CREATE_SUBGRODDIT(char subgrodditname[]){
    char idStr[5];
    sprintf(idStr, "%d", SubGrodditBiggestID);

    if (findSubGrodditByName(&subgroddits,subgrodditname)!=NULL) {printf("Subgroddit r/programming sudah ada!\nGunakan nama lain untuk Subgroddit baru."); return;}
    SubGroddit *newsubgroddit=createSubGroddit(idStr, subgrodditname);
    insertSubGroddit(&subgroddits,newsubgroddit);
    SubGrodditBiggestID++;
}
//todo: ganti strcmp dengan string,h kita
void VIEW_SUBGRODDIT(char subgrodditname[], char mode[],char order[]){
    SubGroddit *subgroddit=findSubGrodditByName(&subgroddits,subgrodditname);
    int urutan;
    if(!strcmp(mode,"INCR")) {
        urutan=1;
    }else if(!strcmp(mode,"DECR"))
    { 
        urutan=0;
    } else{
        printf("order %s tidak dikenali!\nGunakan INCR atau DECR sebagai order yang valid.",order);
        return;
    }

    if (subgroddit==NULL) {
        printf("Subgroddit %s belum ditemukan!\nGunakan perintah CREATE_SUBGRODDIT untuk membuatnya terlebih dahulu", subgrodditname); 
        return;
    }
    if(!strcmp(mode,"HOT")){
        sortListPostByHot(&subgroddit->posts, urutan);
    } else if(!strcmp(mode,"NEW")){
        sortListPostByNew(&subgroddit->posts, urutan);
    } else{
        printf("Mode %s tidak dikenali!\nGunakan HOT atau NEW sebagai mode yang valid.",mode);
        return;
    }
    PostNode *currentPostNode=subgroddit->posts.head;
    while(currentPostNode!=NULL){
        displayPost(*currentPostNode->post);
        currentPostNode=currentPostNode->next;
    }
}
