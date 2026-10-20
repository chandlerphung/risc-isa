LOAD_I R0, 8 # a base address
LOAD_I R1, 239
LOAD_I R2, 255
LOAD_I R3, 52
LOAD_I R4, 1
STORE_B R1, 0(R0) # Mem[8] <- 239
STORE_B R2, 1(R0) # Mem[9] <- 255
STORE_B R3, 2(R0) # Mem[10] <- 52
STORE_B R4, 3(R0) # Mem[11] <- 1
LOAD R7, 0(R0) # little-endian: R7 <- 239 + 255*(2^8) + 52*(2^16) + 1*(2^24) = 20250607
HALT