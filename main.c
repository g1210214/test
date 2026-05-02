#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h> 
#include <vadefs.h> // uintptr_t
#include <time.h>
#include "test.h"
#include "size.h"

// 一、宏定义区:集中管理常量(便于后续修改，比如调整数组大小)
#define ARRAY_SIZE 1000  // 数组长度(替换原ARRAY，命名更直观)

// 二、全局变量区:声明全局变量(注明用途，避免滥用全局变量)
float *g_pFloat = NULL;  // 定义一个空指针 全局浮点型指针(预留内存分配用途)全局指针变量，占用8字节内存
float g_floatArray[ARRAY_SIZE];  // 全局浮点型数组(长度由宏定义控制)在你的系统中，float占用4字节
// 1. 定义一个典型的结构体（模拟业务场景：学生信息）
// 基本类型对齐值：每个基本类型的对齐值 = 自身大小（如 char=1，int=4，float=4，double=8）；
// 结构体字段对齐：每个字段的起始地址必须是 “自身对齐值” 的整数倍；
// 结构体整体对齐：结构体总大小必须是 “最大字段对齐值” 的整数倍（不足则补 0）。
// 步骤 2：验证结构体整体对齐
// 字段总占用：20+4+4=28 字节；
// 结构体最大字段对齐值：max(1,4,4)=4；
// 整体对齐检查：28 是 4 的整数倍（28/4=7），无需额外补 0；
// → 最终结构体大小 = 28 字节。
typedef struct {
    char name[20];   // 字段1：字符数组，20字节，对齐值=1（char的对齐值）
    int age;         // 字段2：int，4字节，对齐值=4
    float score;     // 字段3：float，4字节，对齐值=4
} Student;  // 结构体总大小：20 + 4 + 4 = 28 字节，最大字段对齐值=4，总大小=28字节（对齐值=4）

// 步骤 3：整体对齐校验
// 字段 + 补位总长度：25（name） + 3（age 前补位） + 4（age） + 4（score） = 36 字节；
// 结构体最大对齐值：max(1,4,4)=4；
// 整体对齐检查：36 是 4 的整数倍（36÷4=9），无需额外补位；
// → 最终大小：36 字节（而非你注释中误写的 28 字节）。
typedef struct {
    char name[25];   // 字段1：字符数组，25字节，对齐值=1（char的对齐值）+3字节填充
    int age;         // 字段2：int，4字节，对齐值=4
    float score;     // 字段3：float，4字节，对齐值=4
} Student1;  // 结构体总大小：25 + 4 + 4 = 33 字节，最大字段对齐值=4，总大小=36字节（对齐值=4）

