cleaner/
│
├── src/
│   ├── main.c
│   ├── scanner.c
│   ├── organizer.c
│   ├── renamer.c
│   ├── threadpool.c
│   ├── logger.c
│   ├── metrics.c
│   ├── processor.c
│
├── include/
│   ├── scanner.h
│   ├── organizer.h
│   ├── renamer.h
│   ├── threadpool.h
│   ├── logger.h
│   ├── metrics.h
│   ├── processor.h
│
├── build/
│
└── Makefile

### ✅ Final Project Structure with cMakelists.txt:

cleaner/
│
├── CMakeLists.txt
├── include/
│   ├── logger.h
│   ├── scanner.h
│   ├── threadpool.h
│   └── ...
├── src/
│   ├── main.c
│   ├── logger.c
│   ├── scanner.c
│   └── ...
└── tests/           (optional for later)
