#include <reg51.h>
sbit sw = P1^0;
sbit led=P2^0;
void main(){
    while(1){
        if(sw==1){
            led=1;
        }else{
            led=0;
        }
    }
}