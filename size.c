#include <stdio.h>
#include <stddef.h> // 包含offsetof宏
#include <stdlib.h> // 包含malloc和calloc函数

typedef struct
{
    float x, y, z; // 3个float
    char name[50]; // 50个char
} Point3D;

void show_structure_layout()
{
    // 对于你的 Point3D 结构体:
    // // ✅ 总是这样分配:
    // Point3D* point = malloc(sizeof(Point3D));
    // // ✅ 分配数组:
    // Point3D* points = malloc(count * sizeof(Point3D));
    // // ✅ 最安全的写法(推荐):
    // Point3D* point = malloc(sizeof(*point));
    // Point3D* points = malloc(count * sizeof(*points));
    // // ✅ 需要清零时:
    // Point3D* point = calloc(1, sizeof(Point3D));
    // // ❌ 永远不要:
    // // Point3D* point = malloc(62);  // 硬编码大小
    // // Point3D* point = malloc(12 + 50);  // 手动计算
    // 功能	设置内存块的值	分配并清零	calloc = malloc + memset
    printf("=== Point3D 结构布局分析 ===\n");
    // 分配Point3D大小的内存(未初始化，内容为垃圾值)
    Point3D *p1 = malloc(sizeof(Point3D));
    if (p1 == NULL)
    { // 必须检查malloc是否成功
        printf("内存分配失败！\n");
        return;
    }
    // 打印p1的地址(指针本身的值)
    printf("p1 指针地址:%p\n", (void *)&p1);      // 指针变量p1在栈上的地址
    printf("p1 指向的内存地址:%p\n", (void *)p1); // 堆上分配的内存起始地址

    // calloc分配并清零
    Point3D *p2 = calloc(1, sizeof(Point3D));  // 分配1个元素并清零
    Point3D *p3 = calloc(10, sizeof(Point3D)); // 分配10个元素并清零

    // 查看各个成员的偏移量和大小
    printf("sizeof(float) = %zu\n", sizeof(float));
    printf("sizeof(char[50]) = %zu\n", sizeof(char[50]));

    printf("\n成员偏移量:\n");
    printf("offsetof(Point3D, x)   = %zu\n", offsetof(Point3D, x));
    printf("offsetof(Point3D, y)   = %zu\n", offsetof(Point3D, y));
    printf("offsetof(Point3D, z)   = %zu\n", offsetof(Point3D, z));
    printf("offsetof(Point3D, name) = %zu\n", offsetof(Point3D, name));

    printf("\n实际大小:\n");
    printf("简单相加: 12 + 50 = 62 字节\n");
    printf("sizeof(Point3D) = %zu 字节\n", sizeof(Point3D));

    free(p1);  // 释放malloc分配的内存，避免内存泄漏
    p1 = NULL; // 空指针保护

    // void free_dynamic_point(Point3D_Dynamic* p) {
    //     if (p) {
    //         free(p->name);  // ✅ 先释放嵌套的内存
    //         free(p);        // ✅ 再释放结构体本身
    //     }
    // }
    return;
    // 通常输出(64位系统):
    // sizeof(Point3D) = 64 字节(不是62！)
    // 因为有2字节的对齐填充
}

// 普通函数，指针函数测试
// 1.返回值是 void*（无类型指针），可以指向任何类型的数据。
void *pointer_function_example() {
    // 1. 动态分配堆内存：10个int，共40字节（int占4字节）
    // int *arr = malloc(10 * sizeof(int)); 
    void *arr = malloc(10 * sizeof(int)); 
    /*
    为什么用malloc（堆内存）而非栈数组（int arr[10]）？
    - 栈数组：函数结束后栈内存自动释放，返回栈数组指针会变成野指针（调用者访问崩溃）；
    - 堆内存：生命周期由程序员控制，直到free才释放，调用者能安全访问。
    */

    // 2. 必做：检查malloc是否成功（内存不足时返回NULL）
    if (arr == NULL) {
        printf("内存分配失败！\n");
        return NULL; // 分配失败时返回NULL，让调用者感知错误
    }
    /*
    为什么要检查NULL？
    - malloc并非100%成功（如系统内存耗尽），若跳过检查直接使用arr，会触发空指针解引用崩溃；
    - 返回NULL是“错误码”，调用者可通过判断返回值是否为NULL处理异常。
    */

    // 3. 初始化数组：给堆内存赋值，避免垃圾值 尝试初始化10个int（每个4字节，需40字节），但仅分配10字节，越界！
    for (int i = 0; i < 10; i++) {
        ((int*)arr)[i] = i * 10; // 等价于*(arr+i) = i*10，初始化后数组值为[0,10,20,...,90]
    }
    /*
    为什么要初始化？
    - malloc仅分配内存，不初始化，内存中是随机垃圾值；
    - 初始化后调用者拿到的是有意义的数据，避免逻辑错误（比如计算时用垃圾值）。
    */

    // 存储 10 个不同类型的指针（如 int*、char*、结构体指针），利用 void * 的通用性实现 “指针数组”：
    // void **ptr_arr = malloc(10 * sizeof(void*));
    // int a = 10;
    // char str[] = "test";
    // ptr_arr[0] = &a;    // 存储int*
    // ptr_arr[1] = str;   // 存储char*
    // // 调用时强转使用
    // int *p1 = (int*)ptr_arr[0];
    // char *p2 = (char*)ptr_arr[1];
    
    // 4. 返回堆内存地址，自动转为void*
    return arr; 
    /*
    为什么返回void*而非int*？
    // - void*是“通用指针”，可兼容任意类型指针（调用者可强转为int*///char*/结构体指针等）；
    // - 若函数后续需要扩展（比如返回char数组/结构体），无需修改返回值类型，只需调整内部逻辑，通用性更强；
    // - 注意：arr是int*，返回时自动隐式转换为void*，C语言允许这种转换（无需强制类型转换）。
    // */
}
