#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stddef.h>  // 包含offsetof宏

char g_globalChar = 'G'; // 全局变量，存储在数据段(data segment)中，程序运行期间一直存在，占用1字节内存空间
char *g_globalString = NULL;
float g_floatArray[1000]; // 全局浮点型数组，存储在数据段中，占用4000字节内存空间(假设float占4字节)
float *g_pFloat2 = NULL;

typedef struct {
    float x, y, z;   // 3个float，通常12字节
    char name[50];   // 50个char，50字节
} Point3D;

static int file_local_var = 0;  // 文件作用域的静态变量，只在声明它的文件内可见，其他文件无法访问这个变量，即使使用 extern 也不行

const char *get_time_print_format() {
    // char buffer[100]; // assuming the format is less than 100 characters,局部变量
    static char buffer[100]; // 使用静态变量而不是局部变量，因为静态变量在函数调用之间保持其值
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    printf("time_t: %ld\n", tm->tm_sec); // 打印秒数以验证时间获取正确
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm);
    return buffer;
}

void counter() {
    static int count = 0;  // 只初始化一次
    count++;               // 可以修改！
    printf("Count: %d\n", count);
} //函数调用结束后不会销毁，而是保留在内存中，直到程序结束

void prt(){
    // 方案A:直接分配固定大小(推荐)
    // static char g_global_String[100] = "Hello, World!";
    // 不需要malloc，栈上已分配，生命周期为整个程序
    // 如果没有分配内存，则g_globalString为NULL g_pFloat = 0000000000000000
    // 分配小内存就合理:
    g_globalString = malloc(100); // 分配内存,分配100字节 ≈ 0.1KB 存储普通字符串足够(99字符+'\0')内存占用小，对系统压力小

    // 1. 总是检查malloc返回值
    if (g_globalString == NULL) {
        fprintf(stderr, "内存分配失败\n");
        return;
    }
    // 2. 立即初始化
    memset(g_globalString, 0, 100);  // 清零
    
    // g_globalString: 0000000000B4D7F0(分配的内存地址)
    g_pFloat2 = malloc(sizeof(float)); // 分配内存
    printf("g_globalString: %p\n", (void*)g_globalString);

    // 3. 记得释放(如果不再需要)
    free(g_globalString);
    g_globalString = NULL; // 避免悬空指针
    // printf("g_globalString: %p\n", (void*)g_globalString);

    // 1. 基础分配方式相同
    // char指针分配
    // char* char_ptr = malloc(100 * sizeof(char));  // 100个字符
    // // 简写(因为sizeof(char)总是1)
    // char* char_ptr = malloc(100);  // 100字节

    // // float指针分配
    // float* float_ptr = malloc(100 * sizeof(float));  // 100个float
    // // 不能简写！因为sizeof(float)通常为4
    // // 关键点:malloc只关心字节数，不关心类型。它返回void*，可以赋给任何指针类型。
    // int* int_ptr = malloc(100 * sizeof(int));

    // 什么时候应该分配大内存？
    // 方法A:精确分配(最节省)
    // 如果你要存储特定内容:
    // const char* default_content = "Hello, World!";
    // size_t default_len = strlen(default_content);
    // g_globalString = malloc(default_len + 1);
    // // 方法B:分配缓冲区(更灵活)
    // g_globalString = malloc(256);  // 256是常见选择
    // // 方法C:如果真的需要大缓冲区
    // g_globalString = malloc(1024 * 1024);  // 明确标注1MB
    // // ⚠️ 永远不要盲目分配大内存:
    // // g_globalString = malloc(1000000);  // ❌ 除非你知道为什么需要
    // 对齐原则:考虑内存对齐(如分配64、128、256等2的幂次)
    // 建议:对于字符串处理，128-1024字节通常足够。除非处理大型数据，否则不要轻易分配MB级别的内存。

}

void compare_allocation() {
    // 分配相同字节数
    char* chars = malloc(100);      // 100字节
    float* floats = malloc(100);    // 也是100字节

    // // ❌ 错误:简单相加
    // Point3D* p1 = malloc(12 + 50);  // 假设62字节
    // // 可能不对！因为内存对齐
    // ✅ 正确:使用sizeof
    Point3D* p2 = malloc(sizeof(Point3D));  // 自动计算正确大小
    // ✅ 更安全:使用指针本身
    Point3D* p3 = malloc(sizeof(*p3));  // 即使p3未定义也安全

// 注意:不要这样写！
// Point3D* bad = malloc(10);  // ❌ 10字节，不够一个Point3D
    
    // 但能存储的元素数量不同！
    int char_count = 100 / sizeof(char);      // 100个char
    int float_count = 100 / sizeof(float);    // 25个float(假设float=4字节)
    
    printf("100字节可存储:\n");
    printf("  - %d 个char\n", char_count);
    printf("  - %d 个float\n", float_count);
    
    free(chars);
    free(floats);

    // 错误对比
    // float* wrong = malloc(100);      // ❌ 只分配100字节，不是100个float！
    // float* correct = malloc(100 * sizeof(float));  // ✅ 正确
}

// 2. 为什么不能简单相加？
