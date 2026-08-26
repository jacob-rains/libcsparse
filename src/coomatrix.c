#include "csparse.h"

#include <stdio.h>
#include <stdlib.h>

COOMatrix COOMatrix_alloc(const idx_t nrows, const idx_t ncols, const idx_t nnz) {
	COOMatrix result = INIT_COOMATRIX;
	
	result.nrows = nrows;
	result.ncols = ncols;
	result.nonzeros = nnz;
	
	result.row_idx = (idx_t*) malloc(sizeof(idx_t) * nnz);
	result.col_idx = (idx_t*) malloc(sizeof(idx_t) * nnz);
	result.data = (fp_t*) malloc(sizeof(fp_t) * nnz);
	
	return result;
}

void COOMatrix_free(COOMatrix* mat) {
	if (mat->row_idx != NULL) {
		free(mat->row_idx);
		mat->row_idx = NULL;
	}
	if (mat->col_idx != NULL) {
		free(mat->col_idx);
		mat->col_idx = NULL;
	}
	if (mat->data != NULL) {
		free(mat->data);
		mat->data = NULL;
	}
	mat->nrows = 0;
	mat->ncols = 0;
	mat->nonzeros = 0;
}

idx_t COOMatrix_nrows(const void* ptr) {
	const COOMatrix* self = (COOMatrix*) ptr;
	return self->nrows;
}

idx_t COOMatrix_ncols(const void* ptr) {
	const COOMatrix* self = (COOMatrix*) ptr;
	return self->ncols;
}

idx_t COOMatrix_nnz(const void* ptr) {
	const COOMatrix* self = (COOMatrix*) ptr;
	return self->nonzeros;
}

void COOMatrix_matvec(const void* ptr, const Vector* in_vec, Vector* out_vec) {
	const COOMatrix* self = (COOMatrix*) ptr;
	printf("COOMatrix_matvec not yet implemented\n");
}

SparseMatrix COOMatrix_sparse_matrix(const void* ptr) {
	SparseMatrix result = INIT_SPARSEMATRIX_INTERFACE;
	SparseMatrixVTable result_vtable = {
		.impl_ptr = ptr,
		.nrows = COOMatrix_nrows,
		.ncols = COOMatrix_ncols,
		.nnz = COOMatrix_nnz,
		.matvec = COOMatrix_matvec
	};
	result.vtable = result_vtable;

	return result;
}
