ORG 0H
LJMP MAIN
ORG 100H
	
MAIN:
CLR P1.0
ACALL DELAY_08S
SETB P1.0
ACALL DELAY_12S
SJMP MAIN

DELAY_12S:
push 00h
mov r0, #6
h3: acall delay_200us
djnz r0, h3
pop 00h
ret

DELAY_08S:
push 00h
mov r0, #4
h2: acall delay_200us
djnz r0, h2
pop 00h
ret

delay_200us:
push 00h
mov r0, #195
h1: djnz r0, h1
pop 00h
ret


END