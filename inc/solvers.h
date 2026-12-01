#ifndef SOLVERS_H_
#define SOLVERS_H_

#include <stdbool.h>
#include "preconditioners.h"
#include "sparsematrix.h"

typedef struct {
	bool converged;
} SolverResult;

typedef struct {
	void* impl_ptr;
	SolverResult(*solve_impl)(void*, const SparseMatrix*, const Vector*, Vector*);
} SolverVTable;

typedef struct {
	SolverVTable vtable;

	SolverResult(*solve)(void*, const SparseMatrix*, const Vector*, Vector*);
} Solver;

static inline SolverResult Solver_solve(void* ptr, const SparseMatrix* mat, const Vector* rhs, Vector* soln) {
	Solver* self = (Solver*) ptr;
	return self->vtable.solve_impl(self->vtable.impl_ptr, mat, rhs, soln);
}

#define INIT_SOLVER_INTERFACE { \
	.solve = Solver_solve, \
}

typedef struct {
	fp_t tol;
	Preconditioner* preconditioner;

	Solver(*solver)(const void*);
} PBiCGStab;

extern PBiCGStab PBiCGStab_init(const idx_t);
extern void PBiCGStab_free(PBiCGStab*);

extern Solver PBiCGStab_solver(const void*);

#endif // SOLVERS_H_
