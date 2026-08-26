#include <stdio.h>
#include "csparse.h"

#include <stdlib.h>

Vector Vector_empty(const idx_t size) {
	Vector result = {
		.length = size,
		.array = (fp_t*) malloc(size * sizeof(fp_t)),
	};
	return result;
}

Vector Vector_zeros(const idx_t size) {
	Vector result = {
		.length = size,
		.array = (fp_t*) calloc(size, sizeof(fp_t)),
	};
	return result;
}

void Vector_deinit(Vector* vector) {
	if (vector->array != NULL) {
		free(vector->array);
		vector->array = NULL;
	}
}

void Vector_print(const Vector* vector) {
	printf("< ");
	for (idx_t idx = 0; idx < vector->length - 1; idx++) {
		printf("%f, ", vector->array[idx]);
	}
	printf("%f >\n", vector->array[vector->length - 1]);
}

idx_t SparseMatrix_nrows(const void* ptr) {
	const SparseMatrix* self = (SparseMatrix*) ptr;
	return self->vtable.nrows(self->vtable.impl_ptr);
}

idx_t SparseMatrix_ncols(const void* ptr) {
	const SparseMatrix* self = (SparseMatrix*) ptr;
	return self->vtable.ncols(self->vtable.impl_ptr);
}

idx_t SparseMatrix_nnz(const void* ptr) {
	const SparseMatrix* self = (SparseMatrix*) ptr;
	return self->vtable.nnz(self->vtable.impl_ptr);
}

MatvecError SparseMatrix_matvec(
	const void* ptr,
	const Vector* in_vec_ptr,
	Vector* out_vec_ptr
) {
	const SparseMatrix* self = (SparseMatrix*) ptr;
	return self->vtable.matvec(
		self->vtable.impl_ptr,
		in_vec_ptr,
		out_vec_ptr
	);
}

MatvecError SparseMatrix_transpose_matvec(
	const void* ptr,
	const Vector* in_vec_ptr,
	Vector* out_vec_ptr
) {
	const SparseMatrix* self = (SparseMatrix*) ptr;
	return self->vtable.transpose_matvec(
		self->vtable.impl_ptr,
		in_vec_ptr,
		out_vec_ptr
	);
}
