# sjislit

UTF-8ソースファイル上でShift-JIS(CP932)バイト列を直接埋め込むためのCマクロヘッダ。

## 使い方

```c
#include "sjislit.h"

// 文字列版: SJISバイト列の文字列リテラルに展開される
const char msg[] = SJISLIT_STR(こ, ん, に, ち, は);
// → "\x82\xb1\x82\xf1\x82\xc9\x82\xbf\x82\xcd"

// 通常の文字列リテラルとも連結できる
const char msg2[] = "Hello," SJISLIT_STR(世, 界);

// 単文字版: (upper << 8 | lower) の整数値に展開される
unsigned int code = SJISLIT_CHR(あ);
// → 0x82a0u
```

## ASCII制御文字・記号の扱い

`,` や `\r` などマクロ引数として直接書けない文字は、
通常のCエスケープシーケンスを文字列リテラルとして隣接させること。

```c
// CR+LF を SJIS文字列に続けて埋め込む例
const char line[] = SJISLIT_STR(改) "\x0D\x0A" SJISLIT_STR(行);
```

## ファイル

- `sjislit.h` — 自動生成ヘッダ。直接編集不要
- `generate_sjislit.py` — ヘッダ生成スクリプト

```
python generate_sjislit.py           # sjislit.h を生成
python generate_sjislit.py --dry-run # stdout に出力
```

## 注意

- GCC/Clang: `-std=c11` 以降 + UTF-8ソースファイル必須
- MSVC: `/Zc:preprocessor /utf-8` 必須
- 対応引数数: 最大127文字 (C99/C11 §5.2.4.1 の保証値)
- Unicodeの正規化 (NFC/NFD等) は考慮しない。macOS等でNFD正規化されたソースファイルを使う場合の動作は関知しない

## C仕様的に怪しい点

**動く実装はあるが、標準の保証外または処理系依存の部分がある。**

### 非ASCII識別子のトークン連結

`SJISLIT_TABLE_##こ` のように `##` で非ASCII文字を識別子に連結している。
C11 §6.4.2 では識別子に使える文字を `[A-Za-z0-9_]` とユニバーサル文字名 (`\uXXXX`) に限定しており、
UTF-8バイト列をそのまま識別子に使うのは規格外。
GCC/Clang はデフォルトで拡張として許容しているが、厳密には実装依存。

### MSVCのレガシープリプロセッサ

MSVCのデフォルトプリプロセッサは `__VA_ARGS__` の展開が非準拠であり、動作しない。
`/Zc:preprocessor` (準拠モード) が必須。

## ライセンス

[0BSD](LICENSE) — 帰属表示不要で自由に利用・改変・再配布できる。