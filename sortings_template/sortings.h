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
	printf("| алгоритм                     | время в секундах |\n");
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




//сортировка слиянием - итеративный варинат
// общей идеей является разбиение исходного массива на одиночные элементы и через проходы склееваем.
// например первый проход - берем соседние элементы у 1 элемента и сравниваем, далее склеиваем с подходящим и тд

void mergeSort(int *array, int arraySize){ 
	for (int step = 1; step < arraySize; step = step * 2){ // step = перменая отвечающая за склеенные куски (тк мы идем с низу вверх и склеиваем по 1 элементу друг с другом)
		for (int left = 0; left < arraySize - 1; left = left + 2 * step){ // этот цикл отвечает за нахождения границ для очередной пары
			int mid = left + step - 1;
			if (mid >= arraySize - 1){ //если для левого элемента нет пары то пропускаем так как он уже отсторирован на прошлом проходе
				continue;
			}
			int right = left + 2 * step - 1; //находим конец правой части
			if (right >= arraySize){ 
				right = arraySize - 1; 
			}
			int i = left; // указатель на левую часть
			int j = mid + 1; // указатель на начало правого куска
			while (i <= mid && j <= right){ 
				if (array[i] <= array[j]){ 
					i++; 
				} else {
					int value = array[j]; // буфер для наименьшего из сравнимых чисел
					int index = j; 
					while (index > i){ 
						array[index] = array[index - 1];
						index--;
					}
					array[i] = value;
					i++;
					mid++;
					j++;
				}
			}
		}
	}
}



//вспомогательная функцияё
// общая идея: выбираем один опорный элемент (середину) и раскидываем все числа вокруг него:
// всё, что меньше опорного - отправляем налево, всё что больше - направо.
// потом повторяем то же самое для левой и правой половинок пока массив не отсортируется.

// дополнительная фнукция которая сортирует в левую часть до середины наименьшие элементы а вправо наибольшие
void qs(int *array, int left, int right){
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
	// после цикла массив разделился на две части: до j (меньшие числа) и после i (большие числа)
	if (left < j){ // После первого прохода числа слева просто меньше серединки, но между собой они всё ещё вразброс
		// цсловием if (left < j) мы проверяем что в этом левом куске есть хотя бы два числа и запускаем для него эту же функцию заново чтобы отслортироватт и его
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


//сортировка Шелла ДЕЛАЛ ПЕТР КАШИРИН
//суть такая: сравниваем числа не только рядом, а сначала далеко друг от друга (через шаг step).
//каждый раз уменьшаем шаг в 2 раза, пока не дойдём до 1 - так массив сортируется намного быстрее.
void shellSort(int* array, int arraySize) {
	for (int step = arraySize / 2; step > 0; step = step / 2) { //делаю переменную step и делаю ее половиной массива и каждый раз уменьшаем шаг в 2 раза
		for (int i = step; i < arraySize; i++) { //иду от переменной step до самого конца
			int t = array[i]; //сохраняю текуще число в t, чтобы оно не потерялось 
			int j = i; //беру j, чтобы отходить назад и искать куда вставить t
			while (j >= step && array[j - step] > t) { //проверка если число слева больше t то двигаем его вправо если нет то цикл заканчивается
				array[j] = array[j - step]; //двигаю большее число направо
				j = j - step; //отхожу назад, чтобы проверить следующее число
			}
			array[j] = t; //сохраняю конечное число
		}
	}
}
