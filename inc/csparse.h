#ifndef CSPARSE_H_
#define CSPARSE_H_

#include <stddef.h>

typedef size_t idx_t;
typedef double fp_t;

typedef struct {
	idx_t length;
	fp_t* array;
} Vector;

extern Vector Vector_empty(idx_t);
extern Vector Vector_zeros(idx_t);
extern void Vector_deinit(Vector*);
extern void Vector_print(Vector*);

typedef struct {
	void* impl_ptr;
	idx_t(*rows)(void*);
	idx_t(*cols)(void*);
	idx_t(*nnz)(void*);
	void(*matvec)(void*, Vector*, Vector*);
} SparseMatrixVTable;

extern idx_t SparseMatrix_rows(void*);
extern idx_t SparseMatrix_cols(void*);
extern idx_t SparseMatrix_nnz(void*);
extern void SparseMatrix_matvec(void*, Vector*, Vector*);

typedef struct {
	SparseMatrixVTable vtable;

	idx_t(*rows)(void*);
	idx_t(*cols)(void*);
	idx_t(*nnz)(void*);
	void(*matvec)(void*, Vector*, Vector*);
} SparseMatrix;

#define INIT_SPARSEMATRIX_INTERFACE { \
	.rows = SparseMatrix_rows, \
	.cols = SparseMatrix_cols, \
	.nnz = SparseMatrix_nnz, \
	.matvec = SparseMatrix_matvec \
}

void say_hello();

#endif // CSPARSE_H_
