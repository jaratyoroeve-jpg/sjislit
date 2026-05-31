#!/usr/bin/env python3
# SPDX-License-Identifier: 0BSD
"""
generate_sjislit.py
CP932 (Shift-JIS) 変換テーブルマクロヘッダを生成するスクリプト。

生成物: sjislit.h
  - SJISLIT_STR(...) マクロ: UTF-8文字列をSJISバイト列 (null終端) に変換
  - SJISLIT_CHR(x)  マクロ: 1文字を (upper << 8 | lower) の整数値に変換
  - 最大127引数対応 (C99/C11標準の保証値)
  - CP932でエンコード可能な全文字のテーブルを自動生成
  - マクロ識別子として問題のある文字(空白・制御文字等)は除外

使い方:
  python3 generate_sjislit.py            # → sjislit.h を生成
  python3 generate_sjislit.py --dry-run  # → stdoutに出力
"""

import unicodedata
import argparse
import sys
from pathlib import Path


# ---------------------------------------------------------------------------
# 設定
# ---------------------------------------------------------------------------
MAX_ARGS = 127
OUTPUT_FILE = "sjislit.h"


# ---------------------------------------------------------------------------
# CP932変換テーブルの構築
# ---------------------------------------------------------------------------

def _is_valid_macro_identifier_char(ch: str) -> bool:
    """
    ## トークン連結後にC識別子として有効かどうかを判定する。
    除外対象:
      - 空白文字 (Zs, Zl, Zp)
      - 制御文字 (Cc, Cf, Cs)
      - 単体でCプリプロセッサトークンを壊す記号類 (#, (, ), ,, " 等)
      - DEL (0x7F), 0x80 (CP932では制御文字扱い)
    """
    cat = unicodedata.category(ch)
    if cat.startswith('Z') or cat in ('Cc', 'Cf', 'Cs'):
        return False
    # ASCII記号のうち ## 連結で問題になるもの
    # C識別子に使えるASCII: [A-Za-z0-9_]
    # ただし非ASCII文字はGCC/Clang拡張で識別子として認められる
    cp = ord(ch)
    if cp < 0x80:
        # ASCII範囲は英数字+アンダースコアのみ許可
        return ch.isalnum() or ch == '_'
    return True


def build_cp932_table() -> dict[str, list[int]]:
    """
    CP932でエンコード可能な全Unicodeコードポイントについて
    {Unicode文字: SJISバイトリスト} の辞書を返す。
    マクロ識別子として不適な文字は除外する。
    """
    table: dict[str, list[int]] = {}
    for cp in range(0x20, 0x10000):
        ch = chr(cp)
        if not _is_valid_macro_identifier_char(ch):
            continue
        try:
            encoded = ch.encode('cp932')
            table[ch] = list(encoded)
        except (UnicodeEncodeError, UnicodeDecodeError):
            pass
    return table


# ---------------------------------------------------------------------------
# ヘッダ生成
# ---------------------------------------------------------------------------

def _bytes_to_table_entry(byte_list: list[int]) -> str:
    """統合テーブルエントリ本体: f("\\xXX\\xXX", 0xXXXX)"""
    str_part = '"' + ''.join(f'\\x{b:02x}' for b in byte_list) + '"'
    if len(byte_list) == 1:
        chr_part = f'0x{byte_list[0]:02x}u'
    else:
        chr_part = f'0x{byte_list[0]:02x}{byte_list[1]:02x}u'
    return f'f({str_part}, {chr_part})'



