/*
 * repeat.c
 *
 * プログラミングの最初の壁を越えよう！ C言語編
 * 第5回 while はどこへ戻る？｜条件・処理・更新
 *
 * 1から3まで表示し、更新のあとに条件へ戻る流れを確認します。
 */
#include <stdio.h>

int main(void)
{
    int count = 1;
    while (count <= 3) {
        printf("%d\n", count);
        count = count + 1;
    }
    puts("繰り返し終了");
    return 0;
}
