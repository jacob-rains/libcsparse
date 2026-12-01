#include "preconditioners.h"
#include <stdlib.h>

JacobiPreconditioner JacobiPreconditioner_init(const SparseMatrix* matrix) {
	JacobiPreconditioner result = {
		.preconditioner = JacobiPreconditioner_preconditioner,
	};
	result.size = matrix->nrows(matrix);
	result.diag = (fp_t*) malloc(matrix->nrows(matrix) * sizeof(fp_t));

	return result;
}

void JacobiPreconditioner_free(JacobiPreconditioner* precon) {
	if (precon->diag != NULL) {
		free(precon->diag);
		precon->diag = NULL;
	}
}

void Jacobi_compute_preconditioner(void* ptr, const SparseMatrix* matrix) {
	JacobiPreconditioner* self = (JacobiPreconditioner*) ptr;
	for (idx_t i = 0; i < self->size; i++) {
		const fp_t diag_val = matrix->get(matrix, i, i);
		if (diag_val != 0) self->diag[i] = 1. / diag_val;
		else self->diag[i] = 0;
	}
}

void Jacobi_precondition(const void* ptr, Vector* vector) {
	const JacobiPreconditioner* self = (JacobiPreconditioner*) ptr;
	for (idx_t i = 0; i < self->size; i++) vector->array[i] *= self->diag[i];
}

Preconditioner JacobiPreconditioner_preconditioner(void* ptr) {
	Preconditioner result = INIT_PRECONDITIONER_INTERFACE;

	PreconditionerVTable result_vtable = {
		.impl_ptr = ptr,
		.compute_preconditioner_impl = Jacobi_compute_preconditioner,
		.precondition_impl = Jacobi_precondition,
	};
	result.vtable = result_vtable;

	return result;
}

