#include <stdio.h>

int sum(int a, int b){
	return a+b;
}

int product(int a, int b){
	return a*b;
}

int main() {
	int a, b;

	printf("\nHello, world!\n");

	printf("\nEnter a:");
	if (scanf("%d", &a) != 1) {
		fprintf(stderr, "Invalid value for a.\n");
		return 1;
	}
	printf("\nEnter b:");
	if (scanf("%d", &b) != 1) {
		fprintf(stderr, "Invalid value for b.\n");
		return 1;
	}

	printf("\na = %d, b = %d\n", a, b);

	printf("\nsum(%d, %d) = %d", a, b, sum(a, b));
	printf("\nproduct(%d, %d) = %d\n", a, b, product(a, b));

	return 0;
}
