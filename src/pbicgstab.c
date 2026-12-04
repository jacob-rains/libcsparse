#include "solvers.h"

PBiCGStab PBiCGStab_init(const PBiCGStabOptions options) {
	PBiCGStab result = {
		.options = options,
		.solver = PBiCGStab_solver,
	};

	return result;
}

SolverResult PBiCGStab_solve(
	void* ptr,
	const SparseMatrix* matrix,
	const Vector* rhs,
	Vector* soln
) {
	const PBiCGStab* self = (PBiCGStab*) ptr;
	SolverResult result = {
		.converged = false,
	};

	return result;
}

Solver PBiCGStab_solver(void* ptr) {
	Solver result = INIT_SOLVER_INTERFACE;
	SolverVTable result_vtable = {
		.impl_ptr = ptr,
		.solve_impl = PBiCGStab_solve,
	};
	result.vtable = result_vtable;

	return result;
}
