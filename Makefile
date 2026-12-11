CC = gcc
NVCC = nvcc
CFLAGS = -Wall -O3 -I/usr/local/cuda/include -I/usr/include/nvidia/
LDFLAGS = -lnvidia-ml -lpthread -L/usr/local/cuda/lib64 -lcudart

TARGET = anti_tempest
SRC_C = src/anti_tempest.c
SRC_CU = src/gpu_shifter.cu
OBJ_C = $(SRC_C:.c=.o)
OBJ_CU = $(SRC_CU:.cu=.o)

all: $(TARGET)

$(TARGET): $(OBJ_C) $(OBJ_CU)
	$(CC) $(OBJ_C) $(OBJ_CU) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.cu
	$(NVCC) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET)

.PHONY: all clean
