#ifndef PRECONDITIONERS_H_
#define PRECONDITIONERS_H_

#include "sparsematrix.h"

typedef struct {
	void(*compute_preconditioner)(void*, SparseMatrix*);
	void(*precondition)(void*, Vector*);
} PreconditionerVTable;

typedef struct {
	PreconditionerVTable vtable;

	void(*compute_preconditioner)(void*, SparseMatrix*);
	void(*precondition)(void*, Vector*);
} Preconditioner;

#endif // PRECONDITIONERS_H_