void print_student() {
     // 2. 初始化结构体数组（3个学生）
    Student stu_arr[] = {
        {"张三", 18, 92.5},
        {"李四", 19, 88.0},
        {"王五", 20, 95.8}
    };

    // 3. 核心参数：数组长度（自动计算，避免硬编码）
    // sizeof(stu_arr) = 数组总大小，sizeof(stu_arr[0]) = 单个结构体大小
    int arr_len = sizeof(stu_arr) / sizeof(stu_arr[0]); // 计算数组元素个数 3
    printf("==== 结构体数组基础信息 ====\n");
    printf("单个Student大小:%zu 字节\n", sizeof(Student)); // 单个Student大小：28 字节
    printf("数组总大小：%zu 字节\n", sizeof(stu_arr)); // 数组总大小：84 字节
    printf("数组元素个数：%d\n\n", arr_len); // 数组元素个数：3

    // ==================== 场景1：基础遍历（下标法） ====================
    // 最直观，适合新手，通过下标访问每个元素
    printf("==== 场景1:下标法遍历 ====\n");
    for (int i = 0; i < arr_len; i++) {
        printf("第%d个学生:\n", i+1);
        printf("  姓名：%s\n", stu_arr[i].name);
        printf("  年龄：%d\n", stu_arr[i].age);
        printf("  分数：%.1f\n", stu_arr[i].score);
        // 打印当前元素的地址（验证结构体数组的地址偏移）
        printf("  地址：%p\n", &stu_arr[i]);
    }
    printf("\n");

    // ==================== 场景2：指针法遍历（地址运算） ====================
    // 更高效（无下标计算），贴近底层，适合理解地址偏移
    printf("==== 场景2:指针法遍历 ====\n");
    // 指针指向数组首元素
    Student *p_stu = stu_arr;
    for (int i = 0; i < arr_len; i++) {
        printf("第%d个学生:\n", i+1);
        printf("  姓名：%s\n", p_stu->name);  // 指针访问结构体成员用->
        printf("  年龄：%d\n", p_stu->age);
        printf("  分数：%.1f\n", p_stu->score);
        // 打印指针地址 + uintptr_t十六进制显示（验证偏移）
        printf("  地址(%p)= 0x%jx\n", p_stu, (uintptr_t)p_stu);
        p_stu++;  // 指针+1：偏移整个结构体大小（sizeof(Student)）
    }
    printf("\n");

    // // ==================== 场景3：进阶遍历（带字节偏移验证） ====================
    // // 结合uintptr_t验证结构体数组的地址偏移规则
    // printf("==== 场景3：字节偏移验证遍历 ====\n");
    // uintptr_t arr_start = (uintptr_t)stu_arr;  // 数组首地址（数值）
    // for (int i = 0; i < arr_len; i++) {
    //     // 计算第i个元素的地址：首地址 + i * 单个结构体大小
    //     uintptr_t elem_addr = arr_start + i * sizeof(Student);
    //     // 转回结构体指针，访问成员
    //     Student *cur_stu = (Student*)elem_addr;
        
    //     printf("第%d个学生：\n", i+1);
    //     printf("  计算地址：0x%jx\n", elem_addr);
    //     printf("  实际地址：%p\n", &stu_arr[i]);  // 对比验证地址一致
    //     printf("  姓名：%s，年龄：%d，分数：%.1f\n", 
    //            cur_stu->name, cur_stu->age, cur_stu->score);
    // }

}
void print_array() {
    int data = 100;  // 定义一个整型变量并赋值为100 int类型通常占用4个字节(32位)范围:-2,147,483,648 到 2,147,483,647(有符号)或 0 到 4,294,967,295(无符号)这确实是 2^32 = 4,294,967,296 个不同的值
    // 假设 data = 100，其32位二进制表示为:00000000 00000000 00000000 01100100
    char array[3]; // 试图用一个表达式来初始化整个数组，这是不允许 创建一个包含3个字符的数组，用来存储从整数中提取的字节
    array[0] = (data >> 16) & 0xff;
    // data >> 16 - 将数据右移16位:原始: 00000000 00000000 00000000 01100100
    // 右移: 00000000 00000000 00000000 00000000 (前16位变为0，后16位被移出)
    // & 0xff - 将结果与0xff进行按位与操作，保留低8位:00000000 00000000 00000000 00000000
    array[1] = (data >> 8) & 0xff; // data >> 8 - 将数据右移8位:原始: 00000000 00000000 01100100 00000000
    array[2] = data & 0xff; // 直接与0xff按位与，提取最低8位:原始: 00000000 00000000 00000000 01100100 结果: 01100100 (十进制 100, 十六进制 64)

    printf("array[0] = %02X\n", array[0]);
    printf("array[1] = %02X\n", array[1]);
    printf("array[2] = %02X\n", array[2]);

    // 右移16位通常在以下几种情况下使用:
    // 1. 提取特定字节
    // 当你有一个32位整数，想要提取其中特定的字节时:
    // int data = 0x12345678; // 32位整数
    // // data的内存布局: 12 34 56 78 (4个字节)

    // int byte0 = (data >> 24) & 0xFF; // 提取最高字节: 0x12
    // int byte1 = (data >> 16) & 0xFF; // 提取第二字节: 0x34
    // int byte2 = (data >> 8)  & 0xFF; // 提取第三字节: 0x56
    // int byte3 = (data >> 0)  & 0xFF; // 提取最低字节: 0x78

    // 为什么右移16位？
    // 右移16位意味着:丢弃最低的16位(相当于除以2^16)将较高位的数据移动到较低位置，以便进一步处理
    
}

