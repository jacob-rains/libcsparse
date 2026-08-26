#include "csparse.h"

int main() {
	Vector vector = Vector_empty(10);
	Vector_print(&vector);

	Vector_deinit(&vector);
	
	return 0;
}
