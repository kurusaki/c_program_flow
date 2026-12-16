# 第7回 関数を呼ぶとどこへ進む？｜引数と呼び出し元

`call_function.c` で、`main` から関数を呼んだときに、どこへ進み、どこへ戻るのかを追います。3行の表示がどの順番で出るかを予想し、手元で確かめてみましょう。

[第7回の動画を見る](https://youtu.be/SeftZ1oYeT0)

## サンプルコードと実行方法

[call_function.c](call_function.c) を保存したフォルダで、次のコマンドを順に実行します。`% ` はターミナルのプロンプトです。

```text
% clang call_function.c -o call_function
% ./call_function
```

<details>
<summary>実行結果をみる</summary>

```text
呼び出し前 count = 3
関数の中 number = 3
呼び出し後 count = 3
```

</details>

## 関数の定義と呼び出し

関数は、ひとまとまりの処理に名前を付けたものです。`call_function.c` の上の4行が、関数 `show_number` の定義です。

```c
void show_number(int number)
{
    printf("関数の中 number = %d\n", number);
}
```

- `show_number` は関数の名前です。
- 丸括弧の中の `int number` は引数です。関数を呼ぶときに渡された値を受け取る変数です。
- 先頭の `void` は、この関数が呼び出し元へ値を返さないことを表します。値を返す関数は第8回で扱います。

`main` の中の `show_number(count);` が、関数の呼び出しです。丸括弧の中に書いた `count` の値が、引数の `number` に渡されます。

## 関数を呼ぶと、どこへ進む？

関数は `main` より上に書いてありますが、プログラムは `main` から動き始めます。関数は、書いてあるだけでは動かず、呼ばれたときに中の処理へ進みます。

```mermaid
flowchart TD
    subgraph M["main"]
        A["開始"] --> B["count に 3 を入れる"]
        B --> C["呼び出し前を表示"]
        C --> D["show_number を呼ぶ"]
        E["呼び出し後を表示"] --> F["終了"]
    end
    subgraph S["show_number"]
        G["関数の開始（number に値が入る）"] --> H["関数の中を表示"]
        H --> I["呼び出し元へ戻る"]
    end
    D -->|count の値を渡す| G
    I -->|呼んだ行の次へ| E
```

1. `int count = 3;` で、`count` に3を入れます。
2. `printf` で「呼び出し前 count = 3」を表示します。
3. `show_number(count);` で関数を呼びます。`count` の値の3が、引数の `number` に入ります。
4. 関数の中の `printf` で「関数の中 number = 3」を表示します。
5. 関数の最後の `}` まで進むと、呼び出し元へ戻ります。戻る先は、関数を呼んだ行の次の行です。
6. `printf` で「呼び出し後 count = 3」を表示し、`return 0;` で終わります。

`number` は、関数を呼んでいる間だけ使える変数です。関数が終わると使えなくなります。

## 渡す値を `count + 2` に変える

`show_number(count);` を `show_number(count + 2);` に変えると、何が表示されるでしょうか。予想してから、保存し、コンパイルし直して実行します。

<details>
<summary>予想と結果を照らし合わせる</summary>

```text
呼び出し前 count = 3
関数の中 number = 5
呼び出し後 count = 3
```

`count + 2` を計算した5が、`number` に渡されます。関数から戻ったあとも、`count` は3のままです。関数に渡したのは計算した値で、`count` そのものは変わっていません。

</details>

確認が済んだら、`show_number(count + 2);` を `show_number(count);` に戻します。

## 同じ関数を2回呼ぶ

`main` の `show_number(count);` のあとに2行を加え、同じ関数をもう一度呼びます。

```c
int main(void)
{
    int count = 3;
    printf("呼び出し前 count = %d\n", count);
    show_number(count);
    count = count + 1;
    show_number(count);
    printf("呼び出し後 count = %d\n", count);
    return 0;
}
```

1回目と2回目の呼び出しは、それぞれどこへ戻るでしょうか。表示される数も予想してから、保存し、コンパイルし直して実行します。

<details>
<summary>実行結果をみる</summary>

```text
呼び出し前 count = 3
関数の中 number = 3
関数の中 number = 4
呼び出し後 count = 4
```

1回目の呼び出しは、関数の中で3を表示したあと、`count = count + 1;` へ戻ります。2回目の呼び出しは、4を表示したあと、最後の `printf` へ戻ります。同じ関数でも、戻る先は呼んだ場所の次の行です。

</details>

同じ処理を何度も使うときは、関数にまとめておくと、1行で呼び出せます。確認が済んだら、追加した2行を外します。

## 練習

同じ関数を2回呼ぶ前の、元の `call_function.c` に戻します。12行目の `show_number(count);` を `show_number(10);` に変えると、関数の中では何が表示され、呼んだあとの `count` はいくつになるでしょうか。予想してから、保存し、コンパイルし直して実行します。

```c
int main(void)
{
    int count = 3;
    printf("呼び出し前 count = %d\n", count);
    show_number(10);
    printf("呼び出し後 count = %d\n", count);
    return 0;
}
```

<details>
<summary>答えをみる</summary>

```text
呼び出し前 count = 3
関数の中 number = 10
呼び出し後 count = 3
```

丸括弧に書いた10が、そのまま `number` に渡されます。`count` は渡していないので、呼んだあとも3のままです。関数に渡るのは、丸括弧の中に書いた値です。

</details>

[第6回の教材](../06_for/README.md) · [シリーズ一覧へ戻る](../README.md)