void print_sizeof() {

    printf("char类型占用的字节数: %zu\n", sizeof(char)); 
    printf("short类型占用的字节数: %zu\n", sizeof(short));// 通常占用2个字节(16位)范围:-32,768 到 32,767(有符号)或 0 到 65,535(无符号)这确实是 2^16 = 65,536 个不同的值
    printf("int类型占用的字节数: %zu\n", sizeof(int));
    printf("float类型占用的字节数: %zu\n", sizeof(float));
    printf("double类型占用的字节数: %zu\n", sizeof(double));
    printf("long类型占用的字节数: %zu\n", sizeof(long));
    printf("long long类型占用的字节数: %zu\n", sizeof(long long));
    printf("指针类型占用的字节数: %zu\n", sizeof(void*));
    printf("使用 %%d: %d\n", (int)sizeof(int));   // 需要显式转换
    
}

// 通用指针	generic pointer	特指void*（无类型指针）
void *function_generic_pointer(){
    // 是在堆内存中分配能存储 10 个 char 类型字符的连续空间，并用 char * 类型指针 arr 指向该空间的起始地址
    char *arr = malloc(sizeof(char) * 10); // malloc(...)：向操作系统申请连续的 10 字节堆内存，返回该内存块的起始地址（类型为void*，通用指针）；
    printf("&arr: %p\n", &arr); // 栈上的指针变量地址
    printf("arr: %p\n", arr); // 堆内存起始地址
    printf("&arr[0]: %p\n", &arr[0]); // 堆内存起始地址
    // malloc结束后堆内存的起始地址有了,但是却没有内存分配,calloc = malloc + 初始化(memset 0)
    printf("memset前:arr[0](数值)=%d, arr[0](字符)=%c\n", arr[0], arr[0]);// 未初始化，输出随机乱码（堆内存是垃圾值）memset前:arr[0](数值)=16, arr[0](字符)=
    // ASCII 码 0 对应的是不可见字符（空字符'\0'）
    memset(arr, 0, sizeof(char) * 10); // 将堆内存全部初始化为0 memset后:arr[0](数值)=0, arr[0](字符)=
    // 初始化arr为0
    // 打印memset后的arr[0]（数值是0，字符不可见）
    printf("memset后:arr[0](数值)=%d, arr[0](字符)=%c\n", arr[0], arr[0]);
   
    // 使用该指针访问堆内存，并赋值
    arr[0] = 'a'; // 使用该指针访问堆内存，并赋值
    arr[1] = 'b';
    arr[2] = 'c';
    arr[3] = 'd';
    arr[4] = 'e';
    arr[5] = 'f';
    return arr; // 返回堆内存的起始地址（类型为void*，通用指针）
}

