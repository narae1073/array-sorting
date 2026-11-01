#include <stdlib.h>
#include <stdio.h>

#include "arrayUtils.h"

void printIntArray(int arr[], int length)
{
    for (int i = 0; i < length; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n\n");
}

void randomizeIntArray(int arr[], int length)
{
    // 시드는 호출하는 쪽(main)에서 한 번만 설정한다.
    // 여기서 srand를 호출하면 같은 초 안의 연속 호출이 모두 같은 배열을 만든다.

    // 1. 반복문을 돌며 배열에 랜덤 값 넣기
    for (int i = 0; i < length; i++)
    {
        // rand() % 100 은 0 ~ 99까지 나옵니다.
        // 여기에 + 1을 하면 1 ~ 100 사이의 숫자가 됩니다.
        arr[i] = (rand() % 100) + 1;
    }
}

void swap(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}
