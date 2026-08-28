#ifndef SOLVERS_H_
#define SOLVERS_H_

#include "preconditioners.h"

typedef struct {
	fp_t tol;
	Preconditioner* preconditioner;
} Solver;

#endif // SOLVERS_H_