void array_test() {
    // 地址的本质是uintptr_t（无符号整数，64 位系统占 8 字节，32 位占 4 字节）；
    // %d 是有符号整数，%p 是无符号整数，%d 和 %p 的类型不同，所以打印地址会出问题。
    // void* 是为了匹配 %p 的类型要求，%p 地址显示是默认16进制哦，如果你按十进制算偏移量要转为16进制 
    int arr[5] = {1,2,3,4,5};
    uintptr_t arr_addr = (uintptr_t)arr; // arr（数组名 一级指针 int*）在表达式中会退化为指向第一个元素的指针，因此arr_addr存储arr[0]的地址
    // uintptr_t arr_addr = (uintptr_t)&arr;  // &arr(二级指针int (*)[5]) → 数组整体的地址 地址转为uintptr_t类型 
    // ==== 转uintptr_t（数值运算）====
    // uintptr_t arr_addr1 = (uintptr_t)arr;   // 数值=0x61FD00
    // uintptr_t arr_addr2 = (uintptr_t)&arr;  // 数值=0x61FD00
    // 相同点：arr_addr1 和 arr_addr2 的数值完全相等（都是 0x61FD00），因为原始地址数值相同；
    // 不同点：转 uintptr_t 只是 “记录地址数值”，但二者的 “原始类型差异” 已被抹除 —— 后续对 arr_addr1/arr_addr2 做 +1，都是 “数值 + 1 字节”（而非指针类型的偏移）。
    // → 关键：二者的地址数值完全相同，仅 “类型赋予的偏移规则不同”；当转为 uintptr_t（纯数值）后，类型规则消失，只剩数值 —— 因此 (uintptr_t)&arr 和 (uintptr_t)arr 的值完全一样，+1 后结果也必然一样。
    // 核心差异：
    // 数值运算（uintptr_t）：只关心 “地址的数字值”，&arr 和 arr 数值相同，+1 后结果也相同（都是数字 + 1）；
    // 指针运算（原类型）：关心 “类型赋予的偏移规则”，&arr + 1 偏移 20 字节，arr + 1 偏移 4 字节，结果完全不同。

    // 打印1：&arr → 数组整体的地址
    printf("&arr(数组整体地址)=%p\n", &arr);  // &arr(二级指针int (*)[5]) → 数组整体的地址 arr的地址=000000000061FD00
    // 打印2：arr → 数组首元素arr[0]的地址
    printf("arr(数组首元素地址)=%p\n", arr);  // &arr[0] → 数组首元素arr[0]的地址
    // 验证类型差异（通过指针+1的偏移量）
    printf("&arr + 1 = %p\n", &arr + 1);    // &arr + 1 偏移的总字节数是 5 * sizeof(int) = 5*4 = 20 字节（十进制），但地址是十六进制显示的，必须先做进制转换 &arr + 1 = 000000000061FD14
    printf("arr + 1 = %p\n", arr + 1);      // 偏移4字节（int 元素大小）arr + 1 = 000000000061FD04
    
    // %ju	uintptr_t（无符号地址）	十进制显示地址，兼容 32/64 位	⚠️ 仅需十进制时用
    // 只需将格式化符从十进制的 %ju 替换为十六进制专用的 %jx（小写）/%jX（大写）即可 —— 这是 C99 标准为 uintptr_t 设计的专属格式化符，兼容 32/64 位系统，是最安全的选择。
    printf("(uintptr_t)arr(十六进制)=%jx\n", (uintptr_t)arr); // (uintptr_t)arr(十六进制)=61fd00
    printf("arr_addr + 1(十六进制)=%jx\n", arr_addr + 1);// arr_addr + 1(十六进制)=61fd01
    printf("(uintptr_t)arr + 1(十六进制)=%jx\n", (uintptr_t)arr + 1); // (uintptr_t)arr + 1(十六进制)=61fd01

    // 三、为什么要转 uintptr_t 做算术运算？
    // uintptr_t 的核心价值是：摆脱指针类型的偏移规则，实现 “字节级精准控制”。比如你想让地址 “只偏移 1 字节”（而非按 int / 数组大小偏移），只有通过 uintptr_t 才能实现 —— 原指针类型的运算做不到：
    // 场景 1：字节级精准地址偏移（指针做不到）
    // 指针 arr 的 +1 是 “按 int 类型偏移 4 字节”，但 uintptr_t 的 +1 是 “地址数值 + 1 字节”，可精细访问内存的单个字节：
    int arr_byte[5] = {0x12345678, 2,3,4,5}; // arr[0] = 0x12 34 56 78（4字节）
    // 大端序（网络协议 / 文件存储）：高字节→低地址，低字节→高地址（人类阅读习惯）；小端序（x86 架构）：低字节→低地址，高字节→高地址（计算机存储习惯）
    uintptr_t byte = (uintptr_t)arr_byte; // 地址转为uintptr_t类型,byte是一级地址（也就是arr_byte的首地址）
    printf("arr_byte地址=%p\n", arr_byte); 
    printf("byte地址=%jx\n", byte); // 输出数组首元素地址
    // 访问arr[0]的第一个字节（0x12）—— 指针无法直接做到
    // 1：小端序导致字节读取顺序相反（核心）
    // 你的代码中定义int arr_byte[5] = {0x12345678, ...}，但读取到的字节是0x78/0x56而非0x12/0x34—— 这是 x86 架构的小端序存储规则导致的：
    // 小端序规则：
    // 多字节数据的 “低字节” 存在内存的 “低地址”，“高字节” 存在内存的 “高地址”。以0x12345678（4 字节 int）为例，内存存储顺序（从低地址到高地址）：
    // 内存地址（相对）	存储的字节	对应数值
    // arr_byte[0] + 0	0x78	低字节
    // arr_byte[0] + 1	0x56	次低字节
    // arr_byte[0] + 2	0x34	次高字节
    // arr_byte[0] + 3	0x12	高字节
    char* byte_ptr = (char*)(byte); // 强转为char指针，指向arr[0]的第一个字节
    // 访问arr[0]的第一个字节（0x78）—— 指针无法直接做到
    printf("arr[0]第一个字节值 = 0x%02x\n", *byte_ptr); // 0x78
    // 访问arr[0]的第二个字节（0x56）
    byte_ptr = (char*)(byte + 1);
    printf("arr[0]第二个字节值 = 0x%02x\n", *byte_ptr); // 0x56

    int *ptr = arr; // 数组名arr在表达式中会退化为指向第一个元素的指针，因此ptr指向arr[0]
    int *ptr2 = arr + 1; // 指向arr[1]
    printf("&arr[0]的地址=%p\n", &arr[0]); //arr的地址=000000000061FD00 输出数组首元素地址
    printf("sizeof(arr)=%zu\n", sizeof(arr)); // 输出20(5个int，每个int占4字节)
    printf("&ptr=%p\n",ptr); // ptr=000000000061FD00 输出数组首元素地址
    printf("ptr2=%p\n",ptr2); // ptr2=000000000061FD04 输出数组第二个元素地址

    printf("arr[0]=%d\n", arr[0]); // 输出1
}
enum Color { RED, GREEN, BLUE }; // RED=0, GREEN=1, BLUE=2 枚举本质上就是整数常量的集合：
// gcc -fexec-charset=gbk  main.c  test.c size.c -o main.exe
int main(int argc, char *argv[])
{
    char *file_name = NULL; // 1. 分配堆内存：长度=字符串长度+1（存'\0'）
    char *type = NULL;

    // 将字符串参数转换为整数
    int value = atoi(argv[1]);
    type = argv[2]; // 2. 拷贝字符串到堆内存
    file_name = argv[3];
    if (argc< 4) {
        printf("Usage: %s <value> <type> <file_name>\n", argv[0]);
        return 1; // 错误退出
    }
    // 多分支选择结构：相比于一连串的 if-else if 语句，switch-case 在处理多个固定值判断时，代码结构更清晰，执行效率也更高。
    // 语言	switch表达式能否是字符串？	备注
    // C 语言	❌ 绝对不行	只能是整型、字符型、枚举。
    // C++	❌ 不行	同 C 语言，只能是整型家族。
    // 字符串	char[] 或 char*。	必须用 if-else 配合 strcmp()。
    switch (value) // expression 表达式，可以是任何整数类型（int、char 等）
    {
    case 1: // 常量1
        /* code */
        if(strcmp(type, "sizeof") == 0) // 1. 函数strcmp()比较字符串，返回0表示相等
        {
            print_sizeof();
        }
        break;
    case 2: // 常量1
        /* code */
        if(strcmp(type, "array_test") == 0) // 1. 函数strcmp()比较字符串，返回0表示相等
        {
            array_test();
        }    
        break; // 这是新手最容易犯错的地方。如果在 case 的代码块末尾没有写 break 语句，程序会执行完当前 case 后，继续执行下一个 case 的代码，直到遇到 break 或整个 switch 结束。这种现象被称为“Fall-through”（穿透）
    
    default:
        break;
    }
    // &argv[1](返回的是指针的地址 const char** 类型) argv[1] (返回的是指针的值 const char* 类型
    // 变量	类型	存储的内容	最终指向的目标
    // argv[1]	char*	命令行第二个参数的字符串首地址	字符串（如"test"）
    // p	char*	拷贝argv[1]的值（字符串首地址）	字符串（如"test"）
    // pp	char**	存储&argv[1]（argv[1]的地址）	argv[1]（char*）的地址
    // 一级指针p = 直接拿到 “快递包裹（字符串）”；
    // 二级指针pp = 拿到 “存放快递包裹地址的纸条” → 必须打开纸条（*pp），才能拿到包裹地址，最终找到包裹。
    char *p = NULL;
    char **pp = NULL;
    p = argv[1];
    pp = &argv[1]; //  pp:0000000000B8C768 *pp:hello

    char *pd = NULL;
    // 1. 分配堆内存：长度=字符串长度+1（存'\0'）
    pd = malloc(strlen(argv[1]) + 1); 
    if (pd == NULL) { // 必须检查分配结果
        perror("malloc failed");
        return 1;
    }
    // 2. 拷贝字符串到堆内存
    strcpy(pd, argv[1]);

    // 验证：pd是栈上变量，但指向堆地址
    printf("pd的地址(栈)%pd\n", &pd);       // &pd指针变量-栈地址（如000000000061FE18d）
    printf("pd指向的地址(堆):%pd\n", pd);   // 堆地址（如0000000000B2C7E0d）
    printf("pd指向的字符串:%s\n", pd);       // hello
    // sizeof的返回值类型是size_t（无符号整型，64 位系统通常是unsigned long，32 位是unsigned int）；%d是用来打印int（有符号整型）的格式化符
    // ✅ 正确写法：用%zu（C99 标准）打印size_t类型：
    // 表达式	     含义	                      64 位系统值	32 位系统值
    // sizeof(*pd)	char 类型的大小	               1	        1
    // sizeof(&pd)	char** 类型的大小（二级指针）	8	         4
    printf("char 类型的大小:sizeof(*pd):%zu\n", sizeof(*pd));   // sizeof(*pd)输出1（char大小）char 类型的大小	 
    printf("char *类型的大学(一级指针):sizeof(pd):%zu\n", sizeof(pd));    // sizeof(pd)输出8（指针大小）char *类型d址量积是8字节
    printf("char** 类型的大小(二级指针):sizeof(&pd):%zu\n", sizeof(&pd));   // sizeof(&pd)输出8（指针大小）char** 类型的大小（二级指针）

    // 堆内存可修改（区别于只读段）
    pd[0] = 'H';
    printf("修改后：%s\n", pd);              // Hello

    free(pd); // 必须释放堆内存
    pd = NULL;

    printf("argv[0] = %s,argv[1]:%s,p:%s,pp:%s,pp:%p\n", argv[0], argv[1], p, *pp,pp);// argv[0] = D:\c c++学习\main.exe,argv[1]:hello
    // 取指针变量 buff 自身的地址(栈上的地址，指向 buff 这个指针)
    const char *buff = argv[1]; // &buff(返回的是指针的地址 const char** 类型) buff(返回的是指针的值 const char* 类型)

    // 1. 调用通用指针函数，获取void*
    // 数组名是地址常量，无法被赋值 数组名的本质：buff1是char[128]类型的地址常量（代表数组首元素的地址，&buff1[0]），常量的特点是 “值不可修改”—— 你无法给一个常量赋值，就像不能写5 = 10一样。
    // 编译器报错：error: assignment to expression with array type（无法给数组类型的表达式赋值）
    // 对比：指针变量 vs 数组名（关键区别）
    // 变量类型	是否可赋值	示例
    // char* 指针变量	是	char* p = (char*)func();
    // char [] 数组名	否	char arr[128]; arr = p; ❌
    // 用法注意：
    // a.赋值时，必须强转类型（否则编译器报错）强转类型必须与外部地址存储的类型匹配：如果外部是int*，则强转类型必须为int*类型
    // b.char* buff1 = (char*)function_generic_pointer();只是让指针指向外部地址。访问只读外部地址（地址有效，但无写入权限）buff1[0] = 'H';试图修改只读地址，崩溃！
    // c.让外部地址指向堆内存 / 静态内存（生命周期不受函数影响）：static char str[] = "hello"; 静态内存，程序全程有效 或堆内存：char* str = malloc(6); strcpy(str, "hello");外部地址是 “栈内存”（函数结束后失效）
    // d.打印时，必须确保外部地址存储的内容是合法的字符串（以'\0'结尾），否则printf("%s")会越界访问崩溃
    // e.若要修改，先把外部地址的内容拷贝到可写内存（栈 / 堆） 再操作：char* str = malloc(6); strcpy(str, "hello"); str[0] = 'H'; 也可以拷贝到可写的数组里面 char buff1[128] = {0}; strncpy(buff1, external_ptr, sizeof(buff1)-1); 拷贝到可写数组 buff1[0] = 'H';
    // 外部地址存储的是int（4 字节），但强转为char*后，%s会按 “以\0结尾的字符序列” 解析，而12345的二进制不是字符数据，自然打印乱码。
    char buff1_array[128] = {0}; // 数组初始化全0
    void* buff1 = (char*)function_generic_pointer();
    if (buff1 == NULL) { // 检查地址有效性
        printf("地址无效！\n");
        return 1;
    }
    strncpy(buff1_array, (char*)buff1, sizeof(buff1_array)-1); // 赋值时，必须强转类型（否则编译器报错）强转类型必须与外部地址存储的类型匹配 留1字节存'\0'
    printf("buff1: %p\n", buff1); // 打印地址，是否和外部地址置的内存一致
    printf("%s\n", (char*)buff1); // 成功拿到：hello
    printf("buff1_array: %s\n", buff1_array); // 成功拿到：hello
    printf("buff1_array: %c\n", buff1_array[0]); // 成功拿到：h

    free(buff1); // 释放堆内存
    // void* ptr = function_generic_pointer();
    // // 2. 强转为char*，拷贝字符串到数组（避免越界）
    // strncpy(buff, (char*)ptr, sizeof(buff)-1); // 留1字节存'\0'
    
    array_test(); // 数组测试

    int a = 0;
    float b = 0.0f;
    char c = 'a';
    char *d = "hello world";
    printf("%s\n", get_time_print_format()); // 获取当前时间并格式化输出
    counter();
    counter();  // 测试计数器
    prt();
    
    printf("a=%d, &a=%p, b=%f, c=%c, d=%s\n", a, (void*)&a, b, c, d);
    // 这两者打印出相同的地址?
    printf("g_floatArray address: %p\n", (void*)g_floatArray);
    printf("&g_floatArray[0] address: %p\n", (void*)&g_floatArray[0]);
    // 但它们在一些上下文中表现略有不?
    // 例如 sizeof 运算符中
    printf("sizeof(g_floatArray):     %zu\n", sizeof(g_floatArray));      // 输出 4000 (1000个float) 数组本身，未退�? sizeof(g_floatArray)返回整个数组占用的字节数 sizeof(g_floatArray)返回整个数组占用的字节数
    printf("sizeof(&g_floatArray[0]): %zu\n", sizeof(&g_floatArray[0]));  // 输出 8 (指针大小) &g_floatArray[0]  这是对数组第一个元素取地址 g_floatArray[0]访问数组第一个元素，类型是float &g_floatArray[0]获取该元素的地址，类型是float*(指向float的指针)�?64位系统上，指针通常占用8字节，所以在你的机器上输出是8�?
    printf("g_pFloat = %p\n", g_pFloat);

    // // 1. 指针变量的地址(指针变量自己在内存中的位?)
    // printf("g_pFloat变量的地址: %p\n", (void*)&g_pFloat);
    
    // // 2. 指针变量的值(指针变量存储的)地址)
    // printf("g_pFloat的值: %p\n", (void*)g_pFloat);
    
    print_array();
    print_sizeof();
    // 3. 指针指向的内存?(它指向的内存中的数据)
    // printf("*g_pFloat = %f\n", *g_pFloat);  // 这会崩溃，因为指针是NULL
    
    // // 给指针分配内存后再查看
    // float value = 3.14f;
    // g_pFloat = &value;  // 让指针指向value
    
    // printf("\n分配内存后:\n");
    // printf("g_pFloat变量的地址: %p\n", (void*)&g_pFloat);
    // printf("g_pFloat的值(指向的地址): %p\n", (void*)g_pFloat);
    // printf("g_pFloat指向的内存: %f\n", *g_pFloat);
    
    // // 1. 声明指针变量 - 只是创建了指针本身，没有为目标数据分配内存
    // int *ptr;
    // printf("ptr指针变量的地址: %p\n", (void*)&ptr);
    // printf("ptr的值(未初始化): %p\n", (void*)ptr);  // 垃圾值
    
    // // 2. NULL指针 - 指针存在，但明确表示不指向任何有效内存
    // int *null_ptr = NULL;
    // printf("\nnull_ptr指针变量的地址: %p\n", (void*)&null_ptr);
    // printf("null_ptr的值: %p\n", (void*)null_ptr);  // NULL
    
    // // 3. 栈分配 - 指向栈上的变量
    // value = 42;
    // int *stack_ptr = &value;
    // printf("\nstack_ptr指针变量的地址: %p\n", (void*)&stack_ptr);
    // printf("stack_ptr的值: %p\n", (void*)stack_ptr);
    // printf("stack_ptr指向的内存: %d\n", *stack_ptr);
    
    // // 4. 堆分配 - 使用malloc为指针指向的数据分配内存
    // int *heap_ptr = malloc(sizeof(int));  // 分配4字节内存
    // if (heap_ptr != NULL) {
    //     *heap_ptr = 100;  // 给分配的内存赋值
    //     printf("\nheap_ptr指针变量的地址: %p\n", (void*)&heap_ptr);
    //     printf("heap_ptr的值(指向的堆内存): %p\n", (void*)heap_ptr);
    //     printf("heap_ptr指向的内存: %d\n", *heap_ptr);
    //     free(heap_ptr);  // 释放内存
    // }
    
    // // 验证它们指向的是同一块内存
    // g_floatArray[0] = 3.14f;
    // printf("通过g_floatArray[0]赋值后:\n");
    // printf("g_floatArray[0] = %f\n", g_floatArray[0]);
    // printf("*(&g_floatArray[0]) = %f\n", *(&g_floatArray[0]));
    // printf("Hello World!\n");
    return 0;
}


