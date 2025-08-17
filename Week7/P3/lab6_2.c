#include <at89c5131.h>

sbit LED=P0^7;

int i;

void main(void)
{
	TMOD = 0x11;  
	while(1)
	{	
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

}