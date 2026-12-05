# LIBCSPARSE
A small sparse matrix solver library written in C.

## Features
- Modular, plugin-like interface for different sparse matrix representations
    - Currently implemented matrix representations:
        - Sparse COOrdinate (COOMatrix)
        - Compressed Sparse Row (CSRMatrix)
- Modular solver interface for symmetric and asymmetric matrices
    - Currently implemented solvers:
        - Preconditioned Biconjugate Gradient Stabilized (PBiCGStab)
- Modular preconditioner interface
    - Currently implemented preconditioners:
        - Jacobi Preconditioner

## Dependencies
libcsparse has no external dependencies beyond libc.

## Compiling
The library can be compiled by running
```bash
make
```
The tests can be run with
```bash
make test
```

## Using libcsparse
To compile your program with libcsparse, make sure to include the gcc flags:
```bash
-I<path/to/inc> -L<path/to/lib> -lcsparse
```
for example:
```bash
gcc <your-program.c> -o out -Icsparse/inc -Lcsparse/lib -lcsparse
```

## License
libcsparse is free software and is licensed under the [GNU AGPLv3](LICENSE.txt)
