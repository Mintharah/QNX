#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    printf("--- echo $0 ---\n");
    system("echo $0");

    printf("--- df ---\n");
    system("df");

    printf("--- pidin ---\n");
    system("pidin");

    printf("--- pidin info ---\n");
    system("pidin info");

    return 0;
}
