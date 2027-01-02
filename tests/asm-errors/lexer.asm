; Various errors caught by the lexer

; too long label
verymuchtoolonglabelyesonetwothrefour:

; too big for int
LDI 99999999999

; too big for long (ERANGE)
LDI 99999999999999999999999

; too small for int
LDI -99999999999