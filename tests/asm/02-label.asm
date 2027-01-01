; 02 - Counter code with labels
        LDI 5
loop:   CPI 0           ; always sets C to 1
        ADI 14          ; A + 14 + 1 = A - 1
        BNE loop        ; repeat until A is 0
done:   JMP done