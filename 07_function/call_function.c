/*
 * call_function.c
 *
 * プログラミングの最初の壁を越えよう！ C言語編
 * 第7回 関数を呼ぶとどこへ進む？｜引数と呼び出し元
 *
 * main から show_number を呼び、関数の中へ進んでから呼び出し元へ戻る順番を確認します。
 */
#include <stdio.h>

void show_number(int number)
{
    printf("関数の中 number = %d\n", number);
}

int main(void)
{
    int count = 3;
    printf("呼び出し前 count = %d\n", count);
    show_number(count);
    printf("呼び出し後 count = %d\n", count);
    return 0;
}
