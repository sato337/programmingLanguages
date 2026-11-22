#include <stdio.h>
#include <stdlib.h>

void bubleSort(int x, int *arr){
	int length = x;
	int tmp;
	while (length != 0){
		int maxI = 0;
		for (int i = 1; i < length; i++){
			if (arr[i - 1] > arr[i]){
				tmp = arr[i - 1];
				arr[i - 1] = arr[i];
				arr[i] = tmp;
				maxI = i;
			}
		}
		length = maxI;
	}

}


int main(int argc, char *argv[]){
	int n = argc - 1;
	int *arr = malloc(n * sizeof(int));
	for (int i = 0; i < n; i++){
		arr[i] = atoi(argv[i + 1]);
	}
	bubleSort(n, arr);
	for (int i = 0; i < n; i++){ printf("%d ", arr[i]); }
	free(arr);
	return 0;
	
}
