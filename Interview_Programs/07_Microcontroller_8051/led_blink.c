#include <reg51.h>
sbit Led = P2^0;
void delay(){
    unsigned int i,j;
    for(i=0;i<200;i++)
    for(j=0;j<1275;j++);
}
void main(void){
    while(1){
        Led=1;
        delay();
        Led=0;
        delay();
    }
}