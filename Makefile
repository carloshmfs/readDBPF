CC=clang
TARGET=readDBPF

all: $(TARGET)

$(TARGET): $(TARGET).o
	$(CC) -o $(TARGET) $(TARGET).o

$(TARGET).o: $(TARGET).c
	$(CC) -o $(TARGET).o -c $(TARGET).c

clean:
	rm -rf $(TARGET) $(TARGET).o
