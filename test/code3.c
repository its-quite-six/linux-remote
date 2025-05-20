#include <stdio.h>
#include <unistd.h>  // 用于 sleep() 函数

int main() {
    int seconds;
    
    printf("简易倒计时器\n");
    printf("请输入倒计时秒数: ");
    scanf("%d", &seconds);
    
    printf("倒计时开始！\n");
    
    while (seconds > 0) {
        printf("%d 秒\n", seconds);
        sleep(1);  // 等待1秒
        seconds--;
    }
    
    printf("时间到！\n");
    
    return 0;
}
