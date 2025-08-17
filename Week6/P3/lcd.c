#include <at89c5131.h>
#include <math.h>
#include "lcd.h"

code unsigned char display_msg1[]="   Prediction   ";						//Display msg on 1st line of lcd
code unsigned char display_msg2[]="     Class1     ";						//Display msg on 1st line of lcd
code unsigned char display_msg3[]="     Class2     ";
code unsigned char display_msg4[]="     Input1     ";
code unsigned char display_msg5[]="     Input2     ";

void main()
{
	int w0=-36;
	int w1= 5;
	int w2= 7;
	int x2=0;
	int x1=0;	
	int y = 0;
	float z = 0.0;
	float z2 = 0.0;

	lcd_init();
	lcd_cmd(0x80);													//Move cursor to first line
	lcd_write_string(display_msg4);
	msdelay(5000);
	x1 = P1&0x0F;	

	lcd_cmd(0x80);													//Move cursor to first line
	lcd_write_string(display_msg5);
	msdelay(5000);
	x2 = P1&0x0F;	
	
	y = (1*w0)+(x1*w1)+(x2*w2);
	
	z = 1.0/(1.0 + exp(-y));
	z2 = 1-z;
	
	lcd_cmd(0x80);													//Move cursor to first line
	lcd_write_string("P(Class1)=");
	lcd_cmd(0x8A);	
	lcd_float(z);
	lcd_cmd(0xC0);													//Move cursor to first line
	lcd_write_string("P(Class2)=");
	lcd_cmd(0xCA);	
	lcd_float(z2);	
	


	
	while(1);
		
}