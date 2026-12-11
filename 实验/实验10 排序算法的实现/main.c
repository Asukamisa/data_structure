#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define RANDNUM 50000 //随机数的个数

int Partition (int *arr , int low , int high){
    int pivot = arr[low];
    while(low<high){
        while(low<high&&arr[high]>=pivot) --high;
        arr[low] = arr[high];
        while(low<high&&arr[low]<=pivot) ++low;
        arr[high] = arr[low];
    }
    arr[low] = pivot;
    return low;
}

void QSort(int *arr , int low , int high){
    if(low<high){
        int pivot = Partition(arr,low,high);
        QSort(arr,low,pivot-1);
        QSort(arr,pivot+1,high);
    }
}

void QuickSort(int *arr){
    QSort(arr,0,RANDNUM-1);
}

int main()
{ 
    int iRandNum[RANDNUM];//存放随机数
    clock_t first,second; //记录开始和结束时间（以毫秒为单位）
    int i;
    srand(time(NULL));
    for(i=0 ; i < RANDNUM ; i++)
    {//产生1万个随机数
        iRandNum[i] = rand() % RANDNUM;
    }
    first=clock(); //开始时间
    QuickSort(iRandNum);
    second=clock();//结束时间
    printf("快速排序: %f 秒\n", (double)(second - first) / 1000);

    return 0;
}

