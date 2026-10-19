# store two values, load them back, subtract, and move the result
LOAD_I R0, 0
LOAD_I R1, 42
STORE R1, 0(R0)
LOAD_I R2, 100
STORE R2, 4(R0)
LOAD R3, 0(R0)
LOAD R4, 4(R0)
SUB R5, R4, R3
MOVE R6, R5
HALT