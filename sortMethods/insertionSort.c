#include <stdio.h>
#include <stdlib.h>

void insertionSort(int n, int *arr){
	for (int i = 0; i < n; i++){
		int sorted = i - 1;
		while ((sorted >= 0) && (arr[sorted] > arr[sorted + 1])){
			int temp = arr[sorted];
			arr[sorted] = arr[sorted + 1];
			arr[sorted + 1] = temp;
			sorted--;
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
        free(arr);
        return 0;
        
}

