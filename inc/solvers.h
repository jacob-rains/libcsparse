#ifndef SOLVERS_H_
#define SOLVERS_H_

#include <stdbool.h>
#include "preconditioners.h"

typedef struct {
	bool converged;
} SolverResult;

typedef struct {
	void* impl_ptr;
	SolverResult(*solve_impl)(void*, SparseMatrix*, Vector*, Vector*, Vector*);
} SolverVTable;

typedef struct {
	SolverResult(*solve)(void*, SparseMatrix*, Vector*, Vector*, Vector*);
} Solver;

typedef struct {
	fp_t tol;
	Preconditioner* preconditioner;
} PBiCGStab;

#endif // SOLVERS_H_
