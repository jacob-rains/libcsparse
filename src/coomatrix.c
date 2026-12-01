#include "sparsematrix.h"

#include <stdlib.h>
#include <string.h>

COOMatrix COOMatrix_init(
	const idx_t nrows,
	const idx_t ncols,
	const idx_t nnz
) {
	COOMatrix result = {
		.sparse_matrix = COOMatrix_sparse_matrix,
	};
	
	result.nrows = nrows;
	result.ncols = ncols;
	result.nonzeros = nnz;
	
	result.row_idx = (idx_t*) calloc(nnz, sizeof(idx_t));
	result.col_idx = (idx_t*) calloc(nnz, sizeof(idx_t));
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

fp_t COOMatrix_get(const void* ptr, const idx_t row, const idx_t col) {
	const COOMatrix* self = (COOMatrix*) ptr;
	for (idx_t nz_i = 0; nz_i < self->nonzeros; nz_i++) {
		if ((self->row_idx[nz_i] == row) && (self->col_idx[nz_i] == col))
			return self->data[nz_i];
	}
	return 0;
}

MatvecError COOMatrix_matvec(
	const void* ptr,
	const Vector* in_vec,
	Vector* out_vec
) {
	const COOMatrix* self = (COOMatrix*) ptr;
	if (self->ncols != in_vec->length) return INPUT_VECTOR_DIMENSION_MISMATCH;
	if (self->nrows != out_vec->length) return OUTPUT_VECTOR_DIMENSION_MISMATCH;
	memset(out_vec->array, 0, out_vec->length * sizeof(fp_t));
	for (idx_t nz_i = 0; nz_i < self->nonzeros; nz_i++) {
		out_vec->array[self->row_idx[nz_i]] +=
			self->data[nz_i] * in_vec->array[self->col_idx[nz_i]];
	}
	return NO_ERROR;
}

MatvecError COOMatrix_transpose_matvec(
	const void* ptr,
	const Vector* in_vec,
	Vector* out_vec
) {
	const COOMatrix* self = (COOMatrix*) ptr;
	if (self->nrows != in_vec->length) return INPUT_VECTOR_DIMENSION_MISMATCH;
	if (self->ncols != out_vec->length) return OUTPUT_VECTOR_DIMENSION_MISMATCH;
	memset(out_vec->array, 0, out_vec->length * sizeof(fp_t));
	for (idx_t nz_i = 0; nz_i < self->nonzeros; nz_i++) {
		out_vec->array[self->col_idx[nz_i]] +=
			self->data[nz_i] * in_vec->array[self->row_idx[nz_i]];
	}
	return NO_ERROR;
}

SparseMatrix COOMatrix_sparse_matrix(const void* ptr) {
	SparseMatrix result = {
		.nrows = SparseMatrix_nrows,
		.ncols = SparseMatrix_ncols,
		.nnz = SparseMatrix_nnz,
		.get = SparseMatrix_get,
		.matvec = SparseMatrix_matvec,
		.transpose_matvec = SparseMatrix_transpose_matvec,
	};
	SparseMatrixVTable result_vtable = {
		.impl_ptr = ptr,
		.nrows_impl = COOMatrix_nrows,
		.ncols_impl = COOMatrix_ncols,
		.nnz_impl = COOMatrix_nnz,
		.get_impl = COOMatrix_get,
		.matvec_impl = COOMatrix_matvec,
		.transpose_matvec_impl = COOMatrix_transpose_matvec
	};
	result.vtable = result_vtable;

	return result;
}
