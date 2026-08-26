#include "csparse.h"

#include <stdio.h>
#include <stdlib.h>

typedef int(*test_fn)(void);

int test_vector_print() {
	printf("test_vector_print()\n");
	Vector vector = Vector_empty(10);
	Vector_print(&vector);

	Vector_deinit(&vector);
	
	printf("Success.\n");
	return 0;
}

int test_coomatrix_interface() {
	printf("test_coomatrix_interface()\n");
	idx_t nrows = 5;
	idx_t ncols = 5;
	idx_t nnz = 10;
	
	COOMatrix mat = COOMatrix_alloc(nrows, ncols, nnz);
	SparseMatrix sp_mat = mat.sparse_matrix(&mat);

	if (sp_mat.nrows(&sp_mat) != nrows) return 1;
	if (sp_mat.ncols(&sp_mat) != ncols) return 1;
	if (sp_mat.nnz(&sp_mat) != nnz) return 1;
	
	COOMatrix_free(&mat);
	
	printf("Success.\n");
	return 0;
}

int test_coomatrix_meta() {
	printf("test_coomatrix_meta()\n");
	idx_t nrows = 5;
	idx_t ncols = 5;
	idx_t nnz = 10;
	
	COOMatrix mat = COOMatrix_alloc(nrows, ncols, nnz);
	
	if (mat.nrows != nrows) return 1;
	if (mat.ncols != ncols) return 1;
	if (mat.nonzeros != nnz) return 1;
	
	COOMatrix_free(&mat);

	if (mat.nrows != 0) return 1;
	if (mat.ncols != 0) return 1;
	if (mat.nonzeros != 0) return 1;
	if (mat.row_idx != NULL) return 1;
	if (mat.col_idx != NULL) return 1;
	if (mat.data != NULL) return 1;
	
	printf("Success.\n");
	return 0;
}

int main() {
	test_fn tests[] = {
		test_vector_print,
		test_coomatrix_meta,
		test_coomatrix_interface,
	};
	
	size_t num_errors = 0;
	
	for (size_t test_i = 0; test_i < sizeof(tests) / sizeof(test_fn); test_i++) {
		num_errors += tests[test_i]();
	}
	
	printf("%zu errors.\n", num_errors);
	
	return 0;
}
