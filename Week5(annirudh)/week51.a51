// -- DO NOT CHANGE ANYTHING UNTIL THE **** LINE--//

ORG 0H
LJMP MAIN
ORG 100H
	
MAIN:
	CALL TAKE_INP
	CALL QUANT_ENC	
	CALL LED_DISP
	HERE: SJMP HERE
ORG 130H
// *****************
DELAY:
	PUSH 00H
	PUSH 01H
	MOV R1, #33
	L1: 
		MOV R0, #249
		DJNZ R1, L2
	JMP FRWRD
		
	L2: 
		CALL delay_1ms
		DJNZ R0, L2
		JMP L1
	
	FRWRD:
	POP 01H
	POP 00H
RET

DELAY_4S:
	PUSH 00H
	PUSH 01H
	MOV R1, #17
	L3: 
		MOV R0, #249
		DJNZ R1, L4
	JMP FRWRD1
		
	L4: 
		CALL delay_1ms
		DJNZ R0, L4
		JMP L3
	
	FRWRD1:
	POP 01H
	POP 00H
RET

TAKE_INP:
// ADD YOUR CODE HERE
	MOV 90H, #00FH  // Set to input mode
	SETB P1.4
	CALL DELAY
	CPL P1.4
	MOV A, 90H
	MOV R0, A 		// First part of first input received
	
	MOV 90H, #00FH
	SETB P1.5
	CALL DELAY
	CPL P1.5
	MOV A, 90H
	SWAP A      	// Second part of first input received
	ADD A, R0
	MOV R0, A     	// Both the bits are combined

	MOV 90H, #00FH
	SETB P1.4
	SETB P1.5
	CALL DELAY
	CPL P1.5
	CPL P1.4
	MOV A, 90H		// First part of second input received
	MOV R1, A
	
	MOV 90H, #00FH
	SETB P1.6
	CALL DELAY
	CPL P1.6
	MOV A, 90H
	SWAP A			// Second part of second input received
	ADD A, R1
	MOV R2, A
	
	
	MOV 90H, #00FH  // Set to input mode
	SETB P1.6
	SETB P1.4
	CALL DELAY
	CPL P1.6
	CPL P1.4
	MOV A, 90H
	MOV R3, A		// First part of third input received
	
	MOV 90H, #00FH
	SETB P1.6
	SETB P1.5
	CALL DELAY
	CPL P1.6
	CPL P1.5
	MOV A, 90H		// Second part of third input received
	SWAP A
	ADD A, R3
	MOV R3, A

	MOV 90H, #00FH
	SETB P1.6
	SETB P1.5
	SETB P1.4
	CALL DELAY
	CPL P1.6
	CPL P1.5
	CPL P1.4
	MOV A, 90H		// First part of fourth input received
	MOV R4, A
	
	MOV 90H, #00FH
	SETB P1.7
	CALL DELAY
	CPL P1.7
	MOV A, 90H		// Second part of fourth input received
	SWAP A
	ADD A, R4
	MOV R4, A
	
	// Ouputs are stored in
	// R0 --> First byte
	// R2 --> Second byte
	// R3 --> Third byte
	// R4 --> Fourth byte

RET

QUANT_ENC:
	// ADD YOUR CODE HERE
	MOV A, R0
	MOV R7, A
	CALL LEVEL_CHK
	MOV A, R7
	MOV R0, A
	
	MOV A, R2
	MOV R7, A
	CALL LEVEL_CHK
	MOV A, R7
	MOV R2, A
	
	MOV A, R3
	MOV R7, A
	CALL LEVEL_CHK
	MOV A, R7
	MOV R3, A
	
	MOV A, R4
	MOV R7, A
	CALL LEVEL_CHK
	MOV A, R7
	MOV R4, A
	
RET

LED_DISP:
	MOV A, R0
	SWAP A
	MOV 90H, A
	
	CALL DELAY_4S

	MOV A, R2
	SWAP A
	MOV 90H, A
	
	CALL DELAY_4S
	
	MOV A, R3
	SWAP A
	MOV 90H, A
	
	CALL DELAY_4S
	
	MOV A, R4
	SWAP A
	MOV 90H, A
	
	CALL DELAY_4S
	
	JMP LED_DISP
RET

LEVEL_CHK:
	MOV R1, #63
	MOV R5, #127
	MOV R6, #191
	
	MOV A, R7
	SUBB A, R1
	JC LESS_64
	
	MOV A, R7
	SUBB A, R5
	JC LESS_128
	
	MOV A, R7
	SUBB A, R6
	JC LESS_192
	
	GREATER:
		MOV R7, #008H
		RET

	LESS_192:
		MOV R7, #004H
		RET
		
	LESS_128:
		MOV R7, #002H
		RET
	
	LESS_64:
		MOV R7, #001H
		RET
		
delay_1ms:
	push 00h
	mov r0, #4
	h2: acall delay_250us
	djnz r0, h2
	pop 00h
ret

delay_250us:
	push 00h
	mov r0, #244
	h1: djnz r0, h1
	pop 00h
ret
		
END