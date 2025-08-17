// -- DO NOT CHANGE ANYTHING UNTIL THE **** LINE--//
ORG 0H
LJMP MAIN
ORG 100H
MAIN:
CALL XORSWAP
HERE: SJMP HERE
ORG 130H
// *****************
XORSWAP:
// ADD YOUR CODE HERE

//MOV A,60H
//MOV 60H,61H
//MOV 61H,A

    // Load values from memory
    MOV A, 60H     ; Load value at address 60H into register A
    MOV B, 61H     ; Load value at address 61H into register B

    // XOR swap algorithm
    XRL A, B       ; A = A XOR B
    XRL B, A       ; B = B XOR (A XOR B) = A
    XRL A, B       ; A = (A XOR B) XOR A = B

    // Store values back in memory
    MOV 60H, A     ; Store the swapped value of A at address 60H
    MOV 61H, B     ; Store the swapped value of B at address 61H

RET
END