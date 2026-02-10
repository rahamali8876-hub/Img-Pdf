img2pdf/
├── include/
│   ├── img2pdf.h        // Public API (engine)
│   ├── jpeg_loader.h
│   ├── pdf_writer.h
│   ├── app.h            // Job / state abstraction
│   ├── cli.h
│   ├── gui.h
│   └── error.h
│
├── src/
│   ├── engine/
│   │   ├── jpeg_loader.c
│   │   ├── pdf_writer.c
│   │   └── img2pdf.c
│   │
│   ├── app/
│   │   └── app.c
│   │
│   ├── cli/
│   │   └── cli.c
│   │
│   ├── gui/
│   │   └── gui.c        // GTK / Win32 / SDL
|   |   └── gui_win32.c
│   │
│   ├── error.c
│   └── main.c
│
├── build/
├── Makefile
└── README.md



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



 /c/Users/Flex 1/Desktop/Rofik don/Softwares/C Programming




ls -lh build/img2pdf_static
