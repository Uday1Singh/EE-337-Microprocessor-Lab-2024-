#include <at89c5131.h>
#include "lcd.h"	// Header file with LCD interfacing functions
#include "serial.h" // Header file with UART interfacing functions

sbit LED = P1 ^ 7;
sbit LED6 = P1 ^ 6;
sbit LED5 = P1 ^ 5;
sbit LED4 = P1 ^ 4;

char amt_s[6] = {0, 0, 0, 0, 0, '\0'};
char bal1_s[6] = {0, 0, 0, 0, 0, '\0'};
char bal2_s[6] = {0, 0, 0, 0, 0, '\0'};
char fiveh_s[6] = {0, 0, 0, 0, 0, '\0'};
char oneh_s[6] = {0, 0, 0, 0, 0, '\0'};

// Main function
void main(void)
{
	unsigned char ch = 0;
	unsigned char acc_no = 0;
	unsigned char d1 = 0;
	unsigned char d2 = 0;
	int amt;
	int bal1 = 10000;
	int bal2 = 10000;
	int fiveh = 0;
	int oneh = 0;

	// Initialize port P1 for output from P1.7-P1.4
	P1 = 0x0F;

	// Call initialization functions
	lcd_init();
	uart_init();

initial_state:
	// These strings will be printed in terminal software
	transmit_string("Press A for Account display and W for withdrawing cash\r\n");

	while (1)
	{
		// Receive a character
		ch = receive_char();

		// Decide which test function to run based on character sent
		// Displays the string on the terminal software

		if (ch == 'a' || ch == 'A')
		{
			transmit_string("Hello, Please enter Account Number\r\n");
			acc_no = receive_char();

			if (acc_no == '1')
			{
				int_to_string(bal1, bal1_s);
				transmit_string("Account Holder: Steven\r\n");
				transmit_string("Account Balance: ");
				transmit_string(bal1_s);
				transmit_string("\r\n");
			}
			else if (acc_no == '2')
			{
				int_to_string(bal2, bal2_s);
				transmit_string("Account Holder: Gordon\r\n");
				transmit_string("Account Balance: <>\r\n");
				transmit_string(bal2_s);
				transmit_string("\r\n");
			}
			else
			{
				transmit_string("No such account, please enter valid details\r\n");
			}
			goto initial_state;
		}
		else if (ch == 'w' || ch == 'W')
		{
			transmit_string("Withdraw state, enter account number\r\n");
			acc_no = receive_char();

			if (acc_no == '1')
			{
				int_to_string(bal1, bal1_s);
				transmit_string("Account Holder: Steven\r\n");
				transmit_string("Account Balance: ");
				transmit_string(bal1_s);
				transmit_string("\r\n");
				transmit_string("Enter Amount, in hundreds\r\n");
				d2 = receive_char();
				d1 = receive_char();
				if ((int)d2 > 57 || (int)d2 < 48)
				{
					transmit_string("Invalid Amount\r\n");
					goto initial_state;
				}
				if ((int)d1 > 57 || (int)d1 < 48)
				{
					transmit_string("Invalid Amount\r\n");
					goto initial_state;
				}
				amt = (d2 - '0') * 1000 + (d1 - '0') * 100;
				if (amt > bal1)
				{
					transmit_string("Insufficient Funds\r\n");
					goto initial_state;
				}
				else
				{
					bal1 = bal1 - amt;
					int_to_string(bal1, bal1_s);
					transmit_string("Remaining Balance: \r\n");
					transmit_string(bal1_s);
					transmit_string("\r\n");
					fiveh = amt / 500;
					oneh = (amt - (fiveh * 500)) / 100;
					int_to_string(fiveh, fiveh_s);
					int_to_string(oneh, oneh_s);
					transmit_string("500 Notes: \r\n");
					transmit_string(fiveh_s);
					transmit_string("\r\n");
					transmit_string("100 Notes: \r\n");
					transmit_string(oneh_s);
					transmit_string("\r\n");
					goto initial_state;
				}
			}
			else if (acc_no == '2')
			{
				int_to_string(bal2, bal2_s);
				transmit_string("Account Holder: Gordon\r\n");
				transmit_string("Account Balance: <>\r\n");
				transmit_string(bal2_s);
				transmit_string("\r\n");
				transmit_string("Enter Amount, in hundreds\r\n");
				d2 = receive_char();
				d1 = receive_char();
				if ((int)d2 > 57 || (int)d2 < 48)
				{
					transmit_string("Invalid Amount\r\n");
					goto initial_state;
				}
				if ((int)d1 > 57 || (int)d1 < 48)
				{
					transmit_string("Invalid Amount\r\n");
					goto initial_state;
				}
				amt = (d2 - '0') * 1000 + (d1 - '0') * 100;
				if (amt > bal2)
				{
					transmit_string("Insufficient Funds\r\n");
					goto initial_state;
				}
				else
				{
					bal2 = bal2 - amt;
					int_to_string(bal2, bal2_s);
					transmit_string("Remaining Balance: \r\n");
					transmit_string(bal2_s);
					transmit_string("\r\n");
					fiveh = amt / 500;
					oneh = (amt - (fiveh * 500)) / 100;
					int_to_string(fiveh, fiveh_s);
					int_to_string(oneh, oneh_s);
					transmit_string("500 Notes: \r\n");
					transmit_string(fiveh_s);
					transmit_string("\r\n");
					transmit_string("100 Notes: \r\n");
					transmit_string(oneh_s);
					transmit_string("\r\n");
					goto initial_state;
				}
			}
		}
		else
		{
			transmit_string("No such account, please enter valid details\r\n");
		}
		msdelay(100);
	}
}
