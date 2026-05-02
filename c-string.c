#include "c-string.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void pointer_array_difference(){
    // 固定给字节
    // char *pointer = malloc(100); // 分配100字节内存给char指针
    // 动态给字节
    char *pointer = malloc(10 * sizeof(char)); // 分配10个char字节内存给char指针
    if(pointer == NULL){ // 如果分配失败
        printf("分配内存失败\n");
        return;
    }
    printf("pointer(指针变量地址): %p\n", (void*)&pointer); // 输出指针变量在栈上的地址（如0x7ffeedcba9c8）
    printf("pointer(指针值): %p\n", (void*)pointer);    // 输出堆内存起始地址（如0x55f8b8c2a2a0）
    printf("pointer[0]: %c\n", pointer[0]);       // 输出随机乱码（malloc未初始化，堆内存是垃圾值）

    pointer[0] = 'a'; // 初始化第一个元素为a
    printf("pointer[0]: %c\n", pointer[0]);       // 输出'a'（指针指向的堆内存被初始化）

    pointer =realloc(pointer, 10); // 重新分配内存，大小不变
    printf("pointer[0]: %c\n", pointer[0]);       // 输出'a'（指针指向的堆内存被初始化）
    printf("pointer[1]: %c\n", pointer[1]);       // 输出随机乱码（realloc未初始化，堆内存是垃圾值）

    pointer = calloc(10, sizeof(char)); // 分配10个char字节内存并初始化为0
    printf("pointer[0]: %c\n", pointer[0]);       // 输出'\0'（指针指向的堆内存被初始化为0）

    free(pointer);

    // char arr[10] = "hello"; // 栈上数组，初始化值
    char array[10] = {0}; // 创建一个包含10个字符的数组，并初始化为0
    printf("array(数组变量地址): %p\n", (void*)&array); // 输出数组变量在栈上的地址（如0x7ffeedcba9c0）
    printf("array[0]: %c\n", array[0]);        // 输出'h'（数组有初始化值）

}

