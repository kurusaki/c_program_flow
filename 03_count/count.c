/*
 * count.c
 *
 * プログラミングの最初の壁を越えよう！ C言語編
 * 第3回 count = count + 1 で何が起きる？
 *
 * 代入の前後にデバッグ文を置き、countの値の変化を確かめます。
 */
#include <stdio.h>

int main(void)
{
    int count = 0;
    printf("代入前 count = %d\n", count);
    count = count + 1;
    printf("代入後 count = %d\n", count);
    return 0;
}
