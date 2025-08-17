#include <at89c5131.h>
#include "lcd.h"

unsigned long int a,b,c,a1,a0,b1,b0,c0,c1,c2,c3;
unsigned long int timer = 0;
sbit LED = P3^6;

void main()
{	
	TMOD = 0x10;

	a = 29851;
	b = 11237;	
	
	TL1 = 0x00; //Starting Count value
	TH1 = 0x00;
	LED = ~LED;
	TR1 = 1; 	
	a1 = a/10;
	a0 = a%10;
	b1 = b/10;
	b0 = b%10;
	c0 = a0*b0;
	c1 = a0*b1;
	c2 = a1*b0;
	c3 = a1*b1;
	c = c0 + (c1 + c2)*10 + c3*100;
	TR1 = 0;
	LED = ~LED;	
	timer = TH1*256+ TL1;
	//3226/2000 = 1.616ms execution time
	// product = 13FE57A7(335435867)
	
	while(1);
	
}