/*
 * repeat_for.c
 *
 * プログラミングの最初の壁を越えよう！ C言語編
 * 第6回 for の3つの式はいつ動く？｜初期化・条件・更新
 *
 * 第5回の repeat.c と同じ繰り返しを for で書き、3つの式が動く順番を確認します。
 */
#include <stdio.h>

int main(void)
{
    for (int count = 1; count <= 3; count = count + 1) {
        printf("%d\n", count);
    }
    puts("繰り返し終了");
    return 0;
}
