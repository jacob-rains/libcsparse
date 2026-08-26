#include "csparse.h"

#include <stdio.h>
#include <stdlib.h>

COOMatrix COOMatrix_alloc(idx_t nrows, idx_t ncols, idx_t nnz) {
	COOMatrix result = INIT_COOMATRIX;
	
	result.nrows = nrows;
	result.ncols = ncols;
	result.nonzeros = nnz;
	
	result.row_idx = (idx_t*) malloc(sizeof(idx_t) * nnz);
	result.col_idx = (idx_t*) malloc(sizeof(idx_t) * nnz);
	result.data = (fp_t*) malloc(sizeof(fp_t) * nnz);
	
	return result;
}

COOMatrix COOMatrix_free(COOMatrix* mat) {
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

idx_t COOMatrix_nrows(void* ptr) {
	COOMatrix* self = (COOMatrix*) ptr;
	return self->nrows;
}

idx_t COOMatrix_ncols(void* ptr) {
	COOMatrix* self = (COOMatrix*) ptr;
	return self->ncols;
}

idx_t COOMatrix_nnz(void* ptr) {
	COOMatrix* self = (COOMatrix*) ptr;
	return self->nonzeros;
}

void COOMatrix_matvec(void* ptr, Vector* in_vec, Vector* out_vec) {
	COOMatrix* self = (COOMatrix*) ptr;
	printf("COOMatrix_matvec not yet implemented\n");
}

SparseMatrix COOMatrix_sparse_matrix(void* ptr) {
	SparseMatrix result = INIT_SPARSEMATRIX_INTERFACE;
	
	result.vtable.impl_ptr = ptr;
	result.vtable.nrows = COOMatrix_nrows;
	result.vtable.ncols = COOMatrix_ncols;
	result.vtable.nnz = COOMatrix_nnz;
	result.vtable.matvec = COOMatrix_matvec;
	
	return result;
}