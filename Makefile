# Параметры инструментов
TOOLCHAIN_BIN = /home/efim/.platformio/packages/toolchain-xtensa-esp-elf/bin
GCC     = $(TOOLCHAIN_BIN)/xtensa-esp32-elf-gcc
LD      = /home/efim/.platformio/packages/toolchain-xtensa-esp32s3/bin/xtensa-esp32s3-elf-ld
OBJDUMP = /home/efim/.platformio/packages/toolchain-xtensa-esp32s3/bin/xtensa-esp32s3-elf-objdump

# Пути к библиотекам и линкеру
LIBC     = /home/efim/.platformio/packages/toolchain-xtensa-esp32s3/xtensa-esp32s3-elf/lib/libc.a
LIBM     = /home/efim/.platformio/packages/toolchain-xtensa-esp32s3/xtensa-esp32s3-elf/lib/libm.a
LIBGCC   = /home/efim/.espressif/tools/xtensa-esp32s3-elf/esp-12.2.0_20230208/xtensa-esp32s3-elf/lib/gcc/xtensa-esp32s3-elf/12.2.0/libgcc.a
LDSCRIPT = /home/efim/Documents/PlatformIO/Projects/KOS_3/program/custom.ld
DEST     = /media/efim/3956-02B7/program.elf

# Поиск исходников и заголовков
# Исключаем папки build, .git и т.д.
EXCLUDE_DIRS := build .git .vscode bin
FIND_EXCLUDES := $(foreach dir,$(EXCLUDE_DIRS),-not -path "./$(dir)/*")

# Находим все .c файлы во всех подпапках
SRCS := $(shell find . -name "*.c" $(FIND_EXCLUDES))

# Находим все папки, где лежат .h файлы, и превращаем их во флаги -I
INC_DIRS := $(sort $(dir $(shell find . -name "*.h" $(FIND_EXCLUDES)))) /home/efim/Documents/PlatformIO/Projects/KOS_3/src/launcher
INC_FLAGS := $(addprefix -I,$(INC_DIRS))

# Файлы сборки
OBJ_DIR := build
# Превращаем путь src/main.c в build/src/main.o
OBJS := $(SRCS:./%.c=$(OBJ_DIR)/%.o)
TARGET := program.elf

# Флаги
# Добавлен -fno-common для чистоты линковки и автоматические инклуды
CFLAGS  := -mtext-section-literals -O3 -c $(INC_FLAGS) -fno-common
LDFLAGS := -T $(LDSCRIPT) -r

.PHONY: all clean copy objdump reloc symtab deploy tio

all: $(TARGET) deploy

# Сборка ELF
$(TARGET): $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $^ $(LIBC) $(LIBGCC) $(LIBM)

# Компиляция с автоматическим созданием подпапок в build
$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(GCC) $(CFLAGS) $< -o $@

copy: $(TARGET)
	cp $(TARGET) $(DEST)

objdump:
	$(OBJDUMP) -D -s $(TARGET)

reloc:
	$(OBJDUMP) -r -s $(TARGET)

symtab:
	$(OBJDUMP) -t $(TARGET)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

tio:
	tio --map INLCRNL --baudrate 921600 /dev/ttyACM0

deploy: $(TARGET)
	./elf_sender $(TARGET)

# Отладочная цель, чтобы проверить, что нашел find
debug:
	@echo "Sources: $(SRCS)"
	@echo "Includes: $(INC_FLAGS)"
