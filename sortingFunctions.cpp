#include "sortingFunctions.h"
#include "arrayUtils.h"
#include <vector>

void bubble(int arr[], int length) {
  for (int j = 0; j < length; j++) {
    // printf("i = %d, j = %d\n", i, j);
    int swapped = 0;

    for (int i = 0; i < length - (j + 1); i++) {
      if (arr[i] > arr[i + 1]) {
        swap(&arr[i], &arr[i + 1]);
        swapped = 1;
      }
    }

    if (swapped == 0) {
      break;
    }
  }
}

void selectAndSwap(int arr[], int length) {
  for (int i = 0; i < length - 1; i++) {
    int argmin = i;
    // printf("loop %d\n", i);

    for (int j = i + 1; j < length; j++) {
      if (arr[j] < arr[argmin]) {
        // printf("min = %d\n", min);
        argmin = j;
      }
    }

    if (i != argmin) {
      swap(&arr[i], &arr[argmin]);
    }
  }
}

static void merge(int arr[], int left, int middle, int right) {
  std::vector<int> tmp;
  tmp.reserve(right - left + 1);

  int i = left;
  int j = middle + 1;

  while (i <= middle && j <= right) {
    if (arr[i] <= arr[j]) {
      tmp.push_back(arr[i++]);
    } else {
      tmp.push_back(arr[j++]);
    }
  }

  while (i <= middle) {
    tmp.push_back(arr[i++]);
  }

  while (j <= right) {
    tmp.push_back(arr[j++]);
  }

  for (int k = 0; k < (int)tmp.size(); k++) {
    arr[left + k] = tmp[k];
  }
}

void mergeSort(int arr[], int left, int right) {
  if (right > left) {
    int middle = left + (right - left) / 2;
    mergeSort(arr, left, middle);
    mergeSort(arr, middle + 1, right);
    merge(arr, left, middle, right);
  }
}

void mergeSortWrapper(int arr[], int length) {
  if (length > 1) {
    mergeSort(arr, 0, length - 1);
  }
}

void shellSort(int arr[], int length) {
  for (int gap = length / 2; gap > 0; gap /= 2) {
    for (int i = gap; i < length; i++) {
      int tmp = arr[i];
      int j = i;

      // gap만큼 떨어진 원소들과 비교하며 삽입 위치를 찾는다.
      while (j >= gap && arr[j - gap] > tmp) {
        arr[j] = arr[j - gap];
        j -= gap;
      }

      arr[j] = tmp;
    }
  }
}

// 중복 값이 많아도 O(n log n)에 가깝게 동작하도록 3-way partition을 사용한다.
static void quickSortRange(int arr[], int left, int right) {
  if (left >= right) {
    return;
  }

  int pivot = arr[left + (right - left) / 2];
  int lt = left;
  int i = left;
  int gt = right;

  // arr[left..lt-1] < pivot, arr[lt..gt] == pivot, arr[gt+1..right] > pivot
  while (i <= gt) {
    if (arr[i] < pivot) {
      swap(&arr[lt], &arr[i]);
      lt++;
      i++;
    } else if (arr[i] > pivot) {
      swap(&arr[i], &arr[gt]);
      gt--;
    } else {
      i++;
    }
  }

  quickSortRange(arr, left, lt - 1);
  quickSortRange(arr, gt + 1, right);
}

void quickSort(int arr[], int left, int right) {
  quickSortRange(arr, left, right);
}

void quickSortWrapper(int arr[], int length) {
  if (length > 1) {
    quickSort(arr, 0, length - 1);
  }
}
