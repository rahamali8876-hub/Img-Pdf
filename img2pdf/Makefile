# Makefile 

CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -Iinclude
LDFLAGS = -static
LIBS    = -ljpeg -lgdi32 -lcomdlg32

SRC_DIR = src
BIN_DIR = build

TARGET  = $(BIN_DIR)/img2pdf_static.exe

SRCS = \
    src/main.c \
    src/cli/cli.c \
    src/app/app.c \
    src/engine/img2pdf.c \
    src/engine/jpeg_loader.c \
    src/engine/pdf_writer.c \
    src/error.c \
    src/gui/gui_win32.c \



OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $(TARGET) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)
	rm -f $(TARGET)

run:
	$(TARGET)
