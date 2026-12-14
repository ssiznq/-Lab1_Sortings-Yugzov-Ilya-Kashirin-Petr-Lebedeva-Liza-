#pragma once
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

//дополнительные функции

//функция для генерации массива случайных целых чисел
int* generateArray(int arraySize) {	
	srand(time(NULL));	//иниициализация генератора случайных чисел

	int* arrTemp = (int*)malloc(arraySize * sizeof(int));

	if (arrTemp == NULL) {	//проверка того, что память была выделена
		return NULL;
	}

	for (int i = 0; i < arraySize; i++) {
		arrTemp[i] = rand() % 100;
	}

	return arrTemp;
}

//функция копирования массива
void copyArray(int* baseArray, int* currentArray, int size) {	
	for (int i = 0; i < size; i++) {
		currentArray[i] = baseArray[i];
	}
}

//печать массива на экран
void printArray(int* array, int arraySize) {	
	for (int i = 0; i < arraySize; i++) {
		printf("%d: %d\n", i, array[i]);
	}
}

//вывод результатов в файл
void saveResults(char** names, double* times, char** fileName) {
	//эту функцию нужно реализовать самостоятельно
}


//вывод результатов в виде таблицы НА ЭКРАН
void printTable(char** names, double* times) {
	printf("\n=--------------------------------+------------------=\n");
	printf("| Алгоритм                     | время в секундах |\n");
	printf("=--------------------------------+------------------=\n");
	for (int i = 0; i < 5; i++) {
		if (names[i] != NULL) {
			printf("| %-30s | %-16.6f |\n", names[i], times[i]);
		}
	}
	printf("=--------------------------------+------------------=\n");
	//эту функцию нужно реализовать самостоятельно
}





//функции алгоритмов сортировки
//вместо заглушек в код функций нужно подставить код для соответствующего алгоритма сортировки
//для написания сортировки согласно вашему варианту нужно создать функцию аналогичным образом

//сортировка пузырьком
void bubbleSort(int* array, int arraySize) {
	printf("Bubble sort on %d element array\n", arraySize);
}

//сортировка слиянием - рекурсивный вариант
void mergeSortRec(int* array, int arraySize) {
	printf("Recursive merge sort on %d element array\n", arraySize);
}



void mergeSort(int* array, int arraySize) {
	int* temp = (int*)malloc(arraySize * sizeof(int));
	if (temp == NULL) return;
	for (int step = 1; step < arraySize; step = step * 2){
		for (int left = 0; left < arraySize - 1; left = left + 2 * step){
			int mid = left + step - 1;
			if (mid >= arraySize - 1){
				continue;
			}
			int right = left + 2 * step - 1;
			if (right >= arraySize){
				right = arraySize - 1;
			}
			int i = left;
			int j = mid + 1;
			int k = left;
			while (i <= mid && j <= right){
				if (array[i] <= array[j]){
					temp[k] = array[i];
					i++;
				} else {
					temp[k] = array[j];
					j++;
				}
				k++;
			}
			while (i <= mid){
				temp[k] = array[i];
				i++;
				k++;
			}
			while (j <= right){
				temp[k] = array[j];
				j++;
				k++;
			}
			for (int m = left; m <= right; m++){
				array[m] = temp[m];
			}
		}
	}
	free(temp);
}



//вспомогательная функция 

void qs(int* array, int left, int right){
	int i = left;
	int j = right;
	int midVal = array[(left + right) / 2]; 

	while (i <= j) {
		while (array[i] < midVal){
			i++;
		}
		while (array[j] > midVal){
			j--;
		}
		if (i <= j){
			int temp = array[i];
			array[i] = array[j];
			array[j] = temp;
			i++;
			j--;
		}
	}
	if (left < j){
		qs(array, left, j);
	}
	if (i < right){
		qs(array, i, right);
	}
}
//быстрая сортировка

void quickSort(int* array, int arraySize){
	if (arraySize > 1){
		qs(array, 0, arraySize - 1);
	}
}