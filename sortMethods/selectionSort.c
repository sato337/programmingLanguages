#include <stdio.h>
#include <stdlib.h>

void selectionSort(int n, int  *arr){
	for (int i = 0; i < n; i++){
		int minI = i;
		for (int j = i; j < n; j++){
			if (arr[minI] < arr[j]){
				minI = j;
			}
		}
		if (minI != i){
			int tmp = arr[i]; 
			arr[i] = arr[minI];
			arr[minI] = tmp;
		}
	}
}







int main(int argc, char *argv[]){
        int n = argc - 1;
        int *arr = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++){
                arr[i] = atoi(argv[i + 1]);
        }
       	selectionSort(n, arr);
        for (int i = 0; i < n; i++){ printf("%d ", arr[i]); }
        free(arr);
        return 0;
        
}




