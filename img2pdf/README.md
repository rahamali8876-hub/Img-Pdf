img2pdf/
├── include/
│   ├── img2pdf/                 # 🔒 Public API (DLL boundary)
│   │   ├── img2pdf.h
│   │   ├── error.h
│   │   └── version.h
│   │
│   ├── internal/                # 🔥 Engine internals (NOT installed)
│   │   ├── img2pdf_internal.h   # internal ctx, helpers
│   │   ├── image_loader.h
│   │   ├── jpeg_loader.h
│   │   ├── pdf_writer.h
│   │   ├── metadata.h
│   │   ├── progress.h
│   │   └── alloc.h
            tiff_loader.h
            webp_loader.h  
│   │
│   ├── app/                     # Orchestration layer
│   │   ├── app.h
│   │   └── job.h
│   │
│   ├── cli/
│   │   └── cli.h
│   │
│   └── gui/
│       ├── gui.h
│       └── gui_win32.h
│
├── src/
│   ├── engine/                  # 🧠 Core engine implementation
│   │   ├── img2pdf.c            # ctx create/destroy
│   │   ├── img2pdf_images.c     # add/remove images
│   │   ├── img2pdf_write.c      # write pipeline
│   │   ├── img2pdf_metadata.c
│   │   ├── jpeg_loader.c
│   │   ├── pdf_writer.c
│   │   ├── metadata.c
│   │   ├── progress.c
│   │   └── alloc.c
│   ├── internal/                # 🔥 Engine internals (NOT installed)
│   │   ├── image_loader.c
│   │   ├── image_utils.c
│   │
│   ├── app/
│   │   └── app.c
│   │
│   ├── cli/
│   │   └── cli.c
│   │
│   ├── gui/
│   │   ├── gui.c
│   │   └── gui_win32.c
│   │
│   ├── error.c
│   └── main.c                   # thin CLI entry
│
├── build/
│   └── windows/
│
├── Makefile
├── img2pdf.def                  # MSVC export list
├── README.md
└── LICENSE



### CLI COMMAND
    gcc src/main.c \
        src/app/app.c \
        src/engine/*.c \
        src/gui/gui_win32.c \
        src/error.c \
        -lgdi32 -lcomdlg32 -o build/img2pdf.exe




gcc src/main.c src/jpeg_loader.c src/pdf_writer.c -ljpeg -o build/img2pdf

./build/img2pdf test1.jpg test2.jpg test3.jpg test4.jpg test.jpg out.pdf



### inatallation packeges ( on MSYS TERMINAL )

    pacman -S mingw-w64-x86_64-libjpeg-turbo
    pacman -S mingw-w64-x86_64-make

    pacman -S libjpeg-turbo
    pacman -S make

### REMOVE PACKEGES
    pacman -R mingw-w64-x86_64-make
    

### filter installed packeges 

    pacman -Q
    pacman -Q | grep make
    pacman -Q | grep jpeg

    mingw-w64-x86_64-make 4.4.1-4
    mingw-w64-x86_64-libjpeg-turbo 3.1.3-1


### Find DLL Inside FILES
    nm -g build/img2pdf.dll | grep img2pdf_

### Run one be one
    make
    make test   
    ./build/img2pdf_test



make clean
make
make test

