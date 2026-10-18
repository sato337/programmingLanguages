#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DEF_FUNCTION(type) \
	 int cmp_##type(const void *a, const void *b){\
		type x = *(const type*)a;\
		type y = *(const type*)b;\
		return x-y;\
	}\
	  void sort_##type(type *arr, size_t memb){\
		qsort(arr, memb, sizeof(type), cmp_##type);\
	}

#define PRINT_ARR(arr1, arr2, arr3)\
	for (int i = 0; i < n; i++){ printf("%d  ", arr1[i]); }\
	printf("\n");\
	for (int i = 0; i < n; i++){ printf("%.5f  ", arr2[i]); }\
	printf("\n");\
	for (int i = 0; i < n; i++){ printf("%.5f  ", arr3[i]); }\
	printf("\n");

DEF_FUNCTION(int)
DEF_FUNCTION(double)
DEF_FUNCTION(float)

int main(void) {
	srand(time(NULL));
	size_t n;
	int *arrInt;
	double *arrDouble;
	float *arrFloat;


	scanf("%zu", &n);
	arrInt = malloc(n * sizeof(int));
	arrDouble = malloc(n * sizeof(double));
	arrFloat = malloc(n * sizeof(float));

	for (int i = 0; i < n; i++){
		arrInt[i] = rand() % 100; 
		arrDouble[i] = 9999999.0 * ((double)rand() / ((double)RAND_MAX + 1.0));
		arrFloat[i] = 9999999.0 * ((float)rand() / ((float)RAND_MAX + 1.0));
	}
	printf("Before\n");
	PRINT_ARR(arrInt, arrDouble, arrFloat);
	sort_int(arrInt, n);
	sort_double(arrDouble, n);
	sort_float(arrFloat, n);
	printf("\nAfter\n");
	PRINT_ARR(arrInt, arrDouble, arrFloat);

	free(arrInt);
	free(arrDouble);
	free(arrFloat);

}
