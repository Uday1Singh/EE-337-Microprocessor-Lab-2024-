#include <at89c5131.h>
#include "lcd.h"

code unsigned char display_msgsa[]="     Sa(low)    ";						//Display msg on 1st line of lcd
code unsigned char display_msgre[]="       Re       ";						//Display msg on 1st line of lcd
code unsigned char display_msgga[]="       Ga       ";	
code unsigned char display_msgma[]="       Ma       ";	
code unsigned char display_msgpa[]="       Pa       ";	
code unsigned char display_msgdha[]="      Dha       ";	
code unsigned char display_msgni[]="       Ni       ";
code unsigned char display_msgS_a[]="    Sa(high)    ";
code unsigned char display_msgSi[]="    Silence     ";	

sbit p77=P3^7;
sbit p66=P3^6;
sbit p55=P3^5;
sbit p44=P3^4;
sbit p33=P3^3;
sbit p22=P3^2;
sbit p11=P3^1;
sbit p00=P3^0;

sbit LED=P0^7;


int i;
int r;
int c;

void main(void)
{
	TMOD = 0x11;	
while(1)
{	

P3 = 0x0F;	

p44 = 0;
p55 = 0;
p66 = 0;
p77 = 0;
	
check:	
			while(p11 && p22 && p33 && p00==0)
			{		
			}	

			while(p11 && p22 && p33 && p00!=0)
			{}


			msdelay(20);

if(p11 && p22 && p33 && p00!=0)
{
goto check;	
}

if(p33==0)c=1;
else if(p22==0)c=2;	
else if(p11==0)c=3;	
else if(p00==0)c=4;	

p44=0;
p55=1;
p66=1;
p77=1;
if(p11==0 || p22==0 || p33==0 || p00==0)
{
r=1;
goto end;
}

p44=1;
p55=0;
p66=1;
p77=1;
if(p11==0 || p22==0 || p33==0 || p00==0)
{
r=2;
	goto end;
}

p44=1;
p55=1;
p66=0;
p77=1;
if(p11==0 || p22==0 || p33==0 || p00==0)
{
r=3;
goto end;
}

p44=1;
p55=1;
p66=1;
p77=0;
if(p11==0 || p22==0 || p33==0 || p00==0)
{
r=4;
goto end;	
}

///////////////////////////////////////////////////////

end:
if(r==1 && c==1)
{
	lcd_init();
	lcd_cmd(0x80);													
	msdelay(4);
	lcd_write_string(display_msgsa);
	
for (i=20; i>0; i--){ 
		TL1 = 0xAF;
		TH1 = 0x3C;
		TR1 = 1;
		// Sa
		while (TF1 == 0)//POLLING
			{
				LED = ~LED;
				TL0 = 0xBA;  
				TH0 = 0xEF;
				TR0 = 1;  
				
				while(TF0 == 0);  
				TR0 = 0;  
				TF0 = 0;
			}
		TR1 = 0;
		TF1 = 0;
		}
	
}
if(r==1 && c==2)
{
	lcd_init();
	lcd_cmd(0x80);													
	msdelay(4);
	lcd_write_string(display_msgre);
	
for (i=30; i>0; i--){
		TL1 = 0xAF;
		TH1 = 0x3C;
		TR1 = 1;
		// Re
		while (TF1 == 0)
			{
				LED = ~LED;
				TL0 = 0x88;  
				TH0 = 0xF1;
				TR0 = 1;  
				
				while(TF0 == 0);  
				TR0 = 0;  
				TF0 = 0;
			}
		TR1 = 0;
		TF1 = 0;	
		}
	
}
if(r==1 && c==3)
{
	lcd_init();
	lcd_cmd(0x80);													
	msdelay(4);
	lcd_write_string(display_msgga);
	
for (i=40; i>0; i--){
		TL1 = 0xAF;
		TH1 = 0x3C;
		TR1 = 1;
		// Ga
		while (TF1 == 0)
			{
				LED = ~LED;
				TL0 = 0xFA;  
				TH0 = 0xF2;
				TR0 = 1;  
				
				while(TF0 == 0);  
				TR0 = 0;  
				TF0 = 0;
			}
		TR1 = 0;
		TF1 = 0;	
		}	
	
}
if(r==2 && c==1)
{
	lcd_init();
	lcd_cmd(0x80);													
	msdelay(4);
	lcd_write_string(display_msgma);

		for (i=20; i>0; i--){
		TL1 = 0xAF;
		TH1 = 0x3C;
		TR1 = 1;	
		// Ma
		while (TF1 == 0)
			{
				LED = ~LED;
				TL0 = 0xCB;  
				TH0 = 0xF3;
				TR0 = 1;  
				
				while(TF0 == 0);  
				TR0 = 0;  
				TF0 = 0;
			}
		TR1 = 0;
		TF1 = 0;	
		}	
	
}
if(r==2 && c==2)
{
	lcd_init();
	lcd_cmd(0x80);													
	msdelay(4);
	lcd_write_string(display_msgpa);
	
for (i=40; i>0; i--){
		TL1 = 0xAF;
		TH1 = 0x3C;
		TR1 = 1;	
		// Pa
		while (TF1 == 0)
			{
				LED = ~LED;
				TL0 = 0x26;  
				TH0 = 0xF5;
				TR0 = 1;  
				
				while(TF0 == 0);  
				TR0 = 0;  
				TF0 = 0;
			}
		TR1 = 0;
		TF1 = 0;
		}	
	
}
if(r==2 && c==3)
{
	lcd_init();
	lcd_cmd(0x80);													
	msdelay(4);
	lcd_write_string(display_msgdha);
	
for (i=30; i>0; i--){
		TL1 = 0xAF;
		TH1 = 0x3C;
		TR1 = 1;
		// Dha
		while (TF1 == 0)
			{
				LED = ~LED;
				TL0 = 0x3C;  
				TH0 = 0xF6;
				TR0 = 1;  
				
				while(TF0 == 0);  
				TR0 = 0;  
				TF0 = 0;
			}
		TR1 = 0;
		TF1 = 0;
		}	
	
}
if(r==3 && c==1)
{
	lcd_init();
	lcd_cmd(0x80);													
	msdelay(4);
	lcd_write_string(display_msgni);
	
		for (i=40; i>0; i--){
		TL1 = 0xAF;
		TH1 = 0x3C;
		TR1 = 1;
		// Ni
		while (TF1 == 0)
			{
				LED = ~LED;
				TL0 = 0x51;  
				TH0 = 0xF7;
				TR0 = 1;  
				
				while(TF0 == 0);  
				TR0 = 0;  
				TF0 = 0;
			}
		TR1 = 0;
		TF1 = 0;
		}
	
}
if(r==3 && c==2)
{
	lcd_init();
	lcd_cmd(0x80);													
	msdelay(4);
	lcd_write_string(display_msgS_a);

			for (i=20; i>0; i--){
		TL1 = 0xAF;
		TH1 = 0x3C;
		TR1 = 1;
		// Sa (high)
		while (TF1 == 0)
			{
				LED = ~LED;
				TL0 = 0xDC;  
				TH0 = 0xF7;
				TR0 = 1;  
				
				while(TF0 == 0);  
				TR0 = 0;  
				TF0 = 0;
			}
		TR1 = 0;
		TF1 = 0;
		}
	
}
if(r==3 && c==3)
{
	lcd_init();
	lcd_cmd(0x80);													
	msdelay(4);
	lcd_write_string(display_msgSi);
}



	
}	
}


