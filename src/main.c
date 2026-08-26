#include "csparse.h"

#include <stdio.h>

typedef int(*test_fn)(void);

int test_vector_print() {
	Vector vector = Vector_empty(10);
	Vector_print(&vector);

	Vector_deinit(&vector);
	
	return 0;
}

int test_coomatrix_meta() {
	idx_t nrows = 5;
	idx_t ncols = 5;
	idx_t nnz = 10;
	
	COOMatrix mat = COOMatrix_alloc(nrows, ncols, nnz);
	
	if (mat.nrows != nrows) return 1;
	if (mat.ncols != ncols) return 1;
	if (mat.nonzeros != nnz) return 1;
	
	COOMatrix_free(&mat);
	
	return 0;
}

int main() {
	test_fn tests[] = {
		test_vector_print,
		test_coomatrix_meta
	};
	
	size_t num_errors = 0;
	
	for (size_t test_i = 0; test_i < sizeof(tests) / sizeof(test_fn); test_i++) {
		num_errors += tests[test_i]();
	}
	
	printf("%zu errors.\n", num_errors);
	
	return 0;
}
