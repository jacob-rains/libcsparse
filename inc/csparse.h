#ifndef CSPARSE_H_
#define CSPARSE_H_

#include <stddef.h>

// TODO: Fix const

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
	idx_t(*nrows)(void*);
	idx_t(*ncols)(void*);
	idx_t(*nnz)(void*);
	void(*matvec)(void*, Vector*, Vector*);
} SparseMatrixVTable;

typedef struct {
	SparseMatrixVTable vtable;

	idx_t(*nrows)(void*);
	idx_t(*ncols)(void*);
	idx_t(*nnz)(void*);
	void(*matvec)(void*, Vector*, Vector*);
} SparseMatrix;

extern idx_t SparseMatrix_nrows(void*);
extern idx_t SparseMatrix_ncols(void*);
extern idx_t SparseMatrix_nnz(void*);
extern void SparseMatrix_matvec(void*, Vector*, Vector*);

#define INIT_SPARSEMATRIX_INTERFACE { \
	.nrows = SparseMatrix_nrows, \
	.ncols = SparseMatrix_ncols, \
	.nnz = SparseMatrix_nnz, \
	.matvec = SparseMatrix_matvec \
}

typedef struct {
	idx_t nonzeros;
	idx_t nrows;
	idx_t ncols;
	
	idx_t* row_idx;
	idx_t* col_idx;
	fp_t* data;
	
	SparseMatrix(*sparse_matrix)(void*);
} COOMatrix;

extern COOMatrix COOMatrix_alloc(idx_t, idx_t, idx_t);
extern COOMatrix COOMatrix_free(COOMatrix*);

extern SparseMatrix COOMatrix_sparse_matrix(void*);

#define INIT_COOMATRIX { \
	.sparse_matrix = COOMatrix_sparse_matrix \
}

#endif // CSPARSE_H_
