; Various errors caught by the parser

; Some valid code so that addresses will be calculated
        LDI 5
loop:   CPI 0           ; always sets C to 1
        ADI 14          ; A + 14 + 1 = A - 1
        BNE loop        ; repeat until A is 0
done:   JMP done

; Define label 'done' again
done: HLT

; Label defined after label
label1: label2:

; Instruction with expected operand
label: ADI

; Unknown Instruction
LOL
