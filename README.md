# NullPointerExceptions

## Building and running the project
To compile all libraries and produce an object file called refmem.o run:
```bash
make
```

To compile and run tests for ref_count.c and memory_space.c run:
```bash
make test
```

Compiling and running the tests with Valgrind use:
```bash
make memtest
```

To compile all files used for demo run:
```bash
make demo
```

For running the demo:
```bash
./rundemo
```

This rule removes all object files created during compilation and should be used between every new run of the project: 
```bash
make clean
```
