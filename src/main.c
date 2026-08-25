#include "csparse.h"

int main() {
	say_hello();
	Vector vector = Vector_empty(10);
	Vector_print(&vector);

	Vector_deinit(&vector);
	
	return 0;
}
