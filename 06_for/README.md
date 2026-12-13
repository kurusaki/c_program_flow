# 第6回 `for` の3つの式はいつ動く？｜初期化・条件・更新

`repeat_for.c` で、`for` の丸括弧に並んだ初期化・条件・更新が動く順番を追います。3つの式がそれぞれ何回動くかを予想し、手元で確かめてみましょう。

[第6回の動画を見る](https://youtu.be/9DZTdLawk38)

## サンプルコードと実行方法

[repeat_for.c](repeat_for.c) を保存したフォルダで、次のコマンドを順に実行します。`% ` はターミナルのプロンプトです。

```text
% clang repeat_for.c -o repeat_for
% ./repeat_for
```

<details>
<summary>実行結果をみる</summary>

```text
1
2
3
繰り返し終了
```

</details>

## `while` と `for` を見比べる

第5回の [repeat.c](../05_while/repeat.c) と同じ繰り返しです。3か所に分かれていた初期化・条件・更新が、`for` では1行に並びます。

```c
    int count = 1;
    while (count <= 3) {
        printf("%d\n", count);
        count = count + 1;
    }
```

```c
    for (int count = 1; count <= 3; count = count + 1) {
        printf("%d\n", count);
    }
```

丸括弧の中は、`for (初期化; 条件; 更新)` の順にセミコロンで区切ります。C言語の文法では `int count = 1` は変数の宣言にあたりますが、ここでは3か所をまとめて「3つの式」と呼びます。このように丸括弧の中で用意した `count` は、この `for` の中だけで使えます。

## 3つの式は、いつ動く？

```mermaid
flowchart TD
    A["count に 1 を入れる（初期化）"] --> B{"count は 3 以下？（条件）"}
    B -->|成り立つ| C["count を表示（処理）"]
    C --> D["count に 1 を足す（更新）"]
    D -->|条件へ戻る| B
    B -->|成り立たない| E["繰り返し終了を表示"]
    E --> F["終了"]
```

1. 初期化の `int count = 1` が、最初に1回だけ動きます。
2. 条件の `count <= 3` を確かめます。
3. 条件が成り立てば、波括弧の中の `printf("%d\n", count);` を実行します。
4. 波括弧の中が終わってから、更新の `count = count + 1` が動き、条件へ戻ります。
5. 条件が成り立たなくなったら、波括弧の先の `puts("繰り返し終了");` へ進みます。

初期化は1回、条件は4回、更新は3回動きます。条件の4回目は `count` が4なので成り立たず、繰り返しを抜けます。

## 更新を2ずつに変える

`count = count + 1` を `count = count + 2` に変えると、何が表示されるでしょうか。予想してから、保存し、コンパイルし直して実行します。

<details>
<summary>予想と結果を照らし合わせる</summary>

```text
1
3
繰り返し終了
```

`count` は 1、3、5 と変わります。5は3以下ではないため、5は表示されずに繰り返しを抜けます。

</details>

確認が済んだら、更新を `count = count + 1` に戻します。

`int count = 1` を `int count = 4` に変えた場合は、最初の確認で条件が成り立ちません。`while` と同じように波括弧の中は一度も実行されず、更新も動きません。試したあとは、1に戻します。

## 更新の直前の値を見る

波括弧の中の最後にデバッグ文を追加し、更新が動く前の `count` を表示します。

```c
    for (int count = 1; count <= 3; count = count + 1) {
        printf("%d\n", count);
        printf("更新前 count = %d\n", count);
    }
```

<details>
<summary>実行結果をみる</summary>

```text
1
更新前 count = 1
2
更新前 count = 2
3
更新前 count = 3
繰り返し終了
```

波括弧の最後でも、`count` はまだ増えていません。そのあとに更新が動き、次の表示で1増えた値になります。

</details>

確認が済んだら、デバッグ文を外してもう一度実行します。

## 更新を `count++` と書く

`count++` は、`count` の値を1増やす短い書き方です。値を1増やすことをインクリメントと呼びます。

```c
    for (int count = 1; count <= 3; count++) {
        printf("%d\n", count);
    }
```

保存し、コンパイルし直して実行すると、`count = count + 1` と書いたときと同じ結果になります。更新が動くタイミングと回数も同じです。

## 練習

3、2、1の順に表示するように、`for` の3つの式を変更しましょう。更新が何回動くかも予想してから、保存し、コンパイルし直して実行します。

<details>
<summary>答えをみる</summary>

```c
    for (int count = 3; count >= 1; count = count - 1) {
        printf("%d\n", count);
    }
```

```text
3
2
1
繰り返し終了
```

更新は3回、条件の確認は4回です。最後は `count` が0になり、条件が成り立たなくなります。値を1減らす更新は、`count--` と短く書くこともできます。

</details>

[第5回の教材](../05_while/README.md) · [シリーズ一覧へ戻る](../README.md)
