#include "sparsematrix.h"

#include <stdlib.h>
#include <string.h>

CSRMatrix CSRMatrix_alloc(
	const idx_t nrows,
	const idx_t ncols,
	const idx_t nnz
) {
	CSRMatrix result = INIT_CSRMATRIX;
	
	result.nrows = nrows;
	result.ncols = ncols;
	result.nonzeros = nnz;
	
	result.row_ptrs = (idx_t*) calloc(nrows + 1, sizeof(idx_t));
	result.col_idx = (idx_t*) calloc(nnz, sizeof(idx_t));
	result.data = (fp_t*) malloc(sizeof(fp_t) * nnz);
	
	return result;
}

void CSRMatrix_free(CSRMatrix* mat) {
	if (mat->row_ptrs != NULL) {
		free(mat->row_ptrs);
		mat->row_ptrs = NULL;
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

idx_t CSRMatrix_nrows(const void* ptr) {
	const CSRMatrix* self = (CSRMatrix*) ptr;
	return self->nrows;
}

idx_t CSRMatrix_ncols(const void* ptr) {
	const CSRMatrix* self = (CSRMatrix*) ptr;
	return self->ncols;
}

idx_t CSRMatrix_nnz(const void* ptr) {
	const CSRMatrix* self = (CSRMatrix*) ptr;
	return self->nonzeros;
}

MatvecError CSRMatrix_matvec(
	const void* ptr,
	const Vector* in_vec,
	Vector* out_vec
) {
	const CSRMatrix* self = (CSRMatrix*) ptr;
	if (self->ncols != in_vec->length) return INPUT_VECTOR_DIMENSION_MISMATCH;
	if (self->nrows != out_vec->length) return OUTPUT_VECTOR_DIMENSION_MISMATCH;
	for (idx_t row_i = 0; row_i < self->nrows; row_i++) {
		out_vec->array[row_i] = 0;
		for (idx_t col_j = self->row_ptrs[row_i]; col_j < self->row_ptrs[row_i + 1]; col_j++) {
			out_vec->array[row_i] += 
				self->data[col_j] * in_vec->array[self->col_idx[col_j]];
		}
	}
	return NO_ERROR;
}

MatvecError CSRMatrix_transpose_matvec(
	const void* ptr,
	const Vector* in_vec,
	Vector* out_vec
) {
	const CSRMatrix* self = (CSRMatrix*) ptr;
	if (self->nrows != in_vec->length) return INPUT_VECTOR_DIMENSION_MISMATCH;
	if (self->ncols != out_vec->length) return OUTPUT_VECTOR_DIMENSION_MISMATCH;
	memset(out_vec->array, 0, out_vec->length * sizeof(fp_t));
	for (idx_t row_i = 0; row_i < self->nrows; row_i++) {
		for (idx_t col_j = self->row_ptrs[row_i]; col_j < self->row_ptrs[row_i + 1]; col_j++) {
			out_vec->array[self->col_idx[col_j]] += 
				self->data[col_j] * in_vec->array[row_i];
		}
	}
	return NO_ERROR;
}

SparseMatrix CSRMatrix_sparse_matrix(const void* ptr) {
	SparseMatrix result = INIT_SPARSEMATRIX_INTERFACE;
	SparseMatrixVTable result_vtable = {
		.impl_ptr = ptr,
		.nrows_impl = CSRMatrix_nrows,
		.ncols_impl = CSRMatrix_ncols,
		.nnz_impl = CSRMatrix_nnz,
		.matvec_impl = CSRMatrix_matvec,
		.transpose_matvec_impl = CSRMatrix_transpose_matvec
	};
	result.vtable = result_vtable;

	return result;
}
