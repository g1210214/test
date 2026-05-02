@echo off
echo 编译中...

gcc -finput-charset=UTF-8 -fexec-charset=GBK -g -Wall -Wextra ^
main.c test.c size.c ^
-o main.exe

if %errorlevel% equ 0 (
    echo 编译成功！
    echo 运行程序...
    main.exe %1 %2 %3
) else (
    echo 编译失败！
    pause
)