def _generate_header(max_args: int, table: dict[str, list[int]]) -> str:
    lines: list[str] = []
    a = lines.append  # append のショートカット

    # ----------------------------------------------------------------
    # ファイルヘッダ
    # ----------------------------------------------------------------
    a('// SPDX-License-Identifier: 0BSD')
    a('/**')
    a(' * @file sjislit.h')
    a(' * @brief UTF-8文字列をShift-JIS(CP932)バイト列に変換するCマクロ。')
    a(' *')
    a(' * 【自動生成ファイル】generate_sjislit.py により生成。')
    a(' * 直接編集せず、スクリプトを修正して再生成してください。')
    a(' *')
    a(' * 使用例:')
    a(' *   const char msg[] = SJISLIT_STR(こ, ん, に, ち, は);')
    a(' *   // → "\\x82\\xb1\\x82\\xf1\\x82\\xc9\\x82\\xbf\\x82\\xcd"')
    a(' *   // 隣接する SJISLIT_STR は自動連結される:')
    a(' *   const char msg2[] = SJISLIT_STR(こ, ん) SJISLIT_STR(に, ち, は);')
    a(' *   uint16_t c = SJISLIT_CHR(こ);')
    a(' *   // → 0x82b1')
    a(' *')
    two_byte_count = sum(1 for v in table.values() if len(v) == 2)
    a(f' * 対応引数数: 1 〜 {max_args}')
    a(f' * 対応文字数: {two_byte_count} 文字 (CP932 2バイト文字)')
    a(' *')
    a(' * 注意:')
    a(' *   - GCC/Clang: -std=c11 以降 + UTF-8ソースファイル必須')
    a(' *   - MSVC: /Zc:preprocessor /utf-8 必須')
    a(' *   - 空引数・0引数は未対応 (コンパイルエラーになります)')
    a(' */')
    a('')
    a('#ifndef SJISLIT_H')
    a('#define SJISLIT_H')
    a('')
    a('#include <stdint.h>')
    a('')
    a('/* ----------------------------------------------------------------')
    a(' * MISRA C:2012 逸脱登録')
    a(' * Rule 20.10 (Advisory): ## 演算子の使用')
    a(' *   理由: コンパイル時 CP932 テーブルルックアップに不可欠。')
    a(' *         ## なしでは実行時オーバーヘッドなしの変換を実現できない。')
    a(' * Rule 2.5 (Advisory): 未使用マクロ宣言 (SJISLIT_TABLE_* エントリ)')
    a(' *   理由: テーブルエントリはインクルード側で使用する文字だけが参照される。')
    a(' *         ヘッダ単体では未使用に見えるが、ライブラリの設計上やむを得ない。')
    a(' * いずれも Advisory 逸脱。プロジェクトの逸脱登録簿に記載すること。')
    a(' * ---------------------------------------------------------------- */')
    a('')

    # ----------------------------------------------------------------
    # メインマクロ
    # ----------------------------------------------------------------
    a('#define SJISLIT_STR_FMT(s, i) s /**< @internal 文字列部分セレクタ */')
    a('#define SJISLIT_CHR_FMT(s, i) i /**< @internal 整数値部分セレクタ */')
    a('')
    a('/**')
    a(' * @brief UTF-8文字をShift-JIS(CP932)バイト列の文字列リテラルに変換する。')
    a(' *')
    a(' * 変換対象の文字をカンマ区切りで渡すと、そのSJISバイト列を文字列リテラルとして展開する。')
    a(' * 隣接する @c SJISLIT_STR はCの文字列リテラル連結により自動的に結合される。')
    a(' *')
    a(' * @param ... 変換対象の文字（カンマ区切り、最大127文字）')
    a(' * @return SJISバイト列の文字列リテラル（null終端）')
    a(' *')
    a(' * @code')
    a(' * const char msg[] = SJISLIT_STR(こ, ん, に, ち, は);')
    a(' * // → "\\x82\\xb1\\x82\\xf1\\x82\\xc9\\x82\\xbf\\x82\\xcd"')
    a(' * const char msg2[] = SJISLIT_STR(こ, ん) SJISLIT_STR(に, ち, は);')
    a(' * @endcode')
    a(' */')
    a('#define SJISLIT_STR(...) SJISLIT_DISPATCH(__VA_ARGS__)(__VA_ARGS__)')
    a('')
    a('/**')
    a(' * @brief UTF-8文字1文字をShift-JIS(CP932)の整数値に変換する。')
    a(' *')
    a(' * 1文字をSJISの (upper << 8 | lower) 形式の unsigned int に展開する。')
    a(' *')
    a(' * @param x 変換対象の文字（1文字のみ）')
    a(' * @return (upper << 8 | lower) 形式の整数値 (unsigned int)')
    a(' *')
    a(' * @code')
    a(' * unsigned int code = SJISLIT_CHR(あ);')
    a(' * // → 0x82a0u')
    a(' * @endcode')
    a(' *')
    a(' * @note MISRA C:2012 Rule 20.10 逸脱: テーブルルックアップに ## 演算子が必要。')
    a(' */')
    a('#define SJISLIT_CHR(x) SJISLIT_TABLE_##x(SJISLIT_CHR_FMT)')
    a('')

    # ----------------------------------------------------------------
    # 引数カウント補助マクロ
    # ----------------------------------------------------------------
    a('/* ----------------------------------------------------------------')
    a(f' * 引数カウント: 1 〜 {max_args} に対応')
    a(' * SJISLIT_DISPATCH(...) → SJISLIT_L_N を返す')
    a(' * ---------------------------------------------------------------- */')
    a('')
    a('/* 2段展開でマクロ引数を正しく展開させる */')
    a('#define SJISLIT_DISPATCH(...) SJISLIT_DISPATCH_I(__VA_ARGS__, SJISLIT_RSEQ)')
    a('#define SJISLIT_DISPATCH_I(...) SJISLIT_ARGN(__VA_ARGS__)')
    a('')

    # RSEQ: max_args, max_args-1, ..., 1
    rseq = ', '.join(str(i) for i in range(max_args, 0, -1))
    a(f'#define SJISLIT_RSEQ \\')
    # 長いので80文字ごとに折り返す
    rseq_tokens = [str(i) for i in range(max_args, 0, -1)]
    chunk_lines = []
    chunk = []
    width = 0
    for tok in rseq_tokens:
        if width + len(tok) + 2 > 72:
            chunk_lines.append('    ' + ', '.join(chunk) + ', \\')
            chunk = [tok]
            width = len(tok)
        else:
            chunk.append(tok)
            width += len(tok) + 2
    chunk_lines.append('    ' + ', '.join(chunk))
    for cl in chunk_lines:
        a(cl)
    a('')

    # SJISLIT_ARGN: _1, _2, ..., _N, N, ...
    argn_params = ', '.join(f'_{i}' for i in range(1, max_args + 1))
    a(f'#define SJISLIT_ARGN({argn_params}, N, ...) \\')
    a('    SJISLIT_L_ ## N  /* MISRA C:2012 Rule 20.10 deviation */')
    a('')

    # ----------------------------------------------------------------
    # ループ展開マクロ SJISLIT_L_N
    # ----------------------------------------------------------------
    a('/* ----------------------------------------------------------------')
    a(' * ループ展開: SJISLIT_L_N(x, ...)')
    a(' * N文字分のテーブルルックアップを再帰的に展開する。')
    a(' * ---------------------------------------------------------------- */')
    a('')
    a('/* MISRA C:2012 Rule 20.10 deviation: ## required for table lookup */')
    a('#define SJISLIT_L_1(x)       SJISLIT_TABLE_##x(SJISLIT_STR_FMT)')
    for n in range(2, max_args + 1):
        a(f'#define SJISLIT_L_{n}(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_{n-1}(__VA_ARGS__)')
    a('')

    # ----------------------------------------------------------------
    # 変換テーブル (2バイト文字のみ)
    # ----------------------------------------------------------------
    a('/* ================================================================')
    a(' * 変換テーブル (2バイト CP932文字のみ)')
    a(' * SJISLIT_TABLE_<文字>(f) : f(str_literal, int_value) に展開される。')
    a(' * SJISLIT_STR_FMT で文字列、SJISLIT_CHR_FMT で整数値を選択する。')
    a(' * ASCII互換文字は通常の文字列リテラルで直接記述すること。')
    a(' *')
    a(' * MISRA C:2012 Rule 2.5 deviation: 未使用マクロ宣言。')
    a(' * 各エントリはソース側で参照された文字のみ使用される。')
    a(' * ================================================================ */')
    a('')

    # 2バイト文字: カテゴリ別に分類して出力
    two_byte = {ch: bl for ch, bl in table.items() if len(bl) == 2}

    categories: dict[str, dict[str, list[int]]] = {}
    for ch, bl in two_byte.items():
        cat = _unicode_category_label(ch)
        categories.setdefault(cat, {})[ch] = bl

    for cat_label in sorted(categories.keys()):
        a(f'/* --- {cat_label} --- */')
        for ch, bl in sorted(categories[cat_label].items(), key=lambda x: ord(x[0])):
            entry = _bytes_to_table_entry(bl)
            comment = _safe_comment(ch)
            a(f'#define SJISLIT_TABLE_{ch}(f) {entry}  /* U+{ord(ch):04X} {comment} */')
        a('')

    a('#endif /* SJISLIT_H */')
    return '\n'.join(lines) + '\n'


