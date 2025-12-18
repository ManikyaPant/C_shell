#include <stdio.h>
#include <string.h>

int main(){
    char sttr1[]="hello djfkdslj fdslkfjd sklfjds ";
    char *token;
    const char d[2]=" ";
    token=strtok(sttr1,d);
    while(token!=NULL){
        printf("%s\n",sttr1);
        token=strtok(NULL,d);
    }
return 0;
}
