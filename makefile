# Makefile cho dự án FreeRTOS Cortex-M3 QEMU

# --- CẤU HÌNH ĐƯỜNG DẪN (SỬA LẠI NẾU CẦN) ---
# Giả sử thư mục FreeRTOS nằm trong thư mục dự án
FREERTOS_DIR = ./freertos

# Tên Project
TARGET = demo

# Compiler
CC = arm-none-eabi-gcc
GDB = arm-none-eabi-gdb

# Các flags cho kiến trúc Cortex-M3
MCU_SPEC = -mcpu=cortex-m3 -mthumb -mfloat-abi=soft

# Compiler Flags
CFLAGS += -g3 -Og
CFLAGS = $(MCU_SPEC) -g -O0 -Wall \
         -I. \
         -I$(FREERTOS_DIR)/include \
         -I$(FREERTOS_DIR)/portable/GCC/ARM_CM3

# Linker Flags
LDFLAGS = $(MCU_SPEC) -Tlm3s6965.ld -Wl,--gc-sections --specs=nano.specs --specs=nosys.specs

# Danh sách file nguồn
SRCS = main.c \
       startup.c \
       $(FREERTOS_DIR)/tasks.c \
       $(FREERTOS_DIR)/list.c \
       $(FREERTOS_DIR)/queue.c \
       $(FREERTOS_DIR)/portable/GCC/ARM_CM3/port.c \
       $(FREERTOS_DIR)/portable/MemMang/heap_4.c

# Chuyển đổi .c thành .o
OBJS = $(SRCS:.c=.o)

# Quy tắc build
all: $(TARGET).elf

$(TARGET).elf: $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^
	@echo "Build Finish! Run 'make qemu' to test or use VS Code Debug."

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Lệnh chạy QEMU trực tiếp để test nhanh (Thoát bằng Ctrl+A, sau đó nhấn X)
qemu: $(TARGET).elf
	qemu-system-arm -M lm3s6965evb -nographic -kernel $(TARGET).elf

# Dọn dẹp
clean:
	rm -f $(OBJS) $(TARGET).elf

.PHONY: all clean qemu