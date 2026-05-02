#ifndef __SIZE_H__ // C语言中的头文件保护符(header guard)
#define __SIZE_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

void show_structure_layout();
#endif // __SIZE_H__ 结束头文件保护符的条件编译 如果已经定义了，预处理器会跳过这段代码直到#endif