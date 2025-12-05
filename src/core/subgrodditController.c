#include "subgrodditController.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>

ListSubGroddit *subgroddits;
int SubGrodditBiggestID=0;
void CREATE_SUBGRODDIT(char subgrodditname[]){
    char idStr[5];
    sprintf(idStr, "S%03d", SubGrodditBiggestID);
    if(subgrodditname[0]!='r' || subgrodditname[1]!='/') {printf("Nama subgroddit perlu diawali dengan r/\n"); return;}
    if (findSubGrodditByName(subgroddits,subgrodditname)!=NULL) {printf("Subgroddit %s sudah ada!\nGunakan nama lain untuk Subgroddit baru.\n",subgrodditname); return;}
    SubGroddit *newsubgroddit=createSubGroddit(idStr, subgrodditname);
    insertSubGroddit(subgroddits,newsubgroddit);
    SubGrodditBiggestID++;
    printf("subgroddit %s telah berhasil dibuat", newsubgroddit->name);
}
void VIEW_SUBGRODDIT(char subgrodditname[], char mode[],char order[]){
    SubGroddit *subgroddit=findSubGrodditByName(subgroddits,subgrodditname);
    int urutan;
    if(str_equal(order, "INCR")) {
        urutan=1;
    }else if(str_equal(order, "DECR"))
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
    if(str_equal(mode, "HOT")){
        sortListPostByHot(&subgroddit->posts, urutan);
    } else if(str_equal(mode, "NEW")){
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
