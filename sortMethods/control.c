#include <stdio.h>
#include <stdlib.h>


void insertionSort(int x, int *arr){
	int temp = 0;
	for (int i = 0; i < x; i++){
	int sortI = i - 1;
	while ((sortI != -1) && (arr[sortI] > arr[sortI + 1])){
		temp = arr[sortI];
		arr[sortI] = arr[sortI + 1];
		arr[sortI + 1] = temp;
		sortI--;

	}
	}
}


int main(int argc, char *argv[]){
	int n = argc - 1;
	int *arr = malloc(n * sizeof(int));
	for (int i = 0; i < n; i++){
		arr[i] = atoi(argv[i + 1]);
	}
	insertionSort(n, arr);
	for (int i = 0; i < n; i++){ printf("%d ", arr[i]); }

}
