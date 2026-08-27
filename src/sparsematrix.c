#include <stdio.h>
#include "sparsematrix.h"

#include <stdlib.h>

Vector Vector_empty(const idx_t size) {
	Vector result = {
		.length = size,
		.array = (fp_t*) malloc(size * sizeof(fp_t)),
	};
	return result;
}

Vector Vector_zeros(const idx_t size) {
	Vector result = {
		.length = size,
		.array = (fp_t*) calloc(size, sizeof(fp_t)),
	};
	return result;
}

void Vector_deinit(Vector* vector) {
	if (vector->array != NULL) {
		free(vector->array);
		vector->array = NULL;
	}
}

void Vector_print(const Vector* vector) {
	printf("< ");
	for (idx_t idx = 0; idx < vector->length - 1; idx++) {
		printf("%f, ", vector->array[idx]);
	}
	printf("%f >\n", vector->array[vector->length - 1]);
}
