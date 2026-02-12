# Makefile 

# ===============================
# img2pdf - Windows (MinGW) DLL Build
# ===============================

CC := gcc
AR := ar

CFLAGS := -Wall -Wextra -O2 \
          -Iinclude \
          -I/mingw64/include \
          -Isrc \
          -DIMG2PDF_BUILD_DLL

LIBS := -ljpeg -lpng -lz -lwebp -ltiff

# -------------------------------
# Engine Sources
# -------------------------------

ENGINE_SRC := \
    src/engine/img2pdf.c \
    src/engine/img2pdf_images.c \
    src/engine/img2pdf_metadata.c \
    src/engine/img2pdf_write.c \
    src/engine/jpeg_loader.c \
    src/engine/png_loader.c \
    src/engine/webp_loader.c \
    src/engine/tiff_loader.c \
    src/engine/pdf_writer.c \
    src/engine/metadata.c \
    src/engine/alloc.c \
    src/internal/image_utils.c \
    src/internal/image_loader.c \
    src/error.c

ENGINE_OBJ := $(ENGINE_SRC:.c=.o)

# -------------------------------
# Output
# -------------------------------

DLL     := build/img2pdf.dll
IMPLIB  := build/libimg2pdf.a
TEST_BIN := build/img2pdf_tests

# -------------------------------
# Test Sources
# -------------------------------

TEST_SRC := \
    tests/test_main.c \
    tests/engine/test_img2pdf.c

TEST_OBJ := $(TEST_SRC:.c=.o)

.PHONY: all clean test

# -------------------------------
# Default
# -------------------------------

all: $(DLL)

# -------------------------------
# Ensure build directory exists
# -------------------------------

build:
	mkdir -p build

# -------------------------------
# Build DLL
# -------------------------------

$(DLL): build $(ENGINE_OBJ)
	$(CC) -shared \
	    -Wl,--out-implib,$(IMPLIB) \
	    -o $@ $(ENGINE_OBJ) \
	    $(LIBS)

# -------------------------------
# Compile rule
# -------------------------------

%.o: %.c
	$(CC) $(CFLAGS) -fPIC -c $< -o $@

# -------------------------------
# Build Tests
# -------------------------------

$(TEST_BIN): $(TEST_OBJ) $(IMPLIB)
	$(CC) -o $@ $(TEST_OBJ) \
	    -Lbuild -limg2pdf $(LIBS)

# -------------------------------
# Run Tests
# -------------------------------

test: $(TEST_BIN)
	./$(TEST_BIN)

# -------------------------------
# Clean
# -------------------------------

clean:
	rm -f $(ENGINE_OBJ) $(TEST_OBJ)
	rm -f $(DLL) $(IMPLIB) $(TEST_BIN)


# CC := gcc
# AR := ar

# CFLAGS := -Wall -Wextra -O2 \
#           -Iinclude \
#           -I/mingw64/include \
#           -Isrc \
#           -DIMG2PDF_BUILD_DLL

# # CFLAGS += -I/mingw64/include
# # LDFLAGS += -L/mingw64/lib


# LIBS := -ljpeg -lpng -lz -lwebp -ltiff



# # ENGINE_SRC := \
# #     src/engine/img2pdf.c \
# #     src/engine/img2pdf_images.c \
# #     src/engine/img2pdf_metadata.c \
# #     src/engine/img2pdf_write.c \
# #     src/engine/jpeg_loader.c \
# #     src/engine/png_loader.c \
# #     src/internal/image_utils.c \
# #     src/error.c

# ENGINE_SRC := \
#     src/engine/img2pdf.c \
#     src/engine/img2pdf_images.c \
#     src/engine/img2pdf_metadata.c \
#     src/engine/img2pdf_write.c \
#     src/engine/jpeg_loader.c \
#     src/engine/png_loader.c \
#     src/engine/webp_loader.c \
#     src/engine/tiff_loader.c \
#     src/engine/pdf_writer.c \
#     src/engine/metadata.c \
#     src/engine/alloc.c \
#     src/internal/image_utils.c \
#     src/internal/image_loader.c \
#     src/error.c


          


# ENGINE_OBJ := $(ENGINE_SRC:.c=.o)

# DLL := build/img2pdf.dll
# IMPLIB := build/libimg2pdf.a

# TEST_BIN := build/img2pdf_tests


# TEST_SRC := \
#     tests/test_main.c \
#     tests/engine/test_img2pdf.c \


# TEST_OBJ := $(TEST_SRC:.c=.o)

# .PHONY: all clean test

# # Default target
# all: $(DLL)

# # Ensure build directory exists
# build:
# 	mkdir -p build

# # Build DLL (also generates import library)
# $(DLL): build $(ENGINE_OBJ)
# 	$(CC) -shared \
# 	    -Wl,--out-implib,$(IMPLIB) \
# 	    -o $@ $(ENGINE_OBJ) \
# 	    $(LIBS)

# # Import library depends on DLL
# $(IMPLIB): $(DLL)

# # Object rule
# %.o: %.c
# 	$(CC) $(CFLAGS) -fPIC -c $< -o $@

# # Build tests (depends on DLL via IMPLIB)
# $(TEST_BIN): $(TEST_OBJ) $(IMPLIB)
# 	$(CC) -o $@ $(TEST_OBJ) \
# 	    -Lbuild -limg2pdf $(LIBS)

# # Public test target
# test: $(TEST_BIN)
# 	./$(TEST_BIN)

# clean:
# 	rm -f $(ENGINE_OBJ) $(TEST_OBJ)
# 	rm -f $(DLL) $(IMPLIB) $(TEST_BIN)