// g_floatArray是一个float*类型的指针
// &g_floatArray[0]也是一个float*类型的指针
// %p期望接收的是void*类型的指针
// 所以我们使用(void*)进行显式转换，告诉编译器我们将指针视为通用指针类型

// C语言中数组名和指针的关系
// 数组名是一个指针，数组名本身是一个地址，数组名可以作为指针使用
// g_floatArray - 这是数组名，在大多数表达式中，它会自动转换为指向数组第一个元素的指针，即float*类型�?
// &g_floatArray[0] - 这里g_floatArray[0]是数组的第一个元素(类型是float)，&操作符获取它的地址，因此结果也是float*类型
// 虽然它们最终都指向同一个地址，但在C语言的类型系统中，它们有着细微的区别:
// 表达式	类型	sizeof结果	说明
// g_floatArray	float [1000]	4000	数组本身，未退化
// &g_floatArray[0]	float*	8	指向第一个元素的指针

// g_floatArray 作为数组名，其值就是数组在内存中的起始地址
// &g_floatArray[0] 是对数组第一个元素取地址，也是数组的起始地址
// 所以它们指向完全相同的内存位置

// 三种指针状态总结:
// 状态	指针变量存在	指向有效内存	安全解引用
// NULL指针	是	否	否
// 野指针	是	否(随机)	否
// 有效指针	是	是	是