#include <at89c5131.h>
#include "lcd.h"

unsigned long int a, b, c, a1, a0, b1, b0, c0, c1, c2;
unsigned long int timer = 0;
sbit LED1=P3^6;

void main()
{
	TMOD = 0x10;

	a = 29851;
	b = 11237;
  
	TL1 = 0x00; // Starting Count value
	TH1 = 0x00;
	LED1 = ~LED1;
	TR1 = 1;
	a1 = a / 10;
	a0 = a % 10;
	a1 = b / 10;
	a0 = b % 10;
	c0 = a0 * b0;
	c1 = (a0 + a1) * (b0 + b1);
	c2 = a1 * b1;
	c = c0 + (c1 - c0 - c2) * 10 + c2 * 100;
	TR1 = 0;
	LED1=~LED1;
	timer = timer + 256*TH1+TL1;
	// 3116/2000 = 1.558ms execution time
	//  product = 0

	while (1)
		;
}