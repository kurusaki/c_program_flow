/*
 * score.c
 *
 * プログラミングの最初の壁を越えよう！ C言語編
 * 第4回 条件が成り立つとどの行へ進む？｜if と else
 *
 * 点数に応じた分岐と、分岐のあとに共通の処理へ進む流れを確認します。
 */
#include <stdio.h>

int main(void)
{
    int score = 60;
    if (score >= 60) {
        puts("合格");
    } else {
        puts("不合格");
    }
    puts("判定終了");
    return 0;
}
