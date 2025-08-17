#include <at89c5131.h>
#include "lcd.h"		// Header file with LCD interfacing functions
#include "serial.h"	// Header file with UART interfacing functions

sbit LED=P1^7;
sbit LED6=P1^6;
sbit LED5=P1^5;
sbit LED4=P1^4;


char adc_ip_data_ascii2[6]={0,0,0,0,0,'\0'};
char adc_ip_data_ascii[6]={0,0,0,0,0,'\0'};	
code unsigned char display_msg1[]="Class: ";	
code unsigned char display_msg2[]="Max Val: ";	

int watchdog_counter=0;
int TIMEOUT =2000;
int flag_1 = 0;

void timer0_isr () interrupt 1
{
watchdog_counter++;
	if(watchdog_counter>=TIMEOUT)
	{
		watchdog_counter =0;
	 TH0 = 0x00;  //Values for Timer 0 TH0
	 TL0 = 0x01;  //Values for Timer 0 TL0
	 TR0 = 1;
	 	lcd_cmd(0x80);		
		lcd_write_string("Program Stuck!");
		lcd_cmd(0xC0);		
		lcd_write_string("Restarting...");
			flag_1 = 1;}
}


int w1[2][3] = {{ 1,  0,  0},{-1,  1,  0}};
int b1[3] = { 0, -1,  0};
int w2[3][3] = {{ 0, -3,  0},{-1,  0,  0},{ 1,  0,  1}};
int b2[3] = { 2,  0, -1};
//void task1(void)
//{

//}	

int relu(int z)
{
	if(z>=0)return z;
	else return 0;
}

int argmax(int a,int b, int c)
{
	if(a>b)
	{if(a>c)return 0;
		else return 2;
	}	
	else if(a<b)
	{if(b>c)return 1;
		else return 2;
	}	
	else
	{if(a>c)return 0;
		else if(c>a)return 2;
		else return 0;
	}		
}

int k;
int max;
int i =0;

int x0,x1;
int h0,h1,h2;
int y0,y1,y2;
// Main function
void main(void)
{	
	unsigned char ch=0;
	unsigned char ch2=0;
	ET0 = 1; //activate interrupts for both timers
	ET1 = 1;
	EA = 1; 	
	 TH0 = 0x00;  //Values for Timer 0 TH0
	 TL0 = 0x00;  //Values for Timer 0 TL0	
	TR0 =1;

	
	// Initialize port P1 for output from P1.7-P1.4
	P1 = 0x0F;
	
	// Call initialization functions
	lcd_init();
	uart_init();
	
	// These strings will be printed in terminal software
	transmit_string("************************\r\n");
	transmit_string("******8051 Tests********\r\n");
	transmit_string("************************\r\n");
	
	//task1();
	start:
				ch = receive_char();
				if(flag_1)goto start;
			switch(ch)
			{
				case '0':
			LED = 0;	
	LED6 = 0;
	LED5 = 0;
	LED4 = 0;	
					break;
				
				case '1':
			LED = 0;	
	LED6 = 0;
	LED5 = 0;
	LED4 = 1;	
					break;
				
				case '2':
			LED = 0;	
	LED6 = 0;
	LED5 = 1;
	LED4 = 0;	
					break;

				case '3':
			LED = 0;	
	LED6 = 0;
	LED5 = 1;
	LED4 = 1;	
					break;

				case '4':
			LED = 0;	
	LED6 = 1;
	LED5 = 0;
	LED4 = 0;	
					break;

				case '5':
			LED = 0;	
	LED6 = 1;
	LED5 = 0;
	LED4 = 1;	
					break;

				case '6':
			LED = 0;	
	LED6 = 1;
	LED5 = 1;
	LED4 = 0;	
					break;

				case '7':
			LED = 0;	
	LED6 = 1;
	LED5 = 1;
	LED4 = 1;	
					break;

				case '8':
			LED = 1;	
	LED6 = 0;
	LED5 = 0;
	LED4 = 0;	
					break;	

				case '9':
			LED = 1;	
	LED6 = 0;
	LED5 = 0;
	LED4 = 1;	
			break;				
			}

			ch2 = receive_char();	

			switch(ch2)
			{
				case '0':
			LED = 0;	
	LED6 = 0;
	LED5 = 0;
	LED4 = 0;	
					break;
				
				case '1':
			LED = 0;	
	LED6 = 0;
	LED5 = 0;
	LED4 = 1;	
					break;
				
				case '2':
			LED = 0;	
	LED6 = 0;
	LED5 = 1;
	LED4 = 0;	
					break;

				case '3':
			LED = 0;	
	LED6 = 0;
	LED5 = 1;
	LED4 = 1;	
					break;

				case '4':
			LED = 0;	
	LED6 = 1;
	LED5 = 0;
	LED4 = 0;	
					break;

				case '5':
			LED = 0;	
	LED6 = 1;
	LED5 = 0;
	LED4 = 1;	
					break;

				case '6':
			LED = 0;	
	LED6 = 1;
	LED5 = 1;
	LED4 = 0;	
					break;

				case '7':
			LED = 0;	
	LED6 = 1;
	LED5 = 1;
	LED4 = 1;	
					break;

				case '8':
			LED = 1;	
	LED6 = 0;
	LED5 = 0;
	LED4 = 0;	
					break;	

				case '9':
			LED = 1;	
	LED6 = 0;
	LED5 = 0;
	LED4 = 1;	
			break;				
			}

x0 = ch-'0';
x1 = ch2-'0';

h0 = relu( (w1[0][0]*x0) + (w1[1][0]*x1) + b1[0]);
h1 = relu( (w1[0][1]*x0) + (w1[1][1]*x1) + b1[1]);
h2 = relu( (w1[0][2]*x0) + (w1[1][2]*x1) + b1[2]);

y0 = 	(w2[0][0]*h0) + (w2[1][0]*h1) + (w2[2][0]*h2)  + b2[0];
y1 = 	(w2[0][1]*h0) + (w2[1][1]*h1) + (w2[2][1]*h2)  + b2[1];	
y2 = 	(w2[0][2]*h0) + (w2[1][2]*h1) + (w2[2][2]*h2)  + b2[2];				
				
k = argmax(y0,y1,y2);
if(k==0) max = y0;		
if(k==1) max = y1;	
if(k==2)max = y2;	

		int_to_string(max,adc_ip_data_ascii2);		

		lcd_cmd(0x80);
		lcd_write_string(display_msg1);
		if(k==0)
		lcd_write_string("0");
		if(k==1)
		lcd_write_string("1");
		if(k==2)
		lcd_write_string("2");		
 		
		lcd_cmd(0xC0);					   //Move cursor to 2nd line of LCD
	  lcd_write_string(display_msg2);
		lcd_write_string(adc_ip_data_ascii2);
		
		watchdog_counter = 0;
		TR0 = 0;	
	
	while(1);	

}