def _safe_comment(ch: str) -> str:
    """コメント中に使えるよう文字名を返す。/* */ を含まないよう処理。"""
    try:
        name = unicodedata.name(ch, '?')
    except Exception:
        name = '?'
    # */ が入るとコメントが壊れるので除去
    return name.replace('*/', '* /')


def _unicode_category_label(ch: str) -> str:
    """表示用のカテゴリラベルを返す。"""
    cp = ord(ch)
    if 0xFF61 <= cp <= 0xFF9F:
        return '半角カタカナ'
    if 0x3040 <= cp <= 0x309F:
        return 'ひらがな'
    if 0x30A0 <= cp <= 0x30FF:
        return 'カタカナ'
    if 0x4E00 <= cp <= 0x9FFF:
        return '漢字 (CJK統合漢字)'
    if 0x3000 <= cp <= 0x303F:
        return 'CJK記号・句読点'
    if 0xFF00 <= cp <= 0xFFEF:
        return '全角英数・記号 (半角・全角形)'
    if 0x2000 <= cp <= 0x2FFF:
        return '一般句読点・記号'
    cat = unicodedata.category(ch)
    return f'その他 ({cat})'


# ---------------------------------------------------------------------------
# エントリポイント
# ---------------------------------------------------------------------------

def main() -> None:
    parser = argparse.ArgumentParser(
        description='sjislit.h を生成します。',
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog=__doc__,
    )
    parser.add_argument(
        '--output', type=str, default=OUTPUT_FILE,
        help=f'出力ファイルパス (デフォルト: {OUTPUT_FILE})',
    )
    parser.add_argument(
        '--dry-run', action='store_true',
        help='ファイルに書かずstdoutへ出力する',
    )
    args = parser.parse_args()

    print('CP932変換テーブルを構築中...', file=sys.stderr)
    table = build_cp932_table()
    print(f'  → {len(table)} 文字 (1byte: {sum(1 for v in table.values() if len(v)==1)}, '
          f'2byte: {sum(1 for v in table.values() if len(v)==2)})', file=sys.stderr)

    print(f'ヘッダを生成中 (max_args={MAX_ARGS})...', file=sys.stderr)
    content = _generate_header(MAX_ARGS, table)

    if args.dry_run:
        sys.stdout.write(content)
    else:
        out = Path(args.output)
        out.write_text(content, encoding='utf-8')
        size_kb = out.stat().st_size / 1024
        print(f'出力: {out}  ({size_kb:.1f} KB)', file=sys.stderr)
        print('完了。', file=sys.stderr)


if __name__ == '__main__':
    main()
