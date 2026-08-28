#ifndef PRECONDITIONERS_H_
#define PRECONDITIONERS_H_

#include "sparsematrix.h"

typedef struct {
	void* impl_ptr;
	void(*compute_preconditioner_impl)(void*, SparseMatrix*);
	void(*precondition_impl)(void*, Vector*);
} PreconditionerVTable;

typedef struct {
	PreconditionerVTable vtable;

	void(*compute_preconditioner)(void*, SparseMatrix*);
	void(*precondition)(void*, Vector*);
} Preconditioner;

static inline void Preconditioner_compute_preconditioner(void* ptr, SparseMatrix* mat) {
	Preconditioner* self = (Preconditioner*) ptr;
	self->vtable.compute_preconditioner_impl(self->vtable.impl_ptr, mat);
}

static inline void Preconditioner_precondition(void* ptr, Vector* vec) {
	Preconditioner* self = (Preconditioner*) ptr;
	self->vtable.precondition_impl(self->vtable.impl_ptr, vec);
}

#define INIT_PRECONDITIONER { \
	.compute_preconditioner = Preconditioner_compute_preconditioner, \
	.precondition = Preconditioner_precondition \
}

#endif // PRECONDITIONERS_H_
