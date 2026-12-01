#include "sparsematrix.h"

#include <stdlib.h>
#include <string.h>

CSRMatrix CSRMatrix_init(
	const idx_t nrows,
	const idx_t ncols,
	const idx_t nnz
) {
	CSRMatrix result = {
		.sparse_matrix = CSRMatrix_sparse_matrix,
	};
	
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

fp_t CSRMatrix_get(const void* ptr, const idx_t row, const idx_t col) {
	const CSRMatrix* self = (CSRMatrix*) ptr;
	
	idx_t left_ptr = self->row_ptrs[row];
	idx_t right_ptr = self->row_ptrs[row + 1] - 1;
	if (left_ptr == right_ptr + 1) return 0;

	idx_t guess_ptr = (left_ptr + right_ptr) >> 1;

	if (self->col_idx[left_ptr] == col) return self->data[left_ptr];
	if (self->col_idx[right_ptr] == col) return self->data[right_ptr];
	if (self->col_idx[guess_ptr] == col) return self->data[guess_ptr];

	// binary search for column index matching given column
	while (guess_ptr != left_ptr) {
		const idx_t guess_col = self->col_idx[guess_ptr];
		if (guess_col == col) return self->data[guess_ptr];
		if (guess_col > col) right_ptr = guess_ptr;
		else left_ptr = guess_ptr;
		guess_ptr = (right_ptr + left_ptr) >> 1;
	}
	return 0;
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
		.nrows_impl = CSRMatrix_nrows,
		.ncols_impl = CSRMatrix_ncols,
		.nnz_impl = CSRMatrix_nnz,
		.get_impl = CSRMatrix_get,
		.matvec_impl = CSRMatrix_matvec,
		.transpose_matvec_impl = CSRMatrix_transpose_matvec
	};
	result.vtable = result_vtable;

	return result;
}
