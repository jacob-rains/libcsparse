#include "sparsematrix.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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

fp_t Vector_dot(const Vector* vector_1, const Vector* vector_2) {
	if (vector_1->length != vector_2->length) {
		fprintf(
			stderr,
			__FILE_NAME__ "/Vector_dot: Dimension mismatch (%zu != %zu)",
			vector_1->length,
			vector_2->length
		);
		exit(1);
	}
	fp_t result = 0;
	for (idx_t i = 0; i < vector_1->length; i++) {
		result += vector_1->array[i] * vector_2->array[i];
	}
	return result;
}

fp_t Vector_norm(const Vector* vector) {
	return sqrt(fabs(Vector_dot(vector, vector)));
}
