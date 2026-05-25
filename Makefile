# Compiler
CC = gcc

# Flags
CFLAGS = -Wall -g

# Executable name
TARGET = a.out

# Source files
SRCS = test_encode.c encode.c decode.c

# Object files
OBJS = $(SRCS:.c=.o)

# Default target
all: $(TARGET)

# Link step
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile step
%.o: %.c
	$(CC) $(CFLAGS) -c $<

# Clean
clean:
	del /Q $(OBJS) $(TARGET)

# Encode run
encode:
	./a.out -e beautiful.bmp secret.txt stego.bmp

# Decode run
decode:
	./a.out -d stego.bmp output.txt
	
	