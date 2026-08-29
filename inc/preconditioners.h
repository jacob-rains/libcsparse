#ifndef PRECONDITIONERS_H_
#define PRECONDITIONERS_H_

#include "sparsematrix.h"

typedef struct {
	void* impl_ptr;
	void(*compute_preconditioner_impl)(void*, const SparseMatrix*);
	void(*precondition_impl)(const void*, Vector*);
} PreconditionerVTable;

typedef struct {
	PreconditionerVTable vtable;

	void(*compute_preconditioner)(void*, const SparseMatrix*);
	void(*precondition)(const void*, Vector*);
} Preconditioner;

static inline void Preconditioner_compute_preconditioner(void* ptr, const SparseMatrix* mat) {
	Preconditioner* self = (Preconditioner*) ptr;
	self->vtable.compute_preconditioner_impl(self->vtable.impl_ptr, mat);
}

static inline void Preconditioner_precondition(const void* ptr, Vector* vec) {
	const Preconditioner* self = (Preconditioner*) ptr;
	self->vtable.precondition_impl(self->vtable.impl_ptr, vec);
}

#define INIT_PRECONDITIONER { \
	.compute_preconditioner = Preconditioner_compute_preconditioner, \
	.precondition = Preconditioner_precondition, \
}

typedef struct {
	idx_t size;
	fp_t* diag;

	Preconditioner(*preconditioner)(void*);
} JacobiPreconditioner;

extern JacobiPreconditioner JacobiPreconditioner_init(const SparseMatrix*);
extern void JacobiPreconditioner_free(JacobiPreconditioner*);

extern Preconditioner JacobiPreconditioner_preconditioner(void*);

#define INIT_JACOBI_PRECONDITIONER { \
	.preconditioner = JacobiPreconditioner_preconditioner, \
}

#endif // PRECONDITIONERS_H_
