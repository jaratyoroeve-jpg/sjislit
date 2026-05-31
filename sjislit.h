/**
 * @file sjislit.h
 * @brief UTF-8文字列をShift-JIS(CP932)バイト列に変換するCマクロ。
 *
 * 【自動生成ファイル】generate_sjislit.py により生成。
 * 直接編集せず、スクリプトを修正して再生成してください。
 *
 * 使用例:
 *   const char msg[] = SJISLIT_STR(こ, ん, に, ち, は);
 *   // → "\x82\xb1\x82\xf1\x82\xc9\x82\xbf\x82\xcd"
 *   // 隣接する SJISLIT_STR は自動連結される:
 *   const char msg2[] = SJISLIT_STR(こ, ん) SJISLIT_STR(に, ち, は);
 *   uint16_t c = SJISLIT_CHR(こ);
 *   // → 0x82b1
 *
 * 対応引数数: 1 〜 127
 * 対応文字数: 9211 文字 (CP932 2バイト文字)
 *
 * 注意:
 *   - GCC/Clang: -std=c11 以降 + UTF-8ソースファイル必須
 *   - MSVC: /Zc:preprocessor /utf-8 必須
 *   - 空引数・0引数は未対応 (コンパイルエラーになります)
 */

#ifndef SJISLIT_H
#define SJISLIT_H

#include <stdint.h>

/* ----------------------------------------------------------------
 * MISRA C:2012 逸脱登録
 * Rule 20.10 (Advisory): ## 演算子の使用
 *   理由: コンパイル時 CP932 テーブルルックアップに不可欠。
 *         ## なしでは実行時オーバーヘッドなしの変換を実現できない。
 * Rule 2.5 (Advisory): 未使用マクロ宣言 (SJISLIT_TABLE_* エントリ)
 *   理由: テーブルエントリはインクルード側で使用する文字だけが参照される。
 *         ヘッダ単体では未使用に見えるが、ライブラリの設計上やむを得ない。
 * いずれも Advisory 逸脱。プロジェクトの逸脱登録簿に記載すること。
 * ---------------------------------------------------------------- */

#define SJISLIT_STR_FMT(s, i) s /**< @internal 文字列部分セレクタ */
#define SJISLIT_CHR_FMT(s, i) i /**< @internal 整数値部分セレクタ */

/**
 * @brief UTF-8文字をShift-JIS(CP932)バイト列の文字列リテラルに変換する。
 *
 * 変換対象の文字をカンマ区切りで渡すと、そのSJISバイト列を文字列リテラルとして展開する。
 * 隣接する @c SJISLIT_STR はCの文字列リテラル連結により自動的に結合される。
 *
 * @param ... 変換対象の文字（カンマ区切り、最大127文字）
 * @return SJISバイト列の文字列リテラル（null終端）
 *
 * @code
 * const char msg[] = SJISLIT_STR(こ, ん, に, ち, は);
 * // → "\x82\xb1\x82\xf1\x82\xc9\x82\xbf\x82\xcd"
 * const char msg2[] = SJISLIT_STR(こ, ん) SJISLIT_STR(に, ち, は);
 * @endcode
 */
#define SJISLIT_STR(...) SJISLIT_DISPATCH(__VA_ARGS__)(__VA_ARGS__)

/**
 * @brief UTF-8文字1文字をShift-JIS(CP932)の整数値に変換する。
 *
 * 1文字をSJISの (upper << 8 | lower) 形式の unsigned int に展開する。
 *
 * @param x 変換対象の文字（1文字のみ）
 * @return (upper << 8 | lower) 形式の整数値 (unsigned int)
 *
 * @code
 * unsigned int code = SJISLIT_CHR(あ);
 * // → 0x82a0u
 * @endcode
 *
 * @note MISRA C:2012 Rule 20.10 逸脱: テーブルルックアップに ## 演算子が必要。
 */
#define SJISLIT_CHR(x) SJISLIT_TABLE_##x(SJISLIT_CHR_FMT)

/* ----------------------------------------------------------------
 * 引数カウント: 1 〜 127 に対応
 * SJISLIT_DISPATCH(...) → SJISLIT_L_N を返す
 * ---------------------------------------------------------------- */

/* 2段展開でマクロ引数を正しく展開させる */
#define SJISLIT_DISPATCH(...) SJISLIT_DISPATCH_I(__VA_ARGS__, SJISLIT_RSEQ)
#define SJISLIT_DISPATCH_I(...) SJISLIT_ARGN(__VA_ARGS__)

#define SJISLIT_RSEQ \
    127, 126, 125, 124, 123, 122, 121, 120, 119, 118, 117, 116, 115, 114, \
    113, 112, 111, 110, 109, 108, 107, 106, 105, 104, 103, 102, 101, 100, 99, \
    98, 97, 96, 95, 94, 93, 92, 91, 90, 89, 88, 87, 86, 85, 84, 83, 82, 81, \
    80, 79, 78, 77, 76, 75, 74, 73, 72, 71, 70, 69, 68, 67, 66, 65, 64, 63, \
    62, 61, 60, 59, 58, 57, 56, 55, 54, 53, 52, 51, 50, 49, 48, 47, 46, 45, \
    44, 43, 42, 41, 40, 39, 38, 37, 36, 35, 34, 33, 32, 31, 30, 29, 28, 27, \
    26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, \
    7, 6, 5, 4, 3, 2, 1

#define SJISLIT_ARGN(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59, _60, _61, _62, _63, _64, _65, _66, _67, _68, _69, _70, _71, _72, _73, _74, _75, _76, _77, _78, _79, _80, _81, _82, _83, _84, _85, _86, _87, _88, _89, _90, _91, _92, _93, _94, _95, _96, _97, _98, _99, _100, _101, _102, _103, _104, _105, _106, _107, _108, _109, _110, _111, _112, _113, _114, _115, _116, _117, _118, _119, _120, _121, _122, _123, _124, _125, _126, _127, N, ...) \
    SJISLIT_L_ ## N  /* MISRA C:2012 Rule 20.10 deviation */

/* ----------------------------------------------------------------
 * ループ展開: SJISLIT_L_N(x, ...)
 * N文字分のテーブルルックアップを再帰的に展開する。
 * ---------------------------------------------------------------- */

/* MISRA C:2012 Rule 20.10 deviation: ## required for table lookup */
#define SJISLIT_L_1(x)       SJISLIT_TABLE_##x(SJISLIT_STR_FMT)
#define SJISLIT_L_2(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_1(__VA_ARGS__)
#define SJISLIT_L_3(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_2(__VA_ARGS__)
#define SJISLIT_L_4(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_3(__VA_ARGS__)
#define SJISLIT_L_5(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_4(__VA_ARGS__)
#define SJISLIT_L_6(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_5(__VA_ARGS__)
#define SJISLIT_L_7(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_6(__VA_ARGS__)
#define SJISLIT_L_8(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_7(__VA_ARGS__)
#define SJISLIT_L_9(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_8(__VA_ARGS__)
#define SJISLIT_L_10(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_9(__VA_ARGS__)
#define SJISLIT_L_11(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_10(__VA_ARGS__)
#define SJISLIT_L_12(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_11(__VA_ARGS__)
#define SJISLIT_L_13(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_12(__VA_ARGS__)
#define SJISLIT_L_14(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_13(__VA_ARGS__)
#define SJISLIT_L_15(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_14(__VA_ARGS__)
#define SJISLIT_L_16(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_15(__VA_ARGS__)
#define SJISLIT_L_17(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_16(__VA_ARGS__)
#define SJISLIT_L_18(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_17(__VA_ARGS__)
#define SJISLIT_L_19(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_18(__VA_ARGS__)
#define SJISLIT_L_20(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_19(__VA_ARGS__)
#define SJISLIT_L_21(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_20(__VA_ARGS__)
#define SJISLIT_L_22(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_21(__VA_ARGS__)
#define SJISLIT_L_23(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_22(__VA_ARGS__)
#define SJISLIT_L_24(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_23(__VA_ARGS__)
#define SJISLIT_L_25(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_24(__VA_ARGS__)
#define SJISLIT_L_26(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_25(__VA_ARGS__)
#define SJISLIT_L_27(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_26(__VA_ARGS__)
#define SJISLIT_L_28(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_27(__VA_ARGS__)
#define SJISLIT_L_29(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_28(__VA_ARGS__)
#define SJISLIT_L_30(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_29(__VA_ARGS__)
#define SJISLIT_L_31(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_30(__VA_ARGS__)
#define SJISLIT_L_32(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_31(__VA_ARGS__)
#define SJISLIT_L_33(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_32(__VA_ARGS__)
#define SJISLIT_L_34(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_33(__VA_ARGS__)
#define SJISLIT_L_35(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_34(__VA_ARGS__)
#define SJISLIT_L_36(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_35(__VA_ARGS__)
#define SJISLIT_L_37(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_36(__VA_ARGS__)
#define SJISLIT_L_38(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_37(__VA_ARGS__)
#define SJISLIT_L_39(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_38(__VA_ARGS__)
#define SJISLIT_L_40(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_39(__VA_ARGS__)
#define SJISLIT_L_41(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_40(__VA_ARGS__)
#define SJISLIT_L_42(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_41(__VA_ARGS__)
#define SJISLIT_L_43(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_42(__VA_ARGS__)
#define SJISLIT_L_44(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_43(__VA_ARGS__)
#define SJISLIT_L_45(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_44(__VA_ARGS__)
#define SJISLIT_L_46(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_45(__VA_ARGS__)
#define SJISLIT_L_47(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_46(__VA_ARGS__)
#define SJISLIT_L_48(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_47(__VA_ARGS__)
#define SJISLIT_L_49(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_48(__VA_ARGS__)
#define SJISLIT_L_50(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_49(__VA_ARGS__)
#define SJISLIT_L_51(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_50(__VA_ARGS__)
#define SJISLIT_L_52(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_51(__VA_ARGS__)
#define SJISLIT_L_53(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_52(__VA_ARGS__)
#define SJISLIT_L_54(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_53(__VA_ARGS__)
#define SJISLIT_L_55(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_54(__VA_ARGS__)
#define SJISLIT_L_56(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_55(__VA_ARGS__)
#define SJISLIT_L_57(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_56(__VA_ARGS__)
#define SJISLIT_L_58(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_57(__VA_ARGS__)
#define SJISLIT_L_59(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_58(__VA_ARGS__)
#define SJISLIT_L_60(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_59(__VA_ARGS__)
#define SJISLIT_L_61(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_60(__VA_ARGS__)
#define SJISLIT_L_62(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_61(__VA_ARGS__)
#define SJISLIT_L_63(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_62(__VA_ARGS__)
#define SJISLIT_L_64(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_63(__VA_ARGS__)
#define SJISLIT_L_65(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_64(__VA_ARGS__)
#define SJISLIT_L_66(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_65(__VA_ARGS__)
#define SJISLIT_L_67(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_66(__VA_ARGS__)
#define SJISLIT_L_68(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_67(__VA_ARGS__)
#define SJISLIT_L_69(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_68(__VA_ARGS__)
#define SJISLIT_L_70(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_69(__VA_ARGS__)
#define SJISLIT_L_71(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_70(__VA_ARGS__)
#define SJISLIT_L_72(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_71(__VA_ARGS__)
#define SJISLIT_L_73(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_72(__VA_ARGS__)
#define SJISLIT_L_74(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_73(__VA_ARGS__)
#define SJISLIT_L_75(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_74(__VA_ARGS__)
#define SJISLIT_L_76(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_75(__VA_ARGS__)
#define SJISLIT_L_77(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_76(__VA_ARGS__)
#define SJISLIT_L_78(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_77(__VA_ARGS__)
#define SJISLIT_L_79(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_78(__VA_ARGS__)
#define SJISLIT_L_80(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_79(__VA_ARGS__)
#define SJISLIT_L_81(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_80(__VA_ARGS__)
#define SJISLIT_L_82(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_81(__VA_ARGS__)
#define SJISLIT_L_83(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_82(__VA_ARGS__)
#define SJISLIT_L_84(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_83(__VA_ARGS__)
#define SJISLIT_L_85(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_84(__VA_ARGS__)
#define SJISLIT_L_86(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_85(__VA_ARGS__)
#define SJISLIT_L_87(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_86(__VA_ARGS__)
#define SJISLIT_L_88(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_87(__VA_ARGS__)
#define SJISLIT_L_89(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_88(__VA_ARGS__)
#define SJISLIT_L_90(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_89(__VA_ARGS__)
#define SJISLIT_L_91(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_90(__VA_ARGS__)
#define SJISLIT_L_92(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_91(__VA_ARGS__)
#define SJISLIT_L_93(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_92(__VA_ARGS__)
#define SJISLIT_L_94(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_93(__VA_ARGS__)
#define SJISLIT_L_95(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_94(__VA_ARGS__)
#define SJISLIT_L_96(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_95(__VA_ARGS__)
#define SJISLIT_L_97(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_96(__VA_ARGS__)
#define SJISLIT_L_98(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_97(__VA_ARGS__)
#define SJISLIT_L_99(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_98(__VA_ARGS__)
#define SJISLIT_L_100(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_99(__VA_ARGS__)
#define SJISLIT_L_101(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_100(__VA_ARGS__)
#define SJISLIT_L_102(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_101(__VA_ARGS__)
#define SJISLIT_L_103(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_102(__VA_ARGS__)
#define SJISLIT_L_104(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_103(__VA_ARGS__)
#define SJISLIT_L_105(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_104(__VA_ARGS__)
#define SJISLIT_L_106(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_105(__VA_ARGS__)
#define SJISLIT_L_107(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_106(__VA_ARGS__)
#define SJISLIT_L_108(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_107(__VA_ARGS__)
#define SJISLIT_L_109(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_108(__VA_ARGS__)
#define SJISLIT_L_110(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_109(__VA_ARGS__)
#define SJISLIT_L_111(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_110(__VA_ARGS__)
#define SJISLIT_L_112(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_111(__VA_ARGS__)
#define SJISLIT_L_113(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_112(__VA_ARGS__)
#define SJISLIT_L_114(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_113(__VA_ARGS__)
#define SJISLIT_L_115(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_114(__VA_ARGS__)
#define SJISLIT_L_116(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_115(__VA_ARGS__)
#define SJISLIT_L_117(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_116(__VA_ARGS__)
#define SJISLIT_L_118(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_117(__VA_ARGS__)
#define SJISLIT_L_119(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_118(__VA_ARGS__)
#define SJISLIT_L_120(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_119(__VA_ARGS__)
#define SJISLIT_L_121(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_120(__VA_ARGS__)
#define SJISLIT_L_122(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_121(__VA_ARGS__)
#define SJISLIT_L_123(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_122(__VA_ARGS__)
#define SJISLIT_L_124(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_123(__VA_ARGS__)
#define SJISLIT_L_125(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_124(__VA_ARGS__)
#define SJISLIT_L_126(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_125(__VA_ARGS__)
#define SJISLIT_L_127(x, ...) SJISLIT_TABLE_##x(SJISLIT_STR_FMT) SJISLIT_L_126(__VA_ARGS__)

/* ================================================================
 * 変換テーブル (2バイト CP932文字のみ)
 * SJISLIT_TABLE_<文字>(f) : f(str_literal, int_value) に展開される。
 * SJISLIT_STR_FMT で文字列、SJISLIT_CHR_FMT で整数値を選択する。
 * ASCII互換文字は通常の文字列リテラルで直接記述すること。
 *
 * MISRA C:2012 Rule 2.5 deviation: 未使用マクロ宣言。
 * 各エントリはソース側で参照された文字のみ使用される。
 * ================================================================ */

/* --- CJK記号・句読点 --- */
#define SJISLIT_TABLE_、(f) f("\x81\x41", 0x8141u)  /* U+3001 IDEOGRAPHIC COMMA */
#define SJISLIT_TABLE_。(f) f("\x81\x42", 0x8142u)  /* U+3002 IDEOGRAPHIC FULL STOP */
#define SJISLIT_TABLE_〃(f) f("\x81\x56", 0x8156u)  /* U+3003 DITTO MARK */
#define SJISLIT_TABLE_々(f) f("\x81\x58", 0x8158u)  /* U+3005 IDEOGRAPHIC ITERATION MARK */
#define SJISLIT_TABLE_〆(f) f("\x81\x59", 0x8159u)  /* U+3006 IDEOGRAPHIC CLOSING MARK */
#define SJISLIT_TABLE_〇(f) f("\x81\x5a", 0x815au)  /* U+3007 IDEOGRAPHIC NUMBER ZERO */
#define SJISLIT_TABLE_〈(f) f("\x81\x71", 0x8171u)  /* U+3008 LEFT ANGLE BRACKET */
#define SJISLIT_TABLE_〉(f) f("\x81\x72", 0x8172u)  /* U+3009 RIGHT ANGLE BRACKET */
#define SJISLIT_TABLE_《(f) f("\x81\x73", 0x8173u)  /* U+300A LEFT DOUBLE ANGLE BRACKET */
#define SJISLIT_TABLE_》(f) f("\x81\x74", 0x8174u)  /* U+300B RIGHT DOUBLE ANGLE BRACKET */
#define SJISLIT_TABLE_「(f) f("\x81\x75", 0x8175u)  /* U+300C LEFT CORNER BRACKET */
#define SJISLIT_TABLE_」(f) f("\x81\x76", 0x8176u)  /* U+300D RIGHT CORNER BRACKET */
#define SJISLIT_TABLE_『(f) f("\x81\x77", 0x8177u)  /* U+300E LEFT WHITE CORNER BRACKET */
#define SJISLIT_TABLE_』(f) f("\x81\x78", 0x8178u)  /* U+300F RIGHT WHITE CORNER BRACKET */
#define SJISLIT_TABLE_【(f) f("\x81\x79", 0x8179u)  /* U+3010 LEFT BLACK LENTICULAR BRACKET */
#define SJISLIT_TABLE_】(f) f("\x81\x7a", 0x817au)  /* U+3011 RIGHT BLACK LENTICULAR BRACKET */
#define SJISLIT_TABLE_〒(f) f("\x81\xa7", 0x81a7u)  /* U+3012 POSTAL MARK */
#define SJISLIT_TABLE_〓(f) f("\x81\xac", 0x81acu)  /* U+3013 GETA MARK */
#define SJISLIT_TABLE_〔(f) f("\x81\x6b", 0x816bu)  /* U+3014 LEFT TORTOISE SHELL BRACKET */
#define SJISLIT_TABLE_〕(f) f("\x81\x6c", 0x816cu)  /* U+3015 RIGHT TORTOISE SHELL BRACKET */
#define SJISLIT_TABLE_〜(f) f("\x81\x60", 0x8160u)  /* U+301C WAVE DASH */
#define SJISLIT_TABLE_〝(f) f("\x87\x80", 0x8780u)  /* U+301D REVERSED DOUBLE PRIME QUOTATION MARK */
#define SJISLIT_TABLE_〟(f) f("\x87\x81", 0x8781u)  /* U+301F LOW DOUBLE PRIME QUOTATION MARK */

/* --- その他 (Co) --- */
#define SJISLIT_TABLE_(f) f("\xf0\x40", 0xf040u)  /* U+E000 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x41", 0xf041u)  /* U+E001 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x42", 0xf042u)  /* U+E002 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x43", 0xf043u)  /* U+E003 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x44", 0xf044u)  /* U+E004 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x45", 0xf045u)  /* U+E005 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x46", 0xf046u)  /* U+E006 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x47", 0xf047u)  /* U+E007 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x48", 0xf048u)  /* U+E008 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x49", 0xf049u)  /* U+E009 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x4a", 0xf04au)  /* U+E00A ? */
#define SJISLIT_TABLE_(f) f("\xf0\x4b", 0xf04bu)  /* U+E00B ? */
#define SJISLIT_TABLE_(f) f("\xf0\x4c", 0xf04cu)  /* U+E00C ? */
#define SJISLIT_TABLE_(f) f("\xf0\x4d", 0xf04du)  /* U+E00D ? */
#define SJISLIT_TABLE_(f) f("\xf0\x4e", 0xf04eu)  /* U+E00E ? */
#define SJISLIT_TABLE_(f) f("\xf0\x4f", 0xf04fu)  /* U+E00F ? */
#define SJISLIT_TABLE_(f) f("\xf0\x50", 0xf050u)  /* U+E010 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x51", 0xf051u)  /* U+E011 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x52", 0xf052u)  /* U+E012 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x53", 0xf053u)  /* U+E013 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x54", 0xf054u)  /* U+E014 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x55", 0xf055u)  /* U+E015 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x56", 0xf056u)  /* U+E016 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x57", 0xf057u)  /* U+E017 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x58", 0xf058u)  /* U+E018 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x59", 0xf059u)  /* U+E019 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x5a", 0xf05au)  /* U+E01A ? */
#define SJISLIT_TABLE_(f) f("\xf0\x5b", 0xf05bu)  /* U+E01B ? */
#define SJISLIT_TABLE_(f) f("\xf0\x5c", 0xf05cu)  /* U+E01C ? */
#define SJISLIT_TABLE_(f) f("\xf0\x5d", 0xf05du)  /* U+E01D ? */
#define SJISLIT_TABLE_(f) f("\xf0\x5e", 0xf05eu)  /* U+E01E ? */
#define SJISLIT_TABLE_(f) f("\xf0\x5f", 0xf05fu)  /* U+E01F ? */
#define SJISLIT_TABLE_(f) f("\xf0\x60", 0xf060u)  /* U+E020 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x61", 0xf061u)  /* U+E021 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x62", 0xf062u)  /* U+E022 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x63", 0xf063u)  /* U+E023 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x64", 0xf064u)  /* U+E024 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x65", 0xf065u)  /* U+E025 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x66", 0xf066u)  /* U+E026 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x67", 0xf067u)  /* U+E027 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x68", 0xf068u)  /* U+E028 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x69", 0xf069u)  /* U+E029 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x6a", 0xf06au)  /* U+E02A ? */
#define SJISLIT_TABLE_(f) f("\xf0\x6b", 0xf06bu)  /* U+E02B ? */
#define SJISLIT_TABLE_(f) f("\xf0\x6c", 0xf06cu)  /* U+E02C ? */
#define SJISLIT_TABLE_(f) f("\xf0\x6d", 0xf06du)  /* U+E02D ? */
#define SJISLIT_TABLE_(f) f("\xf0\x6e", 0xf06eu)  /* U+E02E ? */
#define SJISLIT_TABLE_(f) f("\xf0\x6f", 0xf06fu)  /* U+E02F ? */
#define SJISLIT_TABLE_(f) f("\xf0\x70", 0xf070u)  /* U+E030 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x71", 0xf071u)  /* U+E031 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x72", 0xf072u)  /* U+E032 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x73", 0xf073u)  /* U+E033 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x74", 0xf074u)  /* U+E034 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x75", 0xf075u)  /* U+E035 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x76", 0xf076u)  /* U+E036 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x77", 0xf077u)  /* U+E037 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x78", 0xf078u)  /* U+E038 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x79", 0xf079u)  /* U+E039 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x7a", 0xf07au)  /* U+E03A ? */
#define SJISLIT_TABLE_(f) f("\xf0\x7b", 0xf07bu)  /* U+E03B ? */
#define SJISLIT_TABLE_(f) f("\xf0\x7c", 0xf07cu)  /* U+E03C ? */
#define SJISLIT_TABLE_(f) f("\xf0\x7d", 0xf07du)  /* U+E03D ? */
#define SJISLIT_TABLE_(f) f("\xf0\x7e", 0xf07eu)  /* U+E03E ? */
#define SJISLIT_TABLE_(f) f("\xf0\x80", 0xf080u)  /* U+E03F ? */
#define SJISLIT_TABLE_(f) f("\xf0\x81", 0xf081u)  /* U+E040 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x82", 0xf082u)  /* U+E041 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x83", 0xf083u)  /* U+E042 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x84", 0xf084u)  /* U+E043 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x85", 0xf085u)  /* U+E044 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x86", 0xf086u)  /* U+E045 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x87", 0xf087u)  /* U+E046 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x88", 0xf088u)  /* U+E047 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x89", 0xf089u)  /* U+E048 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x8a", 0xf08au)  /* U+E049 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x8b", 0xf08bu)  /* U+E04A ? */
#define SJISLIT_TABLE_(f) f("\xf0\x8c", 0xf08cu)  /* U+E04B ? */
#define SJISLIT_TABLE_(f) f("\xf0\x8d", 0xf08du)  /* U+E04C ? */
#define SJISLIT_TABLE_(f) f("\xf0\x8e", 0xf08eu)  /* U+E04D ? */
#define SJISLIT_TABLE_(f) f("\xf0\x8f", 0xf08fu)  /* U+E04E ? */
#define SJISLIT_TABLE_(f) f("\xf0\x90", 0xf090u)  /* U+E04F ? */
#define SJISLIT_TABLE_(f) f("\xf0\x91", 0xf091u)  /* U+E050 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x92", 0xf092u)  /* U+E051 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x93", 0xf093u)  /* U+E052 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x94", 0xf094u)  /* U+E053 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x95", 0xf095u)  /* U+E054 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x96", 0xf096u)  /* U+E055 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x97", 0xf097u)  /* U+E056 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x98", 0xf098u)  /* U+E057 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x99", 0xf099u)  /* U+E058 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x9a", 0xf09au)  /* U+E059 ? */
#define SJISLIT_TABLE_(f) f("\xf0\x9b", 0xf09bu)  /* U+E05A ? */
#define SJISLIT_TABLE_(f) f("\xf0\x9c", 0xf09cu)  /* U+E05B ? */
#define SJISLIT_TABLE_(f) f("\xf0\x9d", 0xf09du)  /* U+E05C ? */
#define SJISLIT_TABLE_(f) f("\xf0\x9e", 0xf09eu)  /* U+E05D ? */
#define SJISLIT_TABLE_(f) f("\xf0\x9f", 0xf09fu)  /* U+E05E ? */
#define SJISLIT_TABLE_(f) f("\xf0\xa0", 0xf0a0u)  /* U+E05F ? */
#define SJISLIT_TABLE_(f) f("\xf0\xa1", 0xf0a1u)  /* U+E060 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xa2", 0xf0a2u)  /* U+E061 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xa3", 0xf0a3u)  /* U+E062 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xa4", 0xf0a4u)  /* U+E063 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xa5", 0xf0a5u)  /* U+E064 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xa6", 0xf0a6u)  /* U+E065 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xa7", 0xf0a7u)  /* U+E066 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xa8", 0xf0a8u)  /* U+E067 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xa9", 0xf0a9u)  /* U+E068 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xaa", 0xf0aau)  /* U+E069 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xab", 0xf0abu)  /* U+E06A ? */
#define SJISLIT_TABLE_(f) f("\xf0\xac", 0xf0acu)  /* U+E06B ? */
#define SJISLIT_TABLE_(f) f("\xf0\xad", 0xf0adu)  /* U+E06C ? */
#define SJISLIT_TABLE_(f) f("\xf0\xae", 0xf0aeu)  /* U+E06D ? */
#define SJISLIT_TABLE_(f) f("\xf0\xaf", 0xf0afu)  /* U+E06E ? */
#define SJISLIT_TABLE_(f) f("\xf0\xb0", 0xf0b0u)  /* U+E06F ? */
#define SJISLIT_TABLE_(f) f("\xf0\xb1", 0xf0b1u)  /* U+E070 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xb2", 0xf0b2u)  /* U+E071 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xb3", 0xf0b3u)  /* U+E072 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xb4", 0xf0b4u)  /* U+E073 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xb5", 0xf0b5u)  /* U+E074 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xb6", 0xf0b6u)  /* U+E075 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xb7", 0xf0b7u)  /* U+E076 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xb8", 0xf0b8u)  /* U+E077 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xb9", 0xf0b9u)  /* U+E078 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xba", 0xf0bau)  /* U+E079 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xbb", 0xf0bbu)  /* U+E07A ? */
#define SJISLIT_TABLE_(f) f("\xf0\xbc", 0xf0bcu)  /* U+E07B ? */
#define SJISLIT_TABLE_(f) f("\xf0\xbd", 0xf0bdu)  /* U+E07C ? */
#define SJISLIT_TABLE_(f) f("\xf0\xbe", 0xf0beu)  /* U+E07D ? */
#define SJISLIT_TABLE_(f) f("\xf0\xbf", 0xf0bfu)  /* U+E07E ? */
#define SJISLIT_TABLE_(f) f("\xf0\xc0", 0xf0c0u)  /* U+E07F ? */
#define SJISLIT_TABLE_(f) f("\xf0\xc1", 0xf0c1u)  /* U+E080 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xc2", 0xf0c2u)  /* U+E081 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xc3", 0xf0c3u)  /* U+E082 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xc4", 0xf0c4u)  /* U+E083 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xc5", 0xf0c5u)  /* U+E084 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xc6", 0xf0c6u)  /* U+E085 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xc7", 0xf0c7u)  /* U+E086 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xc8", 0xf0c8u)  /* U+E087 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xc9", 0xf0c9u)  /* U+E088 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xca", 0xf0cau)  /* U+E089 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xcb", 0xf0cbu)  /* U+E08A ? */
#define SJISLIT_TABLE_(f) f("\xf0\xcc", 0xf0ccu)  /* U+E08B ? */
#define SJISLIT_TABLE_(f) f("\xf0\xcd", 0xf0cdu)  /* U+E08C ? */
#define SJISLIT_TABLE_(f) f("\xf0\xce", 0xf0ceu)  /* U+E08D ? */
#define SJISLIT_TABLE_(f) f("\xf0\xcf", 0xf0cfu)  /* U+E08E ? */
#define SJISLIT_TABLE_(f) f("\xf0\xd0", 0xf0d0u)  /* U+E08F ? */
#define SJISLIT_TABLE_(f) f("\xf0\xd1", 0xf0d1u)  /* U+E090 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xd2", 0xf0d2u)  /* U+E091 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xd3", 0xf0d3u)  /* U+E092 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xd4", 0xf0d4u)  /* U+E093 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xd5", 0xf0d5u)  /* U+E094 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xd6", 0xf0d6u)  /* U+E095 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xd7", 0xf0d7u)  /* U+E096 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xd8", 0xf0d8u)  /* U+E097 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xd9", 0xf0d9u)  /* U+E098 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xda", 0xf0dau)  /* U+E099 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xdb", 0xf0dbu)  /* U+E09A ? */
#define SJISLIT_TABLE_(f) f("\xf0\xdc", 0xf0dcu)  /* U+E09B ? */
#define SJISLIT_TABLE_(f) f("\xf0\xdd", 0xf0ddu)  /* U+E09C ? */
#define SJISLIT_TABLE_(f) f("\xf0\xde", 0xf0deu)  /* U+E09D ? */
#define SJISLIT_TABLE_(f) f("\xf0\xdf", 0xf0dfu)  /* U+E09E ? */
#define SJISLIT_TABLE_(f) f("\xf0\xe0", 0xf0e0u)  /* U+E09F ? */
#define SJISLIT_TABLE_(f) f("\xf0\xe1", 0xf0e1u)  /* U+E0A0 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xe2", 0xf0e2u)  /* U+E0A1 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xe3", 0xf0e3u)  /* U+E0A2 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xe4", 0xf0e4u)  /* U+E0A3 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xe5", 0xf0e5u)  /* U+E0A4 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xe6", 0xf0e6u)  /* U+E0A5 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xe7", 0xf0e7u)  /* U+E0A6 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xe8", 0xf0e8u)  /* U+E0A7 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xe9", 0xf0e9u)  /* U+E0A8 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xea", 0xf0eau)  /* U+E0A9 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xeb", 0xf0ebu)  /* U+E0AA ? */
#define SJISLIT_TABLE_(f) f("\xf0\xec", 0xf0ecu)  /* U+E0AB ? */
#define SJISLIT_TABLE_(f) f("\xf0\xed", 0xf0edu)  /* U+E0AC ? */
#define SJISLIT_TABLE_(f) f("\xf0\xee", 0xf0eeu)  /* U+E0AD ? */
#define SJISLIT_TABLE_(f) f("\xf0\xef", 0xf0efu)  /* U+E0AE ? */
#define SJISLIT_TABLE_(f) f("\xf0\xf0", 0xf0f0u)  /* U+E0AF ? */
#define SJISLIT_TABLE_(f) f("\xf0\xf1", 0xf0f1u)  /* U+E0B0 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xf2", 0xf0f2u)  /* U+E0B1 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xf3", 0xf0f3u)  /* U+E0B2 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xf4", 0xf0f4u)  /* U+E0B3 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xf5", 0xf0f5u)  /* U+E0B4 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xf6", 0xf0f6u)  /* U+E0B5 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xf7", 0xf0f7u)  /* U+E0B6 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xf8", 0xf0f8u)  /* U+E0B7 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xf9", 0xf0f9u)  /* U+E0B8 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xfa", 0xf0fau)  /* U+E0B9 ? */
#define SJISLIT_TABLE_(f) f("\xf0\xfb", 0xf0fbu)  /* U+E0BA ? */
#define SJISLIT_TABLE_(f) f("\xf0\xfc", 0xf0fcu)  /* U+E0BB ? */
#define SJISLIT_TABLE_(f) f("\xf1\x40", 0xf140u)  /* U+E0BC ? */
#define SJISLIT_TABLE_(f) f("\xf1\x41", 0xf141u)  /* U+E0BD ? */
#define SJISLIT_TABLE_(f) f("\xf1\x42", 0xf142u)  /* U+E0BE ? */
#define SJISLIT_TABLE_(f) f("\xf1\x43", 0xf143u)  /* U+E0BF ? */
#define SJISLIT_TABLE_(f) f("\xf1\x44", 0xf144u)  /* U+E0C0 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x45", 0xf145u)  /* U+E0C1 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x46", 0xf146u)  /* U+E0C2 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x47", 0xf147u)  /* U+E0C3 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x48", 0xf148u)  /* U+E0C4 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x49", 0xf149u)  /* U+E0C5 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x4a", 0xf14au)  /* U+E0C6 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x4b", 0xf14bu)  /* U+E0C7 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x4c", 0xf14cu)  /* U+E0C8 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x4d", 0xf14du)  /* U+E0C9 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x4e", 0xf14eu)  /* U+E0CA ? */
#define SJISLIT_TABLE_(f) f("\xf1\x4f", 0xf14fu)  /* U+E0CB ? */
#define SJISLIT_TABLE_(f) f("\xf1\x50", 0xf150u)  /* U+E0CC ? */
#define SJISLIT_TABLE_(f) f("\xf1\x51", 0xf151u)  /* U+E0CD ? */
#define SJISLIT_TABLE_(f) f("\xf1\x52", 0xf152u)  /* U+E0CE ? */
#define SJISLIT_TABLE_(f) f("\xf1\x53", 0xf153u)  /* U+E0CF ? */
#define SJISLIT_TABLE_(f) f("\xf1\x54", 0xf154u)  /* U+E0D0 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x55", 0xf155u)  /* U+E0D1 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x56", 0xf156u)  /* U+E0D2 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x57", 0xf157u)  /* U+E0D3 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x58", 0xf158u)  /* U+E0D4 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x59", 0xf159u)  /* U+E0D5 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x5a", 0xf15au)  /* U+E0D6 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x5b", 0xf15bu)  /* U+E0D7 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x5c", 0xf15cu)  /* U+E0D8 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x5d", 0xf15du)  /* U+E0D9 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x5e", 0xf15eu)  /* U+E0DA ? */
#define SJISLIT_TABLE_(f) f("\xf1\x5f", 0xf15fu)  /* U+E0DB ? */
#define SJISLIT_TABLE_(f) f("\xf1\x60", 0xf160u)  /* U+E0DC ? */
#define SJISLIT_TABLE_(f) f("\xf1\x61", 0xf161u)  /* U+E0DD ? */
#define SJISLIT_TABLE_(f) f("\xf1\x62", 0xf162u)  /* U+E0DE ? */
#define SJISLIT_TABLE_(f) f("\xf1\x63", 0xf163u)  /* U+E0DF ? */
#define SJISLIT_TABLE_(f) f("\xf1\x64", 0xf164u)  /* U+E0E0 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x65", 0xf165u)  /* U+E0E1 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x66", 0xf166u)  /* U+E0E2 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x67", 0xf167u)  /* U+E0E3 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x68", 0xf168u)  /* U+E0E4 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x69", 0xf169u)  /* U+E0E5 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x6a", 0xf16au)  /* U+E0E6 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x6b", 0xf16bu)  /* U+E0E7 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x6c", 0xf16cu)  /* U+E0E8 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x6d", 0xf16du)  /* U+E0E9 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x6e", 0xf16eu)  /* U+E0EA ? */
#define SJISLIT_TABLE_(f) f("\xf1\x6f", 0xf16fu)  /* U+E0EB ? */
#define SJISLIT_TABLE_(f) f("\xf1\x70", 0xf170u)  /* U+E0EC ? */
#define SJISLIT_TABLE_(f) f("\xf1\x71", 0xf171u)  /* U+E0ED ? */
#define SJISLIT_TABLE_(f) f("\xf1\x72", 0xf172u)  /* U+E0EE ? */
#define SJISLIT_TABLE_(f) f("\xf1\x73", 0xf173u)  /* U+E0EF ? */
#define SJISLIT_TABLE_(f) f("\xf1\x74", 0xf174u)  /* U+E0F0 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x75", 0xf175u)  /* U+E0F1 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x76", 0xf176u)  /* U+E0F2 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x77", 0xf177u)  /* U+E0F3 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x78", 0xf178u)  /* U+E0F4 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x79", 0xf179u)  /* U+E0F5 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x7a", 0xf17au)  /* U+E0F6 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x7b", 0xf17bu)  /* U+E0F7 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x7c", 0xf17cu)  /* U+E0F8 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x7d", 0xf17du)  /* U+E0F9 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x7e", 0xf17eu)  /* U+E0FA ? */
#define SJISLIT_TABLE_(f) f("\xf1\x80", 0xf180u)  /* U+E0FB ? */
#define SJISLIT_TABLE_(f) f("\xf1\x81", 0xf181u)  /* U+E0FC ? */
#define SJISLIT_TABLE_(f) f("\xf1\x82", 0xf182u)  /* U+E0FD ? */
#define SJISLIT_TABLE_(f) f("\xf1\x83", 0xf183u)  /* U+E0FE ? */
#define SJISLIT_TABLE_(f) f("\xf1\x84", 0xf184u)  /* U+E0FF ? */
#define SJISLIT_TABLE_(f) f("\xf1\x85", 0xf185u)  /* U+E100 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x86", 0xf186u)  /* U+E101 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x87", 0xf187u)  /* U+E102 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x88", 0xf188u)  /* U+E103 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x89", 0xf189u)  /* U+E104 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x8a", 0xf18au)  /* U+E105 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x8b", 0xf18bu)  /* U+E106 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x8c", 0xf18cu)  /* U+E107 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x8d", 0xf18du)  /* U+E108 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x8e", 0xf18eu)  /* U+E109 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x8f", 0xf18fu)  /* U+E10A ? */
#define SJISLIT_TABLE_(f) f("\xf1\x90", 0xf190u)  /* U+E10B ? */
#define SJISLIT_TABLE_(f) f("\xf1\x91", 0xf191u)  /* U+E10C ? */
#define SJISLIT_TABLE_(f) f("\xf1\x92", 0xf192u)  /* U+E10D ? */
#define SJISLIT_TABLE_(f) f("\xf1\x93", 0xf193u)  /* U+E10E ? */
#define SJISLIT_TABLE_(f) f("\xf1\x94", 0xf194u)  /* U+E10F ? */
#define SJISLIT_TABLE_(f) f("\xf1\x95", 0xf195u)  /* U+E110 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x96", 0xf196u)  /* U+E111 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x97", 0xf197u)  /* U+E112 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x98", 0xf198u)  /* U+E113 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x99", 0xf199u)  /* U+E114 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x9a", 0xf19au)  /* U+E115 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x9b", 0xf19bu)  /* U+E116 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x9c", 0xf19cu)  /* U+E117 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x9d", 0xf19du)  /* U+E118 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x9e", 0xf19eu)  /* U+E119 ? */
#define SJISLIT_TABLE_(f) f("\xf1\x9f", 0xf19fu)  /* U+E11A ? */
#define SJISLIT_TABLE_(f) f("\xf1\xa0", 0xf1a0u)  /* U+E11B ? */
#define SJISLIT_TABLE_(f) f("\xf1\xa1", 0xf1a1u)  /* U+E11C ? */
#define SJISLIT_TABLE_(f) f("\xf1\xa2", 0xf1a2u)  /* U+E11D ? */
#define SJISLIT_TABLE_(f) f("\xf1\xa3", 0xf1a3u)  /* U+E11E ? */
#define SJISLIT_TABLE_(f) f("\xf1\xa4", 0xf1a4u)  /* U+E11F ? */
#define SJISLIT_TABLE_(f) f("\xf1\xa5", 0xf1a5u)  /* U+E120 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xa6", 0xf1a6u)  /* U+E121 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xa7", 0xf1a7u)  /* U+E122 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xa8", 0xf1a8u)  /* U+E123 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xa9", 0xf1a9u)  /* U+E124 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xaa", 0xf1aau)  /* U+E125 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xab", 0xf1abu)  /* U+E126 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xac", 0xf1acu)  /* U+E127 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xad", 0xf1adu)  /* U+E128 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xae", 0xf1aeu)  /* U+E129 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xaf", 0xf1afu)  /* U+E12A ? */
#define SJISLIT_TABLE_(f) f("\xf1\xb0", 0xf1b0u)  /* U+E12B ? */
#define SJISLIT_TABLE_(f) f("\xf1\xb1", 0xf1b1u)  /* U+E12C ? */
#define SJISLIT_TABLE_(f) f("\xf1\xb2", 0xf1b2u)  /* U+E12D ? */
#define SJISLIT_TABLE_(f) f("\xf1\xb3", 0xf1b3u)  /* U+E12E ? */
#define SJISLIT_TABLE_(f) f("\xf1\xb4", 0xf1b4u)  /* U+E12F ? */
#define SJISLIT_TABLE_(f) f("\xf1\xb5", 0xf1b5u)  /* U+E130 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xb6", 0xf1b6u)  /* U+E131 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xb7", 0xf1b7u)  /* U+E132 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xb8", 0xf1b8u)  /* U+E133 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xb9", 0xf1b9u)  /* U+E134 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xba", 0xf1bau)  /* U+E135 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xbb", 0xf1bbu)  /* U+E136 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xbc", 0xf1bcu)  /* U+E137 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xbd", 0xf1bdu)  /* U+E138 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xbe", 0xf1beu)  /* U+E139 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xbf", 0xf1bfu)  /* U+E13A ? */
#define SJISLIT_TABLE_(f) f("\xf1\xc0", 0xf1c0u)  /* U+E13B ? */
#define SJISLIT_TABLE_(f) f("\xf1\xc1", 0xf1c1u)  /* U+E13C ? */
#define SJISLIT_TABLE_(f) f("\xf1\xc2", 0xf1c2u)  /* U+E13D ? */
#define SJISLIT_TABLE_(f) f("\xf1\xc3", 0xf1c3u)  /* U+E13E ? */
#define SJISLIT_TABLE_(f) f("\xf1\xc4", 0xf1c4u)  /* U+E13F ? */
#define SJISLIT_TABLE_(f) f("\xf1\xc5", 0xf1c5u)  /* U+E140 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xc6", 0xf1c6u)  /* U+E141 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xc7", 0xf1c7u)  /* U+E142 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xc8", 0xf1c8u)  /* U+E143 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xc9", 0xf1c9u)  /* U+E144 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xca", 0xf1cau)  /* U+E145 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xcb", 0xf1cbu)  /* U+E146 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xcc", 0xf1ccu)  /* U+E147 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xcd", 0xf1cdu)  /* U+E148 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xce", 0xf1ceu)  /* U+E149 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xcf", 0xf1cfu)  /* U+E14A ? */
#define SJISLIT_TABLE_(f) f("\xf1\xd0", 0xf1d0u)  /* U+E14B ? */
#define SJISLIT_TABLE_(f) f("\xf1\xd1", 0xf1d1u)  /* U+E14C ? */
#define SJISLIT_TABLE_(f) f("\xf1\xd2", 0xf1d2u)  /* U+E14D ? */
#define SJISLIT_TABLE_(f) f("\xf1\xd3", 0xf1d3u)  /* U+E14E ? */
#define SJISLIT_TABLE_(f) f("\xf1\xd4", 0xf1d4u)  /* U+E14F ? */
#define SJISLIT_TABLE_(f) f("\xf1\xd5", 0xf1d5u)  /* U+E150 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xd6", 0xf1d6u)  /* U+E151 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xd7", 0xf1d7u)  /* U+E152 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xd8", 0xf1d8u)  /* U+E153 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xd9", 0xf1d9u)  /* U+E154 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xda", 0xf1dau)  /* U+E155 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xdb", 0xf1dbu)  /* U+E156 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xdc", 0xf1dcu)  /* U+E157 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xdd", 0xf1ddu)  /* U+E158 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xde", 0xf1deu)  /* U+E159 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xdf", 0xf1dfu)  /* U+E15A ? */
#define SJISLIT_TABLE_(f) f("\xf1\xe0", 0xf1e0u)  /* U+E15B ? */
#define SJISLIT_TABLE_(f) f("\xf1\xe1", 0xf1e1u)  /* U+E15C ? */
#define SJISLIT_TABLE_(f) f("\xf1\xe2", 0xf1e2u)  /* U+E15D ? */
#define SJISLIT_TABLE_(f) f("\xf1\xe3", 0xf1e3u)  /* U+E15E ? */
#define SJISLIT_TABLE_(f) f("\xf1\xe4", 0xf1e4u)  /* U+E15F ? */
#define SJISLIT_TABLE_(f) f("\xf1\xe5", 0xf1e5u)  /* U+E160 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xe6", 0xf1e6u)  /* U+E161 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xe7", 0xf1e7u)  /* U+E162 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xe8", 0xf1e8u)  /* U+E163 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xe9", 0xf1e9u)  /* U+E164 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xea", 0xf1eau)  /* U+E165 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xeb", 0xf1ebu)  /* U+E166 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xec", 0xf1ecu)  /* U+E167 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xed", 0xf1edu)  /* U+E168 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xee", 0xf1eeu)  /* U+E169 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xef", 0xf1efu)  /* U+E16A ? */
#define SJISLIT_TABLE_(f) f("\xf1\xf0", 0xf1f0u)  /* U+E16B ? */
#define SJISLIT_TABLE_(f) f("\xf1\xf1", 0xf1f1u)  /* U+E16C ? */
#define SJISLIT_TABLE_(f) f("\xf1\xf2", 0xf1f2u)  /* U+E16D ? */
#define SJISLIT_TABLE_(f) f("\xf1\xf3", 0xf1f3u)  /* U+E16E ? */
#define SJISLIT_TABLE_(f) f("\xf1\xf4", 0xf1f4u)  /* U+E16F ? */
#define SJISLIT_TABLE_(f) f("\xf1\xf5", 0xf1f5u)  /* U+E170 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xf6", 0xf1f6u)  /* U+E171 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xf7", 0xf1f7u)  /* U+E172 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xf8", 0xf1f8u)  /* U+E173 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xf9", 0xf1f9u)  /* U+E174 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xfa", 0xf1fau)  /* U+E175 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xfb", 0xf1fbu)  /* U+E176 ? */
#define SJISLIT_TABLE_(f) f("\xf1\xfc", 0xf1fcu)  /* U+E177 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x40", 0xf240u)  /* U+E178 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x41", 0xf241u)  /* U+E179 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x42", 0xf242u)  /* U+E17A ? */
#define SJISLIT_TABLE_(f) f("\xf2\x43", 0xf243u)  /* U+E17B ? */
#define SJISLIT_TABLE_(f) f("\xf2\x44", 0xf244u)  /* U+E17C ? */
#define SJISLIT_TABLE_(f) f("\xf2\x45", 0xf245u)  /* U+E17D ? */
#define SJISLIT_TABLE_(f) f("\xf2\x46", 0xf246u)  /* U+E17E ? */
#define SJISLIT_TABLE_(f) f("\xf2\x47", 0xf247u)  /* U+E17F ? */
#define SJISLIT_TABLE_(f) f("\xf2\x48", 0xf248u)  /* U+E180 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x49", 0xf249u)  /* U+E181 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x4a", 0xf24au)  /* U+E182 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x4b", 0xf24bu)  /* U+E183 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x4c", 0xf24cu)  /* U+E184 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x4d", 0xf24du)  /* U+E185 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x4e", 0xf24eu)  /* U+E186 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x4f", 0xf24fu)  /* U+E187 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x50", 0xf250u)  /* U+E188 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x51", 0xf251u)  /* U+E189 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x52", 0xf252u)  /* U+E18A ? */
#define SJISLIT_TABLE_(f) f("\xf2\x53", 0xf253u)  /* U+E18B ? */
#define SJISLIT_TABLE_(f) f("\xf2\x54", 0xf254u)  /* U+E18C ? */
#define SJISLIT_TABLE_(f) f("\xf2\x55", 0xf255u)  /* U+E18D ? */
#define SJISLIT_TABLE_(f) f("\xf2\x56", 0xf256u)  /* U+E18E ? */
#define SJISLIT_TABLE_(f) f("\xf2\x57", 0xf257u)  /* U+E18F ? */
#define SJISLIT_TABLE_(f) f("\xf2\x58", 0xf258u)  /* U+E190 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x59", 0xf259u)  /* U+E191 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x5a", 0xf25au)  /* U+E192 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x5b", 0xf25bu)  /* U+E193 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x5c", 0xf25cu)  /* U+E194 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x5d", 0xf25du)  /* U+E195 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x5e", 0xf25eu)  /* U+E196 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x5f", 0xf25fu)  /* U+E197 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x60", 0xf260u)  /* U+E198 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x61", 0xf261u)  /* U+E199 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x62", 0xf262u)  /* U+E19A ? */
#define SJISLIT_TABLE_(f) f("\xf2\x63", 0xf263u)  /* U+E19B ? */
#define SJISLIT_TABLE_(f) f("\xf2\x64", 0xf264u)  /* U+E19C ? */
#define SJISLIT_TABLE_(f) f("\xf2\x65", 0xf265u)  /* U+E19D ? */
#define SJISLIT_TABLE_(f) f("\xf2\x66", 0xf266u)  /* U+E19E ? */
#define SJISLIT_TABLE_(f) f("\xf2\x67", 0xf267u)  /* U+E19F ? */
#define SJISLIT_TABLE_(f) f("\xf2\x68", 0xf268u)  /* U+E1A0 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x69", 0xf269u)  /* U+E1A1 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x6a", 0xf26au)  /* U+E1A2 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x6b", 0xf26bu)  /* U+E1A3 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x6c", 0xf26cu)  /* U+E1A4 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x6d", 0xf26du)  /* U+E1A5 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x6e", 0xf26eu)  /* U+E1A6 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x6f", 0xf26fu)  /* U+E1A7 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x70", 0xf270u)  /* U+E1A8 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x71", 0xf271u)  /* U+E1A9 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x72", 0xf272u)  /* U+E1AA ? */
#define SJISLIT_TABLE_(f) f("\xf2\x73", 0xf273u)  /* U+E1AB ? */
#define SJISLIT_TABLE_(f) f("\xf2\x74", 0xf274u)  /* U+E1AC ? */
#define SJISLIT_TABLE_(f) f("\xf2\x75", 0xf275u)  /* U+E1AD ? */
#define SJISLIT_TABLE_(f) f("\xf2\x76", 0xf276u)  /* U+E1AE ? */
#define SJISLIT_TABLE_(f) f("\xf2\x77", 0xf277u)  /* U+E1AF ? */
#define SJISLIT_TABLE_(f) f("\xf2\x78", 0xf278u)  /* U+E1B0 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x79", 0xf279u)  /* U+E1B1 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x7a", 0xf27au)  /* U+E1B2 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x7b", 0xf27bu)  /* U+E1B3 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x7c", 0xf27cu)  /* U+E1B4 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x7d", 0xf27du)  /* U+E1B5 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x7e", 0xf27eu)  /* U+E1B6 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x80", 0xf280u)  /* U+E1B7 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x81", 0xf281u)  /* U+E1B8 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x82", 0xf282u)  /* U+E1B9 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x83", 0xf283u)  /* U+E1BA ? */
#define SJISLIT_TABLE_(f) f("\xf2\x84", 0xf284u)  /* U+E1BB ? */
#define SJISLIT_TABLE_(f) f("\xf2\x85", 0xf285u)  /* U+E1BC ? */
#define SJISLIT_TABLE_(f) f("\xf2\x86", 0xf286u)  /* U+E1BD ? */
#define SJISLIT_TABLE_(f) f("\xf2\x87", 0xf287u)  /* U+E1BE ? */
#define SJISLIT_TABLE_(f) f("\xf2\x88", 0xf288u)  /* U+E1BF ? */
#define SJISLIT_TABLE_(f) f("\xf2\x89", 0xf289u)  /* U+E1C0 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x8a", 0xf28au)  /* U+E1C1 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x8b", 0xf28bu)  /* U+E1C2 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x8c", 0xf28cu)  /* U+E1C3 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x8d", 0xf28du)  /* U+E1C4 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x8e", 0xf28eu)  /* U+E1C5 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x8f", 0xf28fu)  /* U+E1C6 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x90", 0xf290u)  /* U+E1C7 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x91", 0xf291u)  /* U+E1C8 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x92", 0xf292u)  /* U+E1C9 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x93", 0xf293u)  /* U+E1CA ? */
#define SJISLIT_TABLE_(f) f("\xf2\x94", 0xf294u)  /* U+E1CB ? */
#define SJISLIT_TABLE_(f) f("\xf2\x95", 0xf295u)  /* U+E1CC ? */
#define SJISLIT_TABLE_(f) f("\xf2\x96", 0xf296u)  /* U+E1CD ? */
#define SJISLIT_TABLE_(f) f("\xf2\x97", 0xf297u)  /* U+E1CE ? */
#define SJISLIT_TABLE_(f) f("\xf2\x98", 0xf298u)  /* U+E1CF ? */
#define SJISLIT_TABLE_(f) f("\xf2\x99", 0xf299u)  /* U+E1D0 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x9a", 0xf29au)  /* U+E1D1 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x9b", 0xf29bu)  /* U+E1D2 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x9c", 0xf29cu)  /* U+E1D3 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x9d", 0xf29du)  /* U+E1D4 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x9e", 0xf29eu)  /* U+E1D5 ? */
#define SJISLIT_TABLE_(f) f("\xf2\x9f", 0xf29fu)  /* U+E1D6 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xa0", 0xf2a0u)  /* U+E1D7 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xa1", 0xf2a1u)  /* U+E1D8 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xa2", 0xf2a2u)  /* U+E1D9 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xa3", 0xf2a3u)  /* U+E1DA ? */
#define SJISLIT_TABLE_(f) f("\xf2\xa4", 0xf2a4u)  /* U+E1DB ? */
#define SJISLIT_TABLE_(f) f("\xf2\xa5", 0xf2a5u)  /* U+E1DC ? */
#define SJISLIT_TABLE_(f) f("\xf2\xa6", 0xf2a6u)  /* U+E1DD ? */
#define SJISLIT_TABLE_(f) f("\xf2\xa7", 0xf2a7u)  /* U+E1DE ? */
#define SJISLIT_TABLE_(f) f("\xf2\xa8", 0xf2a8u)  /* U+E1DF ? */
#define SJISLIT_TABLE_(f) f("\xf2\xa9", 0xf2a9u)  /* U+E1E0 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xaa", 0xf2aau)  /* U+E1E1 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xab", 0xf2abu)  /* U+E1E2 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xac", 0xf2acu)  /* U+E1E3 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xad", 0xf2adu)  /* U+E1E4 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xae", 0xf2aeu)  /* U+E1E5 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xaf", 0xf2afu)  /* U+E1E6 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xb0", 0xf2b0u)  /* U+E1E7 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xb1", 0xf2b1u)  /* U+E1E8 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xb2", 0xf2b2u)  /* U+E1E9 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xb3", 0xf2b3u)  /* U+E1EA ? */
#define SJISLIT_TABLE_(f) f("\xf2\xb4", 0xf2b4u)  /* U+E1EB ? */
#define SJISLIT_TABLE_(f) f("\xf2\xb5", 0xf2b5u)  /* U+E1EC ? */
#define SJISLIT_TABLE_(f) f("\xf2\xb6", 0xf2b6u)  /* U+E1ED ? */
#define SJISLIT_TABLE_(f) f("\xf2\xb7", 0xf2b7u)  /* U+E1EE ? */
#define SJISLIT_TABLE_(f) f("\xf2\xb8", 0xf2b8u)  /* U+E1EF ? */
#define SJISLIT_TABLE_(f) f("\xf2\xb9", 0xf2b9u)  /* U+E1F0 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xba", 0xf2bau)  /* U+E1F1 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xbb", 0xf2bbu)  /* U+E1F2 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xbc", 0xf2bcu)  /* U+E1F3 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xbd", 0xf2bdu)  /* U+E1F4 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xbe", 0xf2beu)  /* U+E1F5 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xbf", 0xf2bfu)  /* U+E1F6 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xc0", 0xf2c0u)  /* U+E1F7 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xc1", 0xf2c1u)  /* U+E1F8 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xc2", 0xf2c2u)  /* U+E1F9 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xc3", 0xf2c3u)  /* U+E1FA ? */
#define SJISLIT_TABLE_(f) f("\xf2\xc4", 0xf2c4u)  /* U+E1FB ? */
#define SJISLIT_TABLE_(f) f("\xf2\xc5", 0xf2c5u)  /* U+E1FC ? */
#define SJISLIT_TABLE_(f) f("\xf2\xc6", 0xf2c6u)  /* U+E1FD ? */
#define SJISLIT_TABLE_(f) f("\xf2\xc7", 0xf2c7u)  /* U+E1FE ? */
#define SJISLIT_TABLE_(f) f("\xf2\xc8", 0xf2c8u)  /* U+E1FF ? */
#define SJISLIT_TABLE_(f) f("\xf2\xc9", 0xf2c9u)  /* U+E200 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xca", 0xf2cau)  /* U+E201 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xcb", 0xf2cbu)  /* U+E202 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xcc", 0xf2ccu)  /* U+E203 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xcd", 0xf2cdu)  /* U+E204 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xce", 0xf2ceu)  /* U+E205 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xcf", 0xf2cfu)  /* U+E206 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xd0", 0xf2d0u)  /* U+E207 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xd1", 0xf2d1u)  /* U+E208 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xd2", 0xf2d2u)  /* U+E209 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xd3", 0xf2d3u)  /* U+E20A ? */
#define SJISLIT_TABLE_(f) f("\xf2\xd4", 0xf2d4u)  /* U+E20B ? */
#define SJISLIT_TABLE_(f) f("\xf2\xd5", 0xf2d5u)  /* U+E20C ? */
#define SJISLIT_TABLE_(f) f("\xf2\xd6", 0xf2d6u)  /* U+E20D ? */
#define SJISLIT_TABLE_(f) f("\xf2\xd7", 0xf2d7u)  /* U+E20E ? */
#define SJISLIT_TABLE_(f) f("\xf2\xd8", 0xf2d8u)  /* U+E20F ? */
#define SJISLIT_TABLE_(f) f("\xf2\xd9", 0xf2d9u)  /* U+E210 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xda", 0xf2dau)  /* U+E211 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xdb", 0xf2dbu)  /* U+E212 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xdc", 0xf2dcu)  /* U+E213 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xdd", 0xf2ddu)  /* U+E214 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xde", 0xf2deu)  /* U+E215 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xdf", 0xf2dfu)  /* U+E216 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xe0", 0xf2e0u)  /* U+E217 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xe1", 0xf2e1u)  /* U+E218 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xe2", 0xf2e2u)  /* U+E219 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xe3", 0xf2e3u)  /* U+E21A ? */
#define SJISLIT_TABLE_(f) f("\xf2\xe4", 0xf2e4u)  /* U+E21B ? */
#define SJISLIT_TABLE_(f) f("\xf2\xe5", 0xf2e5u)  /* U+E21C ? */
#define SJISLIT_TABLE_(f) f("\xf2\xe6", 0xf2e6u)  /* U+E21D ? */
#define SJISLIT_TABLE_(f) f("\xf2\xe7", 0xf2e7u)  /* U+E21E ? */
#define SJISLIT_TABLE_(f) f("\xf2\xe8", 0xf2e8u)  /* U+E21F ? */
#define SJISLIT_TABLE_(f) f("\xf2\xe9", 0xf2e9u)  /* U+E220 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xea", 0xf2eau)  /* U+E221 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xeb", 0xf2ebu)  /* U+E222 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xec", 0xf2ecu)  /* U+E223 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xed", 0xf2edu)  /* U+E224 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xee", 0xf2eeu)  /* U+E225 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xef", 0xf2efu)  /* U+E226 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xf0", 0xf2f0u)  /* U+E227 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xf1", 0xf2f1u)  /* U+E228 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xf2", 0xf2f2u)  /* U+E229 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xf3", 0xf2f3u)  /* U+E22A ? */
#define SJISLIT_TABLE_(f) f("\xf2\xf4", 0xf2f4u)  /* U+E22B ? */
#define SJISLIT_TABLE_(f) f("\xf2\xf5", 0xf2f5u)  /* U+E22C ? */
#define SJISLIT_TABLE_(f) f("\xf2\xf6", 0xf2f6u)  /* U+E22D ? */
#define SJISLIT_TABLE_(f) f("\xf2\xf7", 0xf2f7u)  /* U+E22E ? */
#define SJISLIT_TABLE_(f) f("\xf2\xf8", 0xf2f8u)  /* U+E22F ? */
#define SJISLIT_TABLE_(f) f("\xf2\xf9", 0xf2f9u)  /* U+E230 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xfa", 0xf2fau)  /* U+E231 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xfb", 0xf2fbu)  /* U+E232 ? */
#define SJISLIT_TABLE_(f) f("\xf2\xfc", 0xf2fcu)  /* U+E233 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x40", 0xf340u)  /* U+E234 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x41", 0xf341u)  /* U+E235 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x42", 0xf342u)  /* U+E236 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x43", 0xf343u)  /* U+E237 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x44", 0xf344u)  /* U+E238 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x45", 0xf345u)  /* U+E239 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x46", 0xf346u)  /* U+E23A ? */
#define SJISLIT_TABLE_(f) f("\xf3\x47", 0xf347u)  /* U+E23B ? */
#define SJISLIT_TABLE_(f) f("\xf3\x48", 0xf348u)  /* U+E23C ? */
#define SJISLIT_TABLE_(f) f("\xf3\x49", 0xf349u)  /* U+E23D ? */
#define SJISLIT_TABLE_(f) f("\xf3\x4a", 0xf34au)  /* U+E23E ? */
#define SJISLIT_TABLE_(f) f("\xf3\x4b", 0xf34bu)  /* U+E23F ? */
#define SJISLIT_TABLE_(f) f("\xf3\x4c", 0xf34cu)  /* U+E240 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x4d", 0xf34du)  /* U+E241 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x4e", 0xf34eu)  /* U+E242 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x4f", 0xf34fu)  /* U+E243 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x50", 0xf350u)  /* U+E244 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x51", 0xf351u)  /* U+E245 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x52", 0xf352u)  /* U+E246 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x53", 0xf353u)  /* U+E247 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x54", 0xf354u)  /* U+E248 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x55", 0xf355u)  /* U+E249 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x56", 0xf356u)  /* U+E24A ? */
#define SJISLIT_TABLE_(f) f("\xf3\x57", 0xf357u)  /* U+E24B ? */
#define SJISLIT_TABLE_(f) f("\xf3\x58", 0xf358u)  /* U+E24C ? */
#define SJISLIT_TABLE_(f) f("\xf3\x59", 0xf359u)  /* U+E24D ? */
#define SJISLIT_TABLE_(f) f("\xf3\x5a", 0xf35au)  /* U+E24E ? */
#define SJISLIT_TABLE_(f) f("\xf3\x5b", 0xf35bu)  /* U+E24F ? */
#define SJISLIT_TABLE_(f) f("\xf3\x5c", 0xf35cu)  /* U+E250 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x5d", 0xf35du)  /* U+E251 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x5e", 0xf35eu)  /* U+E252 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x5f", 0xf35fu)  /* U+E253 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x60", 0xf360u)  /* U+E254 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x61", 0xf361u)  /* U+E255 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x62", 0xf362u)  /* U+E256 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x63", 0xf363u)  /* U+E257 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x64", 0xf364u)  /* U+E258 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x65", 0xf365u)  /* U+E259 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x66", 0xf366u)  /* U+E25A ? */
#define SJISLIT_TABLE_(f) f("\xf3\x67", 0xf367u)  /* U+E25B ? */
#define SJISLIT_TABLE_(f) f("\xf3\x68", 0xf368u)  /* U+E25C ? */
#define SJISLIT_TABLE_(f) f("\xf3\x69", 0xf369u)  /* U+E25D ? */
#define SJISLIT_TABLE_(f) f("\xf3\x6a", 0xf36au)  /* U+E25E ? */
#define SJISLIT_TABLE_(f) f("\xf3\x6b", 0xf36bu)  /* U+E25F ? */
#define SJISLIT_TABLE_(f) f("\xf3\x6c", 0xf36cu)  /* U+E260 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x6d", 0xf36du)  /* U+E261 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x6e", 0xf36eu)  /* U+E262 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x6f", 0xf36fu)  /* U+E263 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x70", 0xf370u)  /* U+E264 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x71", 0xf371u)  /* U+E265 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x72", 0xf372u)  /* U+E266 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x73", 0xf373u)  /* U+E267 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x74", 0xf374u)  /* U+E268 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x75", 0xf375u)  /* U+E269 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x76", 0xf376u)  /* U+E26A ? */
#define SJISLIT_TABLE_(f) f("\xf3\x77", 0xf377u)  /* U+E26B ? */
#define SJISLIT_TABLE_(f) f("\xf3\x78", 0xf378u)  /* U+E26C ? */
#define SJISLIT_TABLE_(f) f("\xf3\x79", 0xf379u)  /* U+E26D ? */
#define SJISLIT_TABLE_(f) f("\xf3\x7a", 0xf37au)  /* U+E26E ? */
#define SJISLIT_TABLE_(f) f("\xf3\x7b", 0xf37bu)  /* U+E26F ? */
#define SJISLIT_TABLE_(f) f("\xf3\x7c", 0xf37cu)  /* U+E270 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x7d", 0xf37du)  /* U+E271 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x7e", 0xf37eu)  /* U+E272 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x80", 0xf380u)  /* U+E273 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x81", 0xf381u)  /* U+E274 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x82", 0xf382u)  /* U+E275 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x83", 0xf383u)  /* U+E276 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x84", 0xf384u)  /* U+E277 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x85", 0xf385u)  /* U+E278 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x86", 0xf386u)  /* U+E279 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x87", 0xf387u)  /* U+E27A ? */
#define SJISLIT_TABLE_(f) f("\xf3\x88", 0xf388u)  /* U+E27B ? */
#define SJISLIT_TABLE_(f) f("\xf3\x89", 0xf389u)  /* U+E27C ? */
#define SJISLIT_TABLE_(f) f("\xf3\x8a", 0xf38au)  /* U+E27D ? */
#define SJISLIT_TABLE_(f) f("\xf3\x8b", 0xf38bu)  /* U+E27E ? */
#define SJISLIT_TABLE_(f) f("\xf3\x8c", 0xf38cu)  /* U+E27F ? */
#define SJISLIT_TABLE_(f) f("\xf3\x8d", 0xf38du)  /* U+E280 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x8e", 0xf38eu)  /* U+E281 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x8f", 0xf38fu)  /* U+E282 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x90", 0xf390u)  /* U+E283 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x91", 0xf391u)  /* U+E284 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x92", 0xf392u)  /* U+E285 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x93", 0xf393u)  /* U+E286 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x94", 0xf394u)  /* U+E287 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x95", 0xf395u)  /* U+E288 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x96", 0xf396u)  /* U+E289 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x97", 0xf397u)  /* U+E28A ? */
#define SJISLIT_TABLE_(f) f("\xf3\x98", 0xf398u)  /* U+E28B ? */
#define SJISLIT_TABLE_(f) f("\xf3\x99", 0xf399u)  /* U+E28C ? */
#define SJISLIT_TABLE_(f) f("\xf3\x9a", 0xf39au)  /* U+E28D ? */
#define SJISLIT_TABLE_(f) f("\xf3\x9b", 0xf39bu)  /* U+E28E ? */
#define SJISLIT_TABLE_(f) f("\xf3\x9c", 0xf39cu)  /* U+E28F ? */
#define SJISLIT_TABLE_(f) f("\xf3\x9d", 0xf39du)  /* U+E290 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x9e", 0xf39eu)  /* U+E291 ? */
#define SJISLIT_TABLE_(f) f("\xf3\x9f", 0xf39fu)  /* U+E292 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xa0", 0xf3a0u)  /* U+E293 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xa1", 0xf3a1u)  /* U+E294 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xa2", 0xf3a2u)  /* U+E295 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xa3", 0xf3a3u)  /* U+E296 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xa4", 0xf3a4u)  /* U+E297 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xa5", 0xf3a5u)  /* U+E298 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xa6", 0xf3a6u)  /* U+E299 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xa7", 0xf3a7u)  /* U+E29A ? */
#define SJISLIT_TABLE_(f) f("\xf3\xa8", 0xf3a8u)  /* U+E29B ? */
#define SJISLIT_TABLE_(f) f("\xf3\xa9", 0xf3a9u)  /* U+E29C ? */
#define SJISLIT_TABLE_(f) f("\xf3\xaa", 0xf3aau)  /* U+E29D ? */
#define SJISLIT_TABLE_(f) f("\xf3\xab", 0xf3abu)  /* U+E29E ? */
#define SJISLIT_TABLE_(f) f("\xf3\xac", 0xf3acu)  /* U+E29F ? */
#define SJISLIT_TABLE_(f) f("\xf3\xad", 0xf3adu)  /* U+E2A0 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xae", 0xf3aeu)  /* U+E2A1 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xaf", 0xf3afu)  /* U+E2A2 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xb0", 0xf3b0u)  /* U+E2A3 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xb1", 0xf3b1u)  /* U+E2A4 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xb2", 0xf3b2u)  /* U+E2A5 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xb3", 0xf3b3u)  /* U+E2A6 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xb4", 0xf3b4u)  /* U+E2A7 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xb5", 0xf3b5u)  /* U+E2A8 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xb6", 0xf3b6u)  /* U+E2A9 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xb7", 0xf3b7u)  /* U+E2AA ? */
#define SJISLIT_TABLE_(f) f("\xf3\xb8", 0xf3b8u)  /* U+E2AB ? */
#define SJISLIT_TABLE_(f) f("\xf3\xb9", 0xf3b9u)  /* U+E2AC ? */
#define SJISLIT_TABLE_(f) f("\xf3\xba", 0xf3bau)  /* U+E2AD ? */
#define SJISLIT_TABLE_(f) f("\xf3\xbb", 0xf3bbu)  /* U+E2AE ? */
#define SJISLIT_TABLE_(f) f("\xf3\xbc", 0xf3bcu)  /* U+E2AF ? */
#define SJISLIT_TABLE_(f) f("\xf3\xbd", 0xf3bdu)  /* U+E2B0 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xbe", 0xf3beu)  /* U+E2B1 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xbf", 0xf3bfu)  /* U+E2B2 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xc0", 0xf3c0u)  /* U+E2B3 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xc1", 0xf3c1u)  /* U+E2B4 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xc2", 0xf3c2u)  /* U+E2B5 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xc3", 0xf3c3u)  /* U+E2B6 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xc4", 0xf3c4u)  /* U+E2B7 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xc5", 0xf3c5u)  /* U+E2B8 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xc6", 0xf3c6u)  /* U+E2B9 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xc7", 0xf3c7u)  /* U+E2BA ? */
#define SJISLIT_TABLE_(f) f("\xf3\xc8", 0xf3c8u)  /* U+E2BB ? */
#define SJISLIT_TABLE_(f) f("\xf3\xc9", 0xf3c9u)  /* U+E2BC ? */
#define SJISLIT_TABLE_(f) f("\xf3\xca", 0xf3cau)  /* U+E2BD ? */
#define SJISLIT_TABLE_(f) f("\xf3\xcb", 0xf3cbu)  /* U+E2BE ? */
#define SJISLIT_TABLE_(f) f("\xf3\xcc", 0xf3ccu)  /* U+E2BF ? */
#define SJISLIT_TABLE_(f) f("\xf3\xcd", 0xf3cdu)  /* U+E2C0 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xce", 0xf3ceu)  /* U+E2C1 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xcf", 0xf3cfu)  /* U+E2C2 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xd0", 0xf3d0u)  /* U+E2C3 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xd1", 0xf3d1u)  /* U+E2C4 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xd2", 0xf3d2u)  /* U+E2C5 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xd3", 0xf3d3u)  /* U+E2C6 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xd4", 0xf3d4u)  /* U+E2C7 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xd5", 0xf3d5u)  /* U+E2C8 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xd6", 0xf3d6u)  /* U+E2C9 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xd7", 0xf3d7u)  /* U+E2CA ? */
#define SJISLIT_TABLE_(f) f("\xf3\xd8", 0xf3d8u)  /* U+E2CB ? */
#define SJISLIT_TABLE_(f) f("\xf3\xd9", 0xf3d9u)  /* U+E2CC ? */
#define SJISLIT_TABLE_(f) f("\xf3\xda", 0xf3dau)  /* U+E2CD ? */
#define SJISLIT_TABLE_(f) f("\xf3\xdb", 0xf3dbu)  /* U+E2CE ? */
#define SJISLIT_TABLE_(f) f("\xf3\xdc", 0xf3dcu)  /* U+E2CF ? */
#define SJISLIT_TABLE_(f) f("\xf3\xdd", 0xf3ddu)  /* U+E2D0 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xde", 0xf3deu)  /* U+E2D1 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xdf", 0xf3dfu)  /* U+E2D2 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xe0", 0xf3e0u)  /* U+E2D3 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xe1", 0xf3e1u)  /* U+E2D4 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xe2", 0xf3e2u)  /* U+E2D5 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xe3", 0xf3e3u)  /* U+E2D6 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xe4", 0xf3e4u)  /* U+E2D7 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xe5", 0xf3e5u)  /* U+E2D8 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xe6", 0xf3e6u)  /* U+E2D9 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xe7", 0xf3e7u)  /* U+E2DA ? */
#define SJISLIT_TABLE_(f) f("\xf3\xe8", 0xf3e8u)  /* U+E2DB ? */
#define SJISLIT_TABLE_(f) f("\xf3\xe9", 0xf3e9u)  /* U+E2DC ? */
#define SJISLIT_TABLE_(f) f("\xf3\xea", 0xf3eau)  /* U+E2DD ? */
#define SJISLIT_TABLE_(f) f("\xf3\xeb", 0xf3ebu)  /* U+E2DE ? */
#define SJISLIT_TABLE_(f) f("\xf3\xec", 0xf3ecu)  /* U+E2DF ? */
#define SJISLIT_TABLE_(f) f("\xf3\xed", 0xf3edu)  /* U+E2E0 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xee", 0xf3eeu)  /* U+E2E1 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xef", 0xf3efu)  /* U+E2E2 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xf0", 0xf3f0u)  /* U+E2E3 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xf1", 0xf3f1u)  /* U+E2E4 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xf2", 0xf3f2u)  /* U+E2E5 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xf3", 0xf3f3u)  /* U+E2E6 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xf4", 0xf3f4u)  /* U+E2E7 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xf5", 0xf3f5u)  /* U+E2E8 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xf6", 0xf3f6u)  /* U+E2E9 ? */
#define SJISLIT_TABLE_(f) f("\xf3\xf7", 0xf3f7u)  /* U+E2EA ? */
#define SJISLIT_TABLE_(f) f("\xf3\xf8", 0xf3f8u)  /* U+E2EB ? */
#define SJISLIT_TABLE_(f) f("\xf3\xf9", 0xf3f9u)  /* U+E2EC ? */
#define SJISLIT_TABLE_(f) f("\xf3\xfa", 0xf3fau)  /* U+E2ED ? */
#define SJISLIT_TABLE_(f) f("\xf3\xfb", 0xf3fbu)  /* U+E2EE ? */
#define SJISLIT_TABLE_(f) f("\xf3\xfc", 0xf3fcu)  /* U+E2EF ? */
#define SJISLIT_TABLE_(f) f("\xf4\x40", 0xf440u)  /* U+E2F0 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x41", 0xf441u)  /* U+E2F1 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x42", 0xf442u)  /* U+E2F2 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x43", 0xf443u)  /* U+E2F3 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x44", 0xf444u)  /* U+E2F4 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x45", 0xf445u)  /* U+E2F5 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x46", 0xf446u)  /* U+E2F6 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x47", 0xf447u)  /* U+E2F7 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x48", 0xf448u)  /* U+E2F8 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x49", 0xf449u)  /* U+E2F9 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x4a", 0xf44au)  /* U+E2FA ? */
#define SJISLIT_TABLE_(f) f("\xf4\x4b", 0xf44bu)  /* U+E2FB ? */
#define SJISLIT_TABLE_(f) f("\xf4\x4c", 0xf44cu)  /* U+E2FC ? */
#define SJISLIT_TABLE_(f) f("\xf4\x4d", 0xf44du)  /* U+E2FD ? */
#define SJISLIT_TABLE_(f) f("\xf4\x4e", 0xf44eu)  /* U+E2FE ? */
#define SJISLIT_TABLE_(f) f("\xf4\x4f", 0xf44fu)  /* U+E2FF ? */
#define SJISLIT_TABLE_(f) f("\xf4\x50", 0xf450u)  /* U+E300 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x51", 0xf451u)  /* U+E301 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x52", 0xf452u)  /* U+E302 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x53", 0xf453u)  /* U+E303 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x54", 0xf454u)  /* U+E304 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x55", 0xf455u)  /* U+E305 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x56", 0xf456u)  /* U+E306 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x57", 0xf457u)  /* U+E307 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x58", 0xf458u)  /* U+E308 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x59", 0xf459u)  /* U+E309 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x5a", 0xf45au)  /* U+E30A ? */
#define SJISLIT_TABLE_(f) f("\xf4\x5b", 0xf45bu)  /* U+E30B ? */
#define SJISLIT_TABLE_(f) f("\xf4\x5c", 0xf45cu)  /* U+E30C ? */
#define SJISLIT_TABLE_(f) f("\xf4\x5d", 0xf45du)  /* U+E30D ? */
#define SJISLIT_TABLE_(f) f("\xf4\x5e", 0xf45eu)  /* U+E30E ? */
#define SJISLIT_TABLE_(f) f("\xf4\x5f", 0xf45fu)  /* U+E30F ? */
#define SJISLIT_TABLE_(f) f("\xf4\x60", 0xf460u)  /* U+E310 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x61", 0xf461u)  /* U+E311 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x62", 0xf462u)  /* U+E312 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x63", 0xf463u)  /* U+E313 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x64", 0xf464u)  /* U+E314 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x65", 0xf465u)  /* U+E315 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x66", 0xf466u)  /* U+E316 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x67", 0xf467u)  /* U+E317 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x68", 0xf468u)  /* U+E318 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x69", 0xf469u)  /* U+E319 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x6a", 0xf46au)  /* U+E31A ? */
#define SJISLIT_TABLE_(f) f("\xf4\x6b", 0xf46bu)  /* U+E31B ? */
#define SJISLIT_TABLE_(f) f("\xf4\x6c", 0xf46cu)  /* U+E31C ? */
#define SJISLIT_TABLE_(f) f("\xf4\x6d", 0xf46du)  /* U+E31D ? */
#define SJISLIT_TABLE_(f) f("\xf4\x6e", 0xf46eu)  /* U+E31E ? */
#define SJISLIT_TABLE_(f) f("\xf4\x6f", 0xf46fu)  /* U+E31F ? */
#define SJISLIT_TABLE_(f) f("\xf4\x70", 0xf470u)  /* U+E320 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x71", 0xf471u)  /* U+E321 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x72", 0xf472u)  /* U+E322 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x73", 0xf473u)  /* U+E323 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x74", 0xf474u)  /* U+E324 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x75", 0xf475u)  /* U+E325 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x76", 0xf476u)  /* U+E326 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x77", 0xf477u)  /* U+E327 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x78", 0xf478u)  /* U+E328 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x79", 0xf479u)  /* U+E329 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x7a", 0xf47au)  /* U+E32A ? */
#define SJISLIT_TABLE_(f) f("\xf4\x7b", 0xf47bu)  /* U+E32B ? */
#define SJISLIT_TABLE_(f) f("\xf4\x7c", 0xf47cu)  /* U+E32C ? */
#define SJISLIT_TABLE_(f) f("\xf4\x7d", 0xf47du)  /* U+E32D ? */
#define SJISLIT_TABLE_(f) f("\xf4\x7e", 0xf47eu)  /* U+E32E ? */
#define SJISLIT_TABLE_(f) f("\xf4\x80", 0xf480u)  /* U+E32F ? */
#define SJISLIT_TABLE_(f) f("\xf4\x81", 0xf481u)  /* U+E330 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x82", 0xf482u)  /* U+E331 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x83", 0xf483u)  /* U+E332 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x84", 0xf484u)  /* U+E333 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x85", 0xf485u)  /* U+E334 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x86", 0xf486u)  /* U+E335 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x87", 0xf487u)  /* U+E336 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x88", 0xf488u)  /* U+E337 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x89", 0xf489u)  /* U+E338 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x8a", 0xf48au)  /* U+E339 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x8b", 0xf48bu)  /* U+E33A ? */
#define SJISLIT_TABLE_(f) f("\xf4\x8c", 0xf48cu)  /* U+E33B ? */
#define SJISLIT_TABLE_(f) f("\xf4\x8d", 0xf48du)  /* U+E33C ? */
#define SJISLIT_TABLE_(f) f("\xf4\x8e", 0xf48eu)  /* U+E33D ? */
#define SJISLIT_TABLE_(f) f("\xf4\x8f", 0xf48fu)  /* U+E33E ? */
#define SJISLIT_TABLE_(f) f("\xf4\x90", 0xf490u)  /* U+E33F ? */
#define SJISLIT_TABLE_(f) f("\xf4\x91", 0xf491u)  /* U+E340 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x92", 0xf492u)  /* U+E341 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x93", 0xf493u)  /* U+E342 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x94", 0xf494u)  /* U+E343 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x95", 0xf495u)  /* U+E344 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x96", 0xf496u)  /* U+E345 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x97", 0xf497u)  /* U+E346 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x98", 0xf498u)  /* U+E347 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x99", 0xf499u)  /* U+E348 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x9a", 0xf49au)  /* U+E349 ? */
#define SJISLIT_TABLE_(f) f("\xf4\x9b", 0xf49bu)  /* U+E34A ? */
#define SJISLIT_TABLE_(f) f("\xf4\x9c", 0xf49cu)  /* U+E34B ? */
#define SJISLIT_TABLE_(f) f("\xf4\x9d", 0xf49du)  /* U+E34C ? */
#define SJISLIT_TABLE_(f) f("\xf4\x9e", 0xf49eu)  /* U+E34D ? */
#define SJISLIT_TABLE_(f) f("\xf4\x9f", 0xf49fu)  /* U+E34E ? */
#define SJISLIT_TABLE_(f) f("\xf4\xa0", 0xf4a0u)  /* U+E34F ? */
#define SJISLIT_TABLE_(f) f("\xf4\xa1", 0xf4a1u)  /* U+E350 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xa2", 0xf4a2u)  /* U+E351 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xa3", 0xf4a3u)  /* U+E352 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xa4", 0xf4a4u)  /* U+E353 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xa5", 0xf4a5u)  /* U+E354 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xa6", 0xf4a6u)  /* U+E355 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xa7", 0xf4a7u)  /* U+E356 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xa8", 0xf4a8u)  /* U+E357 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xa9", 0xf4a9u)  /* U+E358 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xaa", 0xf4aau)  /* U+E359 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xab", 0xf4abu)  /* U+E35A ? */
#define SJISLIT_TABLE_(f) f("\xf4\xac", 0xf4acu)  /* U+E35B ? */
#define SJISLIT_TABLE_(f) f("\xf4\xad", 0xf4adu)  /* U+E35C ? */
#define SJISLIT_TABLE_(f) f("\xf4\xae", 0xf4aeu)  /* U+E35D ? */
#define SJISLIT_TABLE_(f) f("\xf4\xaf", 0xf4afu)  /* U+E35E ? */
#define SJISLIT_TABLE_(f) f("\xf4\xb0", 0xf4b0u)  /* U+E35F ? */
#define SJISLIT_TABLE_(f) f("\xf4\xb1", 0xf4b1u)  /* U+E360 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xb2", 0xf4b2u)  /* U+E361 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xb3", 0xf4b3u)  /* U+E362 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xb4", 0xf4b4u)  /* U+E363 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xb5", 0xf4b5u)  /* U+E364 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xb6", 0xf4b6u)  /* U+E365 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xb7", 0xf4b7u)  /* U+E366 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xb8", 0xf4b8u)  /* U+E367 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xb9", 0xf4b9u)  /* U+E368 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xba", 0xf4bau)  /* U+E369 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xbb", 0xf4bbu)  /* U+E36A ? */
#define SJISLIT_TABLE_(f) f("\xf4\xbc", 0xf4bcu)  /* U+E36B ? */
#define SJISLIT_TABLE_(f) f("\xf4\xbd", 0xf4bdu)  /* U+E36C ? */
#define SJISLIT_TABLE_(f) f("\xf4\xbe", 0xf4beu)  /* U+E36D ? */
#define SJISLIT_TABLE_(f) f("\xf4\xbf", 0xf4bfu)  /* U+E36E ? */
#define SJISLIT_TABLE_(f) f("\xf4\xc0", 0xf4c0u)  /* U+E36F ? */
#define SJISLIT_TABLE_(f) f("\xf4\xc1", 0xf4c1u)  /* U+E370 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xc2", 0xf4c2u)  /* U+E371 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xc3", 0xf4c3u)  /* U+E372 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xc4", 0xf4c4u)  /* U+E373 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xc5", 0xf4c5u)  /* U+E374 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xc6", 0xf4c6u)  /* U+E375 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xc7", 0xf4c7u)  /* U+E376 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xc8", 0xf4c8u)  /* U+E377 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xc9", 0xf4c9u)  /* U+E378 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xca", 0xf4cau)  /* U+E379 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xcb", 0xf4cbu)  /* U+E37A ? */
#define SJISLIT_TABLE_(f) f("\xf4\xcc", 0xf4ccu)  /* U+E37B ? */
#define SJISLIT_TABLE_(f) f("\xf4\xcd", 0xf4cdu)  /* U+E37C ? */
#define SJISLIT_TABLE_(f) f("\xf4\xce", 0xf4ceu)  /* U+E37D ? */
#define SJISLIT_TABLE_(f) f("\xf4\xcf", 0xf4cfu)  /* U+E37E ? */
#define SJISLIT_TABLE_(f) f("\xf4\xd0", 0xf4d0u)  /* U+E37F ? */
#define SJISLIT_TABLE_(f) f("\xf4\xd1", 0xf4d1u)  /* U+E380 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xd2", 0xf4d2u)  /* U+E381 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xd3", 0xf4d3u)  /* U+E382 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xd4", 0xf4d4u)  /* U+E383 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xd5", 0xf4d5u)  /* U+E384 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xd6", 0xf4d6u)  /* U+E385 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xd7", 0xf4d7u)  /* U+E386 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xd8", 0xf4d8u)  /* U+E387 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xd9", 0xf4d9u)  /* U+E388 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xda", 0xf4dau)  /* U+E389 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xdb", 0xf4dbu)  /* U+E38A ? */
#define SJISLIT_TABLE_(f) f("\xf4\xdc", 0xf4dcu)  /* U+E38B ? */
#define SJISLIT_TABLE_(f) f("\xf4\xdd", 0xf4ddu)  /* U+E38C ? */
#define SJISLIT_TABLE_(f) f("\xf4\xde", 0xf4deu)  /* U+E38D ? */
#define SJISLIT_TABLE_(f) f("\xf4\xdf", 0xf4dfu)  /* U+E38E ? */
#define SJISLIT_TABLE_(f) f("\xf4\xe0", 0xf4e0u)  /* U+E38F ? */
#define SJISLIT_TABLE_(f) f("\xf4\xe1", 0xf4e1u)  /* U+E390 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xe2", 0xf4e2u)  /* U+E391 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xe3", 0xf4e3u)  /* U+E392 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xe4", 0xf4e4u)  /* U+E393 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xe5", 0xf4e5u)  /* U+E394 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xe6", 0xf4e6u)  /* U+E395 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xe7", 0xf4e7u)  /* U+E396 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xe8", 0xf4e8u)  /* U+E397 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xe9", 0xf4e9u)  /* U+E398 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xea", 0xf4eau)  /* U+E399 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xeb", 0xf4ebu)  /* U+E39A ? */
#define SJISLIT_TABLE_(f) f("\xf4\xec", 0xf4ecu)  /* U+E39B ? */
#define SJISLIT_TABLE_(f) f("\xf4\xed", 0xf4edu)  /* U+E39C ? */
#define SJISLIT_TABLE_(f) f("\xf4\xee", 0xf4eeu)  /* U+E39D ? */
#define SJISLIT_TABLE_(f) f("\xf4\xef", 0xf4efu)  /* U+E39E ? */
#define SJISLIT_TABLE_(f) f("\xf4\xf0", 0xf4f0u)  /* U+E39F ? */
#define SJISLIT_TABLE_(f) f("\xf4\xf1", 0xf4f1u)  /* U+E3A0 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xf2", 0xf4f2u)  /* U+E3A1 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xf3", 0xf4f3u)  /* U+E3A2 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xf4", 0xf4f4u)  /* U+E3A3 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xf5", 0xf4f5u)  /* U+E3A4 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xf6", 0xf4f6u)  /* U+E3A5 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xf7", 0xf4f7u)  /* U+E3A6 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xf8", 0xf4f8u)  /* U+E3A7 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xf9", 0xf4f9u)  /* U+E3A8 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xfa", 0xf4fau)  /* U+E3A9 ? */
#define SJISLIT_TABLE_(f) f("\xf4\xfb", 0xf4fbu)  /* U+E3AA ? */
#define SJISLIT_TABLE_(f) f("\xf4\xfc", 0xf4fcu)  /* U+E3AB ? */
#define SJISLIT_TABLE_(f) f("\xf5\x40", 0xf540u)  /* U+E3AC ? */
#define SJISLIT_TABLE_(f) f("\xf5\x41", 0xf541u)  /* U+E3AD ? */
#define SJISLIT_TABLE_(f) f("\xf5\x42", 0xf542u)  /* U+E3AE ? */
#define SJISLIT_TABLE_(f) f("\xf5\x43", 0xf543u)  /* U+E3AF ? */
#define SJISLIT_TABLE_(f) f("\xf5\x44", 0xf544u)  /* U+E3B0 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x45", 0xf545u)  /* U+E3B1 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x46", 0xf546u)  /* U+E3B2 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x47", 0xf547u)  /* U+E3B3 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x48", 0xf548u)  /* U+E3B4 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x49", 0xf549u)  /* U+E3B5 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x4a", 0xf54au)  /* U+E3B6 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x4b", 0xf54bu)  /* U+E3B7 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x4c", 0xf54cu)  /* U+E3B8 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x4d", 0xf54du)  /* U+E3B9 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x4e", 0xf54eu)  /* U+E3BA ? */
#define SJISLIT_TABLE_(f) f("\xf5\x4f", 0xf54fu)  /* U+E3BB ? */
#define SJISLIT_TABLE_(f) f("\xf5\x50", 0xf550u)  /* U+E3BC ? */
#define SJISLIT_TABLE_(f) f("\xf5\x51", 0xf551u)  /* U+E3BD ? */
#define SJISLIT_TABLE_(f) f("\xf5\x52", 0xf552u)  /* U+E3BE ? */
#define SJISLIT_TABLE_(f) f("\xf5\x53", 0xf553u)  /* U+E3BF ? */
#define SJISLIT_TABLE_(f) f("\xf5\x54", 0xf554u)  /* U+E3C0 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x55", 0xf555u)  /* U+E3C1 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x56", 0xf556u)  /* U+E3C2 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x57", 0xf557u)  /* U+E3C3 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x58", 0xf558u)  /* U+E3C4 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x59", 0xf559u)  /* U+E3C5 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x5a", 0xf55au)  /* U+E3C6 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x5b", 0xf55bu)  /* U+E3C7 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x5c", 0xf55cu)  /* U+E3C8 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x5d", 0xf55du)  /* U+E3C9 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x5e", 0xf55eu)  /* U+E3CA ? */
#define SJISLIT_TABLE_(f) f("\xf5\x5f", 0xf55fu)  /* U+E3CB ? */
#define SJISLIT_TABLE_(f) f("\xf5\x60", 0xf560u)  /* U+E3CC ? */
#define SJISLIT_TABLE_(f) f("\xf5\x61", 0xf561u)  /* U+E3CD ? */
#define SJISLIT_TABLE_(f) f("\xf5\x62", 0xf562u)  /* U+E3CE ? */
#define SJISLIT_TABLE_(f) f("\xf5\x63", 0xf563u)  /* U+E3CF ? */
#define SJISLIT_TABLE_(f) f("\xf5\x64", 0xf564u)  /* U+E3D0 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x65", 0xf565u)  /* U+E3D1 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x66", 0xf566u)  /* U+E3D2 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x67", 0xf567u)  /* U+E3D3 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x68", 0xf568u)  /* U+E3D4 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x69", 0xf569u)  /* U+E3D5 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x6a", 0xf56au)  /* U+E3D6 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x6b", 0xf56bu)  /* U+E3D7 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x6c", 0xf56cu)  /* U+E3D8 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x6d", 0xf56du)  /* U+E3D9 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x6e", 0xf56eu)  /* U+E3DA ? */
#define SJISLIT_TABLE_(f) f("\xf5\x6f", 0xf56fu)  /* U+E3DB ? */
#define SJISLIT_TABLE_(f) f("\xf5\x70", 0xf570u)  /* U+E3DC ? */
#define SJISLIT_TABLE_(f) f("\xf5\x71", 0xf571u)  /* U+E3DD ? */
#define SJISLIT_TABLE_(f) f("\xf5\x72", 0xf572u)  /* U+E3DE ? */
#define SJISLIT_TABLE_(f) f("\xf5\x73", 0xf573u)  /* U+E3DF ? */
#define SJISLIT_TABLE_(f) f("\xf5\x74", 0xf574u)  /* U+E3E0 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x75", 0xf575u)  /* U+E3E1 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x76", 0xf576u)  /* U+E3E2 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x77", 0xf577u)  /* U+E3E3 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x78", 0xf578u)  /* U+E3E4 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x79", 0xf579u)  /* U+E3E5 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x7a", 0xf57au)  /* U+E3E6 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x7b", 0xf57bu)  /* U+E3E7 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x7c", 0xf57cu)  /* U+E3E8 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x7d", 0xf57du)  /* U+E3E9 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x7e", 0xf57eu)  /* U+E3EA ? */
#define SJISLIT_TABLE_(f) f("\xf5\x80", 0xf580u)  /* U+E3EB ? */
#define SJISLIT_TABLE_(f) f("\xf5\x81", 0xf581u)  /* U+E3EC ? */
#define SJISLIT_TABLE_(f) f("\xf5\x82", 0xf582u)  /* U+E3ED ? */
#define SJISLIT_TABLE_(f) f("\xf5\x83", 0xf583u)  /* U+E3EE ? */
#define SJISLIT_TABLE_(f) f("\xf5\x84", 0xf584u)  /* U+E3EF ? */
#define SJISLIT_TABLE_(f) f("\xf5\x85", 0xf585u)  /* U+E3F0 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x86", 0xf586u)  /* U+E3F1 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x87", 0xf587u)  /* U+E3F2 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x88", 0xf588u)  /* U+E3F3 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x89", 0xf589u)  /* U+E3F4 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x8a", 0xf58au)  /* U+E3F5 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x8b", 0xf58bu)  /* U+E3F6 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x8c", 0xf58cu)  /* U+E3F7 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x8d", 0xf58du)  /* U+E3F8 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x8e", 0xf58eu)  /* U+E3F9 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x8f", 0xf58fu)  /* U+E3FA ? */
#define SJISLIT_TABLE_(f) f("\xf5\x90", 0xf590u)  /* U+E3FB ? */
#define SJISLIT_TABLE_(f) f("\xf5\x91", 0xf591u)  /* U+E3FC ? */
#define SJISLIT_TABLE_(f) f("\xf5\x92", 0xf592u)  /* U+E3FD ? */
#define SJISLIT_TABLE_(f) f("\xf5\x93", 0xf593u)  /* U+E3FE ? */
#define SJISLIT_TABLE_(f) f("\xf5\x94", 0xf594u)  /* U+E3FF ? */
#define SJISLIT_TABLE_(f) f("\xf5\x95", 0xf595u)  /* U+E400 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x96", 0xf596u)  /* U+E401 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x97", 0xf597u)  /* U+E402 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x98", 0xf598u)  /* U+E403 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x99", 0xf599u)  /* U+E404 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x9a", 0xf59au)  /* U+E405 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x9b", 0xf59bu)  /* U+E406 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x9c", 0xf59cu)  /* U+E407 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x9d", 0xf59du)  /* U+E408 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x9e", 0xf59eu)  /* U+E409 ? */
#define SJISLIT_TABLE_(f) f("\xf5\x9f", 0xf59fu)  /* U+E40A ? */
#define SJISLIT_TABLE_(f) f("\xf5\xa0", 0xf5a0u)  /* U+E40B ? */
#define SJISLIT_TABLE_(f) f("\xf5\xa1", 0xf5a1u)  /* U+E40C ? */
#define SJISLIT_TABLE_(f) f("\xf5\xa2", 0xf5a2u)  /* U+E40D ? */
#define SJISLIT_TABLE_(f) f("\xf5\xa3", 0xf5a3u)  /* U+E40E ? */
#define SJISLIT_TABLE_(f) f("\xf5\xa4", 0xf5a4u)  /* U+E40F ? */
#define SJISLIT_TABLE_(f) f("\xf5\xa5", 0xf5a5u)  /* U+E410 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xa6", 0xf5a6u)  /* U+E411 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xa7", 0xf5a7u)  /* U+E412 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xa8", 0xf5a8u)  /* U+E413 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xa9", 0xf5a9u)  /* U+E414 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xaa", 0xf5aau)  /* U+E415 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xab", 0xf5abu)  /* U+E416 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xac", 0xf5acu)  /* U+E417 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xad", 0xf5adu)  /* U+E418 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xae", 0xf5aeu)  /* U+E419 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xaf", 0xf5afu)  /* U+E41A ? */
#define SJISLIT_TABLE_(f) f("\xf5\xb0", 0xf5b0u)  /* U+E41B ? */
#define SJISLIT_TABLE_(f) f("\xf5\xb1", 0xf5b1u)  /* U+E41C ? */
#define SJISLIT_TABLE_(f) f("\xf5\xb2", 0xf5b2u)  /* U+E41D ? */
#define SJISLIT_TABLE_(f) f("\xf5\xb3", 0xf5b3u)  /* U+E41E ? */
#define SJISLIT_TABLE_(f) f("\xf5\xb4", 0xf5b4u)  /* U+E41F ? */
#define SJISLIT_TABLE_(f) f("\xf5\xb5", 0xf5b5u)  /* U+E420 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xb6", 0xf5b6u)  /* U+E421 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xb7", 0xf5b7u)  /* U+E422 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xb8", 0xf5b8u)  /* U+E423 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xb9", 0xf5b9u)  /* U+E424 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xba", 0xf5bau)  /* U+E425 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xbb", 0xf5bbu)  /* U+E426 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xbc", 0xf5bcu)  /* U+E427 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xbd", 0xf5bdu)  /* U+E428 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xbe", 0xf5beu)  /* U+E429 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xbf", 0xf5bfu)  /* U+E42A ? */
#define SJISLIT_TABLE_(f) f("\xf5\xc0", 0xf5c0u)  /* U+E42B ? */
#define SJISLIT_TABLE_(f) f("\xf5\xc1", 0xf5c1u)  /* U+E42C ? */
#define SJISLIT_TABLE_(f) f("\xf5\xc2", 0xf5c2u)  /* U+E42D ? */
#define SJISLIT_TABLE_(f) f("\xf5\xc3", 0xf5c3u)  /* U+E42E ? */
#define SJISLIT_TABLE_(f) f("\xf5\xc4", 0xf5c4u)  /* U+E42F ? */
#define SJISLIT_TABLE_(f) f("\xf5\xc5", 0xf5c5u)  /* U+E430 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xc6", 0xf5c6u)  /* U+E431 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xc7", 0xf5c7u)  /* U+E432 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xc8", 0xf5c8u)  /* U+E433 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xc9", 0xf5c9u)  /* U+E434 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xca", 0xf5cau)  /* U+E435 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xcb", 0xf5cbu)  /* U+E436 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xcc", 0xf5ccu)  /* U+E437 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xcd", 0xf5cdu)  /* U+E438 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xce", 0xf5ceu)  /* U+E439 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xcf", 0xf5cfu)  /* U+E43A ? */
#define SJISLIT_TABLE_(f) f("\xf5\xd0", 0xf5d0u)  /* U+E43B ? */
#define SJISLIT_TABLE_(f) f("\xf5\xd1", 0xf5d1u)  /* U+E43C ? */
#define SJISLIT_TABLE_(f) f("\xf5\xd2", 0xf5d2u)  /* U+E43D ? */
#define SJISLIT_TABLE_(f) f("\xf5\xd3", 0xf5d3u)  /* U+E43E ? */
#define SJISLIT_TABLE_(f) f("\xf5\xd4", 0xf5d4u)  /* U+E43F ? */
#define SJISLIT_TABLE_(f) f("\xf5\xd5", 0xf5d5u)  /* U+E440 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xd6", 0xf5d6u)  /* U+E441 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xd7", 0xf5d7u)  /* U+E442 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xd8", 0xf5d8u)  /* U+E443 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xd9", 0xf5d9u)  /* U+E444 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xda", 0xf5dau)  /* U+E445 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xdb", 0xf5dbu)  /* U+E446 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xdc", 0xf5dcu)  /* U+E447 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xdd", 0xf5ddu)  /* U+E448 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xde", 0xf5deu)  /* U+E449 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xdf", 0xf5dfu)  /* U+E44A ? */
#define SJISLIT_TABLE_(f) f("\xf5\xe0", 0xf5e0u)  /* U+E44B ? */
#define SJISLIT_TABLE_(f) f("\xf5\xe1", 0xf5e1u)  /* U+E44C ? */
#define SJISLIT_TABLE_(f) f("\xf5\xe2", 0xf5e2u)  /* U+E44D ? */
#define SJISLIT_TABLE_(f) f("\xf5\xe3", 0xf5e3u)  /* U+E44E ? */
#define SJISLIT_TABLE_(f) f("\xf5\xe4", 0xf5e4u)  /* U+E44F ? */
#define SJISLIT_TABLE_(f) f("\xf5\xe5", 0xf5e5u)  /* U+E450 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xe6", 0xf5e6u)  /* U+E451 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xe7", 0xf5e7u)  /* U+E452 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xe8", 0xf5e8u)  /* U+E453 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xe9", 0xf5e9u)  /* U+E454 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xea", 0xf5eau)  /* U+E455 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xeb", 0xf5ebu)  /* U+E456 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xec", 0xf5ecu)  /* U+E457 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xed", 0xf5edu)  /* U+E458 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xee", 0xf5eeu)  /* U+E459 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xef", 0xf5efu)  /* U+E45A ? */
#define SJISLIT_TABLE_(f) f("\xf5\xf0", 0xf5f0u)  /* U+E45B ? */
#define SJISLIT_TABLE_(f) f("\xf5\xf1", 0xf5f1u)  /* U+E45C ? */
#define SJISLIT_TABLE_(f) f("\xf5\xf2", 0xf5f2u)  /* U+E45D ? */
#define SJISLIT_TABLE_(f) f("\xf5\xf3", 0xf5f3u)  /* U+E45E ? */
#define SJISLIT_TABLE_(f) f("\xf5\xf4", 0xf5f4u)  /* U+E45F ? */
#define SJISLIT_TABLE_(f) f("\xf5\xf5", 0xf5f5u)  /* U+E460 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xf6", 0xf5f6u)  /* U+E461 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xf7", 0xf5f7u)  /* U+E462 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xf8", 0xf5f8u)  /* U+E463 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xf9", 0xf5f9u)  /* U+E464 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xfa", 0xf5fau)  /* U+E465 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xfb", 0xf5fbu)  /* U+E466 ? */
#define SJISLIT_TABLE_(f) f("\xf5\xfc", 0xf5fcu)  /* U+E467 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x40", 0xf640u)  /* U+E468 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x41", 0xf641u)  /* U+E469 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x42", 0xf642u)  /* U+E46A ? */
#define SJISLIT_TABLE_(f) f("\xf6\x43", 0xf643u)  /* U+E46B ? */
#define SJISLIT_TABLE_(f) f("\xf6\x44", 0xf644u)  /* U+E46C ? */
#define SJISLIT_TABLE_(f) f("\xf6\x45", 0xf645u)  /* U+E46D ? */
#define SJISLIT_TABLE_(f) f("\xf6\x46", 0xf646u)  /* U+E46E ? */
#define SJISLIT_TABLE_(f) f("\xf6\x47", 0xf647u)  /* U+E46F ? */
#define SJISLIT_TABLE_(f) f("\xf6\x48", 0xf648u)  /* U+E470 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x49", 0xf649u)  /* U+E471 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x4a", 0xf64au)  /* U+E472 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x4b", 0xf64bu)  /* U+E473 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x4c", 0xf64cu)  /* U+E474 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x4d", 0xf64du)  /* U+E475 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x4e", 0xf64eu)  /* U+E476 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x4f", 0xf64fu)  /* U+E477 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x50", 0xf650u)  /* U+E478 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x51", 0xf651u)  /* U+E479 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x52", 0xf652u)  /* U+E47A ? */
#define SJISLIT_TABLE_(f) f("\xf6\x53", 0xf653u)  /* U+E47B ? */
#define SJISLIT_TABLE_(f) f("\xf6\x54", 0xf654u)  /* U+E47C ? */
#define SJISLIT_TABLE_(f) f("\xf6\x55", 0xf655u)  /* U+E47D ? */
#define SJISLIT_TABLE_(f) f("\xf6\x56", 0xf656u)  /* U+E47E ? */
#define SJISLIT_TABLE_(f) f("\xf6\x57", 0xf657u)  /* U+E47F ? */
#define SJISLIT_TABLE_(f) f("\xf6\x58", 0xf658u)  /* U+E480 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x59", 0xf659u)  /* U+E481 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x5a", 0xf65au)  /* U+E482 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x5b", 0xf65bu)  /* U+E483 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x5c", 0xf65cu)  /* U+E484 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x5d", 0xf65du)  /* U+E485 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x5e", 0xf65eu)  /* U+E486 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x5f", 0xf65fu)  /* U+E487 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x60", 0xf660u)  /* U+E488 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x61", 0xf661u)  /* U+E489 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x62", 0xf662u)  /* U+E48A ? */
#define SJISLIT_TABLE_(f) f("\xf6\x63", 0xf663u)  /* U+E48B ? */
#define SJISLIT_TABLE_(f) f("\xf6\x64", 0xf664u)  /* U+E48C ? */
#define SJISLIT_TABLE_(f) f("\xf6\x65", 0xf665u)  /* U+E48D ? */
#define SJISLIT_TABLE_(f) f("\xf6\x66", 0xf666u)  /* U+E48E ? */
#define SJISLIT_TABLE_(f) f("\xf6\x67", 0xf667u)  /* U+E48F ? */
#define SJISLIT_TABLE_(f) f("\xf6\x68", 0xf668u)  /* U+E490 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x69", 0xf669u)  /* U+E491 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x6a", 0xf66au)  /* U+E492 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x6b", 0xf66bu)  /* U+E493 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x6c", 0xf66cu)  /* U+E494 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x6d", 0xf66du)  /* U+E495 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x6e", 0xf66eu)  /* U+E496 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x6f", 0xf66fu)  /* U+E497 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x70", 0xf670u)  /* U+E498 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x71", 0xf671u)  /* U+E499 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x72", 0xf672u)  /* U+E49A ? */
#define SJISLIT_TABLE_(f) f("\xf6\x73", 0xf673u)  /* U+E49B ? */
#define SJISLIT_TABLE_(f) f("\xf6\x74", 0xf674u)  /* U+E49C ? */
#define SJISLIT_TABLE_(f) f("\xf6\x75", 0xf675u)  /* U+E49D ? */
#define SJISLIT_TABLE_(f) f("\xf6\x76", 0xf676u)  /* U+E49E ? */
#define SJISLIT_TABLE_(f) f("\xf6\x77", 0xf677u)  /* U+E49F ? */
#define SJISLIT_TABLE_(f) f("\xf6\x78", 0xf678u)  /* U+E4A0 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x79", 0xf679u)  /* U+E4A1 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x7a", 0xf67au)  /* U+E4A2 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x7b", 0xf67bu)  /* U+E4A3 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x7c", 0xf67cu)  /* U+E4A4 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x7d", 0xf67du)  /* U+E4A5 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x7e", 0xf67eu)  /* U+E4A6 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x80", 0xf680u)  /* U+E4A7 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x81", 0xf681u)  /* U+E4A8 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x82", 0xf682u)  /* U+E4A9 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x83", 0xf683u)  /* U+E4AA ? */
#define SJISLIT_TABLE_(f) f("\xf6\x84", 0xf684u)  /* U+E4AB ? */
#define SJISLIT_TABLE_(f) f("\xf6\x85", 0xf685u)  /* U+E4AC ? */
#define SJISLIT_TABLE_(f) f("\xf6\x86", 0xf686u)  /* U+E4AD ? */
#define SJISLIT_TABLE_(f) f("\xf6\x87", 0xf687u)  /* U+E4AE ? */
#define SJISLIT_TABLE_(f) f("\xf6\x88", 0xf688u)  /* U+E4AF ? */
#define SJISLIT_TABLE_(f) f("\xf6\x89", 0xf689u)  /* U+E4B0 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x8a", 0xf68au)  /* U+E4B1 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x8b", 0xf68bu)  /* U+E4B2 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x8c", 0xf68cu)  /* U+E4B3 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x8d", 0xf68du)  /* U+E4B4 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x8e", 0xf68eu)  /* U+E4B5 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x8f", 0xf68fu)  /* U+E4B6 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x90", 0xf690u)  /* U+E4B7 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x91", 0xf691u)  /* U+E4B8 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x92", 0xf692u)  /* U+E4B9 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x93", 0xf693u)  /* U+E4BA ? */
#define SJISLIT_TABLE_(f) f("\xf6\x94", 0xf694u)  /* U+E4BB ? */
#define SJISLIT_TABLE_(f) f("\xf6\x95", 0xf695u)  /* U+E4BC ? */
#define SJISLIT_TABLE_(f) f("\xf6\x96", 0xf696u)  /* U+E4BD ? */
#define SJISLIT_TABLE_(f) f("\xf6\x97", 0xf697u)  /* U+E4BE ? */
#define SJISLIT_TABLE_(f) f("\xf6\x98", 0xf698u)  /* U+E4BF ? */
#define SJISLIT_TABLE_(f) f("\xf6\x99", 0xf699u)  /* U+E4C0 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x9a", 0xf69au)  /* U+E4C1 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x9b", 0xf69bu)  /* U+E4C2 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x9c", 0xf69cu)  /* U+E4C3 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x9d", 0xf69du)  /* U+E4C4 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x9e", 0xf69eu)  /* U+E4C5 ? */
#define SJISLIT_TABLE_(f) f("\xf6\x9f", 0xf69fu)  /* U+E4C6 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xa0", 0xf6a0u)  /* U+E4C7 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xa1", 0xf6a1u)  /* U+E4C8 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xa2", 0xf6a2u)  /* U+E4C9 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xa3", 0xf6a3u)  /* U+E4CA ? */
#define SJISLIT_TABLE_(f) f("\xf6\xa4", 0xf6a4u)  /* U+E4CB ? */
#define SJISLIT_TABLE_(f) f("\xf6\xa5", 0xf6a5u)  /* U+E4CC ? */
#define SJISLIT_TABLE_(f) f("\xf6\xa6", 0xf6a6u)  /* U+E4CD ? */
#define SJISLIT_TABLE_(f) f("\xf6\xa7", 0xf6a7u)  /* U+E4CE ? */
#define SJISLIT_TABLE_(f) f("\xf6\xa8", 0xf6a8u)  /* U+E4CF ? */
#define SJISLIT_TABLE_(f) f("\xf6\xa9", 0xf6a9u)  /* U+E4D0 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xaa", 0xf6aau)  /* U+E4D1 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xab", 0xf6abu)  /* U+E4D2 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xac", 0xf6acu)  /* U+E4D3 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xad", 0xf6adu)  /* U+E4D4 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xae", 0xf6aeu)  /* U+E4D5 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xaf", 0xf6afu)  /* U+E4D6 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xb0", 0xf6b0u)  /* U+E4D7 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xb1", 0xf6b1u)  /* U+E4D8 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xb2", 0xf6b2u)  /* U+E4D9 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xb3", 0xf6b3u)  /* U+E4DA ? */
#define SJISLIT_TABLE_(f) f("\xf6\xb4", 0xf6b4u)  /* U+E4DB ? */
#define SJISLIT_TABLE_(f) f("\xf6\xb5", 0xf6b5u)  /* U+E4DC ? */
#define SJISLIT_TABLE_(f) f("\xf6\xb6", 0xf6b6u)  /* U+E4DD ? */
#define SJISLIT_TABLE_(f) f("\xf6\xb7", 0xf6b7u)  /* U+E4DE ? */
#define SJISLIT_TABLE_(f) f("\xf6\xb8", 0xf6b8u)  /* U+E4DF ? */
#define SJISLIT_TABLE_(f) f("\xf6\xb9", 0xf6b9u)  /* U+E4E0 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xba", 0xf6bau)  /* U+E4E1 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xbb", 0xf6bbu)  /* U+E4E2 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xbc", 0xf6bcu)  /* U+E4E3 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xbd", 0xf6bdu)  /* U+E4E4 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xbe", 0xf6beu)  /* U+E4E5 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xbf", 0xf6bfu)  /* U+E4E6 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xc0", 0xf6c0u)  /* U+E4E7 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xc1", 0xf6c1u)  /* U+E4E8 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xc2", 0xf6c2u)  /* U+E4E9 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xc3", 0xf6c3u)  /* U+E4EA ? */
#define SJISLIT_TABLE_(f) f("\xf6\xc4", 0xf6c4u)  /* U+E4EB ? */
#define SJISLIT_TABLE_(f) f("\xf6\xc5", 0xf6c5u)  /* U+E4EC ? */
#define SJISLIT_TABLE_(f) f("\xf6\xc6", 0xf6c6u)  /* U+E4ED ? */
#define SJISLIT_TABLE_(f) f("\xf6\xc7", 0xf6c7u)  /* U+E4EE ? */
#define SJISLIT_TABLE_(f) f("\xf6\xc8", 0xf6c8u)  /* U+E4EF ? */
#define SJISLIT_TABLE_(f) f("\xf6\xc9", 0xf6c9u)  /* U+E4F0 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xca", 0xf6cau)  /* U+E4F1 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xcb", 0xf6cbu)  /* U+E4F2 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xcc", 0xf6ccu)  /* U+E4F3 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xcd", 0xf6cdu)  /* U+E4F4 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xce", 0xf6ceu)  /* U+E4F5 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xcf", 0xf6cfu)  /* U+E4F6 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xd0", 0xf6d0u)  /* U+E4F7 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xd1", 0xf6d1u)  /* U+E4F8 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xd2", 0xf6d2u)  /* U+E4F9 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xd3", 0xf6d3u)  /* U+E4FA ? */
#define SJISLIT_TABLE_(f) f("\xf6\xd4", 0xf6d4u)  /* U+E4FB ? */
#define SJISLIT_TABLE_(f) f("\xf6\xd5", 0xf6d5u)  /* U+E4FC ? */
#define SJISLIT_TABLE_(f) f("\xf6\xd6", 0xf6d6u)  /* U+E4FD ? */
#define SJISLIT_TABLE_(f) f("\xf6\xd7", 0xf6d7u)  /* U+E4FE ? */
#define SJISLIT_TABLE_(f) f("\xf6\xd8", 0xf6d8u)  /* U+E4FF ? */
#define SJISLIT_TABLE_(f) f("\xf6\xd9", 0xf6d9u)  /* U+E500 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xda", 0xf6dau)  /* U+E501 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xdb", 0xf6dbu)  /* U+E502 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xdc", 0xf6dcu)  /* U+E503 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xdd", 0xf6ddu)  /* U+E504 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xde", 0xf6deu)  /* U+E505 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xdf", 0xf6dfu)  /* U+E506 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xe0", 0xf6e0u)  /* U+E507 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xe1", 0xf6e1u)  /* U+E508 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xe2", 0xf6e2u)  /* U+E509 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xe3", 0xf6e3u)  /* U+E50A ? */
#define SJISLIT_TABLE_(f) f("\xf6\xe4", 0xf6e4u)  /* U+E50B ? */
#define SJISLIT_TABLE_(f) f("\xf6\xe5", 0xf6e5u)  /* U+E50C ? */
#define SJISLIT_TABLE_(f) f("\xf6\xe6", 0xf6e6u)  /* U+E50D ? */
#define SJISLIT_TABLE_(f) f("\xf6\xe7", 0xf6e7u)  /* U+E50E ? */
#define SJISLIT_TABLE_(f) f("\xf6\xe8", 0xf6e8u)  /* U+E50F ? */
#define SJISLIT_TABLE_(f) f("\xf6\xe9", 0xf6e9u)  /* U+E510 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xea", 0xf6eau)  /* U+E511 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xeb", 0xf6ebu)  /* U+E512 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xec", 0xf6ecu)  /* U+E513 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xed", 0xf6edu)  /* U+E514 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xee", 0xf6eeu)  /* U+E515 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xef", 0xf6efu)  /* U+E516 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xf0", 0xf6f0u)  /* U+E517 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xf1", 0xf6f1u)  /* U+E518 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xf2", 0xf6f2u)  /* U+E519 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xf3", 0xf6f3u)  /* U+E51A ? */
#define SJISLIT_TABLE_(f) f("\xf6\xf4", 0xf6f4u)  /* U+E51B ? */
#define SJISLIT_TABLE_(f) f("\xf6\xf5", 0xf6f5u)  /* U+E51C ? */
#define SJISLIT_TABLE_(f) f("\xf6\xf6", 0xf6f6u)  /* U+E51D ? */
#define SJISLIT_TABLE_(f) f("\xf6\xf7", 0xf6f7u)  /* U+E51E ? */
#define SJISLIT_TABLE_(f) f("\xf6\xf8", 0xf6f8u)  /* U+E51F ? */
#define SJISLIT_TABLE_(f) f("\xf6\xf9", 0xf6f9u)  /* U+E520 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xfa", 0xf6fau)  /* U+E521 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xfb", 0xf6fbu)  /* U+E522 ? */
#define SJISLIT_TABLE_(f) f("\xf6\xfc", 0xf6fcu)  /* U+E523 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x40", 0xf740u)  /* U+E524 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x41", 0xf741u)  /* U+E525 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x42", 0xf742u)  /* U+E526 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x43", 0xf743u)  /* U+E527 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x44", 0xf744u)  /* U+E528 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x45", 0xf745u)  /* U+E529 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x46", 0xf746u)  /* U+E52A ? */
#define SJISLIT_TABLE_(f) f("\xf7\x47", 0xf747u)  /* U+E52B ? */
#define SJISLIT_TABLE_(f) f("\xf7\x48", 0xf748u)  /* U+E52C ? */
#define SJISLIT_TABLE_(f) f("\xf7\x49", 0xf749u)  /* U+E52D ? */
#define SJISLIT_TABLE_(f) f("\xf7\x4a", 0xf74au)  /* U+E52E ? */
#define SJISLIT_TABLE_(f) f("\xf7\x4b", 0xf74bu)  /* U+E52F ? */
#define SJISLIT_TABLE_(f) f("\xf7\x4c", 0xf74cu)  /* U+E530 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x4d", 0xf74du)  /* U+E531 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x4e", 0xf74eu)  /* U+E532 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x4f", 0xf74fu)  /* U+E533 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x50", 0xf750u)  /* U+E534 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x51", 0xf751u)  /* U+E535 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x52", 0xf752u)  /* U+E536 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x53", 0xf753u)  /* U+E537 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x54", 0xf754u)  /* U+E538 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x55", 0xf755u)  /* U+E539 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x56", 0xf756u)  /* U+E53A ? */
#define SJISLIT_TABLE_(f) f("\xf7\x57", 0xf757u)  /* U+E53B ? */
#define SJISLIT_TABLE_(f) f("\xf7\x58", 0xf758u)  /* U+E53C ? */
#define SJISLIT_TABLE_(f) f("\xf7\x59", 0xf759u)  /* U+E53D ? */
#define SJISLIT_TABLE_(f) f("\xf7\x5a", 0xf75au)  /* U+E53E ? */
#define SJISLIT_TABLE_(f) f("\xf7\x5b", 0xf75bu)  /* U+E53F ? */
#define SJISLIT_TABLE_(f) f("\xf7\x5c", 0xf75cu)  /* U+E540 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x5d", 0xf75du)  /* U+E541 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x5e", 0xf75eu)  /* U+E542 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x5f", 0xf75fu)  /* U+E543 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x60", 0xf760u)  /* U+E544 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x61", 0xf761u)  /* U+E545 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x62", 0xf762u)  /* U+E546 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x63", 0xf763u)  /* U+E547 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x64", 0xf764u)  /* U+E548 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x65", 0xf765u)  /* U+E549 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x66", 0xf766u)  /* U+E54A ? */
#define SJISLIT_TABLE_(f) f("\xf7\x67", 0xf767u)  /* U+E54B ? */
#define SJISLIT_TABLE_(f) f("\xf7\x68", 0xf768u)  /* U+E54C ? */
#define SJISLIT_TABLE_(f) f("\xf7\x69", 0xf769u)  /* U+E54D ? */
#define SJISLIT_TABLE_(f) f("\xf7\x6a", 0xf76au)  /* U+E54E ? */
#define SJISLIT_TABLE_(f) f("\xf7\x6b", 0xf76bu)  /* U+E54F ? */
#define SJISLIT_TABLE_(f) f("\xf7\x6c", 0xf76cu)  /* U+E550 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x6d", 0xf76du)  /* U+E551 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x6e", 0xf76eu)  /* U+E552 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x6f", 0xf76fu)  /* U+E553 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x70", 0xf770u)  /* U+E554 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x71", 0xf771u)  /* U+E555 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x72", 0xf772u)  /* U+E556 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x73", 0xf773u)  /* U+E557 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x74", 0xf774u)  /* U+E558 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x75", 0xf775u)  /* U+E559 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x76", 0xf776u)  /* U+E55A ? */
#define SJISLIT_TABLE_(f) f("\xf7\x77", 0xf777u)  /* U+E55B ? */
#define SJISLIT_TABLE_(f) f("\xf7\x78", 0xf778u)  /* U+E55C ? */
#define SJISLIT_TABLE_(f) f("\xf7\x79", 0xf779u)  /* U+E55D ? */
#define SJISLIT_TABLE_(f) f("\xf7\x7a", 0xf77au)  /* U+E55E ? */
#define SJISLIT_TABLE_(f) f("\xf7\x7b", 0xf77bu)  /* U+E55F ? */
#define SJISLIT_TABLE_(f) f("\xf7\x7c", 0xf77cu)  /* U+E560 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x7d", 0xf77du)  /* U+E561 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x7e", 0xf77eu)  /* U+E562 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x80", 0xf780u)  /* U+E563 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x81", 0xf781u)  /* U+E564 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x82", 0xf782u)  /* U+E565 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x83", 0xf783u)  /* U+E566 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x84", 0xf784u)  /* U+E567 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x85", 0xf785u)  /* U+E568 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x86", 0xf786u)  /* U+E569 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x87", 0xf787u)  /* U+E56A ? */
#define SJISLIT_TABLE_(f) f("\xf7\x88", 0xf788u)  /* U+E56B ? */
#define SJISLIT_TABLE_(f) f("\xf7\x89", 0xf789u)  /* U+E56C ? */
#define SJISLIT_TABLE_(f) f("\xf7\x8a", 0xf78au)  /* U+E56D ? */
#define SJISLIT_TABLE_(f) f("\xf7\x8b", 0xf78bu)  /* U+E56E ? */
#define SJISLIT_TABLE_(f) f("\xf7\x8c", 0xf78cu)  /* U+E56F ? */
#define SJISLIT_TABLE_(f) f("\xf7\x8d", 0xf78du)  /* U+E570 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x8e", 0xf78eu)  /* U+E571 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x8f", 0xf78fu)  /* U+E572 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x90", 0xf790u)  /* U+E573 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x91", 0xf791u)  /* U+E574 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x92", 0xf792u)  /* U+E575 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x93", 0xf793u)  /* U+E576 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x94", 0xf794u)  /* U+E577 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x95", 0xf795u)  /* U+E578 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x96", 0xf796u)  /* U+E579 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x97", 0xf797u)  /* U+E57A ? */
#define SJISLIT_TABLE_(f) f("\xf7\x98", 0xf798u)  /* U+E57B ? */
#define SJISLIT_TABLE_(f) f("\xf7\x99", 0xf799u)  /* U+E57C ? */
#define SJISLIT_TABLE_(f) f("\xf7\x9a", 0xf79au)  /* U+E57D ? */
#define SJISLIT_TABLE_(f) f("\xf7\x9b", 0xf79bu)  /* U+E57E ? */
#define SJISLIT_TABLE_(f) f("\xf7\x9c", 0xf79cu)  /* U+E57F ? */
#define SJISLIT_TABLE_(f) f("\xf7\x9d", 0xf79du)  /* U+E580 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x9e", 0xf79eu)  /* U+E581 ? */
#define SJISLIT_TABLE_(f) f("\xf7\x9f", 0xf79fu)  /* U+E582 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xa0", 0xf7a0u)  /* U+E583 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xa1", 0xf7a1u)  /* U+E584 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xa2", 0xf7a2u)  /* U+E585 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xa3", 0xf7a3u)  /* U+E586 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xa4", 0xf7a4u)  /* U+E587 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xa5", 0xf7a5u)  /* U+E588 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xa6", 0xf7a6u)  /* U+E589 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xa7", 0xf7a7u)  /* U+E58A ? */
#define SJISLIT_TABLE_(f) f("\xf7\xa8", 0xf7a8u)  /* U+E58B ? */
#define SJISLIT_TABLE_(f) f("\xf7\xa9", 0xf7a9u)  /* U+E58C ? */
#define SJISLIT_TABLE_(f) f("\xf7\xaa", 0xf7aau)  /* U+E58D ? */
#define SJISLIT_TABLE_(f) f("\xf7\xab", 0xf7abu)  /* U+E58E ? */
#define SJISLIT_TABLE_(f) f("\xf7\xac", 0xf7acu)  /* U+E58F ? */
#define SJISLIT_TABLE_(f) f("\xf7\xad", 0xf7adu)  /* U+E590 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xae", 0xf7aeu)  /* U+E591 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xaf", 0xf7afu)  /* U+E592 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xb0", 0xf7b0u)  /* U+E593 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xb1", 0xf7b1u)  /* U+E594 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xb2", 0xf7b2u)  /* U+E595 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xb3", 0xf7b3u)  /* U+E596 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xb4", 0xf7b4u)  /* U+E597 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xb5", 0xf7b5u)  /* U+E598 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xb6", 0xf7b6u)  /* U+E599 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xb7", 0xf7b7u)  /* U+E59A ? */
#define SJISLIT_TABLE_(f) f("\xf7\xb8", 0xf7b8u)  /* U+E59B ? */
#define SJISLIT_TABLE_(f) f("\xf7\xb9", 0xf7b9u)  /* U+E59C ? */
#define SJISLIT_TABLE_(f) f("\xf7\xba", 0xf7bau)  /* U+E59D ? */
#define SJISLIT_TABLE_(f) f("\xf7\xbb", 0xf7bbu)  /* U+E59E ? */
#define SJISLIT_TABLE_(f) f("\xf7\xbc", 0xf7bcu)  /* U+E59F ? */
#define SJISLIT_TABLE_(f) f("\xf7\xbd", 0xf7bdu)  /* U+E5A0 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xbe", 0xf7beu)  /* U+E5A1 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xbf", 0xf7bfu)  /* U+E5A2 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xc0", 0xf7c0u)  /* U+E5A3 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xc1", 0xf7c1u)  /* U+E5A4 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xc2", 0xf7c2u)  /* U+E5A5 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xc3", 0xf7c3u)  /* U+E5A6 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xc4", 0xf7c4u)  /* U+E5A7 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xc5", 0xf7c5u)  /* U+E5A8 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xc6", 0xf7c6u)  /* U+E5A9 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xc7", 0xf7c7u)  /* U+E5AA ? */
#define SJISLIT_TABLE_(f) f("\xf7\xc8", 0xf7c8u)  /* U+E5AB ? */
#define SJISLIT_TABLE_(f) f("\xf7\xc9", 0xf7c9u)  /* U+E5AC ? */
#define SJISLIT_TABLE_(f) f("\xf7\xca", 0xf7cau)  /* U+E5AD ? */
#define SJISLIT_TABLE_(f) f("\xf7\xcb", 0xf7cbu)  /* U+E5AE ? */
#define SJISLIT_TABLE_(f) f("\xf7\xcc", 0xf7ccu)  /* U+E5AF ? */
#define SJISLIT_TABLE_(f) f("\xf7\xcd", 0xf7cdu)  /* U+E5B0 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xce", 0xf7ceu)  /* U+E5B1 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xcf", 0xf7cfu)  /* U+E5B2 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xd0", 0xf7d0u)  /* U+E5B3 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xd1", 0xf7d1u)  /* U+E5B4 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xd2", 0xf7d2u)  /* U+E5B5 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xd3", 0xf7d3u)  /* U+E5B6 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xd4", 0xf7d4u)  /* U+E5B7 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xd5", 0xf7d5u)  /* U+E5B8 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xd6", 0xf7d6u)  /* U+E5B9 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xd7", 0xf7d7u)  /* U+E5BA ? */
#define SJISLIT_TABLE_(f) f("\xf7\xd8", 0xf7d8u)  /* U+E5BB ? */
#define SJISLIT_TABLE_(f) f("\xf7\xd9", 0xf7d9u)  /* U+E5BC ? */
#define SJISLIT_TABLE_(f) f("\xf7\xda", 0xf7dau)  /* U+E5BD ? */
#define SJISLIT_TABLE_(f) f("\xf7\xdb", 0xf7dbu)  /* U+E5BE ? */
#define SJISLIT_TABLE_(f) f("\xf7\xdc", 0xf7dcu)  /* U+E5BF ? */
#define SJISLIT_TABLE_(f) f("\xf7\xdd", 0xf7ddu)  /* U+E5C0 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xde", 0xf7deu)  /* U+E5C1 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xdf", 0xf7dfu)  /* U+E5C2 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xe0", 0xf7e0u)  /* U+E5C3 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xe1", 0xf7e1u)  /* U+E5C4 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xe2", 0xf7e2u)  /* U+E5C5 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xe3", 0xf7e3u)  /* U+E5C6 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xe4", 0xf7e4u)  /* U+E5C7 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xe5", 0xf7e5u)  /* U+E5C8 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xe6", 0xf7e6u)  /* U+E5C9 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xe7", 0xf7e7u)  /* U+E5CA ? */
#define SJISLIT_TABLE_(f) f("\xf7\xe8", 0xf7e8u)  /* U+E5CB ? */
#define SJISLIT_TABLE_(f) f("\xf7\xe9", 0xf7e9u)  /* U+E5CC ? */
#define SJISLIT_TABLE_(f) f("\xf7\xea", 0xf7eau)  /* U+E5CD ? */
#define SJISLIT_TABLE_(f) f("\xf7\xeb", 0xf7ebu)  /* U+E5CE ? */
#define SJISLIT_TABLE_(f) f("\xf7\xec", 0xf7ecu)  /* U+E5CF ? */
#define SJISLIT_TABLE_(f) f("\xf7\xed", 0xf7edu)  /* U+E5D0 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xee", 0xf7eeu)  /* U+E5D1 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xef", 0xf7efu)  /* U+E5D2 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xf0", 0xf7f0u)  /* U+E5D3 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xf1", 0xf7f1u)  /* U+E5D4 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xf2", 0xf7f2u)  /* U+E5D5 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xf3", 0xf7f3u)  /* U+E5D6 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xf4", 0xf7f4u)  /* U+E5D7 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xf5", 0xf7f5u)  /* U+E5D8 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xf6", 0xf7f6u)  /* U+E5D9 ? */
#define SJISLIT_TABLE_(f) f("\xf7\xf7", 0xf7f7u)  /* U+E5DA ? */
#define SJISLIT_TABLE_(f) f("\xf7\xf8", 0xf7f8u)  /* U+E5DB ? */
#define SJISLIT_TABLE_(f) f("\xf7\xf9", 0xf7f9u)  /* U+E5DC ? */
#define SJISLIT_TABLE_(f) f("\xf7\xfa", 0xf7fau)  /* U+E5DD ? */
#define SJISLIT_TABLE_(f) f("\xf7\xfb", 0xf7fbu)  /* U+E5DE ? */
#define SJISLIT_TABLE_(f) f("\xf7\xfc", 0xf7fcu)  /* U+E5DF ? */
#define SJISLIT_TABLE_(f) f("\xf8\x40", 0xf840u)  /* U+E5E0 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x41", 0xf841u)  /* U+E5E1 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x42", 0xf842u)  /* U+E5E2 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x43", 0xf843u)  /* U+E5E3 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x44", 0xf844u)  /* U+E5E4 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x45", 0xf845u)  /* U+E5E5 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x46", 0xf846u)  /* U+E5E6 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x47", 0xf847u)  /* U+E5E7 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x48", 0xf848u)  /* U+E5E8 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x49", 0xf849u)  /* U+E5E9 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x4a", 0xf84au)  /* U+E5EA ? */
#define SJISLIT_TABLE_(f) f("\xf8\x4b", 0xf84bu)  /* U+E5EB ? */
#define SJISLIT_TABLE_(f) f("\xf8\x4c", 0xf84cu)  /* U+E5EC ? */
#define SJISLIT_TABLE_(f) f("\xf8\x4d", 0xf84du)  /* U+E5ED ? */
#define SJISLIT_TABLE_(f) f("\xf8\x4e", 0xf84eu)  /* U+E5EE ? */
#define SJISLIT_TABLE_(f) f("\xf8\x4f", 0xf84fu)  /* U+E5EF ? */
#define SJISLIT_TABLE_(f) f("\xf8\x50", 0xf850u)  /* U+E5F0 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x51", 0xf851u)  /* U+E5F1 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x52", 0xf852u)  /* U+E5F2 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x53", 0xf853u)  /* U+E5F3 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x54", 0xf854u)  /* U+E5F4 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x55", 0xf855u)  /* U+E5F5 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x56", 0xf856u)  /* U+E5F6 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x57", 0xf857u)  /* U+E5F7 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x58", 0xf858u)  /* U+E5F8 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x59", 0xf859u)  /* U+E5F9 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x5a", 0xf85au)  /* U+E5FA ? */
#define SJISLIT_TABLE_(f) f("\xf8\x5b", 0xf85bu)  /* U+E5FB ? */
#define SJISLIT_TABLE_(f) f("\xf8\x5c", 0xf85cu)  /* U+E5FC ? */
#define SJISLIT_TABLE_(f) f("\xf8\x5d", 0xf85du)  /* U+E5FD ? */
#define SJISLIT_TABLE_(f) f("\xf8\x5e", 0xf85eu)  /* U+E5FE ? */
#define SJISLIT_TABLE_(f) f("\xf8\x5f", 0xf85fu)  /* U+E5FF ? */
#define SJISLIT_TABLE_(f) f("\xf8\x60", 0xf860u)  /* U+E600 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x61", 0xf861u)  /* U+E601 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x62", 0xf862u)  /* U+E602 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x63", 0xf863u)  /* U+E603 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x64", 0xf864u)  /* U+E604 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x65", 0xf865u)  /* U+E605 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x66", 0xf866u)  /* U+E606 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x67", 0xf867u)  /* U+E607 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x68", 0xf868u)  /* U+E608 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x69", 0xf869u)  /* U+E609 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x6a", 0xf86au)  /* U+E60A ? */
#define SJISLIT_TABLE_(f) f("\xf8\x6b", 0xf86bu)  /* U+E60B ? */
#define SJISLIT_TABLE_(f) f("\xf8\x6c", 0xf86cu)  /* U+E60C ? */
#define SJISLIT_TABLE_(f) f("\xf8\x6d", 0xf86du)  /* U+E60D ? */
#define SJISLIT_TABLE_(f) f("\xf8\x6e", 0xf86eu)  /* U+E60E ? */
#define SJISLIT_TABLE_(f) f("\xf8\x6f", 0xf86fu)  /* U+E60F ? */
#define SJISLIT_TABLE_(f) f("\xf8\x70", 0xf870u)  /* U+E610 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x71", 0xf871u)  /* U+E611 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x72", 0xf872u)  /* U+E612 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x73", 0xf873u)  /* U+E613 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x74", 0xf874u)  /* U+E614 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x75", 0xf875u)  /* U+E615 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x76", 0xf876u)  /* U+E616 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x77", 0xf877u)  /* U+E617 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x78", 0xf878u)  /* U+E618 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x79", 0xf879u)  /* U+E619 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x7a", 0xf87au)  /* U+E61A ? */
#define SJISLIT_TABLE_(f) f("\xf8\x7b", 0xf87bu)  /* U+E61B ? */
#define SJISLIT_TABLE_(f) f("\xf8\x7c", 0xf87cu)  /* U+E61C ? */
#define SJISLIT_TABLE_(f) f("\xf8\x7d", 0xf87du)  /* U+E61D ? */
#define SJISLIT_TABLE_(f) f("\xf8\x7e", 0xf87eu)  /* U+E61E ? */
#define SJISLIT_TABLE_(f) f("\xf8\x80", 0xf880u)  /* U+E61F ? */
#define SJISLIT_TABLE_(f) f("\xf8\x81", 0xf881u)  /* U+E620 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x82", 0xf882u)  /* U+E621 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x83", 0xf883u)  /* U+E622 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x84", 0xf884u)  /* U+E623 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x85", 0xf885u)  /* U+E624 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x86", 0xf886u)  /* U+E625 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x87", 0xf887u)  /* U+E626 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x88", 0xf888u)  /* U+E627 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x89", 0xf889u)  /* U+E628 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x8a", 0xf88au)  /* U+E629 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x8b", 0xf88bu)  /* U+E62A ? */
#define SJISLIT_TABLE_(f) f("\xf8\x8c", 0xf88cu)  /* U+E62B ? */
#define SJISLIT_TABLE_(f) f("\xf8\x8d", 0xf88du)  /* U+E62C ? */
#define SJISLIT_TABLE_(f) f("\xf8\x8e", 0xf88eu)  /* U+E62D ? */
#define SJISLIT_TABLE_(f) f("\xf8\x8f", 0xf88fu)  /* U+E62E ? */
#define SJISLIT_TABLE_(f) f("\xf8\x90", 0xf890u)  /* U+E62F ? */
#define SJISLIT_TABLE_(f) f("\xf8\x91", 0xf891u)  /* U+E630 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x92", 0xf892u)  /* U+E631 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x93", 0xf893u)  /* U+E632 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x94", 0xf894u)  /* U+E633 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x95", 0xf895u)  /* U+E634 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x96", 0xf896u)  /* U+E635 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x97", 0xf897u)  /* U+E636 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x98", 0xf898u)  /* U+E637 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x99", 0xf899u)  /* U+E638 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x9a", 0xf89au)  /* U+E639 ? */
#define SJISLIT_TABLE_(f) f("\xf8\x9b", 0xf89bu)  /* U+E63A ? */
#define SJISLIT_TABLE_(f) f("\xf8\x9c", 0xf89cu)  /* U+E63B ? */
#define SJISLIT_TABLE_(f) f("\xf8\x9d", 0xf89du)  /* U+E63C ? */
#define SJISLIT_TABLE_(f) f("\xf8\x9e", 0xf89eu)  /* U+E63D ? */
#define SJISLIT_TABLE_(f) f("\xf8\x9f", 0xf89fu)  /* U+E63E ? */
#define SJISLIT_TABLE_(f) f("\xf8\xa0", 0xf8a0u)  /* U+E63F ? */
#define SJISLIT_TABLE_(f) f("\xf8\xa1", 0xf8a1u)  /* U+E640 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xa2", 0xf8a2u)  /* U+E641 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xa3", 0xf8a3u)  /* U+E642 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xa4", 0xf8a4u)  /* U+E643 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xa5", 0xf8a5u)  /* U+E644 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xa6", 0xf8a6u)  /* U+E645 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xa7", 0xf8a7u)  /* U+E646 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xa8", 0xf8a8u)  /* U+E647 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xa9", 0xf8a9u)  /* U+E648 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xaa", 0xf8aau)  /* U+E649 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xab", 0xf8abu)  /* U+E64A ? */
#define SJISLIT_TABLE_(f) f("\xf8\xac", 0xf8acu)  /* U+E64B ? */
#define SJISLIT_TABLE_(f) f("\xf8\xad", 0xf8adu)  /* U+E64C ? */
#define SJISLIT_TABLE_(f) f("\xf8\xae", 0xf8aeu)  /* U+E64D ? */
#define SJISLIT_TABLE_(f) f("\xf8\xaf", 0xf8afu)  /* U+E64E ? */
#define SJISLIT_TABLE_(f) f("\xf8\xb0", 0xf8b0u)  /* U+E64F ? */
#define SJISLIT_TABLE_(f) f("\xf8\xb1", 0xf8b1u)  /* U+E650 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xb2", 0xf8b2u)  /* U+E651 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xb3", 0xf8b3u)  /* U+E652 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xb4", 0xf8b4u)  /* U+E653 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xb5", 0xf8b5u)  /* U+E654 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xb6", 0xf8b6u)  /* U+E655 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xb7", 0xf8b7u)  /* U+E656 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xb8", 0xf8b8u)  /* U+E657 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xb9", 0xf8b9u)  /* U+E658 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xba", 0xf8bau)  /* U+E659 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xbb", 0xf8bbu)  /* U+E65A ? */
#define SJISLIT_TABLE_(f) f("\xf8\xbc", 0xf8bcu)  /* U+E65B ? */
#define SJISLIT_TABLE_(f) f("\xf8\xbd", 0xf8bdu)  /* U+E65C ? */
#define SJISLIT_TABLE_(f) f("\xf8\xbe", 0xf8beu)  /* U+E65D ? */
#define SJISLIT_TABLE_(f) f("\xf8\xbf", 0xf8bfu)  /* U+E65E ? */
#define SJISLIT_TABLE_(f) f("\xf8\xc0", 0xf8c0u)  /* U+E65F ? */
#define SJISLIT_TABLE_(f) f("\xf8\xc1", 0xf8c1u)  /* U+E660 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xc2", 0xf8c2u)  /* U+E661 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xc3", 0xf8c3u)  /* U+E662 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xc4", 0xf8c4u)  /* U+E663 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xc5", 0xf8c5u)  /* U+E664 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xc6", 0xf8c6u)  /* U+E665 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xc7", 0xf8c7u)  /* U+E666 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xc8", 0xf8c8u)  /* U+E667 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xc9", 0xf8c9u)  /* U+E668 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xca", 0xf8cau)  /* U+E669 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xcb", 0xf8cbu)  /* U+E66A ? */
#define SJISLIT_TABLE_(f) f("\xf8\xcc", 0xf8ccu)  /* U+E66B ? */
#define SJISLIT_TABLE_(f) f("\xf8\xcd", 0xf8cdu)  /* U+E66C ? */
#define SJISLIT_TABLE_(f) f("\xf8\xce", 0xf8ceu)  /* U+E66D ? */
#define SJISLIT_TABLE_(f) f("\xf8\xcf", 0xf8cfu)  /* U+E66E ? */
#define SJISLIT_TABLE_(f) f("\xf8\xd0", 0xf8d0u)  /* U+E66F ? */
#define SJISLIT_TABLE_(f) f("\xf8\xd1", 0xf8d1u)  /* U+E670 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xd2", 0xf8d2u)  /* U+E671 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xd3", 0xf8d3u)  /* U+E672 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xd4", 0xf8d4u)  /* U+E673 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xd5", 0xf8d5u)  /* U+E674 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xd6", 0xf8d6u)  /* U+E675 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xd7", 0xf8d7u)  /* U+E676 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xd8", 0xf8d8u)  /* U+E677 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xd9", 0xf8d9u)  /* U+E678 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xda", 0xf8dau)  /* U+E679 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xdb", 0xf8dbu)  /* U+E67A ? */
#define SJISLIT_TABLE_(f) f("\xf8\xdc", 0xf8dcu)  /* U+E67B ? */
#define SJISLIT_TABLE_(f) f("\xf8\xdd", 0xf8ddu)  /* U+E67C ? */
#define SJISLIT_TABLE_(f) f("\xf8\xde", 0xf8deu)  /* U+E67D ? */
#define SJISLIT_TABLE_(f) f("\xf8\xdf", 0xf8dfu)  /* U+E67E ? */
#define SJISLIT_TABLE_(f) f("\xf8\xe0", 0xf8e0u)  /* U+E67F ? */
#define SJISLIT_TABLE_(f) f("\xf8\xe1", 0xf8e1u)  /* U+E680 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xe2", 0xf8e2u)  /* U+E681 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xe3", 0xf8e3u)  /* U+E682 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xe4", 0xf8e4u)  /* U+E683 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xe5", 0xf8e5u)  /* U+E684 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xe6", 0xf8e6u)  /* U+E685 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xe7", 0xf8e7u)  /* U+E686 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xe8", 0xf8e8u)  /* U+E687 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xe9", 0xf8e9u)  /* U+E688 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xea", 0xf8eau)  /* U+E689 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xeb", 0xf8ebu)  /* U+E68A ? */
#define SJISLIT_TABLE_(f) f("\xf8\xec", 0xf8ecu)  /* U+E68B ? */
#define SJISLIT_TABLE_(f) f("\xf8\xed", 0xf8edu)  /* U+E68C ? */
#define SJISLIT_TABLE_(f) f("\xf8\xee", 0xf8eeu)  /* U+E68D ? */
#define SJISLIT_TABLE_(f) f("\xf8\xef", 0xf8efu)  /* U+E68E ? */
#define SJISLIT_TABLE_(f) f("\xf8\xf0", 0xf8f0u)  /* U+E68F ? */
#define SJISLIT_TABLE_(f) f("\xf8\xf1", 0xf8f1u)  /* U+E690 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xf2", 0xf8f2u)  /* U+E691 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xf3", 0xf8f3u)  /* U+E692 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xf4", 0xf8f4u)  /* U+E693 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xf5", 0xf8f5u)  /* U+E694 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xf6", 0xf8f6u)  /* U+E695 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xf7", 0xf8f7u)  /* U+E696 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xf8", 0xf8f8u)  /* U+E697 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xf9", 0xf8f9u)  /* U+E698 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xfa", 0xf8fau)  /* U+E699 ? */
#define SJISLIT_TABLE_(f) f("\xf8\xfb", 0xf8fbu)  /* U+E69A ? */
#define SJISLIT_TABLE_(f) f("\xf8\xfc", 0xf8fcu)  /* U+E69B ? */
#define SJISLIT_TABLE_(f) f("\xf9\x40", 0xf940u)  /* U+E69C ? */
#define SJISLIT_TABLE_(f) f("\xf9\x41", 0xf941u)  /* U+E69D ? */
#define SJISLIT_TABLE_(f) f("\xf9\x42", 0xf942u)  /* U+E69E ? */
#define SJISLIT_TABLE_(f) f("\xf9\x43", 0xf943u)  /* U+E69F ? */
#define SJISLIT_TABLE_(f) f("\xf9\x44", 0xf944u)  /* U+E6A0 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x45", 0xf945u)  /* U+E6A1 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x46", 0xf946u)  /* U+E6A2 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x47", 0xf947u)  /* U+E6A3 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x48", 0xf948u)  /* U+E6A4 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x49", 0xf949u)  /* U+E6A5 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x4a", 0xf94au)  /* U+E6A6 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x4b", 0xf94bu)  /* U+E6A7 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x4c", 0xf94cu)  /* U+E6A8 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x4d", 0xf94du)  /* U+E6A9 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x4e", 0xf94eu)  /* U+E6AA ? */
#define SJISLIT_TABLE_(f) f("\xf9\x4f", 0xf94fu)  /* U+E6AB ? */
#define SJISLIT_TABLE_(f) f("\xf9\x50", 0xf950u)  /* U+E6AC ? */
#define SJISLIT_TABLE_(f) f("\xf9\x51", 0xf951u)  /* U+E6AD ? */
#define SJISLIT_TABLE_(f) f("\xf9\x52", 0xf952u)  /* U+E6AE ? */
#define SJISLIT_TABLE_(f) f("\xf9\x53", 0xf953u)  /* U+E6AF ? */
#define SJISLIT_TABLE_(f) f("\xf9\x54", 0xf954u)  /* U+E6B0 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x55", 0xf955u)  /* U+E6B1 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x56", 0xf956u)  /* U+E6B2 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x57", 0xf957u)  /* U+E6B3 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x58", 0xf958u)  /* U+E6B4 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x59", 0xf959u)  /* U+E6B5 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x5a", 0xf95au)  /* U+E6B6 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x5b", 0xf95bu)  /* U+E6B7 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x5c", 0xf95cu)  /* U+E6B8 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x5d", 0xf95du)  /* U+E6B9 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x5e", 0xf95eu)  /* U+E6BA ? */
#define SJISLIT_TABLE_(f) f("\xf9\x5f", 0xf95fu)  /* U+E6BB ? */
#define SJISLIT_TABLE_(f) f("\xf9\x60", 0xf960u)  /* U+E6BC ? */
#define SJISLIT_TABLE_(f) f("\xf9\x61", 0xf961u)  /* U+E6BD ? */
#define SJISLIT_TABLE_(f) f("\xf9\x62", 0xf962u)  /* U+E6BE ? */
#define SJISLIT_TABLE_(f) f("\xf9\x63", 0xf963u)  /* U+E6BF ? */
#define SJISLIT_TABLE_(f) f("\xf9\x64", 0xf964u)  /* U+E6C0 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x65", 0xf965u)  /* U+E6C1 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x66", 0xf966u)  /* U+E6C2 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x67", 0xf967u)  /* U+E6C3 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x68", 0xf968u)  /* U+E6C4 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x69", 0xf969u)  /* U+E6C5 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x6a", 0xf96au)  /* U+E6C6 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x6b", 0xf96bu)  /* U+E6C7 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x6c", 0xf96cu)  /* U+E6C8 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x6d", 0xf96du)  /* U+E6C9 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x6e", 0xf96eu)  /* U+E6CA ? */
#define SJISLIT_TABLE_(f) f("\xf9\x6f", 0xf96fu)  /* U+E6CB ? */
#define SJISLIT_TABLE_(f) f("\xf9\x70", 0xf970u)  /* U+E6CC ? */
#define SJISLIT_TABLE_(f) f("\xf9\x71", 0xf971u)  /* U+E6CD ? */
#define SJISLIT_TABLE_(f) f("\xf9\x72", 0xf972u)  /* U+E6CE ? */
#define SJISLIT_TABLE_(f) f("\xf9\x73", 0xf973u)  /* U+E6CF ? */
#define SJISLIT_TABLE_(f) f("\xf9\x74", 0xf974u)  /* U+E6D0 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x75", 0xf975u)  /* U+E6D1 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x76", 0xf976u)  /* U+E6D2 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x77", 0xf977u)  /* U+E6D3 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x78", 0xf978u)  /* U+E6D4 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x79", 0xf979u)  /* U+E6D5 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x7a", 0xf97au)  /* U+E6D6 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x7b", 0xf97bu)  /* U+E6D7 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x7c", 0xf97cu)  /* U+E6D8 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x7d", 0xf97du)  /* U+E6D9 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x7e", 0xf97eu)  /* U+E6DA ? */
#define SJISLIT_TABLE_(f) f("\xf9\x80", 0xf980u)  /* U+E6DB ? */
#define SJISLIT_TABLE_(f) f("\xf9\x81", 0xf981u)  /* U+E6DC ? */
#define SJISLIT_TABLE_(f) f("\xf9\x82", 0xf982u)  /* U+E6DD ? */
#define SJISLIT_TABLE_(f) f("\xf9\x83", 0xf983u)  /* U+E6DE ? */
#define SJISLIT_TABLE_(f) f("\xf9\x84", 0xf984u)  /* U+E6DF ? */
#define SJISLIT_TABLE_(f) f("\xf9\x85", 0xf985u)  /* U+E6E0 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x86", 0xf986u)  /* U+E6E1 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x87", 0xf987u)  /* U+E6E2 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x88", 0xf988u)  /* U+E6E3 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x89", 0xf989u)  /* U+E6E4 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x8a", 0xf98au)  /* U+E6E5 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x8b", 0xf98bu)  /* U+E6E6 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x8c", 0xf98cu)  /* U+E6E7 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x8d", 0xf98du)  /* U+E6E8 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x8e", 0xf98eu)  /* U+E6E9 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x8f", 0xf98fu)  /* U+E6EA ? */
#define SJISLIT_TABLE_(f) f("\xf9\x90", 0xf990u)  /* U+E6EB ? */
#define SJISLIT_TABLE_(f) f("\xf9\x91", 0xf991u)  /* U+E6EC ? */
#define SJISLIT_TABLE_(f) f("\xf9\x92", 0xf992u)  /* U+E6ED ? */
#define SJISLIT_TABLE_(f) f("\xf9\x93", 0xf993u)  /* U+E6EE ? */
#define SJISLIT_TABLE_(f) f("\xf9\x94", 0xf994u)  /* U+E6EF ? */
#define SJISLIT_TABLE_(f) f("\xf9\x95", 0xf995u)  /* U+E6F0 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x96", 0xf996u)  /* U+E6F1 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x97", 0xf997u)  /* U+E6F2 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x98", 0xf998u)  /* U+E6F3 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x99", 0xf999u)  /* U+E6F4 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x9a", 0xf99au)  /* U+E6F5 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x9b", 0xf99bu)  /* U+E6F6 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x9c", 0xf99cu)  /* U+E6F7 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x9d", 0xf99du)  /* U+E6F8 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x9e", 0xf99eu)  /* U+E6F9 ? */
#define SJISLIT_TABLE_(f) f("\xf9\x9f", 0xf99fu)  /* U+E6FA ? */
#define SJISLIT_TABLE_(f) f("\xf9\xa0", 0xf9a0u)  /* U+E6FB ? */
#define SJISLIT_TABLE_(f) f("\xf9\xa1", 0xf9a1u)  /* U+E6FC ? */
#define SJISLIT_TABLE_(f) f("\xf9\xa2", 0xf9a2u)  /* U+E6FD ? */
#define SJISLIT_TABLE_(f) f("\xf9\xa3", 0xf9a3u)  /* U+E6FE ? */
#define SJISLIT_TABLE_(f) f("\xf9\xa4", 0xf9a4u)  /* U+E6FF ? */
#define SJISLIT_TABLE_(f) f("\xf9\xa5", 0xf9a5u)  /* U+E700 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xa6", 0xf9a6u)  /* U+E701 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xa7", 0xf9a7u)  /* U+E702 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xa8", 0xf9a8u)  /* U+E703 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xa9", 0xf9a9u)  /* U+E704 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xaa", 0xf9aau)  /* U+E705 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xab", 0xf9abu)  /* U+E706 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xac", 0xf9acu)  /* U+E707 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xad", 0xf9adu)  /* U+E708 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xae", 0xf9aeu)  /* U+E709 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xaf", 0xf9afu)  /* U+E70A ? */
#define SJISLIT_TABLE_(f) f("\xf9\xb0", 0xf9b0u)  /* U+E70B ? */
#define SJISLIT_TABLE_(f) f("\xf9\xb1", 0xf9b1u)  /* U+E70C ? */
#define SJISLIT_TABLE_(f) f("\xf9\xb2", 0xf9b2u)  /* U+E70D ? */
#define SJISLIT_TABLE_(f) f("\xf9\xb3", 0xf9b3u)  /* U+E70E ? */
#define SJISLIT_TABLE_(f) f("\xf9\xb4", 0xf9b4u)  /* U+E70F ? */
#define SJISLIT_TABLE_(f) f("\xf9\xb5", 0xf9b5u)  /* U+E710 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xb6", 0xf9b6u)  /* U+E711 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xb7", 0xf9b7u)  /* U+E712 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xb8", 0xf9b8u)  /* U+E713 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xb9", 0xf9b9u)  /* U+E714 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xba", 0xf9bau)  /* U+E715 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xbb", 0xf9bbu)  /* U+E716 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xbc", 0xf9bcu)  /* U+E717 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xbd", 0xf9bdu)  /* U+E718 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xbe", 0xf9beu)  /* U+E719 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xbf", 0xf9bfu)  /* U+E71A ? */
#define SJISLIT_TABLE_(f) f("\xf9\xc0", 0xf9c0u)  /* U+E71B ? */
#define SJISLIT_TABLE_(f) f("\xf9\xc1", 0xf9c1u)  /* U+E71C ? */
#define SJISLIT_TABLE_(f) f("\xf9\xc2", 0xf9c2u)  /* U+E71D ? */
#define SJISLIT_TABLE_(f) f("\xf9\xc3", 0xf9c3u)  /* U+E71E ? */
#define SJISLIT_TABLE_(f) f("\xf9\xc4", 0xf9c4u)  /* U+E71F ? */
#define SJISLIT_TABLE_(f) f("\xf9\xc5", 0xf9c5u)  /* U+E720 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xc6", 0xf9c6u)  /* U+E721 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xc7", 0xf9c7u)  /* U+E722 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xc8", 0xf9c8u)  /* U+E723 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xc9", 0xf9c9u)  /* U+E724 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xca", 0xf9cau)  /* U+E725 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xcb", 0xf9cbu)  /* U+E726 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xcc", 0xf9ccu)  /* U+E727 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xcd", 0xf9cdu)  /* U+E728 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xce", 0xf9ceu)  /* U+E729 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xcf", 0xf9cfu)  /* U+E72A ? */
#define SJISLIT_TABLE_(f) f("\xf9\xd0", 0xf9d0u)  /* U+E72B ? */
#define SJISLIT_TABLE_(f) f("\xf9\xd1", 0xf9d1u)  /* U+E72C ? */
#define SJISLIT_TABLE_(f) f("\xf9\xd2", 0xf9d2u)  /* U+E72D ? */
#define SJISLIT_TABLE_(f) f("\xf9\xd3", 0xf9d3u)  /* U+E72E ? */
#define SJISLIT_TABLE_(f) f("\xf9\xd4", 0xf9d4u)  /* U+E72F ? */
#define SJISLIT_TABLE_(f) f("\xf9\xd5", 0xf9d5u)  /* U+E730 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xd6", 0xf9d6u)  /* U+E731 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xd7", 0xf9d7u)  /* U+E732 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xd8", 0xf9d8u)  /* U+E733 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xd9", 0xf9d9u)  /* U+E734 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xda", 0xf9dau)  /* U+E735 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xdb", 0xf9dbu)  /* U+E736 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xdc", 0xf9dcu)  /* U+E737 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xdd", 0xf9ddu)  /* U+E738 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xde", 0xf9deu)  /* U+E739 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xdf", 0xf9dfu)  /* U+E73A ? */
#define SJISLIT_TABLE_(f) f("\xf9\xe0", 0xf9e0u)  /* U+E73B ? */
#define SJISLIT_TABLE_(f) f("\xf9\xe1", 0xf9e1u)  /* U+E73C ? */
#define SJISLIT_TABLE_(f) f("\xf9\xe2", 0xf9e2u)  /* U+E73D ? */
#define SJISLIT_TABLE_(f) f("\xf9\xe3", 0xf9e3u)  /* U+E73E ? */
#define SJISLIT_TABLE_(f) f("\xf9\xe4", 0xf9e4u)  /* U+E73F ? */
#define SJISLIT_TABLE_(f) f("\xf9\xe5", 0xf9e5u)  /* U+E740 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xe6", 0xf9e6u)  /* U+E741 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xe7", 0xf9e7u)  /* U+E742 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xe8", 0xf9e8u)  /* U+E743 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xe9", 0xf9e9u)  /* U+E744 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xea", 0xf9eau)  /* U+E745 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xeb", 0xf9ebu)  /* U+E746 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xec", 0xf9ecu)  /* U+E747 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xed", 0xf9edu)  /* U+E748 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xee", 0xf9eeu)  /* U+E749 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xef", 0xf9efu)  /* U+E74A ? */
#define SJISLIT_TABLE_(f) f("\xf9\xf0", 0xf9f0u)  /* U+E74B ? */
#define SJISLIT_TABLE_(f) f("\xf9\xf1", 0xf9f1u)  /* U+E74C ? */
#define SJISLIT_TABLE_(f) f("\xf9\xf2", 0xf9f2u)  /* U+E74D ? */
#define SJISLIT_TABLE_(f) f("\xf9\xf3", 0xf9f3u)  /* U+E74E ? */
#define SJISLIT_TABLE_(f) f("\xf9\xf4", 0xf9f4u)  /* U+E74F ? */
#define SJISLIT_TABLE_(f) f("\xf9\xf5", 0xf9f5u)  /* U+E750 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xf6", 0xf9f6u)  /* U+E751 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xf7", 0xf9f7u)  /* U+E752 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xf8", 0xf9f8u)  /* U+E753 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xf9", 0xf9f9u)  /* U+E754 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xfa", 0xf9fau)  /* U+E755 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xfb", 0xf9fbu)  /* U+E756 ? */
#define SJISLIT_TABLE_(f) f("\xf9\xfc", 0xf9fcu)  /* U+E757 ? */

/* --- その他 (Ll) --- */
#define SJISLIT_TABLE_α(f) f("\x83\xbf", 0x83bfu)  /* U+03B1 GREEK SMALL LETTER ALPHA */
#define SJISLIT_TABLE_β(f) f("\x83\xc0", 0x83c0u)  /* U+03B2 GREEK SMALL LETTER BETA */
#define SJISLIT_TABLE_γ(f) f("\x83\xc1", 0x83c1u)  /* U+03B3 GREEK SMALL LETTER GAMMA */
#define SJISLIT_TABLE_δ(f) f("\x83\xc2", 0x83c2u)  /* U+03B4 GREEK SMALL LETTER DELTA */
#define SJISLIT_TABLE_ε(f) f("\x83\xc3", 0x83c3u)  /* U+03B5 GREEK SMALL LETTER EPSILON */
#define SJISLIT_TABLE_ζ(f) f("\x83\xc4", 0x83c4u)  /* U+03B6 GREEK SMALL LETTER ZETA */
#define SJISLIT_TABLE_η(f) f("\x83\xc5", 0x83c5u)  /* U+03B7 GREEK SMALL LETTER ETA */
#define SJISLIT_TABLE_θ(f) f("\x83\xc6", 0x83c6u)  /* U+03B8 GREEK SMALL LETTER THETA */
#define SJISLIT_TABLE_ι(f) f("\x83\xc7", 0x83c7u)  /* U+03B9 GREEK SMALL LETTER IOTA */
#define SJISLIT_TABLE_κ(f) f("\x83\xc8", 0x83c8u)  /* U+03BA GREEK SMALL LETTER KAPPA */
#define SJISLIT_TABLE_λ(f) f("\x83\xc9", 0x83c9u)  /* U+03BB GREEK SMALL LETTER LAMDA */
#define SJISLIT_TABLE_μ(f) f("\x83\xca", 0x83cau)  /* U+03BC GREEK SMALL LETTER MU */
#define SJISLIT_TABLE_ν(f) f("\x83\xcb", 0x83cbu)  /* U+03BD GREEK SMALL LETTER NU */
#define SJISLIT_TABLE_ξ(f) f("\x83\xcc", 0x83ccu)  /* U+03BE GREEK SMALL LETTER XI */
#define SJISLIT_TABLE_ο(f) f("\x83\xcd", 0x83cdu)  /* U+03BF GREEK SMALL LETTER OMICRON */
#define SJISLIT_TABLE_π(f) f("\x83\xce", 0x83ceu)  /* U+03C0 GREEK SMALL LETTER PI */
#define SJISLIT_TABLE_ρ(f) f("\x83\xcf", 0x83cfu)  /* U+03C1 GREEK SMALL LETTER RHO */
#define SJISLIT_TABLE_σ(f) f("\x83\xd0", 0x83d0u)  /* U+03C3 GREEK SMALL LETTER SIGMA */
#define SJISLIT_TABLE_τ(f) f("\x83\xd1", 0x83d1u)  /* U+03C4 GREEK SMALL LETTER TAU */
#define SJISLIT_TABLE_υ(f) f("\x83\xd2", 0x83d2u)  /* U+03C5 GREEK SMALL LETTER UPSILON */
#define SJISLIT_TABLE_φ(f) f("\x83\xd3", 0x83d3u)  /* U+03C6 GREEK SMALL LETTER PHI */
#define SJISLIT_TABLE_χ(f) f("\x83\xd4", 0x83d4u)  /* U+03C7 GREEK SMALL LETTER CHI */
#define SJISLIT_TABLE_ψ(f) f("\x83\xd5", 0x83d5u)  /* U+03C8 GREEK SMALL LETTER PSI */
#define SJISLIT_TABLE_ω(f) f("\x83\xd6", 0x83d6u)  /* U+03C9 GREEK SMALL LETTER OMEGA */
#define SJISLIT_TABLE_а(f) f("\x84\x70", 0x8470u)  /* U+0430 CYRILLIC SMALL LETTER A */
#define SJISLIT_TABLE_б(f) f("\x84\x71", 0x8471u)  /* U+0431 CYRILLIC SMALL LETTER BE */
#define SJISLIT_TABLE_в(f) f("\x84\x72", 0x8472u)  /* U+0432 CYRILLIC SMALL LETTER VE */
#define SJISLIT_TABLE_г(f) f("\x84\x73", 0x8473u)  /* U+0433 CYRILLIC SMALL LETTER GHE */
#define SJISLIT_TABLE_д(f) f("\x84\x74", 0x8474u)  /* U+0434 CYRILLIC SMALL LETTER DE */
#define SJISLIT_TABLE_е(f) f("\x84\x75", 0x8475u)  /* U+0435 CYRILLIC SMALL LETTER IE */
#define SJISLIT_TABLE_ж(f) f("\x84\x77", 0x8477u)  /* U+0436 CYRILLIC SMALL LETTER ZHE */
#define SJISLIT_TABLE_з(f) f("\x84\x78", 0x8478u)  /* U+0437 CYRILLIC SMALL LETTER ZE */
#define SJISLIT_TABLE_и(f) f("\x84\x79", 0x8479u)  /* U+0438 CYRILLIC SMALL LETTER I */
#define SJISLIT_TABLE_й(f) f("\x84\x7a", 0x847au)  /* U+0439 CYRILLIC SMALL LETTER SHORT I */
#define SJISLIT_TABLE_к(f) f("\x84\x7b", 0x847bu)  /* U+043A CYRILLIC SMALL LETTER KA */
#define SJISLIT_TABLE_л(f) f("\x84\x7c", 0x847cu)  /* U+043B CYRILLIC SMALL LETTER EL */
#define SJISLIT_TABLE_м(f) f("\x84\x7d", 0x847du)  /* U+043C CYRILLIC SMALL LETTER EM */
#define SJISLIT_TABLE_н(f) f("\x84\x7e", 0x847eu)  /* U+043D CYRILLIC SMALL LETTER EN */
#define SJISLIT_TABLE_о(f) f("\x84\x80", 0x8480u)  /* U+043E CYRILLIC SMALL LETTER O */
#define SJISLIT_TABLE_п(f) f("\x84\x81", 0x8481u)  /* U+043F CYRILLIC SMALL LETTER PE */
#define SJISLIT_TABLE_р(f) f("\x84\x82", 0x8482u)  /* U+0440 CYRILLIC SMALL LETTER ER */
#define SJISLIT_TABLE_с(f) f("\x84\x83", 0x8483u)  /* U+0441 CYRILLIC SMALL LETTER ES */
#define SJISLIT_TABLE_т(f) f("\x84\x84", 0x8484u)  /* U+0442 CYRILLIC SMALL LETTER TE */
#define SJISLIT_TABLE_у(f) f("\x84\x85", 0x8485u)  /* U+0443 CYRILLIC SMALL LETTER U */
#define SJISLIT_TABLE_ф(f) f("\x84\x86", 0x8486u)  /* U+0444 CYRILLIC SMALL LETTER EF */
#define SJISLIT_TABLE_х(f) f("\x84\x87", 0x8487u)  /* U+0445 CYRILLIC SMALL LETTER HA */
#define SJISLIT_TABLE_ц(f) f("\x84\x88", 0x8488u)  /* U+0446 CYRILLIC SMALL LETTER TSE */
#define SJISLIT_TABLE_ч(f) f("\x84\x89", 0x8489u)  /* U+0447 CYRILLIC SMALL LETTER CHE */
#define SJISLIT_TABLE_ш(f) f("\x84\x8a", 0x848au)  /* U+0448 CYRILLIC SMALL LETTER SHA */
#define SJISLIT_TABLE_щ(f) f("\x84\x8b", 0x848bu)  /* U+0449 CYRILLIC SMALL LETTER SHCHA */
#define SJISLIT_TABLE_ъ(f) f("\x84\x8c", 0x848cu)  /* U+044A CYRILLIC SMALL LETTER HARD SIGN */
#define SJISLIT_TABLE_ы(f) f("\x84\x8d", 0x848du)  /* U+044B CYRILLIC SMALL LETTER YERU */
#define SJISLIT_TABLE_ь(f) f("\x84\x8e", 0x848eu)  /* U+044C CYRILLIC SMALL LETTER SOFT SIGN */
#define SJISLIT_TABLE_э(f) f("\x84\x8f", 0x848fu)  /* U+044D CYRILLIC SMALL LETTER E */
#define SJISLIT_TABLE_ю(f) f("\x84\x90", 0x8490u)  /* U+044E CYRILLIC SMALL LETTER YU */
#define SJISLIT_TABLE_я(f) f("\x84\x91", 0x8491u)  /* U+044F CYRILLIC SMALL LETTER YA */
#define SJISLIT_TABLE_ё(f) f("\x84\x76", 0x8476u)  /* U+0451 CYRILLIC SMALL LETTER IO */

/* --- その他 (Lo) --- */
#define SJISLIT_TABLE_朗(f) f("\xed\xc4", 0xedc4u)  /* U+F929 CJK COMPATIBILITY IDEOGRAPH-F929 */
#define SJISLIT_TABLE_隆(f) f("\xee\xcd", 0xeecdu)  /* U+F9DC CJK COMPATIBILITY IDEOGRAPH-F9DC */
#define SJISLIT_TABLE_﨎(f) f("\xed\x73", 0xed73u)  /* U+FA0E CJK COMPATIBILITY IDEOGRAPH-FA0E */
#define SJISLIT_TABLE_﨏(f) f("\xed\x7e", 0xed7eu)  /* U+FA0F CJK COMPATIBILITY IDEOGRAPH-FA0F */
#define SJISLIT_TABLE_塚(f) f("\xed\x80", 0xed80u)  /* U+FA10 CJK COMPATIBILITY IDEOGRAPH-FA10 */
#define SJISLIT_TABLE_﨑(f) f("\xed\x95", 0xed95u)  /* U+FA11 CJK COMPATIBILITY IDEOGRAPH-FA11 */
#define SJISLIT_TABLE_晴(f) f("\xed\xbc", 0xedbcu)  /* U+FA12 CJK COMPATIBILITY IDEOGRAPH-FA12 */
#define SJISLIT_TABLE_﨓(f) f("\xed\xcc", 0xedccu)  /* U+FA13 CJK COMPATIBILITY IDEOGRAPH-FA13 */
#define SJISLIT_TABLE_﨔(f) f("\xed\xce", 0xedceu)  /* U+FA14 CJK COMPATIBILITY IDEOGRAPH-FA14 */
#define SJISLIT_TABLE_凞(f) f("\xed\xf9", 0xedf9u)  /* U+FA15 CJK COMPATIBILITY IDEOGRAPH-FA15 */
#define SJISLIT_TABLE_猪(f) f("\xee\x42", 0xee42u)  /* U+FA16 CJK COMPATIBILITY IDEOGRAPH-FA16 */
#define SJISLIT_TABLE_益(f) f("\xee\x59", 0xee59u)  /* U+FA17 CJK COMPATIBILITY IDEOGRAPH-FA17 */
#define SJISLIT_TABLE_礼(f) f("\xee\x61", 0xee61u)  /* U+FA18 CJK COMPATIBILITY IDEOGRAPH-FA18 */
#define SJISLIT_TABLE_神(f) f("\xee\x62", 0xee62u)  /* U+FA19 CJK COMPATIBILITY IDEOGRAPH-FA19 */
#define SJISLIT_TABLE_祥(f) f("\xee\x63", 0xee63u)  /* U+FA1A CJK COMPATIBILITY IDEOGRAPH-FA1A */
#define SJISLIT_TABLE_福(f) f("\xee\x65", 0xee65u)  /* U+FA1B CJK COMPATIBILITY IDEOGRAPH-FA1B */
#define SJISLIT_TABLE_靖(f) f("\xee\x69", 0xee69u)  /* U+FA1C CJK COMPATIBILITY IDEOGRAPH-FA1C */
#define SJISLIT_TABLE_精(f) f("\xee\x6c", 0xee6cu)  /* U+FA1D CJK COMPATIBILITY IDEOGRAPH-FA1D */
#define SJISLIT_TABLE_羽(f) f("\xee\x75", 0xee75u)  /* U+FA1E CJK COMPATIBILITY IDEOGRAPH-FA1E */
#define SJISLIT_TABLE_﨟(f) f("\xee\x81", 0xee81u)  /* U+FA1F CJK COMPATIBILITY IDEOGRAPH-FA1F */
#define SJISLIT_TABLE_蘒(f) f("\xee\x83", 0xee83u)  /* U+FA20 CJK COMPATIBILITY IDEOGRAPH-FA20 */
#define SJISLIT_TABLE_﨡(f) f("\xee\x84", 0xee84u)  /* U+FA21 CJK COMPATIBILITY IDEOGRAPH-FA21 */
#define SJISLIT_TABLE_諸(f) f("\xee\x8d", 0xee8du)  /* U+FA22 CJK COMPATIBILITY IDEOGRAPH-FA22 */
#define SJISLIT_TABLE_﨣(f) f("\xee\x95", 0xee95u)  /* U+FA23 CJK COMPATIBILITY IDEOGRAPH-FA23 */
#define SJISLIT_TABLE_﨤(f) f("\xee\x97", 0xee97u)  /* U+FA24 CJK COMPATIBILITY IDEOGRAPH-FA24 */
#define SJISLIT_TABLE_逸(f) f("\xee\x98", 0xee98u)  /* U+FA25 CJK COMPATIBILITY IDEOGRAPH-FA25 */
#define SJISLIT_TABLE_都(f) f("\xee\x9b", 0xee9bu)  /* U+FA26 CJK COMPATIBILITY IDEOGRAPH-FA26 */
#define SJISLIT_TABLE_﨧(f) f("\xee\xb7", 0xeeb7u)  /* U+FA27 CJK COMPATIBILITY IDEOGRAPH-FA27 */
#define SJISLIT_TABLE_﨨(f) f("\xee\xbe", 0xeebeu)  /* U+FA28 CJK COMPATIBILITY IDEOGRAPH-FA28 */
#define SJISLIT_TABLE_﨩(f) f("\xee\xce", 0xeeceu)  /* U+FA29 CJK COMPATIBILITY IDEOGRAPH-FA29 */
#define SJISLIT_TABLE_飯(f) f("\xee\xda", 0xeedau)  /* U+FA2A CJK COMPATIBILITY IDEOGRAPH-FA2A */
#define SJISLIT_TABLE_飼(f) f("\xee\xdb", 0xeedbu)  /* U+FA2B CJK COMPATIBILITY IDEOGRAPH-FA2B */
#define SJISLIT_TABLE_館(f) f("\xee\xdd", 0xeeddu)  /* U+FA2C CJK COMPATIBILITY IDEOGRAPH-FA2C */
#define SJISLIT_TABLE_鶴(f) f("\xee\xea", 0xeeeau)  /* U+FA2D CJK COMPATIBILITY IDEOGRAPH-FA2D */

/* --- その他 (Lu) --- */
#define SJISLIT_TABLE_Α(f) f("\x83\x9f", 0x839fu)  /* U+0391 GREEK CAPITAL LETTER ALPHA */
#define SJISLIT_TABLE_Β(f) f("\x83\xa0", 0x83a0u)  /* U+0392 GREEK CAPITAL LETTER BETA */
#define SJISLIT_TABLE_Γ(f) f("\x83\xa1", 0x83a1u)  /* U+0393 GREEK CAPITAL LETTER GAMMA */
#define SJISLIT_TABLE_Δ(f) f("\x83\xa2", 0x83a2u)  /* U+0394 GREEK CAPITAL LETTER DELTA */
#define SJISLIT_TABLE_Ε(f) f("\x83\xa3", 0x83a3u)  /* U+0395 GREEK CAPITAL LETTER EPSILON */
#define SJISLIT_TABLE_Ζ(f) f("\x83\xa4", 0x83a4u)  /* U+0396 GREEK CAPITAL LETTER ZETA */
#define SJISLIT_TABLE_Η(f) f("\x83\xa5", 0x83a5u)  /* U+0397 GREEK CAPITAL LETTER ETA */
#define SJISLIT_TABLE_Θ(f) f("\x83\xa6", 0x83a6u)  /* U+0398 GREEK CAPITAL LETTER THETA */
#define SJISLIT_TABLE_Ι(f) f("\x83\xa7", 0x83a7u)  /* U+0399 GREEK CAPITAL LETTER IOTA */
#define SJISLIT_TABLE_Κ(f) f("\x83\xa8", 0x83a8u)  /* U+039A GREEK CAPITAL LETTER KAPPA */
#define SJISLIT_TABLE_Λ(f) f("\x83\xa9", 0x83a9u)  /* U+039B GREEK CAPITAL LETTER LAMDA */
#define SJISLIT_TABLE_Μ(f) f("\x83\xaa", 0x83aau)  /* U+039C GREEK CAPITAL LETTER MU */
#define SJISLIT_TABLE_Ν(f) f("\x83\xab", 0x83abu)  /* U+039D GREEK CAPITAL LETTER NU */
#define SJISLIT_TABLE_Ξ(f) f("\x83\xac", 0x83acu)  /* U+039E GREEK CAPITAL LETTER XI */
#define SJISLIT_TABLE_Ο(f) f("\x83\xad", 0x83adu)  /* U+039F GREEK CAPITAL LETTER OMICRON */
#define SJISLIT_TABLE_Π(f) f("\x83\xae", 0x83aeu)  /* U+03A0 GREEK CAPITAL LETTER PI */
#define SJISLIT_TABLE_Ρ(f) f("\x83\xaf", 0x83afu)  /* U+03A1 GREEK CAPITAL LETTER RHO */
#define SJISLIT_TABLE_Σ(f) f("\x83\xb0", 0x83b0u)  /* U+03A3 GREEK CAPITAL LETTER SIGMA */
#define SJISLIT_TABLE_Τ(f) f("\x83\xb1", 0x83b1u)  /* U+03A4 GREEK CAPITAL LETTER TAU */
#define SJISLIT_TABLE_Υ(f) f("\x83\xb2", 0x83b2u)  /* U+03A5 GREEK CAPITAL LETTER UPSILON */
#define SJISLIT_TABLE_Φ(f) f("\x83\xb3", 0x83b3u)  /* U+03A6 GREEK CAPITAL LETTER PHI */
#define SJISLIT_TABLE_Χ(f) f("\x83\xb4", 0x83b4u)  /* U+03A7 GREEK CAPITAL LETTER CHI */
#define SJISLIT_TABLE_Ψ(f) f("\x83\xb5", 0x83b5u)  /* U+03A8 GREEK CAPITAL LETTER PSI */
#define SJISLIT_TABLE_Ω(f) f("\x83\xb6", 0x83b6u)  /* U+03A9 GREEK CAPITAL LETTER OMEGA */
#define SJISLIT_TABLE_Ё(f) f("\x84\x46", 0x8446u)  /* U+0401 CYRILLIC CAPITAL LETTER IO */
#define SJISLIT_TABLE_А(f) f("\x84\x40", 0x8440u)  /* U+0410 CYRILLIC CAPITAL LETTER A */
#define SJISLIT_TABLE_Б(f) f("\x84\x41", 0x8441u)  /* U+0411 CYRILLIC CAPITAL LETTER BE */
#define SJISLIT_TABLE_В(f) f("\x84\x42", 0x8442u)  /* U+0412 CYRILLIC CAPITAL LETTER VE */
#define SJISLIT_TABLE_Г(f) f("\x84\x43", 0x8443u)  /* U+0413 CYRILLIC CAPITAL LETTER GHE */
#define SJISLIT_TABLE_Д(f) f("\x84\x44", 0x8444u)  /* U+0414 CYRILLIC CAPITAL LETTER DE */
#define SJISLIT_TABLE_Е(f) f("\x84\x45", 0x8445u)  /* U+0415 CYRILLIC CAPITAL LETTER IE */
#define SJISLIT_TABLE_Ж(f) f("\x84\x47", 0x8447u)  /* U+0416 CYRILLIC CAPITAL LETTER ZHE */
#define SJISLIT_TABLE_З(f) f("\x84\x48", 0x8448u)  /* U+0417 CYRILLIC CAPITAL LETTER ZE */
#define SJISLIT_TABLE_И(f) f("\x84\x49", 0x8449u)  /* U+0418 CYRILLIC CAPITAL LETTER I */
#define SJISLIT_TABLE_Й(f) f("\x84\x4a", 0x844au)  /* U+0419 CYRILLIC CAPITAL LETTER SHORT I */
#define SJISLIT_TABLE_К(f) f("\x84\x4b", 0x844bu)  /* U+041A CYRILLIC CAPITAL LETTER KA */
#define SJISLIT_TABLE_Л(f) f("\x84\x4c", 0x844cu)  /* U+041B CYRILLIC CAPITAL LETTER EL */
#define SJISLIT_TABLE_М(f) f("\x84\x4d", 0x844du)  /* U+041C CYRILLIC CAPITAL LETTER EM */
#define SJISLIT_TABLE_Н(f) f("\x84\x4e", 0x844eu)  /* U+041D CYRILLIC CAPITAL LETTER EN */
#define SJISLIT_TABLE_О(f) f("\x84\x4f", 0x844fu)  /* U+041E CYRILLIC CAPITAL LETTER O */
#define SJISLIT_TABLE_П(f) f("\x84\x50", 0x8450u)  /* U+041F CYRILLIC CAPITAL LETTER PE */
#define SJISLIT_TABLE_Р(f) f("\x84\x51", 0x8451u)  /* U+0420 CYRILLIC CAPITAL LETTER ER */
#define SJISLIT_TABLE_С(f) f("\x84\x52", 0x8452u)  /* U+0421 CYRILLIC CAPITAL LETTER ES */
#define SJISLIT_TABLE_Т(f) f("\x84\x53", 0x8453u)  /* U+0422 CYRILLIC CAPITAL LETTER TE */
#define SJISLIT_TABLE_У(f) f("\x84\x54", 0x8454u)  /* U+0423 CYRILLIC CAPITAL LETTER U */
#define SJISLIT_TABLE_Ф(f) f("\x84\x55", 0x8455u)  /* U+0424 CYRILLIC CAPITAL LETTER EF */
#define SJISLIT_TABLE_Х(f) f("\x84\x56", 0x8456u)  /* U+0425 CYRILLIC CAPITAL LETTER HA */
#define SJISLIT_TABLE_Ц(f) f("\x84\x57", 0x8457u)  /* U+0426 CYRILLIC CAPITAL LETTER TSE */
#define SJISLIT_TABLE_Ч(f) f("\x84\x58", 0x8458u)  /* U+0427 CYRILLIC CAPITAL LETTER CHE */
#define SJISLIT_TABLE_Ш(f) f("\x84\x59", 0x8459u)  /* U+0428 CYRILLIC CAPITAL LETTER SHA */
#define SJISLIT_TABLE_Щ(f) f("\x84\x5a", 0x845au)  /* U+0429 CYRILLIC CAPITAL LETTER SHCHA */
#define SJISLIT_TABLE_Ъ(f) f("\x84\x5b", 0x845bu)  /* U+042A CYRILLIC CAPITAL LETTER HARD SIGN */
#define SJISLIT_TABLE_Ы(f) f("\x84\x5c", 0x845cu)  /* U+042B CYRILLIC CAPITAL LETTER YERU */
#define SJISLIT_TABLE_Ь(f) f("\x84\x5d", 0x845du)  /* U+042C CYRILLIC CAPITAL LETTER SOFT SIGN */
#define SJISLIT_TABLE_Э(f) f("\x84\x5e", 0x845eu)  /* U+042D CYRILLIC CAPITAL LETTER E */
#define SJISLIT_TABLE_Ю(f) f("\x84\x5f", 0x845fu)  /* U+042E CYRILLIC CAPITAL LETTER YU */
#define SJISLIT_TABLE_Я(f) f("\x84\x60", 0x8460u)  /* U+042F CYRILLIC CAPITAL LETTER YA */

/* --- その他 (Po) --- */
#define SJISLIT_TABLE_§(f) f("\x81\x98", 0x8198u)  /* U+00A7 SECTION SIGN */
#define SJISLIT_TABLE_¶(f) f("\x81\xf7", 0x81f7u)  /* U+00B6 PILCROW SIGN */

/* --- その他 (Sc) --- */
#define SJISLIT_TABLE_¢(f) f("\x81\x91", 0x8191u)  /* U+00A2 CENT SIGN */
#define SJISLIT_TABLE_£(f) f("\x81\x92", 0x8192u)  /* U+00A3 POUND SIGN */

/* --- その他 (Sk) --- */
#define SJISLIT_TABLE_¨(f) f("\x81\x4e", 0x814eu)  /* U+00A8 DIAERESIS */
#define SJISLIT_TABLE_´(f) f("\x81\x4c", 0x814cu)  /* U+00B4 ACUTE ACCENT */

/* --- その他 (Sm) --- */
#define SJISLIT_TABLE_¬(f) f("\x81\xca", 0x81cau)  /* U+00AC NOT SIGN */
#define SJISLIT_TABLE_±(f) f("\x81\x7d", 0x817du)  /* U+00B1 PLUS-MINUS SIGN */
#define SJISLIT_TABLE_×(f) f("\x81\x7e", 0x817eu)  /* U+00D7 MULTIPLICATION SIGN */
#define SJISLIT_TABLE_÷(f) f("\x81\x80", 0x8180u)  /* U+00F7 DIVISION SIGN */

/* --- その他 (So) --- */
#define SJISLIT_TABLE_°(f) f("\x81\x8b", 0x818bu)  /* U+00B0 DEGREE SIGN */
#define SJISLIT_TABLE_㈱(f) f("\x87\x8a", 0x878au)  /* U+3231 PARENTHESIZED IDEOGRAPH STOCK */
#define SJISLIT_TABLE_㈲(f) f("\x87\x8b", 0x878bu)  /* U+3232 PARENTHESIZED IDEOGRAPH HAVE */
#define SJISLIT_TABLE_㈹(f) f("\x87\x8c", 0x878cu)  /* U+3239 PARENTHESIZED IDEOGRAPH REPRESENT */
#define SJISLIT_TABLE_㊤(f) f("\x87\x85", 0x8785u)  /* U+32A4 CIRCLED IDEOGRAPH HIGH */
#define SJISLIT_TABLE_㊥(f) f("\x87\x86", 0x8786u)  /* U+32A5 CIRCLED IDEOGRAPH CENTRE */
#define SJISLIT_TABLE_㊦(f) f("\x87\x87", 0x8787u)  /* U+32A6 CIRCLED IDEOGRAPH LOW */
#define SJISLIT_TABLE_㊧(f) f("\x87\x88", 0x8788u)  /* U+32A7 CIRCLED IDEOGRAPH LEFT */
#define SJISLIT_TABLE_㊨(f) f("\x87\x89", 0x8789u)  /* U+32A8 CIRCLED IDEOGRAPH RIGHT */
#define SJISLIT_TABLE_㌃(f) f("\x87\x65", 0x8765u)  /* U+3303 SQUARE AARU */
#define SJISLIT_TABLE_㌍(f) f("\x87\x69", 0x8769u)  /* U+330D SQUARE KARORII */
#define SJISLIT_TABLE_㌔(f) f("\x87\x60", 0x8760u)  /* U+3314 SQUARE KIRO */
#define SJISLIT_TABLE_㌘(f) f("\x87\x63", 0x8763u)  /* U+3318 SQUARE GURAMU */
#define SJISLIT_TABLE_㌢(f) f("\x87\x61", 0x8761u)  /* U+3322 SQUARE SENTI */
#define SJISLIT_TABLE_㌣(f) f("\x87\x6b", 0x876bu)  /* U+3323 SQUARE SENTO */
#define SJISLIT_TABLE_㌦(f) f("\x87\x6a", 0x876au)  /* U+3326 SQUARE DORU */
#define SJISLIT_TABLE_㌧(f) f("\x87\x64", 0x8764u)  /* U+3327 SQUARE TON */
#define SJISLIT_TABLE_㌫(f) f("\x87\x6c", 0x876cu)  /* U+332B SQUARE PAASENTO */
#define SJISLIT_TABLE_㌶(f) f("\x87\x66", 0x8766u)  /* U+3336 SQUARE HEKUTAARU */
#define SJISLIT_TABLE_㌻(f) f("\x87\x6e", 0x876eu)  /* U+333B SQUARE PEEZI */
#define SJISLIT_TABLE_㍉(f) f("\x87\x5f", 0x875fu)  /* U+3349 SQUARE MIRI */
#define SJISLIT_TABLE_㍊(f) f("\x87\x6d", 0x876du)  /* U+334A SQUARE MIRIBAARU */
#define SJISLIT_TABLE_㍍(f) f("\x87\x62", 0x8762u)  /* U+334D SQUARE MEETORU */
#define SJISLIT_TABLE_㍑(f) f("\x87\x67", 0x8767u)  /* U+3351 SQUARE RITTORU */
#define SJISLIT_TABLE_㍗(f) f("\x87\x68", 0x8768u)  /* U+3357 SQUARE WATTO */
#define SJISLIT_TABLE_㍻(f) f("\x87\x7e", 0x877eu)  /* U+337B SQUARE ERA NAME HEISEI */
#define SJISLIT_TABLE_㍼(f) f("\x87\x8f", 0x878fu)  /* U+337C SQUARE ERA NAME SYOUWA */
#define SJISLIT_TABLE_㍽(f) f("\x87\x8e", 0x878eu)  /* U+337D SQUARE ERA NAME TAISYOU */
#define SJISLIT_TABLE_㍾(f) f("\x87\x8d", 0x878du)  /* U+337E SQUARE ERA NAME MEIZI */
#define SJISLIT_TABLE_㎎(f) f("\x87\x72", 0x8772u)  /* U+338E SQUARE MG */
#define SJISLIT_TABLE_㎏(f) f("\x87\x73", 0x8773u)  /* U+338F SQUARE KG */
#define SJISLIT_TABLE_㎜(f) f("\x87\x6f", 0x876fu)  /* U+339C SQUARE MM */
#define SJISLIT_TABLE_㎝(f) f("\x87\x70", 0x8770u)  /* U+339D SQUARE CM */
#define SJISLIT_TABLE_㎞(f) f("\x87\x71", 0x8771u)  /* U+339E SQUARE KM */
#define SJISLIT_TABLE_㎡(f) f("\x87\x75", 0x8775u)  /* U+33A1 SQUARE M SQUARED */
#define SJISLIT_TABLE_㏄(f) f("\x87\x74", 0x8774u)  /* U+33C4 SQUARE CC */
#define SJISLIT_TABLE_㏍(f) f("\x87\x83", 0x8783u)  /* U+33CD SQUARE KK */

/* --- ひらがな --- */
#define SJISLIT_TABLE_ぁ(f) f("\x82\x9f", 0x829fu)  /* U+3041 HIRAGANA LETTER SMALL A */
#define SJISLIT_TABLE_あ(f) f("\x82\xa0", 0x82a0u)  /* U+3042 HIRAGANA LETTER A */
#define SJISLIT_TABLE_ぃ(f) f("\x82\xa1", 0x82a1u)  /* U+3043 HIRAGANA LETTER SMALL I */
#define SJISLIT_TABLE_い(f) f("\x82\xa2", 0x82a2u)  /* U+3044 HIRAGANA LETTER I */
#define SJISLIT_TABLE_ぅ(f) f("\x82\xa3", 0x82a3u)  /* U+3045 HIRAGANA LETTER SMALL U */
#define SJISLIT_TABLE_う(f) f("\x82\xa4", 0x82a4u)  /* U+3046 HIRAGANA LETTER U */
#define SJISLIT_TABLE_ぇ(f) f("\x82\xa5", 0x82a5u)  /* U+3047 HIRAGANA LETTER SMALL E */
#define SJISLIT_TABLE_え(f) f("\x82\xa6", 0x82a6u)  /* U+3048 HIRAGANA LETTER E */
#define SJISLIT_TABLE_ぉ(f) f("\x82\xa7", 0x82a7u)  /* U+3049 HIRAGANA LETTER SMALL O */
#define SJISLIT_TABLE_お(f) f("\x82\xa8", 0x82a8u)  /* U+304A HIRAGANA LETTER O */
#define SJISLIT_TABLE_か(f) f("\x82\xa9", 0x82a9u)  /* U+304B HIRAGANA LETTER KA */
#define SJISLIT_TABLE_が(f) f("\x82\xaa", 0x82aau)  /* U+304C HIRAGANA LETTER GA */
#define SJISLIT_TABLE_き(f) f("\x82\xab", 0x82abu)  /* U+304D HIRAGANA LETTER KI */
#define SJISLIT_TABLE_ぎ(f) f("\x82\xac", 0x82acu)  /* U+304E HIRAGANA LETTER GI */
#define SJISLIT_TABLE_く(f) f("\x82\xad", 0x82adu)  /* U+304F HIRAGANA LETTER KU */
#define SJISLIT_TABLE_ぐ(f) f("\x82\xae", 0x82aeu)  /* U+3050 HIRAGANA LETTER GU */
#define SJISLIT_TABLE_け(f) f("\x82\xaf", 0x82afu)  /* U+3051 HIRAGANA LETTER KE */
#define SJISLIT_TABLE_げ(f) f("\x82\xb0", 0x82b0u)  /* U+3052 HIRAGANA LETTER GE */
#define SJISLIT_TABLE_こ(f) f("\x82\xb1", 0x82b1u)  /* U+3053 HIRAGANA LETTER KO */
#define SJISLIT_TABLE_ご(f) f("\x82\xb2", 0x82b2u)  /* U+3054 HIRAGANA LETTER GO */
#define SJISLIT_TABLE_さ(f) f("\x82\xb3", 0x82b3u)  /* U+3055 HIRAGANA LETTER SA */
#define SJISLIT_TABLE_ざ(f) f("\x82\xb4", 0x82b4u)  /* U+3056 HIRAGANA LETTER ZA */
#define SJISLIT_TABLE_し(f) f("\x82\xb5", 0x82b5u)  /* U+3057 HIRAGANA LETTER SI */
#define SJISLIT_TABLE_じ(f) f("\x82\xb6", 0x82b6u)  /* U+3058 HIRAGANA LETTER ZI */
#define SJISLIT_TABLE_す(f) f("\x82\xb7", 0x82b7u)  /* U+3059 HIRAGANA LETTER SU */
#define SJISLIT_TABLE_ず(f) f("\x82\xb8", 0x82b8u)  /* U+305A HIRAGANA LETTER ZU */
#define SJISLIT_TABLE_せ(f) f("\x82\xb9", 0x82b9u)  /* U+305B HIRAGANA LETTER SE */
#define SJISLIT_TABLE_ぜ(f) f("\x82\xba", 0x82bau)  /* U+305C HIRAGANA LETTER ZE */
#define SJISLIT_TABLE_そ(f) f("\x82\xbb", 0x82bbu)  /* U+305D HIRAGANA LETTER SO */
#define SJISLIT_TABLE_ぞ(f) f("\x82\xbc", 0x82bcu)  /* U+305E HIRAGANA LETTER ZO */
#define SJISLIT_TABLE_た(f) f("\x82\xbd", 0x82bdu)  /* U+305F HIRAGANA LETTER TA */
#define SJISLIT_TABLE_だ(f) f("\x82\xbe", 0x82beu)  /* U+3060 HIRAGANA LETTER DA */
#define SJISLIT_TABLE_ち(f) f("\x82\xbf", 0x82bfu)  /* U+3061 HIRAGANA LETTER TI */
#define SJISLIT_TABLE_ぢ(f) f("\x82\xc0", 0x82c0u)  /* U+3062 HIRAGANA LETTER DI */
#define SJISLIT_TABLE_っ(f) f("\x82\xc1", 0x82c1u)  /* U+3063 HIRAGANA LETTER SMALL TU */
#define SJISLIT_TABLE_つ(f) f("\x82\xc2", 0x82c2u)  /* U+3064 HIRAGANA LETTER TU */
#define SJISLIT_TABLE_づ(f) f("\x82\xc3", 0x82c3u)  /* U+3065 HIRAGANA LETTER DU */
#define SJISLIT_TABLE_て(f) f("\x82\xc4", 0x82c4u)  /* U+3066 HIRAGANA LETTER TE */
#define SJISLIT_TABLE_で(f) f("\x82\xc5", 0x82c5u)  /* U+3067 HIRAGANA LETTER DE */
#define SJISLIT_TABLE_と(f) f("\x82\xc6", 0x82c6u)  /* U+3068 HIRAGANA LETTER TO */
#define SJISLIT_TABLE_ど(f) f("\x82\xc7", 0x82c7u)  /* U+3069 HIRAGANA LETTER DO */
#define SJISLIT_TABLE_な(f) f("\x82\xc8", 0x82c8u)  /* U+306A HIRAGANA LETTER NA */
#define SJISLIT_TABLE_に(f) f("\x82\xc9", 0x82c9u)  /* U+306B HIRAGANA LETTER NI */
#define SJISLIT_TABLE_ぬ(f) f("\x82\xca", 0x82cau)  /* U+306C HIRAGANA LETTER NU */
#define SJISLIT_TABLE_ね(f) f("\x82\xcb", 0x82cbu)  /* U+306D HIRAGANA LETTER NE */
#define SJISLIT_TABLE_の(f) f("\x82\xcc", 0x82ccu)  /* U+306E HIRAGANA LETTER NO */
#define SJISLIT_TABLE_は(f) f("\x82\xcd", 0x82cdu)  /* U+306F HIRAGANA LETTER HA */
#define SJISLIT_TABLE_ば(f) f("\x82\xce", 0x82ceu)  /* U+3070 HIRAGANA LETTER BA */
#define SJISLIT_TABLE_ぱ(f) f("\x82\xcf", 0x82cfu)  /* U+3071 HIRAGANA LETTER PA */
#define SJISLIT_TABLE_ひ(f) f("\x82\xd0", 0x82d0u)  /* U+3072 HIRAGANA LETTER HI */
#define SJISLIT_TABLE_び(f) f("\x82\xd1", 0x82d1u)  /* U+3073 HIRAGANA LETTER BI */
#define SJISLIT_TABLE_ぴ(f) f("\x82\xd2", 0x82d2u)  /* U+3074 HIRAGANA LETTER PI */
#define SJISLIT_TABLE_ふ(f) f("\x82\xd3", 0x82d3u)  /* U+3075 HIRAGANA LETTER HU */
#define SJISLIT_TABLE_ぶ(f) f("\x82\xd4", 0x82d4u)  /* U+3076 HIRAGANA LETTER BU */
#define SJISLIT_TABLE_ぷ(f) f("\x82\xd5", 0x82d5u)  /* U+3077 HIRAGANA LETTER PU */
#define SJISLIT_TABLE_へ(f) f("\x82\xd6", 0x82d6u)  /* U+3078 HIRAGANA LETTER HE */
#define SJISLIT_TABLE_べ(f) f("\x82\xd7", 0x82d7u)  /* U+3079 HIRAGANA LETTER BE */
#define SJISLIT_TABLE_ぺ(f) f("\x82\xd8", 0x82d8u)  /* U+307A HIRAGANA LETTER PE */
#define SJISLIT_TABLE_ほ(f) f("\x82\xd9", 0x82d9u)  /* U+307B HIRAGANA LETTER HO */
#define SJISLIT_TABLE_ぼ(f) f("\x82\xda", 0x82dau)  /* U+307C HIRAGANA LETTER BO */
#define SJISLIT_TABLE_ぽ(f) f("\x82\xdb", 0x82dbu)  /* U+307D HIRAGANA LETTER PO */
#define SJISLIT_TABLE_ま(f) f("\x82\xdc", 0x82dcu)  /* U+307E HIRAGANA LETTER MA */
#define SJISLIT_TABLE_み(f) f("\x82\xdd", 0x82ddu)  /* U+307F HIRAGANA LETTER MI */
#define SJISLIT_TABLE_む(f) f("\x82\xde", 0x82deu)  /* U+3080 HIRAGANA LETTER MU */
#define SJISLIT_TABLE_め(f) f("\x82\xdf", 0x82dfu)  /* U+3081 HIRAGANA LETTER ME */
#define SJISLIT_TABLE_も(f) f("\x82\xe0", 0x82e0u)  /* U+3082 HIRAGANA LETTER MO */
#define SJISLIT_TABLE_ゃ(f) f("\x82\xe1", 0x82e1u)  /* U+3083 HIRAGANA LETTER SMALL YA */
#define SJISLIT_TABLE_や(f) f("\x82\xe2", 0x82e2u)  /* U+3084 HIRAGANA LETTER YA */
#define SJISLIT_TABLE_ゅ(f) f("\x82\xe3", 0x82e3u)  /* U+3085 HIRAGANA LETTER SMALL YU */
#define SJISLIT_TABLE_ゆ(f) f("\x82\xe4", 0x82e4u)  /* U+3086 HIRAGANA LETTER YU */
#define SJISLIT_TABLE_ょ(f) f("\x82\xe5", 0x82e5u)  /* U+3087 HIRAGANA LETTER SMALL YO */
#define SJISLIT_TABLE_よ(f) f("\x82\xe6", 0x82e6u)  /* U+3088 HIRAGANA LETTER YO */
#define SJISLIT_TABLE_ら(f) f("\x82\xe7", 0x82e7u)  /* U+3089 HIRAGANA LETTER RA */
#define SJISLIT_TABLE_り(f) f("\x82\xe8", 0x82e8u)  /* U+308A HIRAGANA LETTER RI */
#define SJISLIT_TABLE_る(f) f("\x82\xe9", 0x82e9u)  /* U+308B HIRAGANA LETTER RU */
#define SJISLIT_TABLE_れ(f) f("\x82\xea", 0x82eau)  /* U+308C HIRAGANA LETTER RE */
#define SJISLIT_TABLE_ろ(f) f("\x82\xeb", 0x82ebu)  /* U+308D HIRAGANA LETTER RO */
#define SJISLIT_TABLE_ゎ(f) f("\x82\xec", 0x82ecu)  /* U+308E HIRAGANA LETTER SMALL WA */
#define SJISLIT_TABLE_わ(f) f("\x82\xed", 0x82edu)  /* U+308F HIRAGANA LETTER WA */
#define SJISLIT_TABLE_ゐ(f) f("\x82\xee", 0x82eeu)  /* U+3090 HIRAGANA LETTER WI */
#define SJISLIT_TABLE_ゑ(f) f("\x82\xef", 0x82efu)  /* U+3091 HIRAGANA LETTER WE */
#define SJISLIT_TABLE_を(f) f("\x82\xf0", 0x82f0u)  /* U+3092 HIRAGANA LETTER WO */
#define SJISLIT_TABLE_ん(f) f("\x82\xf1", 0x82f1u)  /* U+3093 HIRAGANA LETTER N */
#define SJISLIT_TABLE_゛(f) f("\x81\x4a", 0x814au)  /* U+309B KATAKANA-HIRAGANA VOICED SOUND MARK */
#define SJISLIT_TABLE_゜(f) f("\x81\x4b", 0x814bu)  /* U+309C KATAKANA-HIRAGANA SEMI-VOICED SOUND MARK */
#define SJISLIT_TABLE_ゝ(f) f("\x81\x54", 0x8154u)  /* U+309D HIRAGANA ITERATION MARK */
#define SJISLIT_TABLE_ゞ(f) f("\x81\x55", 0x8155u)  /* U+309E HIRAGANA VOICED ITERATION MARK */

/* --- カタカナ --- */
#define SJISLIT_TABLE_ァ(f) f("\x83\x40", 0x8340u)  /* U+30A1 KATAKANA LETTER SMALL A */
#define SJISLIT_TABLE_ア(f) f("\x83\x41", 0x8341u)  /* U+30A2 KATAKANA LETTER A */
#define SJISLIT_TABLE_ィ(f) f("\x83\x42", 0x8342u)  /* U+30A3 KATAKANA LETTER SMALL I */
#define SJISLIT_TABLE_イ(f) f("\x83\x43", 0x8343u)  /* U+30A4 KATAKANA LETTER I */
#define SJISLIT_TABLE_ゥ(f) f("\x83\x44", 0x8344u)  /* U+30A5 KATAKANA LETTER SMALL U */
#define SJISLIT_TABLE_ウ(f) f("\x83\x45", 0x8345u)  /* U+30A6 KATAKANA LETTER U */
#define SJISLIT_TABLE_ェ(f) f("\x83\x46", 0x8346u)  /* U+30A7 KATAKANA LETTER SMALL E */
#define SJISLIT_TABLE_エ(f) f("\x83\x47", 0x8347u)  /* U+30A8 KATAKANA LETTER E */
#define SJISLIT_TABLE_ォ(f) f("\x83\x48", 0x8348u)  /* U+30A9 KATAKANA LETTER SMALL O */
#define SJISLIT_TABLE_オ(f) f("\x83\x49", 0x8349u)  /* U+30AA KATAKANA LETTER O */
#define SJISLIT_TABLE_カ(f) f("\x83\x4a", 0x834au)  /* U+30AB KATAKANA LETTER KA */
#define SJISLIT_TABLE_ガ(f) f("\x83\x4b", 0x834bu)  /* U+30AC KATAKANA LETTER GA */
#define SJISLIT_TABLE_キ(f) f("\x83\x4c", 0x834cu)  /* U+30AD KATAKANA LETTER KI */
#define SJISLIT_TABLE_ギ(f) f("\x83\x4d", 0x834du)  /* U+30AE KATAKANA LETTER GI */
#define SJISLIT_TABLE_ク(f) f("\x83\x4e", 0x834eu)  /* U+30AF KATAKANA LETTER KU */
#define SJISLIT_TABLE_グ(f) f("\x83\x4f", 0x834fu)  /* U+30B0 KATAKANA LETTER GU */
#define SJISLIT_TABLE_ケ(f) f("\x83\x50", 0x8350u)  /* U+30B1 KATAKANA LETTER KE */
#define SJISLIT_TABLE_ゲ(f) f("\x83\x51", 0x8351u)  /* U+30B2 KATAKANA LETTER GE */
#define SJISLIT_TABLE_コ(f) f("\x83\x52", 0x8352u)  /* U+30B3 KATAKANA LETTER KO */
#define SJISLIT_TABLE_ゴ(f) f("\x83\x53", 0x8353u)  /* U+30B4 KATAKANA LETTER GO */
#define SJISLIT_TABLE_サ(f) f("\x83\x54", 0x8354u)  /* U+30B5 KATAKANA LETTER SA */
#define SJISLIT_TABLE_ザ(f) f("\x83\x55", 0x8355u)  /* U+30B6 KATAKANA LETTER ZA */
#define SJISLIT_TABLE_シ(f) f("\x83\x56", 0x8356u)  /* U+30B7 KATAKANA LETTER SI */
#define SJISLIT_TABLE_ジ(f) f("\x83\x57", 0x8357u)  /* U+30B8 KATAKANA LETTER ZI */
#define SJISLIT_TABLE_ス(f) f("\x83\x58", 0x8358u)  /* U+30B9 KATAKANA LETTER SU */
#define SJISLIT_TABLE_ズ(f) f("\x83\x59", 0x8359u)  /* U+30BA KATAKANA LETTER ZU */
#define SJISLIT_TABLE_セ(f) f("\x83\x5a", 0x835au)  /* U+30BB KATAKANA LETTER SE */
#define SJISLIT_TABLE_ゼ(f) f("\x83\x5b", 0x835bu)  /* U+30BC KATAKANA LETTER ZE */
#define SJISLIT_TABLE_ソ(f) f("\x83\x5c", 0x835cu)  /* U+30BD KATAKANA LETTER SO */
#define SJISLIT_TABLE_ゾ(f) f("\x83\x5d", 0x835du)  /* U+30BE KATAKANA LETTER ZO */
#define SJISLIT_TABLE_タ(f) f("\x83\x5e", 0x835eu)  /* U+30BF KATAKANA LETTER TA */
#define SJISLIT_TABLE_ダ(f) f("\x83\x5f", 0x835fu)  /* U+30C0 KATAKANA LETTER DA */
#define SJISLIT_TABLE_チ(f) f("\x83\x60", 0x8360u)  /* U+30C1 KATAKANA LETTER TI */
#define SJISLIT_TABLE_ヂ(f) f("\x83\x61", 0x8361u)  /* U+30C2 KATAKANA LETTER DI */
#define SJISLIT_TABLE_ッ(f) f("\x83\x62", 0x8362u)  /* U+30C3 KATAKANA LETTER SMALL TU */
#define SJISLIT_TABLE_ツ(f) f("\x83\x63", 0x8363u)  /* U+30C4 KATAKANA LETTER TU */
#define SJISLIT_TABLE_ヅ(f) f("\x83\x64", 0x8364u)  /* U+30C5 KATAKANA LETTER DU */
#define SJISLIT_TABLE_テ(f) f("\x83\x65", 0x8365u)  /* U+30C6 KATAKANA LETTER TE */
#define SJISLIT_TABLE_デ(f) f("\x83\x66", 0x8366u)  /* U+30C7 KATAKANA LETTER DE */
#define SJISLIT_TABLE_ト(f) f("\x83\x67", 0x8367u)  /* U+30C8 KATAKANA LETTER TO */
#define SJISLIT_TABLE_ド(f) f("\x83\x68", 0x8368u)  /* U+30C9 KATAKANA LETTER DO */
#define SJISLIT_TABLE_ナ(f) f("\x83\x69", 0x8369u)  /* U+30CA KATAKANA LETTER NA */
#define SJISLIT_TABLE_ニ(f) f("\x83\x6a", 0x836au)  /* U+30CB KATAKANA LETTER NI */
#define SJISLIT_TABLE_ヌ(f) f("\x83\x6b", 0x836bu)  /* U+30CC KATAKANA LETTER NU */
#define SJISLIT_TABLE_ネ(f) f("\x83\x6c", 0x836cu)  /* U+30CD KATAKANA LETTER NE */
#define SJISLIT_TABLE_ノ(f) f("\x83\x6d", 0x836du)  /* U+30CE KATAKANA LETTER NO */
#define SJISLIT_TABLE_ハ(f) f("\x83\x6e", 0x836eu)  /* U+30CF KATAKANA LETTER HA */
#define SJISLIT_TABLE_バ(f) f("\x83\x6f", 0x836fu)  /* U+30D0 KATAKANA LETTER BA */
#define SJISLIT_TABLE_パ(f) f("\x83\x70", 0x8370u)  /* U+30D1 KATAKANA LETTER PA */
#define SJISLIT_TABLE_ヒ(f) f("\x83\x71", 0x8371u)  /* U+30D2 KATAKANA LETTER HI */
#define SJISLIT_TABLE_ビ(f) f("\x83\x72", 0x8372u)  /* U+30D3 KATAKANA LETTER BI */
#define SJISLIT_TABLE_ピ(f) f("\x83\x73", 0x8373u)  /* U+30D4 KATAKANA LETTER PI */
#define SJISLIT_TABLE_フ(f) f("\x83\x74", 0x8374u)  /* U+30D5 KATAKANA LETTER HU */
#define SJISLIT_TABLE_ブ(f) f("\x83\x75", 0x8375u)  /* U+30D6 KATAKANA LETTER BU */
#define SJISLIT_TABLE_プ(f) f("\x83\x76", 0x8376u)  /* U+30D7 KATAKANA LETTER PU */
#define SJISLIT_TABLE_ヘ(f) f("\x83\x77", 0x8377u)  /* U+30D8 KATAKANA LETTER HE */
#define SJISLIT_TABLE_ベ(f) f("\x83\x78", 0x8378u)  /* U+30D9 KATAKANA LETTER BE */
#define SJISLIT_TABLE_ペ(f) f("\x83\x79", 0x8379u)  /* U+30DA KATAKANA LETTER PE */
#define SJISLIT_TABLE_ホ(f) f("\x83\x7a", 0x837au)  /* U+30DB KATAKANA LETTER HO */
#define SJISLIT_TABLE_ボ(f) f("\x83\x7b", 0x837bu)  /* U+30DC KATAKANA LETTER BO */
#define SJISLIT_TABLE_ポ(f) f("\x83\x7c", 0x837cu)  /* U+30DD KATAKANA LETTER PO */
#define SJISLIT_TABLE_マ(f) f("\x83\x7d", 0x837du)  /* U+30DE KATAKANA LETTER MA */
#define SJISLIT_TABLE_ミ(f) f("\x83\x7e", 0x837eu)  /* U+30DF KATAKANA LETTER MI */
#define SJISLIT_TABLE_ム(f) f("\x83\x80", 0x8380u)  /* U+30E0 KATAKANA LETTER MU */
#define SJISLIT_TABLE_メ(f) f("\x83\x81", 0x8381u)  /* U+30E1 KATAKANA LETTER ME */
#define SJISLIT_TABLE_モ(f) f("\x83\x82", 0x8382u)  /* U+30E2 KATAKANA LETTER MO */
#define SJISLIT_TABLE_ャ(f) f("\x83\x83", 0x8383u)  /* U+30E3 KATAKANA LETTER SMALL YA */
#define SJISLIT_TABLE_ヤ(f) f("\x83\x84", 0x8384u)  /* U+30E4 KATAKANA LETTER YA */
#define SJISLIT_TABLE_ュ(f) f("\x83\x85", 0x8385u)  /* U+30E5 KATAKANA LETTER SMALL YU */
#define SJISLIT_TABLE_ユ(f) f("\x83\x86", 0x8386u)  /* U+30E6 KATAKANA LETTER YU */
#define SJISLIT_TABLE_ョ(f) f("\x83\x87", 0x8387u)  /* U+30E7 KATAKANA LETTER SMALL YO */
#define SJISLIT_TABLE_ヨ(f) f("\x83\x88", 0x8388u)  /* U+30E8 KATAKANA LETTER YO */
#define SJISLIT_TABLE_ラ(f) f("\x83\x89", 0x8389u)  /* U+30E9 KATAKANA LETTER RA */
#define SJISLIT_TABLE_リ(f) f("\x83\x8a", 0x838au)  /* U+30EA KATAKANA LETTER RI */
#define SJISLIT_TABLE_ル(f) f("\x83\x8b", 0x838bu)  /* U+30EB KATAKANA LETTER RU */
#define SJISLIT_TABLE_レ(f) f("\x83\x8c", 0x838cu)  /* U+30EC KATAKANA LETTER RE */
#define SJISLIT_TABLE_ロ(f) f("\x83\x8d", 0x838du)  /* U+30ED KATAKANA LETTER RO */
#define SJISLIT_TABLE_ヮ(f) f("\x83\x8e", 0x838eu)  /* U+30EE KATAKANA LETTER SMALL WA */
#define SJISLIT_TABLE_ワ(f) f("\x83\x8f", 0x838fu)  /* U+30EF KATAKANA LETTER WA */
#define SJISLIT_TABLE_ヰ(f) f("\x83\x90", 0x8390u)  /* U+30F0 KATAKANA LETTER WI */
#define SJISLIT_TABLE_ヱ(f) f("\x83\x91", 0x8391u)  /* U+30F1 KATAKANA LETTER WE */
#define SJISLIT_TABLE_ヲ(f) f("\x83\x92", 0x8392u)  /* U+30F2 KATAKANA LETTER WO */
#define SJISLIT_TABLE_ン(f) f("\x83\x93", 0x8393u)  /* U+30F3 KATAKANA LETTER N */
#define SJISLIT_TABLE_ヴ(f) f("\x83\x94", 0x8394u)  /* U+30F4 KATAKANA LETTER VU */
#define SJISLIT_TABLE_ヵ(f) f("\x83\x95", 0x8395u)  /* U+30F5 KATAKANA LETTER SMALL KA */
#define SJISLIT_TABLE_ヶ(f) f("\x83\x96", 0x8396u)  /* U+30F6 KATAKANA LETTER SMALL KE */
#define SJISLIT_TABLE_・(f) f("\x81\x45", 0x8145u)  /* U+30FB KATAKANA MIDDLE DOT */
#define SJISLIT_TABLE_ー(f) f("\x81\x5b", 0x815bu)  /* U+30FC KATAKANA-HIRAGANA PROLONGED SOUND MARK */
#define SJISLIT_TABLE_ヽ(f) f("\x81\x52", 0x8152u)  /* U+30FD KATAKANA ITERATION MARK */
#define SJISLIT_TABLE_ヾ(f) f("\x81\x53", 0x8153u)  /* U+30FE KATAKANA VOICED ITERATION MARK */

/* --- 一般句読点・記号 --- */
#define SJISLIT_TABLE_‐(f) f("\x81\x5d", 0x815du)  /* U+2010 HYPHEN */
#define SJISLIT_TABLE_―(f) f("\x81\x5c", 0x815cu)  /* U+2015 HORIZONTAL BAR */
#define SJISLIT_TABLE_‖(f) f("\x81\x61", 0x8161u)  /* U+2016 DOUBLE VERTICAL LINE */
#define SJISLIT_TABLE_‘(f) f("\x81\x65", 0x8165u)  /* U+2018 LEFT SINGLE QUOTATION MARK */
#define SJISLIT_TABLE_’(f) f("\x81\x66", 0x8166u)  /* U+2019 RIGHT SINGLE QUOTATION MARK */
#define SJISLIT_TABLE_“(f) f("\x81\x67", 0x8167u)  /* U+201C LEFT DOUBLE QUOTATION MARK */
#define SJISLIT_TABLE_”(f) f("\x81\x68", 0x8168u)  /* U+201D RIGHT DOUBLE QUOTATION MARK */
#define SJISLIT_TABLE_†(f) f("\x81\xf5", 0x81f5u)  /* U+2020 DAGGER */
#define SJISLIT_TABLE_‡(f) f("\x81\xf6", 0x81f6u)  /* U+2021 DOUBLE DAGGER */
#define SJISLIT_TABLE_‥(f) f("\x81\x64", 0x8164u)  /* U+2025 TWO DOT LEADER */
#define SJISLIT_TABLE_…(f) f("\x81\x63", 0x8163u)  /* U+2026 HORIZONTAL ELLIPSIS */
#define SJISLIT_TABLE_‰(f) f("\x81\xf1", 0x81f1u)  /* U+2030 PER MILLE SIGN */
#define SJISLIT_TABLE_′(f) f("\x81\x8c", 0x818cu)  /* U+2032 PRIME */
#define SJISLIT_TABLE_″(f) f("\x81\x8d", 0x818du)  /* U+2033 DOUBLE PRIME */
#define SJISLIT_TABLE_※(f) f("\x81\xa6", 0x81a6u)  /* U+203B REFERENCE MARK */
#define SJISLIT_TABLE_℃(f) f("\x81\x8e", 0x818eu)  /* U+2103 DEGREE CELSIUS */
#define SJISLIT_TABLE_№(f) f("\x87\x82", 0x8782u)  /* U+2116 NUMERO SIGN */
#define SJISLIT_TABLE_℡(f) f("\x87\x84", 0x8784u)  /* U+2121 TELEPHONE SIGN */
#define SJISLIT_TABLE_Å(f) f("\x81\xf0", 0x81f0u)  /* U+212B ANGSTROM SIGN */
#define SJISLIT_TABLE_Ⅰ(f) f("\x87\x54", 0x8754u)  /* U+2160 ROMAN NUMERAL ONE */
#define SJISLIT_TABLE_Ⅱ(f) f("\x87\x55", 0x8755u)  /* U+2161 ROMAN NUMERAL TWO */
#define SJISLIT_TABLE_Ⅲ(f) f("\x87\x56", 0x8756u)  /* U+2162 ROMAN NUMERAL THREE */
#define SJISLIT_TABLE_Ⅳ(f) f("\x87\x57", 0x8757u)  /* U+2163 ROMAN NUMERAL FOUR */
#define SJISLIT_TABLE_Ⅴ(f) f("\x87\x58", 0x8758u)  /* U+2164 ROMAN NUMERAL FIVE */
#define SJISLIT_TABLE_Ⅵ(f) f("\x87\x59", 0x8759u)  /* U+2165 ROMAN NUMERAL SIX */
#define SJISLIT_TABLE_Ⅶ(f) f("\x87\x5a", 0x875au)  /* U+2166 ROMAN NUMERAL SEVEN */
#define SJISLIT_TABLE_Ⅷ(f) f("\x87\x5b", 0x875bu)  /* U+2167 ROMAN NUMERAL EIGHT */
#define SJISLIT_TABLE_Ⅸ(f) f("\x87\x5c", 0x875cu)  /* U+2168 ROMAN NUMERAL NINE */
#define SJISLIT_TABLE_Ⅹ(f) f("\x87\x5d", 0x875du)  /* U+2169 ROMAN NUMERAL TEN */
#define SJISLIT_TABLE_ⅰ(f) f("\xee\xef", 0xeeefu)  /* U+2170 SMALL ROMAN NUMERAL ONE */
#define SJISLIT_TABLE_ⅱ(f) f("\xee\xf0", 0xeef0u)  /* U+2171 SMALL ROMAN NUMERAL TWO */
#define SJISLIT_TABLE_ⅲ(f) f("\xee\xf1", 0xeef1u)  /* U+2172 SMALL ROMAN NUMERAL THREE */
#define SJISLIT_TABLE_ⅳ(f) f("\xee\xf2", 0xeef2u)  /* U+2173 SMALL ROMAN NUMERAL FOUR */
#define SJISLIT_TABLE_ⅴ(f) f("\xee\xf3", 0xeef3u)  /* U+2174 SMALL ROMAN NUMERAL FIVE */
#define SJISLIT_TABLE_ⅵ(f) f("\xee\xf4", 0xeef4u)  /* U+2175 SMALL ROMAN NUMERAL SIX */
#define SJISLIT_TABLE_ⅶ(f) f("\xee\xf5", 0xeef5u)  /* U+2176 SMALL ROMAN NUMERAL SEVEN */
#define SJISLIT_TABLE_ⅷ(f) f("\xee\xf6", 0xeef6u)  /* U+2177 SMALL ROMAN NUMERAL EIGHT */
#define SJISLIT_TABLE_ⅸ(f) f("\xee\xf7", 0xeef7u)  /* U+2178 SMALL ROMAN NUMERAL NINE */
#define SJISLIT_TABLE_ⅹ(f) f("\xee\xf8", 0xeef8u)  /* U+2179 SMALL ROMAN NUMERAL TEN */
#define SJISLIT_TABLE_←(f) f("\x81\xa9", 0x81a9u)  /* U+2190 LEFTWARDS ARROW */
#define SJISLIT_TABLE_↑(f) f("\x81\xaa", 0x81aau)  /* U+2191 UPWARDS ARROW */
#define SJISLIT_TABLE_→(f) f("\x81\xa8", 0x81a8u)  /* U+2192 RIGHTWARDS ARROW */
#define SJISLIT_TABLE_↓(f) f("\x81\xab", 0x81abu)  /* U+2193 DOWNWARDS ARROW */
#define SJISLIT_TABLE_⇒(f) f("\x81\xcb", 0x81cbu)  /* U+21D2 RIGHTWARDS DOUBLE ARROW */
#define SJISLIT_TABLE_⇔(f) f("\x81\xcc", 0x81ccu)  /* U+21D4 LEFT RIGHT DOUBLE ARROW */
#define SJISLIT_TABLE_∀(f) f("\x81\xcd", 0x81cdu)  /* U+2200 FOR ALL */
#define SJISLIT_TABLE_∂(f) f("\x81\xdd", 0x81ddu)  /* U+2202 PARTIAL DIFFERENTIAL */
#define SJISLIT_TABLE_∃(f) f("\x81\xce", 0x81ceu)  /* U+2203 THERE EXISTS */
#define SJISLIT_TABLE_∇(f) f("\x81\xde", 0x81deu)  /* U+2207 NABLA */
#define SJISLIT_TABLE_∈(f) f("\x81\xb8", 0x81b8u)  /* U+2208 ELEMENT OF */
#define SJISLIT_TABLE_∋(f) f("\x81\xb9", 0x81b9u)  /* U+220B CONTAINS AS MEMBER */
#define SJISLIT_TABLE_∑(f) f("\x87\x94", 0x8794u)  /* U+2211 N-ARY SUMMATION */
#define SJISLIT_TABLE_−(f) f("\x81\x7c", 0x817cu)  /* U+2212 MINUS SIGN */
#define SJISLIT_TABLE_√(f) f("\x81\xe3", 0x81e3u)  /* U+221A SQUARE ROOT */
#define SJISLIT_TABLE_∝(f) f("\x81\xe5", 0x81e5u)  /* U+221D PROPORTIONAL TO */
#define SJISLIT_TABLE_∞(f) f("\x81\x87", 0x8187u)  /* U+221E INFINITY */
#define SJISLIT_TABLE_∟(f) f("\x87\x98", 0x8798u)  /* U+221F RIGHT ANGLE */
#define SJISLIT_TABLE_∠(f) f("\x81\xda", 0x81dau)  /* U+2220 ANGLE */
#define SJISLIT_TABLE_∥(f) f("\x81\x61", 0x8161u)  /* U+2225 PARALLEL TO */
#define SJISLIT_TABLE_∧(f) f("\x81\xc8", 0x81c8u)  /* U+2227 LOGICAL AND */
#define SJISLIT_TABLE_∨(f) f("\x81\xc9", 0x81c9u)  /* U+2228 LOGICAL OR */
#define SJISLIT_TABLE_∩(f) f("\x81\xbf", 0x81bfu)  /* U+2229 INTERSECTION */
#define SJISLIT_TABLE_∪(f) f("\x81\xbe", 0x81beu)  /* U+222A UNION */
#define SJISLIT_TABLE_∫(f) f("\x81\xe7", 0x81e7u)  /* U+222B INTEGRAL */
#define SJISLIT_TABLE_∬(f) f("\x81\xe8", 0x81e8u)  /* U+222C DOUBLE INTEGRAL */
#define SJISLIT_TABLE_∮(f) f("\x87\x93", 0x8793u)  /* U+222E CONTOUR INTEGRAL */
#define SJISLIT_TABLE_∴(f) f("\x81\x88", 0x8188u)  /* U+2234 THEREFORE */
#define SJISLIT_TABLE_∵(f) f("\x81\xe6", 0x81e6u)  /* U+2235 BECAUSE */
#define SJISLIT_TABLE_∽(f) f("\x81\xe4", 0x81e4u)  /* U+223D REVERSED TILDE */
#define SJISLIT_TABLE_≒(f) f("\x81\xe0", 0x81e0u)  /* U+2252 APPROXIMATELY EQUAL TO OR THE IMAGE OF */
#define SJISLIT_TABLE_≠(f) f("\x81\x82", 0x8182u)  /* U+2260 NOT EQUAL TO */
#define SJISLIT_TABLE_≡(f) f("\x81\xdf", 0x81dfu)  /* U+2261 IDENTICAL TO */
#define SJISLIT_TABLE_≦(f) f("\x81\x85", 0x8185u)  /* U+2266 LESS-THAN OVER EQUAL TO */
#define SJISLIT_TABLE_≧(f) f("\x81\x86", 0x8186u)  /* U+2267 GREATER-THAN OVER EQUAL TO */
#define SJISLIT_TABLE_≪(f) f("\x81\xe1", 0x81e1u)  /* U+226A MUCH LESS-THAN */
#define SJISLIT_TABLE_≫(f) f("\x81\xe2", 0x81e2u)  /* U+226B MUCH GREATER-THAN */
#define SJISLIT_TABLE_⊂(f) f("\x81\xbc", 0x81bcu)  /* U+2282 SUBSET OF */
#define SJISLIT_TABLE_⊃(f) f("\x81\xbd", 0x81bdu)  /* U+2283 SUPERSET OF */
#define SJISLIT_TABLE_⊆(f) f("\x81\xba", 0x81bau)  /* U+2286 SUBSET OF OR EQUAL TO */
#define SJISLIT_TABLE_⊇(f) f("\x81\xbb", 0x81bbu)  /* U+2287 SUPERSET OF OR EQUAL TO */
#define SJISLIT_TABLE_⊥(f) f("\x81\xdb", 0x81dbu)  /* U+22A5 UP TACK */
#define SJISLIT_TABLE_⊿(f) f("\x87\x99", 0x8799u)  /* U+22BF RIGHT TRIANGLE */
#define SJISLIT_TABLE_⌒(f) f("\x81\xdc", 0x81dcu)  /* U+2312 ARC */
#define SJISLIT_TABLE_①(f) f("\x87\x40", 0x8740u)  /* U+2460 CIRCLED DIGIT ONE */
#define SJISLIT_TABLE_②(f) f("\x87\x41", 0x8741u)  /* U+2461 CIRCLED DIGIT TWO */
#define SJISLIT_TABLE_③(f) f("\x87\x42", 0x8742u)  /* U+2462 CIRCLED DIGIT THREE */
#define SJISLIT_TABLE_④(f) f("\x87\x43", 0x8743u)  /* U+2463 CIRCLED DIGIT FOUR */
#define SJISLIT_TABLE_⑤(f) f("\x87\x44", 0x8744u)  /* U+2464 CIRCLED DIGIT FIVE */
#define SJISLIT_TABLE_⑥(f) f("\x87\x45", 0x8745u)  /* U+2465 CIRCLED DIGIT SIX */
#define SJISLIT_TABLE_⑦(f) f("\x87\x46", 0x8746u)  /* U+2466 CIRCLED DIGIT SEVEN */
#define SJISLIT_TABLE_⑧(f) f("\x87\x47", 0x8747u)  /* U+2467 CIRCLED DIGIT EIGHT */
#define SJISLIT_TABLE_⑨(f) f("\x87\x48", 0x8748u)  /* U+2468 CIRCLED DIGIT NINE */
#define SJISLIT_TABLE_⑩(f) f("\x87\x49", 0x8749u)  /* U+2469 CIRCLED NUMBER TEN */
#define SJISLIT_TABLE_⑪(f) f("\x87\x4a", 0x874au)  /* U+246A CIRCLED NUMBER ELEVEN */
#define SJISLIT_TABLE_⑫(f) f("\x87\x4b", 0x874bu)  /* U+246B CIRCLED NUMBER TWELVE */
#define SJISLIT_TABLE_⑬(f) f("\x87\x4c", 0x874cu)  /* U+246C CIRCLED NUMBER THIRTEEN */
#define SJISLIT_TABLE_⑭(f) f("\x87\x4d", 0x874du)  /* U+246D CIRCLED NUMBER FOURTEEN */
#define SJISLIT_TABLE_⑮(f) f("\x87\x4e", 0x874eu)  /* U+246E CIRCLED NUMBER FIFTEEN */
#define SJISLIT_TABLE_⑯(f) f("\x87\x4f", 0x874fu)  /* U+246F CIRCLED NUMBER SIXTEEN */
#define SJISLIT_TABLE_⑰(f) f("\x87\x50", 0x8750u)  /* U+2470 CIRCLED NUMBER SEVENTEEN */
#define SJISLIT_TABLE_⑱(f) f("\x87\x51", 0x8751u)  /* U+2471 CIRCLED NUMBER EIGHTEEN */
#define SJISLIT_TABLE_⑲(f) f("\x87\x52", 0x8752u)  /* U+2472 CIRCLED NUMBER NINETEEN */
#define SJISLIT_TABLE_⑳(f) f("\x87\x53", 0x8753u)  /* U+2473 CIRCLED NUMBER TWENTY */
#define SJISLIT_TABLE_─(f) f("\x84\x9f", 0x849fu)  /* U+2500 BOX DRAWINGS LIGHT HORIZONTAL */
#define SJISLIT_TABLE_━(f) f("\x84\xaa", 0x84aau)  /* U+2501 BOX DRAWINGS HEAVY HORIZONTAL */
#define SJISLIT_TABLE_│(f) f("\x84\xa0", 0x84a0u)  /* U+2502 BOX DRAWINGS LIGHT VERTICAL */
#define SJISLIT_TABLE_┃(f) f("\x84\xab", 0x84abu)  /* U+2503 BOX DRAWINGS HEAVY VERTICAL */
#define SJISLIT_TABLE_┌(f) f("\x84\xa1", 0x84a1u)  /* U+250C BOX DRAWINGS LIGHT DOWN AND RIGHT */
#define SJISLIT_TABLE_┏(f) f("\x84\xac", 0x84acu)  /* U+250F BOX DRAWINGS HEAVY DOWN AND RIGHT */
#define SJISLIT_TABLE_┐(f) f("\x84\xa2", 0x84a2u)  /* U+2510 BOX DRAWINGS LIGHT DOWN AND LEFT */
#define SJISLIT_TABLE_┓(f) f("\x84\xad", 0x84adu)  /* U+2513 BOX DRAWINGS HEAVY DOWN AND LEFT */
#define SJISLIT_TABLE_└(f) f("\x84\xa4", 0x84a4u)  /* U+2514 BOX DRAWINGS LIGHT UP AND RIGHT */
#define SJISLIT_TABLE_┗(f) f("\x84\xaf", 0x84afu)  /* U+2517 BOX DRAWINGS HEAVY UP AND RIGHT */
#define SJISLIT_TABLE_┘(f) f("\x84\xa3", 0x84a3u)  /* U+2518 BOX DRAWINGS LIGHT UP AND LEFT */
#define SJISLIT_TABLE_┛(f) f("\x84\xae", 0x84aeu)  /* U+251B BOX DRAWINGS HEAVY UP AND LEFT */
#define SJISLIT_TABLE_├(f) f("\x84\xa5", 0x84a5u)  /* U+251C BOX DRAWINGS LIGHT VERTICAL AND RIGHT */
#define SJISLIT_TABLE_┝(f) f("\x84\xba", 0x84bau)  /* U+251D BOX DRAWINGS VERTICAL LIGHT AND RIGHT HEAVY */
#define SJISLIT_TABLE_┠(f) f("\x84\xb5", 0x84b5u)  /* U+2520 BOX DRAWINGS VERTICAL HEAVY AND RIGHT LIGHT */
#define SJISLIT_TABLE_┣(f) f("\x84\xb0", 0x84b0u)  /* U+2523 BOX DRAWINGS HEAVY VERTICAL AND RIGHT */
#define SJISLIT_TABLE_┤(f) f("\x84\xa7", 0x84a7u)  /* U+2524 BOX DRAWINGS LIGHT VERTICAL AND LEFT */
#define SJISLIT_TABLE_┥(f) f("\x84\xbc", 0x84bcu)  /* U+2525 BOX DRAWINGS VERTICAL LIGHT AND LEFT HEAVY */
#define SJISLIT_TABLE_┨(f) f("\x84\xb7", 0x84b7u)  /* U+2528 BOX DRAWINGS VERTICAL HEAVY AND LEFT LIGHT */
#define SJISLIT_TABLE_┫(f) f("\x84\xb2", 0x84b2u)  /* U+252B BOX DRAWINGS HEAVY VERTICAL AND LEFT */
#define SJISLIT_TABLE_┬(f) f("\x84\xa6", 0x84a6u)  /* U+252C BOX DRAWINGS LIGHT DOWN AND HORIZONTAL */
#define SJISLIT_TABLE_┯(f) f("\x84\xb6", 0x84b6u)  /* U+252F BOX DRAWINGS DOWN LIGHT AND HORIZONTAL HEAVY */
#define SJISLIT_TABLE_┰(f) f("\x84\xbb", 0x84bbu)  /* U+2530 BOX DRAWINGS DOWN HEAVY AND HORIZONTAL LIGHT */
#define SJISLIT_TABLE_┳(f) f("\x84\xb1", 0x84b1u)  /* U+2533 BOX DRAWINGS HEAVY DOWN AND HORIZONTAL */
#define SJISLIT_TABLE_┴(f) f("\x84\xa8", 0x84a8u)  /* U+2534 BOX DRAWINGS LIGHT UP AND HORIZONTAL */
#define SJISLIT_TABLE_┷(f) f("\x84\xb8", 0x84b8u)  /* U+2537 BOX DRAWINGS UP LIGHT AND HORIZONTAL HEAVY */
#define SJISLIT_TABLE_┸(f) f("\x84\xbd", 0x84bdu)  /* U+2538 BOX DRAWINGS UP HEAVY AND HORIZONTAL LIGHT */
#define SJISLIT_TABLE_┻(f) f("\x84\xb3", 0x84b3u)  /* U+253B BOX DRAWINGS HEAVY UP AND HORIZONTAL */
#define SJISLIT_TABLE_┼(f) f("\x84\xa9", 0x84a9u)  /* U+253C BOX DRAWINGS LIGHT VERTICAL AND HORIZONTAL */
#define SJISLIT_TABLE_┿(f) f("\x84\xb9", 0x84b9u)  /* U+253F BOX DRAWINGS VERTICAL LIGHT AND HORIZONTAL HEAVY */
#define SJISLIT_TABLE_╂(f) f("\x84\xbe", 0x84beu)  /* U+2542 BOX DRAWINGS VERTICAL HEAVY AND HORIZONTAL LIGHT */
#define SJISLIT_TABLE_╋(f) f("\x84\xb4", 0x84b4u)  /* U+254B BOX DRAWINGS HEAVY VERTICAL AND HORIZONTAL */
#define SJISLIT_TABLE_■(f) f("\x81\xa1", 0x81a1u)  /* U+25A0 BLACK SQUARE */
#define SJISLIT_TABLE_□(f) f("\x81\xa0", 0x81a0u)  /* U+25A1 WHITE SQUARE */
#define SJISLIT_TABLE_▲(f) f("\x81\xa3", 0x81a3u)  /* U+25B2 BLACK UP-POINTING TRIANGLE */
#define SJISLIT_TABLE_△(f) f("\x81\xa2", 0x81a2u)  /* U+25B3 WHITE UP-POINTING TRIANGLE */
#define SJISLIT_TABLE_▼(f) f("\x81\xa5", 0x81a5u)  /* U+25BC BLACK DOWN-POINTING TRIANGLE */
#define SJISLIT_TABLE_▽(f) f("\x81\xa4", 0x81a4u)  /* U+25BD WHITE DOWN-POINTING TRIANGLE */
#define SJISLIT_TABLE_◆(f) f("\x81\x9f", 0x819fu)  /* U+25C6 BLACK DIAMOND */
#define SJISLIT_TABLE_◇(f) f("\x81\x9e", 0x819eu)  /* U+25C7 WHITE DIAMOND */
#define SJISLIT_TABLE_○(f) f("\x81\x9b", 0x819bu)  /* U+25CB WHITE CIRCLE */
#define SJISLIT_TABLE_◎(f) f("\x81\x9d", 0x819du)  /* U+25CE BULLSEYE */
#define SJISLIT_TABLE_●(f) f("\x81\x9c", 0x819cu)  /* U+25CF BLACK CIRCLE */
#define SJISLIT_TABLE_◯(f) f("\x81\xfc", 0x81fcu)  /* U+25EF LARGE CIRCLE */
#define SJISLIT_TABLE_★(f) f("\x81\x9a", 0x819au)  /* U+2605 BLACK STAR */
#define SJISLIT_TABLE_☆(f) f("\x81\x99", 0x8199u)  /* U+2606 WHITE STAR */
#define SJISLIT_TABLE_♀(f) f("\x81\x8a", 0x818au)  /* U+2640 FEMALE SIGN */
#define SJISLIT_TABLE_♂(f) f("\x81\x89", 0x8189u)  /* U+2642 MALE SIGN */
#define SJISLIT_TABLE_♪(f) f("\x81\xf4", 0x81f4u)  /* U+266A EIGHTH NOTE */
#define SJISLIT_TABLE_♭(f) f("\x81\xf3", 0x81f3u)  /* U+266D MUSIC FLAT SIGN */
#define SJISLIT_TABLE_♯(f) f("\x81\xf2", 0x81f2u)  /* U+266F MUSIC SHARP SIGN */

/* --- 全角英数・記号 (半角・全角形) --- */
#define SJISLIT_TABLE_！(f) f("\x81\x49", 0x8149u)  /* U+FF01 FULLWIDTH EXCLAMATION MARK */
#define SJISLIT_TABLE_＂(f) f("\xee\xfc", 0xeefcu)  /* U+FF02 FULLWIDTH QUOTATION MARK */
#define SJISLIT_TABLE_＃(f) f("\x81\x94", 0x8194u)  /* U+FF03 FULLWIDTH NUMBER SIGN */
#define SJISLIT_TABLE_＄(f) f("\x81\x90", 0x8190u)  /* U+FF04 FULLWIDTH DOLLAR SIGN */
#define SJISLIT_TABLE_％(f) f("\x81\x93", 0x8193u)  /* U+FF05 FULLWIDTH PERCENT SIGN */
#define SJISLIT_TABLE_＆(f) f("\x81\x95", 0x8195u)  /* U+FF06 FULLWIDTH AMPERSAND */
#define SJISLIT_TABLE_＇(f) f("\xee\xfb", 0xeefbu)  /* U+FF07 FULLWIDTH APOSTROPHE */
#define SJISLIT_TABLE_（(f) f("\x81\x69", 0x8169u)  /* U+FF08 FULLWIDTH LEFT PARENTHESIS */
#define SJISLIT_TABLE_）(f) f("\x81\x6a", 0x816au)  /* U+FF09 FULLWIDTH RIGHT PARENTHESIS */
#define SJISLIT_TABLE_＊(f) f("\x81\x96", 0x8196u)  /* U+FF0A FULLWIDTH ASTERISK */
#define SJISLIT_TABLE_＋(f) f("\x81\x7b", 0x817bu)  /* U+FF0B FULLWIDTH PLUS SIGN */
#define SJISLIT_TABLE_，(f) f("\x81\x43", 0x8143u)  /* U+FF0C FULLWIDTH COMMA */
#define SJISLIT_TABLE_－(f) f("\x81\x7c", 0x817cu)  /* U+FF0D FULLWIDTH HYPHEN-MINUS */
#define SJISLIT_TABLE_．(f) f("\x81\x44", 0x8144u)  /* U+FF0E FULLWIDTH FULL STOP */
#define SJISLIT_TABLE_／(f) f("\x81\x5e", 0x815eu)  /* U+FF0F FULLWIDTH SOLIDUS */
#define SJISLIT_TABLE_０(f) f("\x82\x4f", 0x824fu)  /* U+FF10 FULLWIDTH DIGIT ZERO */
#define SJISLIT_TABLE_１(f) f("\x82\x50", 0x8250u)  /* U+FF11 FULLWIDTH DIGIT ONE */
#define SJISLIT_TABLE_２(f) f("\x82\x51", 0x8251u)  /* U+FF12 FULLWIDTH DIGIT TWO */
#define SJISLIT_TABLE_３(f) f("\x82\x52", 0x8252u)  /* U+FF13 FULLWIDTH DIGIT THREE */
#define SJISLIT_TABLE_４(f) f("\x82\x53", 0x8253u)  /* U+FF14 FULLWIDTH DIGIT FOUR */
#define SJISLIT_TABLE_５(f) f("\x82\x54", 0x8254u)  /* U+FF15 FULLWIDTH DIGIT FIVE */
#define SJISLIT_TABLE_６(f) f("\x82\x55", 0x8255u)  /* U+FF16 FULLWIDTH DIGIT SIX */
#define SJISLIT_TABLE_７(f) f("\x82\x56", 0x8256u)  /* U+FF17 FULLWIDTH DIGIT SEVEN */
#define SJISLIT_TABLE_８(f) f("\x82\x57", 0x8257u)  /* U+FF18 FULLWIDTH DIGIT EIGHT */
#define SJISLIT_TABLE_９(f) f("\x82\x58", 0x8258u)  /* U+FF19 FULLWIDTH DIGIT NINE */
#define SJISLIT_TABLE_：(f) f("\x81\x46", 0x8146u)  /* U+FF1A FULLWIDTH COLON */
#define SJISLIT_TABLE_；(f) f("\x81\x47", 0x8147u)  /* U+FF1B FULLWIDTH SEMICOLON */
#define SJISLIT_TABLE_＜(f) f("\x81\x83", 0x8183u)  /* U+FF1C FULLWIDTH LESS-THAN SIGN */
#define SJISLIT_TABLE_＝(f) f("\x81\x81", 0x8181u)  /* U+FF1D FULLWIDTH EQUALS SIGN */
#define SJISLIT_TABLE_＞(f) f("\x81\x84", 0x8184u)  /* U+FF1E FULLWIDTH GREATER-THAN SIGN */
#define SJISLIT_TABLE_？(f) f("\x81\x48", 0x8148u)  /* U+FF1F FULLWIDTH QUESTION MARK */
#define SJISLIT_TABLE_＠(f) f("\x81\x97", 0x8197u)  /* U+FF20 FULLWIDTH COMMERCIAL AT */
#define SJISLIT_TABLE_Ａ(f) f("\x82\x60", 0x8260u)  /* U+FF21 FULLWIDTH LATIN CAPITAL LETTER A */
#define SJISLIT_TABLE_Ｂ(f) f("\x82\x61", 0x8261u)  /* U+FF22 FULLWIDTH LATIN CAPITAL LETTER B */
#define SJISLIT_TABLE_Ｃ(f) f("\x82\x62", 0x8262u)  /* U+FF23 FULLWIDTH LATIN CAPITAL LETTER C */
#define SJISLIT_TABLE_Ｄ(f) f("\x82\x63", 0x8263u)  /* U+FF24 FULLWIDTH LATIN CAPITAL LETTER D */
#define SJISLIT_TABLE_Ｅ(f) f("\x82\x64", 0x8264u)  /* U+FF25 FULLWIDTH LATIN CAPITAL LETTER E */
#define SJISLIT_TABLE_Ｆ(f) f("\x82\x65", 0x8265u)  /* U+FF26 FULLWIDTH LATIN CAPITAL LETTER F */
#define SJISLIT_TABLE_Ｇ(f) f("\x82\x66", 0x8266u)  /* U+FF27 FULLWIDTH LATIN CAPITAL LETTER G */
#define SJISLIT_TABLE_Ｈ(f) f("\x82\x67", 0x8267u)  /* U+FF28 FULLWIDTH LATIN CAPITAL LETTER H */
#define SJISLIT_TABLE_Ｉ(f) f("\x82\x68", 0x8268u)  /* U+FF29 FULLWIDTH LATIN CAPITAL LETTER I */
#define SJISLIT_TABLE_Ｊ(f) f("\x82\x69", 0x8269u)  /* U+FF2A FULLWIDTH LATIN CAPITAL LETTER J */
#define SJISLIT_TABLE_Ｋ(f) f("\x82\x6a", 0x826au)  /* U+FF2B FULLWIDTH LATIN CAPITAL LETTER K */
#define SJISLIT_TABLE_Ｌ(f) f("\x82\x6b", 0x826bu)  /* U+FF2C FULLWIDTH LATIN CAPITAL LETTER L */
#define SJISLIT_TABLE_Ｍ(f) f("\x82\x6c", 0x826cu)  /* U+FF2D FULLWIDTH LATIN CAPITAL LETTER M */
#define SJISLIT_TABLE_Ｎ(f) f("\x82\x6d", 0x826du)  /* U+FF2E FULLWIDTH LATIN CAPITAL LETTER N */
#define SJISLIT_TABLE_Ｏ(f) f("\x82\x6e", 0x826eu)  /* U+FF2F FULLWIDTH LATIN CAPITAL LETTER O */
#define SJISLIT_TABLE_Ｐ(f) f("\x82\x6f", 0x826fu)  /* U+FF30 FULLWIDTH LATIN CAPITAL LETTER P */
#define SJISLIT_TABLE_Ｑ(f) f("\x82\x70", 0x8270u)  /* U+FF31 FULLWIDTH LATIN CAPITAL LETTER Q */
#define SJISLIT_TABLE_Ｒ(f) f("\x82\x71", 0x8271u)  /* U+FF32 FULLWIDTH LATIN CAPITAL LETTER R */
#define SJISLIT_TABLE_Ｓ(f) f("\x82\x72", 0x8272u)  /* U+FF33 FULLWIDTH LATIN CAPITAL LETTER S */
#define SJISLIT_TABLE_Ｔ(f) f("\x82\x73", 0x8273u)  /* U+FF34 FULLWIDTH LATIN CAPITAL LETTER T */
#define SJISLIT_TABLE_Ｕ(f) f("\x82\x74", 0x8274u)  /* U+FF35 FULLWIDTH LATIN CAPITAL LETTER U */
#define SJISLIT_TABLE_Ｖ(f) f("\x82\x75", 0x8275u)  /* U+FF36 FULLWIDTH LATIN CAPITAL LETTER V */
#define SJISLIT_TABLE_Ｗ(f) f("\x82\x76", 0x8276u)  /* U+FF37 FULLWIDTH LATIN CAPITAL LETTER W */
#define SJISLIT_TABLE_Ｘ(f) f("\x82\x77", 0x8277u)  /* U+FF38 FULLWIDTH LATIN CAPITAL LETTER X */
#define SJISLIT_TABLE_Ｙ(f) f("\x82\x78", 0x8278u)  /* U+FF39 FULLWIDTH LATIN CAPITAL LETTER Y */
#define SJISLIT_TABLE_Ｚ(f) f("\x82\x79", 0x8279u)  /* U+FF3A FULLWIDTH LATIN CAPITAL LETTER Z */
#define SJISLIT_TABLE_［(f) f("\x81\x6d", 0x816du)  /* U+FF3B FULLWIDTH LEFT SQUARE BRACKET */
#define SJISLIT_TABLE_＼(f) f("\x81\x5f", 0x815fu)  /* U+FF3C FULLWIDTH REVERSE SOLIDUS */
#define SJISLIT_TABLE_］(f) f("\x81\x6e", 0x816eu)  /* U+FF3D FULLWIDTH RIGHT SQUARE BRACKET */
#define SJISLIT_TABLE_＾(f) f("\x81\x4f", 0x814fu)  /* U+FF3E FULLWIDTH CIRCUMFLEX ACCENT */
#define SJISLIT_TABLE_＿(f) f("\x81\x51", 0x8151u)  /* U+FF3F FULLWIDTH LOW LINE */
#define SJISLIT_TABLE_｀(f) f("\x81\x4d", 0x814du)  /* U+FF40 FULLWIDTH GRAVE ACCENT */
#define SJISLIT_TABLE_ａ(f) f("\x82\x81", 0x8281u)  /* U+FF41 FULLWIDTH LATIN SMALL LETTER A */
#define SJISLIT_TABLE_ｂ(f) f("\x82\x82", 0x8282u)  /* U+FF42 FULLWIDTH LATIN SMALL LETTER B */
#define SJISLIT_TABLE_ｃ(f) f("\x82\x83", 0x8283u)  /* U+FF43 FULLWIDTH LATIN SMALL LETTER C */
#define SJISLIT_TABLE_ｄ(f) f("\x82\x84", 0x8284u)  /* U+FF44 FULLWIDTH LATIN SMALL LETTER D */
#define SJISLIT_TABLE_ｅ(f) f("\x82\x85", 0x8285u)  /* U+FF45 FULLWIDTH LATIN SMALL LETTER E */
#define SJISLIT_TABLE_ｆ(f) f("\x82\x86", 0x8286u)  /* U+FF46 FULLWIDTH LATIN SMALL LETTER F */
#define SJISLIT_TABLE_ｇ(f) f("\x82\x87", 0x8287u)  /* U+FF47 FULLWIDTH LATIN SMALL LETTER G */
#define SJISLIT_TABLE_ｈ(f) f("\x82\x88", 0x8288u)  /* U+FF48 FULLWIDTH LATIN SMALL LETTER H */
#define SJISLIT_TABLE_ｉ(f) f("\x82\x89", 0x8289u)  /* U+FF49 FULLWIDTH LATIN SMALL LETTER I */
#define SJISLIT_TABLE_ｊ(f) f("\x82\x8a", 0x828au)  /* U+FF4A FULLWIDTH LATIN SMALL LETTER J */
#define SJISLIT_TABLE_ｋ(f) f("\x82\x8b", 0x828bu)  /* U+FF4B FULLWIDTH LATIN SMALL LETTER K */
#define SJISLIT_TABLE_ｌ(f) f("\x82\x8c", 0x828cu)  /* U+FF4C FULLWIDTH LATIN SMALL LETTER L */
#define SJISLIT_TABLE_ｍ(f) f("\x82\x8d", 0x828du)  /* U+FF4D FULLWIDTH LATIN SMALL LETTER M */
#define SJISLIT_TABLE_ｎ(f) f("\x82\x8e", 0x828eu)  /* U+FF4E FULLWIDTH LATIN SMALL LETTER N */
#define SJISLIT_TABLE_ｏ(f) f("\x82\x8f", 0x828fu)  /* U+FF4F FULLWIDTH LATIN SMALL LETTER O */
#define SJISLIT_TABLE_ｐ(f) f("\x82\x90", 0x8290u)  /* U+FF50 FULLWIDTH LATIN SMALL LETTER P */
#define SJISLIT_TABLE_ｑ(f) f("\x82\x91", 0x8291u)  /* U+FF51 FULLWIDTH LATIN SMALL LETTER Q */
#define SJISLIT_TABLE_ｒ(f) f("\x82\x92", 0x8292u)  /* U+FF52 FULLWIDTH LATIN SMALL LETTER R */
#define SJISLIT_TABLE_ｓ(f) f("\x82\x93", 0x8293u)  /* U+FF53 FULLWIDTH LATIN SMALL LETTER S */
#define SJISLIT_TABLE_ｔ(f) f("\x82\x94", 0x8294u)  /* U+FF54 FULLWIDTH LATIN SMALL LETTER T */
#define SJISLIT_TABLE_ｕ(f) f("\x82\x95", 0x8295u)  /* U+FF55 FULLWIDTH LATIN SMALL LETTER U */
#define SJISLIT_TABLE_ｖ(f) f("\x82\x96", 0x8296u)  /* U+FF56 FULLWIDTH LATIN SMALL LETTER V */
#define SJISLIT_TABLE_ｗ(f) f("\x82\x97", 0x8297u)  /* U+FF57 FULLWIDTH LATIN SMALL LETTER W */
#define SJISLIT_TABLE_ｘ(f) f("\x82\x98", 0x8298u)  /* U+FF58 FULLWIDTH LATIN SMALL LETTER X */
#define SJISLIT_TABLE_ｙ(f) f("\x82\x99", 0x8299u)  /* U+FF59 FULLWIDTH LATIN SMALL LETTER Y */
#define SJISLIT_TABLE_ｚ(f) f("\x82\x9a", 0x829au)  /* U+FF5A FULLWIDTH LATIN SMALL LETTER Z */
#define SJISLIT_TABLE_｛(f) f("\x81\x6f", 0x816fu)  /* U+FF5B FULLWIDTH LEFT CURLY BRACKET */
#define SJISLIT_TABLE_｜(f) f("\x81\x62", 0x8162u)  /* U+FF5C FULLWIDTH VERTICAL LINE */
#define SJISLIT_TABLE_｝(f) f("\x81\x70", 0x8170u)  /* U+FF5D FULLWIDTH RIGHT CURLY BRACKET */
#define SJISLIT_TABLE_～(f) f("\x81\x60", 0x8160u)  /* U+FF5E FULLWIDTH TILDE */
#define SJISLIT_TABLE_￠(f) f("\x81\x91", 0x8191u)  /* U+FFE0 FULLWIDTH CENT SIGN */
#define SJISLIT_TABLE_￡(f) f("\x81\x92", 0x8192u)  /* U+FFE1 FULLWIDTH POUND SIGN */
#define SJISLIT_TABLE_￢(f) f("\x81\xca", 0x81cau)  /* U+FFE2 FULLWIDTH NOT SIGN */
#define SJISLIT_TABLE_￣(f) f("\x81\x50", 0x8150u)  /* U+FFE3 FULLWIDTH MACRON */
#define SJISLIT_TABLE_￤(f) f("\xee\xfa", 0xeefau)  /* U+FFE4 FULLWIDTH BROKEN BAR */
#define SJISLIT_TABLE_￥(f) f("\x81\x8f", 0x818fu)  /* U+FFE5 FULLWIDTH YEN SIGN */

/* --- 漢字 (CJK統合漢字) --- */
#define SJISLIT_TABLE_一(f) f("\x88\xea", 0x88eau)  /* U+4E00 CJK UNIFIED IDEOGRAPH-4E00 */
#define SJISLIT_TABLE_丁(f) f("\x92\x9a", 0x929au)  /* U+4E01 CJK UNIFIED IDEOGRAPH-4E01 */
#define SJISLIT_TABLE_七(f) f("\x8e\xb5", 0x8eb5u)  /* U+4E03 CJK UNIFIED IDEOGRAPH-4E03 */
#define SJISLIT_TABLE_万(f) f("\x96\x9c", 0x969cu)  /* U+4E07 CJK UNIFIED IDEOGRAPH-4E07 */
#define SJISLIT_TABLE_丈(f) f("\x8f\xe4", 0x8fe4u)  /* U+4E08 CJK UNIFIED IDEOGRAPH-4E08 */
#define SJISLIT_TABLE_三(f) f("\x8e\x4f", 0x8e4fu)  /* U+4E09 CJK UNIFIED IDEOGRAPH-4E09 */
#define SJISLIT_TABLE_上(f) f("\x8f\xe3", 0x8fe3u)  /* U+4E0A CJK UNIFIED IDEOGRAPH-4E0A */
#define SJISLIT_TABLE_下(f) f("\x89\xba", 0x89bau)  /* U+4E0B CJK UNIFIED IDEOGRAPH-4E0B */
#define SJISLIT_TABLE_不(f) f("\x95\x73", 0x9573u)  /* U+4E0D CJK UNIFIED IDEOGRAPH-4E0D */
#define SJISLIT_TABLE_与(f) f("\x97\x5e", 0x975eu)  /* U+4E0E CJK UNIFIED IDEOGRAPH-4E0E */
#define SJISLIT_TABLE_丐(f) f("\x98\xa0", 0x98a0u)  /* U+4E10 CJK UNIFIED IDEOGRAPH-4E10 */
#define SJISLIT_TABLE_丑(f) f("\x89\x4e", 0x894eu)  /* U+4E11 CJK UNIFIED IDEOGRAPH-4E11 */
#define SJISLIT_TABLE_且(f) f("\x8a\x8e", 0x8a8eu)  /* U+4E14 CJK UNIFIED IDEOGRAPH-4E14 */
#define SJISLIT_TABLE_丕(f) f("\x98\xa1", 0x98a1u)  /* U+4E15 CJK UNIFIED IDEOGRAPH-4E15 */
#define SJISLIT_TABLE_世(f) f("\x90\xa2", 0x90a2u)  /* U+4E16 CJK UNIFIED IDEOGRAPH-4E16 */
#define SJISLIT_TABLE_丗(f) f("\x99\xc0", 0x99c0u)  /* U+4E17 CJK UNIFIED IDEOGRAPH-4E17 */
#define SJISLIT_TABLE_丘(f) f("\x8b\x75", 0x8b75u)  /* U+4E18 CJK UNIFIED IDEOGRAPH-4E18 */
#define SJISLIT_TABLE_丙(f) f("\x95\xb8", 0x95b8u)  /* U+4E19 CJK UNIFIED IDEOGRAPH-4E19 */
#define SJISLIT_TABLE_丞(f) f("\x8f\xe5", 0x8fe5u)  /* U+4E1E CJK UNIFIED IDEOGRAPH-4E1E */
#define SJISLIT_TABLE_両(f) f("\x97\xbc", 0x97bcu)  /* U+4E21 CJK UNIFIED IDEOGRAPH-4E21 */
#define SJISLIT_TABLE_並(f) f("\x95\xc0", 0x95c0u)  /* U+4E26 CJK UNIFIED IDEOGRAPH-4E26 */
#define SJISLIT_TABLE_丨(f) f("\xed\x4c", 0xed4cu)  /* U+4E28 CJK UNIFIED IDEOGRAPH-4E28 */
#define SJISLIT_TABLE_个(f) f("\x98\xa2", 0x98a2u)  /* U+4E2A CJK UNIFIED IDEOGRAPH-4E2A */
#define SJISLIT_TABLE_中(f) f("\x92\x86", 0x9286u)  /* U+4E2D CJK UNIFIED IDEOGRAPH-4E2D */
#define SJISLIT_TABLE_丱(f) f("\x98\xa3", 0x98a3u)  /* U+4E31 CJK UNIFIED IDEOGRAPH-4E31 */
#define SJISLIT_TABLE_串(f) f("\x8b\xf8", 0x8bf8u)  /* U+4E32 CJK UNIFIED IDEOGRAPH-4E32 */
#define SJISLIT_TABLE_丶(f) f("\x98\xa4", 0x98a4u)  /* U+4E36 CJK UNIFIED IDEOGRAPH-4E36 */
#define SJISLIT_TABLE_丸(f) f("\x8a\xdb", 0x8adbu)  /* U+4E38 CJK UNIFIED IDEOGRAPH-4E38 */
#define SJISLIT_TABLE_丹(f) f("\x92\x4f", 0x924fu)  /* U+4E39 CJK UNIFIED IDEOGRAPH-4E39 */
#define SJISLIT_TABLE_主(f) f("\x8e\xe5", 0x8ee5u)  /* U+4E3B CJK UNIFIED IDEOGRAPH-4E3B */
#define SJISLIT_TABLE_丼(f) f("\x98\xa5", 0x98a5u)  /* U+4E3C CJK UNIFIED IDEOGRAPH-4E3C */
#define SJISLIT_TABLE_丿(f) f("\x98\xa6", 0x98a6u)  /* U+4E3F CJK UNIFIED IDEOGRAPH-4E3F */
#define SJISLIT_TABLE_乂(f) f("\x98\xa7", 0x98a7u)  /* U+4E42 CJK UNIFIED IDEOGRAPH-4E42 */
#define SJISLIT_TABLE_乃(f) f("\x94\x54", 0x9454u)  /* U+4E43 CJK UNIFIED IDEOGRAPH-4E43 */
#define SJISLIT_TABLE_久(f) f("\x8b\x76", 0x8b76u)  /* U+4E45 CJK UNIFIED IDEOGRAPH-4E45 */
#define SJISLIT_TABLE_之(f) f("\x94\x56", 0x9456u)  /* U+4E4B CJK UNIFIED IDEOGRAPH-4E4B */
#define SJISLIT_TABLE_乍(f) f("\x93\xe1", 0x93e1u)  /* U+4E4D CJK UNIFIED IDEOGRAPH-4E4D */
#define SJISLIT_TABLE_乎(f) f("\x8c\xc1", 0x8cc1u)  /* U+4E4E CJK UNIFIED IDEOGRAPH-4E4E */
#define SJISLIT_TABLE_乏(f) f("\x96\x52", 0x9652u)  /* U+4E4F CJK UNIFIED IDEOGRAPH-4E4F */
#define SJISLIT_TABLE_乕(f) f("\xe5\x68", 0xe568u)  /* U+4E55 CJK UNIFIED IDEOGRAPH-4E55 */
#define SJISLIT_TABLE_乖(f) f("\x98\xa8", 0x98a8u)  /* U+4E56 CJK UNIFIED IDEOGRAPH-4E56 */
#define SJISLIT_TABLE_乗(f) f("\x8f\xe6", 0x8fe6u)  /* U+4E57 CJK UNIFIED IDEOGRAPH-4E57 */
#define SJISLIT_TABLE_乘(f) f("\x98\xa9", 0x98a9u)  /* U+4E58 CJK UNIFIED IDEOGRAPH-4E58 */
#define SJISLIT_TABLE_乙(f) f("\x89\xb3", 0x89b3u)  /* U+4E59 CJK UNIFIED IDEOGRAPH-4E59 */
#define SJISLIT_TABLE_九(f) f("\x8b\xe3", 0x8be3u)  /* U+4E5D CJK UNIFIED IDEOGRAPH-4E5D */
#define SJISLIT_TABLE_乞(f) f("\x8c\xee", 0x8ceeu)  /* U+4E5E CJK UNIFIED IDEOGRAPH-4E5E */
#define SJISLIT_TABLE_也(f) f("\x96\xe7", 0x96e7u)  /* U+4E5F CJK UNIFIED IDEOGRAPH-4E5F */
#define SJISLIT_TABLE_乢(f) f("\x9b\xa4", 0x9ba4u)  /* U+4E62 CJK UNIFIED IDEOGRAPH-4E62 */
#define SJISLIT_TABLE_乱(f) f("\x97\x90", 0x9790u)  /* U+4E71 CJK UNIFIED IDEOGRAPH-4E71 */
#define SJISLIT_TABLE_乳(f) f("\x93\xfb", 0x93fbu)  /* U+4E73 CJK UNIFIED IDEOGRAPH-4E73 */
#define SJISLIT_TABLE_乾(f) f("\x8a\xa3", 0x8aa3u)  /* U+4E7E CJK UNIFIED IDEOGRAPH-4E7E */
#define SJISLIT_TABLE_亀(f) f("\x8b\x54", 0x8b54u)  /* U+4E80 CJK UNIFIED IDEOGRAPH-4E80 */
#define SJISLIT_TABLE_亂(f) f("\x98\xaa", 0x98aau)  /* U+4E82 CJK UNIFIED IDEOGRAPH-4E82 */
#define SJISLIT_TABLE_亅(f) f("\x98\xab", 0x98abu)  /* U+4E85 CJK UNIFIED IDEOGRAPH-4E85 */
#define SJISLIT_TABLE_了(f) f("\x97\xb9", 0x97b9u)  /* U+4E86 CJK UNIFIED IDEOGRAPH-4E86 */
#define SJISLIT_TABLE_予(f) f("\x97\x5c", 0x975cu)  /* U+4E88 CJK UNIFIED IDEOGRAPH-4E88 */
#define SJISLIT_TABLE_争(f) f("\x91\x88", 0x9188u)  /* U+4E89 CJK UNIFIED IDEOGRAPH-4E89 */
#define SJISLIT_TABLE_亊(f) f("\x98\xad", 0x98adu)  /* U+4E8A CJK UNIFIED IDEOGRAPH-4E8A */
#define SJISLIT_TABLE_事(f) f("\x8e\x96", 0x8e96u)  /* U+4E8B CJK UNIFIED IDEOGRAPH-4E8B */
#define SJISLIT_TABLE_二(f) f("\x93\xf1", 0x93f1u)  /* U+4E8C CJK UNIFIED IDEOGRAPH-4E8C */
#define SJISLIT_TABLE_于(f) f("\x98\xb0", 0x98b0u)  /* U+4E8E CJK UNIFIED IDEOGRAPH-4E8E */
#define SJISLIT_TABLE_云(f) f("\x89\x5d", 0x895du)  /* U+4E91 CJK UNIFIED IDEOGRAPH-4E91 */
#define SJISLIT_TABLE_互(f) f("\x8c\xdd", 0x8cddu)  /* U+4E92 CJK UNIFIED IDEOGRAPH-4E92 */
#define SJISLIT_TABLE_五(f) f("\x8c\xdc", 0x8cdcu)  /* U+4E94 CJK UNIFIED IDEOGRAPH-4E94 */
#define SJISLIT_TABLE_井(f) f("\x88\xe4", 0x88e4u)  /* U+4E95 CJK UNIFIED IDEOGRAPH-4E95 */
#define SJISLIT_TABLE_亘(f) f("\x98\x6a", 0x986au)  /* U+4E98 CJK UNIFIED IDEOGRAPH-4E98 */
#define SJISLIT_TABLE_亙(f) f("\x98\x69", 0x9869u)  /* U+4E99 CJK UNIFIED IDEOGRAPH-4E99 */
#define SJISLIT_TABLE_些(f) f("\x8d\xb1", 0x8db1u)  /* U+4E9B CJK UNIFIED IDEOGRAPH-4E9B */
#define SJISLIT_TABLE_亜(f) f("\x88\x9f", 0x889fu)  /* U+4E9C CJK UNIFIED IDEOGRAPH-4E9C */
#define SJISLIT_TABLE_亞(f) f("\x98\xb1", 0x98b1u)  /* U+4E9E CJK UNIFIED IDEOGRAPH-4E9E */
#define SJISLIT_TABLE_亟(f) f("\x98\xb2", 0x98b2u)  /* U+4E9F CJK UNIFIED IDEOGRAPH-4E9F */
#define SJISLIT_TABLE_亠(f) f("\x98\xb3", 0x98b3u)  /* U+4EA0 CJK UNIFIED IDEOGRAPH-4EA0 */
#define SJISLIT_TABLE_亡(f) f("\x96\x53", 0x9653u)  /* U+4EA1 CJK UNIFIED IDEOGRAPH-4EA1 */
#define SJISLIT_TABLE_亢(f) f("\x98\xb4", 0x98b4u)  /* U+4EA2 CJK UNIFIED IDEOGRAPH-4EA2 */
#define SJISLIT_TABLE_交(f) f("\x8c\xf0", 0x8cf0u)  /* U+4EA4 CJK UNIFIED IDEOGRAPH-4EA4 */
#define SJISLIT_TABLE_亥(f) f("\x88\xe5", 0x88e5u)  /* U+4EA5 CJK UNIFIED IDEOGRAPH-4EA5 */
#define SJISLIT_TABLE_亦(f) f("\x96\x92", 0x9692u)  /* U+4EA6 CJK UNIFIED IDEOGRAPH-4EA6 */
#define SJISLIT_TABLE_亨(f) f("\x8b\x9c", 0x8b9cu)  /* U+4EA8 CJK UNIFIED IDEOGRAPH-4EA8 */
#define SJISLIT_TABLE_享(f) f("\x8b\x9d", 0x8b9du)  /* U+4EAB CJK UNIFIED IDEOGRAPH-4EAB */
#define SJISLIT_TABLE_京(f) f("\x8b\x9e", 0x8b9eu)  /* U+4EAC CJK UNIFIED IDEOGRAPH-4EAC */
#define SJISLIT_TABLE_亭(f) f("\x92\xe0", 0x92e0u)  /* U+4EAD CJK UNIFIED IDEOGRAPH-4EAD */
#define SJISLIT_TABLE_亮(f) f("\x97\xba", 0x97bau)  /* U+4EAE CJK UNIFIED IDEOGRAPH-4EAE */
#define SJISLIT_TABLE_亰(f) f("\x98\xb5", 0x98b5u)  /* U+4EB0 CJK UNIFIED IDEOGRAPH-4EB0 */
#define SJISLIT_TABLE_亳(f) f("\x98\xb6", 0x98b6u)  /* U+4EB3 CJK UNIFIED IDEOGRAPH-4EB3 */
#define SJISLIT_TABLE_亶(f) f("\x98\xb7", 0x98b7u)  /* U+4EB6 CJK UNIFIED IDEOGRAPH-4EB6 */
#define SJISLIT_TABLE_人(f) f("\x90\x6c", 0x906cu)  /* U+4EBA CJK UNIFIED IDEOGRAPH-4EBA */
#define SJISLIT_TABLE_什(f) f("\x8f\x59", 0x8f59u)  /* U+4EC0 CJK UNIFIED IDEOGRAPH-4EC0 */
#define SJISLIT_TABLE_仁(f) f("\x90\x6d", 0x906du)  /* U+4EC1 CJK UNIFIED IDEOGRAPH-4EC1 */
#define SJISLIT_TABLE_仂(f) f("\x98\xbc", 0x98bcu)  /* U+4EC2 CJK UNIFIED IDEOGRAPH-4EC2 */
#define SJISLIT_TABLE_仄(f) f("\x98\xba", 0x98bau)  /* U+4EC4 CJK UNIFIED IDEOGRAPH-4EC4 */
#define SJISLIT_TABLE_仆(f) f("\x98\xbb", 0x98bbu)  /* U+4EC6 CJK UNIFIED IDEOGRAPH-4EC6 */
#define SJISLIT_TABLE_仇(f) f("\x8b\x77", 0x8b77u)  /* U+4EC7 CJK UNIFIED IDEOGRAPH-4EC7 */
#define SJISLIT_TABLE_今(f) f("\x8d\xa1", 0x8da1u)  /* U+4ECA CJK UNIFIED IDEOGRAPH-4ECA */
#define SJISLIT_TABLE_介(f) f("\x89\xee", 0x89eeu)  /* U+4ECB CJK UNIFIED IDEOGRAPH-4ECB */
#define SJISLIT_TABLE_仍(f) f("\x98\xb9", 0x98b9u)  /* U+4ECD CJK UNIFIED IDEOGRAPH-4ECD */
#define SJISLIT_TABLE_从(f) f("\x98\xb8", 0x98b8u)  /* U+4ECE CJK UNIFIED IDEOGRAPH-4ECE */
#define SJISLIT_TABLE_仏(f) f("\x95\xa7", 0x95a7u)  /* U+4ECF CJK UNIFIED IDEOGRAPH-4ECF */
#define SJISLIT_TABLE_仔(f) f("\x8e\x65", 0x8e65u)  /* U+4ED4 CJK UNIFIED IDEOGRAPH-4ED4 */
#define SJISLIT_TABLE_仕(f) f("\x8e\x64", 0x8e64u)  /* U+4ED5 CJK UNIFIED IDEOGRAPH-4ED5 */
#define SJISLIT_TABLE_他(f) f("\x91\xbc", 0x91bcu)  /* U+4ED6 CJK UNIFIED IDEOGRAPH-4ED6 */
#define SJISLIT_TABLE_仗(f) f("\x98\xbd", 0x98bdu)  /* U+4ED7 CJK UNIFIED IDEOGRAPH-4ED7 */
#define SJISLIT_TABLE_付(f) f("\x95\x74", 0x9574u)  /* U+4ED8 CJK UNIFIED IDEOGRAPH-4ED8 */
#define SJISLIT_TABLE_仙(f) f("\x90\xe5", 0x90e5u)  /* U+4ED9 CJK UNIFIED IDEOGRAPH-4ED9 */
#define SJISLIT_TABLE_仝(f) f("\x81\x57", 0x8157u)  /* U+4EDD CJK UNIFIED IDEOGRAPH-4EDD */
#define SJISLIT_TABLE_仞(f) f("\x98\xbe", 0x98beu)  /* U+4EDE CJK UNIFIED IDEOGRAPH-4EDE */
#define SJISLIT_TABLE_仟(f) f("\x98\xc0", 0x98c0u)  /* U+4EDF CJK UNIFIED IDEOGRAPH-4EDF */
#define SJISLIT_TABLE_仡(f) f("\xed\x4d", 0xed4du)  /* U+4EE1 CJK UNIFIED IDEOGRAPH-4EE1 */
#define SJISLIT_TABLE_代(f) f("\x91\xe3", 0x91e3u)  /* U+4EE3 CJK UNIFIED IDEOGRAPH-4EE3 */
#define SJISLIT_TABLE_令(f) f("\x97\xdf", 0x97dfu)  /* U+4EE4 CJK UNIFIED IDEOGRAPH-4EE4 */
#define SJISLIT_TABLE_以(f) f("\x88\xc8", 0x88c8u)  /* U+4EE5 CJK UNIFIED IDEOGRAPH-4EE5 */
#define SJISLIT_TABLE_仭(f) f("\x98\xbf", 0x98bfu)  /* U+4EED CJK UNIFIED IDEOGRAPH-4EED */
#define SJISLIT_TABLE_仮(f) f("\x89\xbc", 0x89bcu)  /* U+4EEE CJK UNIFIED IDEOGRAPH-4EEE */
#define SJISLIT_TABLE_仰(f) f("\x8b\xc2", 0x8bc2u)  /* U+4EF0 CJK UNIFIED IDEOGRAPH-4EF0 */
#define SJISLIT_TABLE_仲(f) f("\x92\x87", 0x9287u)  /* U+4EF2 CJK UNIFIED IDEOGRAPH-4EF2 */
#define SJISLIT_TABLE_件(f) f("\x8c\x8f", 0x8c8fu)  /* U+4EF6 CJK UNIFIED IDEOGRAPH-4EF6 */
#define SJISLIT_TABLE_价(f) f("\x98\xc1", 0x98c1u)  /* U+4EF7 CJK UNIFIED IDEOGRAPH-4EF7 */
#define SJISLIT_TABLE_任(f) f("\x94\x43", 0x9443u)  /* U+4EFB CJK UNIFIED IDEOGRAPH-4EFB */
#define SJISLIT_TABLE_仼(f) f("\xed\x4e", 0xed4eu)  /* U+4EFC CJK UNIFIED IDEOGRAPH-4EFC */
#define SJISLIT_TABLE_伀(f) f("\xed\x4f", 0xed4fu)  /* U+4F00 CJK UNIFIED IDEOGRAPH-4F00 */
#define SJISLIT_TABLE_企(f) f("\x8a\xe9", 0x8ae9u)  /* U+4F01 CJK UNIFIED IDEOGRAPH-4F01 */
#define SJISLIT_TABLE_伃(f) f("\xed\x50", 0xed50u)  /* U+4F03 CJK UNIFIED IDEOGRAPH-4F03 */
#define SJISLIT_TABLE_伉(f) f("\x98\xc2", 0x98c2u)  /* U+4F09 CJK UNIFIED IDEOGRAPH-4F09 */
#define SJISLIT_TABLE_伊(f) f("\x88\xc9", 0x88c9u)  /* U+4F0A CJK UNIFIED IDEOGRAPH-4F0A */
#define SJISLIT_TABLE_伍(f) f("\x8c\xde", 0x8cdeu)  /* U+4F0D CJK UNIFIED IDEOGRAPH-4F0D */
#define SJISLIT_TABLE_伎(f) f("\x8a\xea", 0x8aeau)  /* U+4F0E CJK UNIFIED IDEOGRAPH-4F0E */
#define SJISLIT_TABLE_伏(f) f("\x95\x9a", 0x959au)  /* U+4F0F CJK UNIFIED IDEOGRAPH-4F0F */
#define SJISLIT_TABLE_伐(f) f("\x94\xb0", 0x94b0u)  /* U+4F10 CJK UNIFIED IDEOGRAPH-4F10 */
#define SJISLIT_TABLE_休(f) f("\x8b\x78", 0x8b78u)  /* U+4F11 CJK UNIFIED IDEOGRAPH-4F11 */
#define SJISLIT_TABLE_会(f) f("\x89\xef", 0x89efu)  /* U+4F1A CJK UNIFIED IDEOGRAPH-4F1A */
#define SJISLIT_TABLE_伜(f) f("\x98\xe5", 0x98e5u)  /* U+4F1C CJK UNIFIED IDEOGRAPH-4F1C */
#define SJISLIT_TABLE_伝(f) f("\x93\x60", 0x9360u)  /* U+4F1D CJK UNIFIED IDEOGRAPH-4F1D */
#define SJISLIT_TABLE_伯(f) f("\x94\x8c", 0x948cu)  /* U+4F2F CJK UNIFIED IDEOGRAPH-4F2F */
#define SJISLIT_TABLE_估(f) f("\x98\xc4", 0x98c4u)  /* U+4F30 CJK UNIFIED IDEOGRAPH-4F30 */
#define SJISLIT_TABLE_伴(f) f("\x94\xba", 0x94bau)  /* U+4F34 CJK UNIFIED IDEOGRAPH-4F34 */
#define SJISLIT_TABLE_伶(f) f("\x97\xe0", 0x97e0u)  /* U+4F36 CJK UNIFIED IDEOGRAPH-4F36 */
#define SJISLIT_TABLE_伸(f) f("\x90\x4c", 0x904cu)  /* U+4F38 CJK UNIFIED IDEOGRAPH-4F38 */
#define SJISLIT_TABLE_伹(f) f("\xed\x51", 0xed51u)  /* U+4F39 CJK UNIFIED IDEOGRAPH-4F39 */
#define SJISLIT_TABLE_伺(f) f("\x8e\x66", 0x8e66u)  /* U+4F3A CJK UNIFIED IDEOGRAPH-4F3A */
#define SJISLIT_TABLE_似(f) f("\x8e\x97", 0x8e97u)  /* U+4F3C CJK UNIFIED IDEOGRAPH-4F3C */
#define SJISLIT_TABLE_伽(f) f("\x89\xbe", 0x89beu)  /* U+4F3D CJK UNIFIED IDEOGRAPH-4F3D */
#define SJISLIT_TABLE_佃(f) f("\x92\xcf", 0x92cfu)  /* U+4F43 CJK UNIFIED IDEOGRAPH-4F43 */
#define SJISLIT_TABLE_但(f) f("\x92\x41", 0x9241u)  /* U+4F46 CJK UNIFIED IDEOGRAPH-4F46 */
#define SJISLIT_TABLE_佇(f) f("\x98\xc8", 0x98c8u)  /* U+4F47 CJK UNIFIED IDEOGRAPH-4F47 */
#define SJISLIT_TABLE_位(f) f("\x88\xca", 0x88cau)  /* U+4F4D CJK UNIFIED IDEOGRAPH-4F4D */
#define SJISLIT_TABLE_低(f) f("\x92\xe1", 0x92e1u)  /* U+4F4E CJK UNIFIED IDEOGRAPH-4F4E */
#define SJISLIT_TABLE_住(f) f("\x8f\x5a", 0x8f5au)  /* U+4F4F CJK UNIFIED IDEOGRAPH-4F4F */
#define SJISLIT_TABLE_佐(f) f("\x8d\xb2", 0x8db2u)  /* U+4F50 CJK UNIFIED IDEOGRAPH-4F50 */
#define SJISLIT_TABLE_佑(f) f("\x97\x43", 0x9743u)  /* U+4F51 CJK UNIFIED IDEOGRAPH-4F51 */
#define SJISLIT_TABLE_体(f) f("\x91\xcc", 0x91ccu)  /* U+4F53 CJK UNIFIED IDEOGRAPH-4F53 */
#define SJISLIT_TABLE_何(f) f("\x89\xbd", 0x89bdu)  /* U+4F55 CJK UNIFIED IDEOGRAPH-4F55 */
#define SJISLIT_TABLE_佖(f) f("\xed\x52", 0xed52u)  /* U+4F56 CJK UNIFIED IDEOGRAPH-4F56 */
#define SJISLIT_TABLE_佗(f) f("\x98\xc7", 0x98c7u)  /* U+4F57 CJK UNIFIED IDEOGRAPH-4F57 */
#define SJISLIT_TABLE_余(f) f("\x97\x5d", 0x975du)  /* U+4F59 CJK UNIFIED IDEOGRAPH-4F59 */
#define SJISLIT_TABLE_佚(f) f("\x98\xc3", 0x98c3u)  /* U+4F5A CJK UNIFIED IDEOGRAPH-4F5A */
#define SJISLIT_TABLE_佛(f) f("\x98\xc5", 0x98c5u)  /* U+4F5B CJK UNIFIED IDEOGRAPH-4F5B */
#define SJISLIT_TABLE_作(f) f("\x8d\xec", 0x8decu)  /* U+4F5C CJK UNIFIED IDEOGRAPH-4F5C */
#define SJISLIT_TABLE_佝(f) f("\x98\xc6", 0x98c6u)  /* U+4F5D CJK UNIFIED IDEOGRAPH-4F5D */
#define SJISLIT_TABLE_佞(f) f("\x9b\x43", 0x9b43u)  /* U+4F5E CJK UNIFIED IDEOGRAPH-4F5E */
#define SJISLIT_TABLE_佩(f) f("\x98\xce", 0x98ceu)  /* U+4F69 CJK UNIFIED IDEOGRAPH-4F69 */
#define SJISLIT_TABLE_佯(f) f("\x98\xd1", 0x98d1u)  /* U+4F6F CJK UNIFIED IDEOGRAPH-4F6F */
#define SJISLIT_TABLE_佰(f) f("\x98\xcf", 0x98cfu)  /* U+4F70 CJK UNIFIED IDEOGRAPH-4F70 */
#define SJISLIT_TABLE_佳(f) f("\x89\xc0", 0x89c0u)  /* U+4F73 CJK UNIFIED IDEOGRAPH-4F73 */
#define SJISLIT_TABLE_併(f) f("\x95\xb9", 0x95b9u)  /* U+4F75 CJK UNIFIED IDEOGRAPH-4F75 */
#define SJISLIT_TABLE_佶(f) f("\x98\xc9", 0x98c9u)  /* U+4F76 CJK UNIFIED IDEOGRAPH-4F76 */
#define SJISLIT_TABLE_佻(f) f("\x98\xcd", 0x98cdu)  /* U+4F7B CJK UNIFIED IDEOGRAPH-4F7B */
#define SJISLIT_TABLE_佼(f) f("\x8c\xf1", 0x8cf1u)  /* U+4F7C CJK UNIFIED IDEOGRAPH-4F7C */
#define SJISLIT_TABLE_使(f) f("\x8e\x67", 0x8e67u)  /* U+4F7F CJK UNIFIED IDEOGRAPH-4F7F */
#define SJISLIT_TABLE_侃(f) f("\x8a\xa4", 0x8aa4u)  /* U+4F83 CJK UNIFIED IDEOGRAPH-4F83 */
#define SJISLIT_TABLE_來(f) f("\x98\xd2", 0x98d2u)  /* U+4F86 CJK UNIFIED IDEOGRAPH-4F86 */
#define SJISLIT_TABLE_侈(f) f("\x98\xca", 0x98cau)  /* U+4F88 CJK UNIFIED IDEOGRAPH-4F88 */
#define SJISLIT_TABLE_侊(f) f("\xed\x54", 0xed54u)  /* U+4F8A CJK UNIFIED IDEOGRAPH-4F8A */
#define SJISLIT_TABLE_例(f) f("\x97\xe1", 0x97e1u)  /* U+4F8B CJK UNIFIED IDEOGRAPH-4F8B */
#define SJISLIT_TABLE_侍(f) f("\x8e\x98", 0x8e98u)  /* U+4F8D CJK UNIFIED IDEOGRAPH-4F8D */
#define SJISLIT_TABLE_侏(f) f("\x98\xcb", 0x98cbu)  /* U+4F8F CJK UNIFIED IDEOGRAPH-4F8F */
#define SJISLIT_TABLE_侑(f) f("\x98\xd0", 0x98d0u)  /* U+4F91 CJK UNIFIED IDEOGRAPH-4F91 */
#define SJISLIT_TABLE_侒(f) f("\xed\x53", 0xed53u)  /* U+4F92 CJK UNIFIED IDEOGRAPH-4F92 */
#define SJISLIT_TABLE_侔(f) f("\xed\x56", 0xed56u)  /* U+4F94 CJK UNIFIED IDEOGRAPH-4F94 */
#define SJISLIT_TABLE_侖(f) f("\x98\xd3", 0x98d3u)  /* U+4F96 CJK UNIFIED IDEOGRAPH-4F96 */
#define SJISLIT_TABLE_侘(f) f("\x98\xcc", 0x98ccu)  /* U+4F98 CJK UNIFIED IDEOGRAPH-4F98 */
#define SJISLIT_TABLE_侚(f) f("\xed\x55", 0xed55u)  /* U+4F9A CJK UNIFIED IDEOGRAPH-4F9A */
#define SJISLIT_TABLE_供(f) f("\x8b\x9f", 0x8b9fu)  /* U+4F9B CJK UNIFIED IDEOGRAPH-4F9B */
#define SJISLIT_TABLE_依(f) f("\x88\xcb", 0x88cbu)  /* U+4F9D CJK UNIFIED IDEOGRAPH-4F9D */
#define SJISLIT_TABLE_侠(f) f("\x8b\xa0", 0x8ba0u)  /* U+4FA0 CJK UNIFIED IDEOGRAPH-4FA0 */
#define SJISLIT_TABLE_価(f) f("\x89\xbf", 0x89bfu)  /* U+4FA1 CJK UNIFIED IDEOGRAPH-4FA1 */
#define SJISLIT_TABLE_侫(f) f("\x9b\x44", 0x9b44u)  /* U+4FAB CJK UNIFIED IDEOGRAPH-4FAB */
#define SJISLIT_TABLE_侭(f) f("\x96\x99", 0x9699u)  /* U+4FAD CJK UNIFIED IDEOGRAPH-4FAD */
#define SJISLIT_TABLE_侮(f) f("\x95\x8e", 0x958eu)  /* U+4FAE CJK UNIFIED IDEOGRAPH-4FAE */
#define SJISLIT_TABLE_侯(f) f("\x8c\xf2", 0x8cf2u)  /* U+4FAF CJK UNIFIED IDEOGRAPH-4FAF */
#define SJISLIT_TABLE_侵(f) f("\x90\x4e", 0x904eu)  /* U+4FB5 CJK UNIFIED IDEOGRAPH-4FB5 */
#define SJISLIT_TABLE_侶(f) f("\x97\xb5", 0x97b5u)  /* U+4FB6 CJK UNIFIED IDEOGRAPH-4FB6 */
#define SJISLIT_TABLE_便(f) f("\x95\xd6", 0x95d6u)  /* U+4FBF CJK UNIFIED IDEOGRAPH-4FBF */
#define SJISLIT_TABLE_係(f) f("\x8c\x57", 0x8c57u)  /* U+4FC2 CJK UNIFIED IDEOGRAPH-4FC2 */
#define SJISLIT_TABLE_促(f) f("\x91\xa3", 0x91a3u)  /* U+4FC3 CJK UNIFIED IDEOGRAPH-4FC3 */
#define SJISLIT_TABLE_俄(f) f("\x89\xe2", 0x89e2u)  /* U+4FC4 CJK UNIFIED IDEOGRAPH-4FC4 */
#define SJISLIT_TABLE_俉(f) f("\xed\x45", 0xed45u)  /* U+4FC9 CJK UNIFIED IDEOGRAPH-4FC9 */
#define SJISLIT_TABLE_俊(f) f("\x8f\x72", 0x8f72u)  /* U+4FCA CJK UNIFIED IDEOGRAPH-4FCA */
#define SJISLIT_TABLE_俍(f) f("\xed\x57", 0xed57u)  /* U+4FCD CJK UNIFIED IDEOGRAPH-4FCD */
#define SJISLIT_TABLE_俎(f) f("\x98\xd7", 0x98d7u)  /* U+4FCE CJK UNIFIED IDEOGRAPH-4FCE */
#define SJISLIT_TABLE_俐(f) f("\x98\xdc", 0x98dcu)  /* U+4FD0 CJK UNIFIED IDEOGRAPH-4FD0 */
#define SJISLIT_TABLE_俑(f) f("\x98\xda", 0x98dau)  /* U+4FD1 CJK UNIFIED IDEOGRAPH-4FD1 */
#define SJISLIT_TABLE_俔(f) f("\x98\xd5", 0x98d5u)  /* U+4FD4 CJK UNIFIED IDEOGRAPH-4FD4 */
#define SJISLIT_TABLE_俗(f) f("\x91\xad", 0x91adu)  /* U+4FD7 CJK UNIFIED IDEOGRAPH-4FD7 */
#define SJISLIT_TABLE_俘(f) f("\x98\xd8", 0x98d8u)  /* U+4FD8 CJK UNIFIED IDEOGRAPH-4FD8 */
#define SJISLIT_TABLE_俚(f) f("\x98\xdb", 0x98dbu)  /* U+4FDA CJK UNIFIED IDEOGRAPH-4FDA */
#define SJISLIT_TABLE_俛(f) f("\x98\xd9", 0x98d9u)  /* U+4FDB CJK UNIFIED IDEOGRAPH-4FDB */
#define SJISLIT_TABLE_保(f) f("\x95\xdb", 0x95dbu)  /* U+4FDD CJK UNIFIED IDEOGRAPH-4FDD */
#define SJISLIT_TABLE_俟(f) f("\x98\xd6", 0x98d6u)  /* U+4FDF CJK UNIFIED IDEOGRAPH-4FDF */
#define SJISLIT_TABLE_信(f) f("\x90\x4d", 0x904du)  /* U+4FE1 CJK UNIFIED IDEOGRAPH-4FE1 */
#define SJISLIT_TABLE_俣(f) f("\x96\x93", 0x9693u)  /* U+4FE3 CJK UNIFIED IDEOGRAPH-4FE3 */
#define SJISLIT_TABLE_俤(f) f("\x98\xdd", 0x98ddu)  /* U+4FE4 CJK UNIFIED IDEOGRAPH-4FE4 */
#define SJISLIT_TABLE_俥(f) f("\x98\xde", 0x98deu)  /* U+4FE5 CJK UNIFIED IDEOGRAPH-4FE5 */
#define SJISLIT_TABLE_修(f) f("\x8f\x43", 0x8f43u)  /* U+4FEE CJK UNIFIED IDEOGRAPH-4FEE */
#define SJISLIT_TABLE_俯(f) f("\x98\xeb", 0x98ebu)  /* U+4FEF CJK UNIFIED IDEOGRAPH-4FEF */
#define SJISLIT_TABLE_俳(f) f("\x94\x6f", 0x946fu)  /* U+4FF3 CJK UNIFIED IDEOGRAPH-4FF3 */
#define SJISLIT_TABLE_俵(f) f("\x95\x55", 0x9555u)  /* U+4FF5 CJK UNIFIED IDEOGRAPH-4FF5 */
#define SJISLIT_TABLE_俶(f) f("\x98\xe6", 0x98e6u)  /* U+4FF6 CJK UNIFIED IDEOGRAPH-4FF6 */
#define SJISLIT_TABLE_俸(f) f("\x95\xee", 0x95eeu)  /* U+4FF8 CJK UNIFIED IDEOGRAPH-4FF8 */
#define SJISLIT_TABLE_俺(f) f("\x89\xb4", 0x89b4u)  /* U+4FFA CJK UNIFIED IDEOGRAPH-4FFA */
#define SJISLIT_TABLE_俾(f) f("\x98\xea", 0x98eau)  /* U+4FFE CJK UNIFIED IDEOGRAPH-4FFE */
#define SJISLIT_TABLE_俿(f) f("\xed\x5a", 0xed5au)  /* U+4FFF CJK UNIFIED IDEOGRAPH-4FFF */
#define SJISLIT_TABLE_倅(f) f("\x98\xe4", 0x98e4u)  /* U+5005 CJK UNIFIED IDEOGRAPH-5005 */
#define SJISLIT_TABLE_倆(f) f("\x98\xed", 0x98edu)  /* U+5006 CJK UNIFIED IDEOGRAPH-5006 */
#define SJISLIT_TABLE_倉(f) f("\x91\x71", 0x9171u)  /* U+5009 CJK UNIFIED IDEOGRAPH-5009 */
#define SJISLIT_TABLE_個(f) f("\x8c\xc2", 0x8cc2u)  /* U+500B CJK UNIFIED IDEOGRAPH-500B */
#define SJISLIT_TABLE_倍(f) f("\x94\x7b", 0x947bu)  /* U+500D CJK UNIFIED IDEOGRAPH-500D */
#define SJISLIT_TABLE_倏(f) f("\xe0\xc5", 0xe0c5u)  /* U+500F CJK UNIFIED IDEOGRAPH-500F */
#define SJISLIT_TABLE_們(f) f("\x98\xec", 0x98ecu)  /* U+5011 CJK UNIFIED IDEOGRAPH-5011 */
#define SJISLIT_TABLE_倒(f) f("\x93\x7c", 0x937cu)  /* U+5012 CJK UNIFIED IDEOGRAPH-5012 */
#define SJISLIT_TABLE_倔(f) f("\x98\xe1", 0x98e1u)  /* U+5014 CJK UNIFIED IDEOGRAPH-5014 */
#define SJISLIT_TABLE_倖(f) f("\x8c\xf4", 0x8cf4u)  /* U+5016 CJK UNIFIED IDEOGRAPH-5016 */
#define SJISLIT_TABLE_候(f) f("\x8c\xf3", 0x8cf3u)  /* U+5019 CJK UNIFIED IDEOGRAPH-5019 */
#define SJISLIT_TABLE_倚(f) f("\x98\xdf", 0x98dfu)  /* U+501A CJK UNIFIED IDEOGRAPH-501A */
#define SJISLIT_TABLE_倞(f) f("\xed\x5b", 0xed5bu)  /* U+501E CJK UNIFIED IDEOGRAPH-501E */
#define SJISLIT_TABLE_借(f) f("\x8e\xd8", 0x8ed8u)  /* U+501F CJK UNIFIED IDEOGRAPH-501F */
#define SJISLIT_TABLE_倡(f) f("\x98\xe7", 0x98e7u)  /* U+5021 CJK UNIFIED IDEOGRAPH-5021 */
#define SJISLIT_TABLE_倢(f) f("\xed\x59", 0xed59u)  /* U+5022 CJK UNIFIED IDEOGRAPH-5022 */
#define SJISLIT_TABLE_倣(f) f("\x95\xed", 0x95edu)  /* U+5023 CJK UNIFIED IDEOGRAPH-5023 */
#define SJISLIT_TABLE_値(f) f("\x92\x6c", 0x926cu)  /* U+5024 CJK UNIFIED IDEOGRAPH-5024 */
#define SJISLIT_TABLE_倥(f) f("\x98\xe3", 0x98e3u)  /* U+5025 CJK UNIFIED IDEOGRAPH-5025 */
#define SJISLIT_TABLE_倦(f) f("\x8c\x91", 0x8c91u)  /* U+5026 CJK UNIFIED IDEOGRAPH-5026 */
#define SJISLIT_TABLE_倨(f) f("\x98\xe0", 0x98e0u)  /* U+5028 CJK UNIFIED IDEOGRAPH-5028 */
#define SJISLIT_TABLE_倩(f) f("\x98\xe8", 0x98e8u)  /* U+5029 CJK UNIFIED IDEOGRAPH-5029 */
#define SJISLIT_TABLE_倪(f) f("\x98\xe2", 0x98e2u)  /* U+502A CJK UNIFIED IDEOGRAPH-502A */
#define SJISLIT_TABLE_倫(f) f("\x97\xcf", 0x97cfu)  /* U+502B CJK UNIFIED IDEOGRAPH-502B */
#define SJISLIT_TABLE_倬(f) f("\x98\xe9", 0x98e9u)  /* U+502C CJK UNIFIED IDEOGRAPH-502C */
#define SJISLIT_TABLE_倭(f) f("\x98\x60", 0x9860u)  /* U+502D CJK UNIFIED IDEOGRAPH-502D */
#define SJISLIT_TABLE_倶(f) f("\x8b\xe4", 0x8be4u)  /* U+5036 CJK UNIFIED IDEOGRAPH-5036 */
#define SJISLIT_TABLE_倹(f) f("\x8c\x90", 0x8c90u)  /* U+5039 CJK UNIFIED IDEOGRAPH-5039 */
#define SJISLIT_TABLE_偀(f) f("\xed\x58", 0xed58u)  /* U+5040 CJK UNIFIED IDEOGRAPH-5040 */
#define SJISLIT_TABLE_偂(f) f("\xed\x5e", 0xed5eu)  /* U+5042 CJK UNIFIED IDEOGRAPH-5042 */
#define SJISLIT_TABLE_偃(f) f("\x98\xee", 0x98eeu)  /* U+5043 CJK UNIFIED IDEOGRAPH-5043 */
#define SJISLIT_TABLE_偆(f) f("\xed\x5c", 0xed5cu)  /* U+5046 CJK UNIFIED IDEOGRAPH-5046 */
#define SJISLIT_TABLE_假(f) f("\x98\xef", 0x98efu)  /* U+5047 CJK UNIFIED IDEOGRAPH-5047 */
#define SJISLIT_TABLE_偈(f) f("\x98\xf3", 0x98f3u)  /* U+5048 CJK UNIFIED IDEOGRAPH-5048 */
#define SJISLIT_TABLE_偉(f) f("\x88\xcc", 0x88ccu)  /* U+5049 CJK UNIFIED IDEOGRAPH-5049 */
#define SJISLIT_TABLE_偏(f) f("\x95\xce", 0x95ceu)  /* U+504F CJK UNIFIED IDEOGRAPH-504F */
#define SJISLIT_TABLE_偐(f) f("\x98\xf2", 0x98f2u)  /* U+5050 CJK UNIFIED IDEOGRAPH-5050 */
#define SJISLIT_TABLE_偕(f) f("\x98\xf1", 0x98f1u)  /* U+5055 CJK UNIFIED IDEOGRAPH-5055 */
#define SJISLIT_TABLE_偖(f) f("\x98\xf5", 0x98f5u)  /* U+5056 CJK UNIFIED IDEOGRAPH-5056 */
#define SJISLIT_TABLE_做(f) f("\x98\xf4", 0x98f4u)  /* U+505A CJK UNIFIED IDEOGRAPH-505A */
#define SJISLIT_TABLE_停(f) f("\x92\xe2", 0x92e2u)  /* U+505C CJK UNIFIED IDEOGRAPH-505C */
#define SJISLIT_TABLE_健(f) f("\x8c\x92", 0x8c92u)  /* U+5065 CJK UNIFIED IDEOGRAPH-5065 */
#define SJISLIT_TABLE_偬(f) f("\x98\xf6", 0x98f6u)  /* U+506C CJK UNIFIED IDEOGRAPH-506C */
#define SJISLIT_TABLE_偰(f) f("\xed\x5d", 0xed5du)  /* U+5070 CJK UNIFIED IDEOGRAPH-5070 */
#define SJISLIT_TABLE_偲(f) f("\x8e\xc3", 0x8ec3u)  /* U+5072 CJK UNIFIED IDEOGRAPH-5072 */
#define SJISLIT_TABLE_側(f) f("\x91\xa4", 0x91a4u)  /* U+5074 CJK UNIFIED IDEOGRAPH-5074 */
#define SJISLIT_TABLE_偵(f) f("\x92\xe3", 0x92e3u)  /* U+5075 CJK UNIFIED IDEOGRAPH-5075 */
#define SJISLIT_TABLE_偶(f) f("\x8b\xf4", 0x8bf4u)  /* U+5076 CJK UNIFIED IDEOGRAPH-5076 */
#define SJISLIT_TABLE_偸(f) f("\x98\xf7", 0x98f7u)  /* U+5078 CJK UNIFIED IDEOGRAPH-5078 */
#define SJISLIT_TABLE_偽(f) f("\x8b\x55", 0x8b55u)  /* U+507D CJK UNIFIED IDEOGRAPH-507D */
#define SJISLIT_TABLE_傀(f) f("\x98\xf8", 0x98f8u)  /* U+5080 CJK UNIFIED IDEOGRAPH-5080 */
#define SJISLIT_TABLE_傅(f) f("\x98\xfa", 0x98fau)  /* U+5085 CJK UNIFIED IDEOGRAPH-5085 */
#define SJISLIT_TABLE_傍(f) f("\x96\x54", 0x9654u)  /* U+508D CJK UNIFIED IDEOGRAPH-508D */
#define SJISLIT_TABLE_傑(f) f("\x8c\x86", 0x8c86u)  /* U+5091 CJK UNIFIED IDEOGRAPH-5091 */
#define SJISLIT_TABLE_傔(f) f("\xed\x5f", 0xed5fu)  /* U+5094 CJK UNIFIED IDEOGRAPH-5094 */
#define SJISLIT_TABLE_傘(f) f("\x8e\x50", 0x8e50u)  /* U+5098 CJK UNIFIED IDEOGRAPH-5098 */
#define SJISLIT_TABLE_備(f) f("\x94\xf5", 0x94f5u)  /* U+5099 CJK UNIFIED IDEOGRAPH-5099 */
#define SJISLIT_TABLE_傚(f) f("\x98\xf9", 0x98f9u)  /* U+509A CJK UNIFIED IDEOGRAPH-509A */
#define SJISLIT_TABLE_催(f) f("\x8d\xc3", 0x8dc3u)  /* U+50AC CJK UNIFIED IDEOGRAPH-50AC */
#define SJISLIT_TABLE_傭(f) f("\x97\x62", 0x9762u)  /* U+50AD CJK UNIFIED IDEOGRAPH-50AD */
#define SJISLIT_TABLE_傲(f) f("\x98\xfc", 0x98fcu)  /* U+50B2 CJK UNIFIED IDEOGRAPH-50B2 */
#define SJISLIT_TABLE_傳(f) f("\x99\x42", 0x9942u)  /* U+50B3 CJK UNIFIED IDEOGRAPH-50B3 */
#define SJISLIT_TABLE_傴(f) f("\x98\xfb", 0x98fbu)  /* U+50B4 CJK UNIFIED IDEOGRAPH-50B4 */
#define SJISLIT_TABLE_債(f) f("\x8d\xc2", 0x8dc2u)  /* U+50B5 CJK UNIFIED IDEOGRAPH-50B5 */
#define SJISLIT_TABLE_傷(f) f("\x8f\x9d", 0x8f9du)  /* U+50B7 CJK UNIFIED IDEOGRAPH-50B7 */
#define SJISLIT_TABLE_傾(f) f("\x8c\x58", 0x8c58u)  /* U+50BE CJK UNIFIED IDEOGRAPH-50BE */
#define SJISLIT_TABLE_僂(f) f("\x99\x43", 0x9943u)  /* U+50C2 CJK UNIFIED IDEOGRAPH-50C2 */
#define SJISLIT_TABLE_僅(f) f("\x8b\xcd", 0x8bcdu)  /* U+50C5 CJK UNIFIED IDEOGRAPH-50C5 */
#define SJISLIT_TABLE_僉(f) f("\x99\x40", 0x9940u)  /* U+50C9 CJK UNIFIED IDEOGRAPH-50C9 */
#define SJISLIT_TABLE_僊(f) f("\x99\x41", 0x9941u)  /* U+50CA CJK UNIFIED IDEOGRAPH-50CA */
#define SJISLIT_TABLE_働(f) f("\x93\xad", 0x93adu)  /* U+50CD CJK UNIFIED IDEOGRAPH-50CD */
#define SJISLIT_TABLE_像(f) f("\x91\x9c", 0x919cu)  /* U+50CF CJK UNIFIED IDEOGRAPH-50CF */
#define SJISLIT_TABLE_僑(f) f("\x8b\xa1", 0x8ba1u)  /* U+50D1 CJK UNIFIED IDEOGRAPH-50D1 */
#define SJISLIT_TABLE_僕(f) f("\x96\x6c", 0x966cu)  /* U+50D5 CJK UNIFIED IDEOGRAPH-50D5 */
#define SJISLIT_TABLE_僖(f) f("\x99\x44", 0x9944u)  /* U+50D6 CJK UNIFIED IDEOGRAPH-50D6 */
#define SJISLIT_TABLE_僘(f) f("\xed\x61", 0xed61u)  /* U+50D8 CJK UNIFIED IDEOGRAPH-50D8 */
#define SJISLIT_TABLE_僚(f) f("\x97\xbb", 0x97bbu)  /* U+50DA CJK UNIFIED IDEOGRAPH-50DA */
#define SJISLIT_TABLE_僞(f) f("\x99\x45", 0x9945u)  /* U+50DE CJK UNIFIED IDEOGRAPH-50DE */
#define SJISLIT_TABLE_僣(f) f("\x99\x48", 0x9948u)  /* U+50E3 CJK UNIFIED IDEOGRAPH-50E3 */
#define SJISLIT_TABLE_僥(f) f("\x99\x46", 0x9946u)  /* U+50E5 CJK UNIFIED IDEOGRAPH-50E5 */
#define SJISLIT_TABLE_僧(f) f("\x91\x6d", 0x916du)  /* U+50E7 CJK UNIFIED IDEOGRAPH-50E7 */
#define SJISLIT_TABLE_僭(f) f("\x99\x47", 0x9947u)  /* U+50ED CJK UNIFIED IDEOGRAPH-50ED */
#define SJISLIT_TABLE_僮(f) f("\x99\x49", 0x9949u)  /* U+50EE CJK UNIFIED IDEOGRAPH-50EE */
#define SJISLIT_TABLE_僴(f) f("\xed\x60", 0xed60u)  /* U+50F4 CJK UNIFIED IDEOGRAPH-50F4 */
#define SJISLIT_TABLE_僵(f) f("\x99\x4b", 0x994bu)  /* U+50F5 CJK UNIFIED IDEOGRAPH-50F5 */
#define SJISLIT_TABLE_價(f) f("\x99\x4a", 0x994au)  /* U+50F9 CJK UNIFIED IDEOGRAPH-50F9 */
#define SJISLIT_TABLE_僻(f) f("\x95\xc6", 0x95c6u)  /* U+50FB CJK UNIFIED IDEOGRAPH-50FB */
#define SJISLIT_TABLE_儀(f) f("\x8b\x56", 0x8b56u)  /* U+5100 CJK UNIFIED IDEOGRAPH-5100 */
#define SJISLIT_TABLE_儁(f) f("\x99\x4d", 0x994du)  /* U+5101 CJK UNIFIED IDEOGRAPH-5101 */
#define SJISLIT_TABLE_儂(f) f("\x99\x4e", 0x994eu)  /* U+5102 CJK UNIFIED IDEOGRAPH-5102 */
#define SJISLIT_TABLE_億(f) f("\x89\xad", 0x89adu)  /* U+5104 CJK UNIFIED IDEOGRAPH-5104 */
#define SJISLIT_TABLE_儉(f) f("\x99\x4c", 0x994cu)  /* U+5109 CJK UNIFIED IDEOGRAPH-5109 */
#define SJISLIT_TABLE_儒(f) f("\x8e\xf2", 0x8ef2u)  /* U+5112 CJK UNIFIED IDEOGRAPH-5112 */
#define SJISLIT_TABLE_儔(f) f("\x99\x51", 0x9951u)  /* U+5114 CJK UNIFIED IDEOGRAPH-5114 */
#define SJISLIT_TABLE_儕(f) f("\x99\x50", 0x9950u)  /* U+5115 CJK UNIFIED IDEOGRAPH-5115 */
#define SJISLIT_TABLE_儖(f) f("\x99\x4f", 0x994fu)  /* U+5116 CJK UNIFIED IDEOGRAPH-5116 */
#define SJISLIT_TABLE_儘(f) f("\x98\xd4", 0x98d4u)  /* U+5118 CJK UNIFIED IDEOGRAPH-5118 */
#define SJISLIT_TABLE_儚(f) f("\x99\x52", 0x9952u)  /* U+511A CJK UNIFIED IDEOGRAPH-511A */
#define SJISLIT_TABLE_償(f) f("\x8f\x9e", 0x8f9eu)  /* U+511F CJK UNIFIED IDEOGRAPH-511F */
#define SJISLIT_TABLE_儡(f) f("\x99\x53", 0x9953u)  /* U+5121 CJK UNIFIED IDEOGRAPH-5121 */
#define SJISLIT_TABLE_優(f) f("\x97\x44", 0x9744u)  /* U+512A CJK UNIFIED IDEOGRAPH-512A */
#define SJISLIT_TABLE_儲(f) f("\x96\xd7", 0x96d7u)  /* U+5132 CJK UNIFIED IDEOGRAPH-5132 */
#define SJISLIT_TABLE_儷(f) f("\x99\x55", 0x9955u)  /* U+5137 CJK UNIFIED IDEOGRAPH-5137 */
#define SJISLIT_TABLE_儺(f) f("\x99\x54", 0x9954u)  /* U+513A CJK UNIFIED IDEOGRAPH-513A */
#define SJISLIT_TABLE_儻(f) f("\x99\x57", 0x9957u)  /* U+513B CJK UNIFIED IDEOGRAPH-513B */
#define SJISLIT_TABLE_儼(f) f("\x99\x56", 0x9956u)  /* U+513C CJK UNIFIED IDEOGRAPH-513C */
#define SJISLIT_TABLE_儿(f) f("\x99\x58", 0x9958u)  /* U+513F CJK UNIFIED IDEOGRAPH-513F */
#define SJISLIT_TABLE_兀(f) f("\x99\x59", 0x9959u)  /* U+5140 CJK UNIFIED IDEOGRAPH-5140 */
#define SJISLIT_TABLE_允(f) f("\x88\xf2", 0x88f2u)  /* U+5141 CJK UNIFIED IDEOGRAPH-5141 */
#define SJISLIT_TABLE_元(f) f("\x8c\xb3", 0x8cb3u)  /* U+5143 CJK UNIFIED IDEOGRAPH-5143 */
#define SJISLIT_TABLE_兄(f) f("\x8c\x5a", 0x8c5au)  /* U+5144 CJK UNIFIED IDEOGRAPH-5144 */
#define SJISLIT_TABLE_充(f) f("\x8f\x5b", 0x8f5bu)  /* U+5145 CJK UNIFIED IDEOGRAPH-5145 */
#define SJISLIT_TABLE_兆(f) f("\x92\x9b", 0x929bu)  /* U+5146 CJK UNIFIED IDEOGRAPH-5146 */
#define SJISLIT_TABLE_兇(f) f("\x8b\xa2", 0x8ba2u)  /* U+5147 CJK UNIFIED IDEOGRAPH-5147 */
#define SJISLIT_TABLE_先(f) f("\x90\xe6", 0x90e6u)  /* U+5148 CJK UNIFIED IDEOGRAPH-5148 */
#define SJISLIT_TABLE_光(f) f("\x8c\xf5", 0x8cf5u)  /* U+5149 CJK UNIFIED IDEOGRAPH-5149 */
#define SJISLIT_TABLE_兊(f) f("\xed\x62", 0xed62u)  /* U+514A CJK UNIFIED IDEOGRAPH-514A */
#define SJISLIT_TABLE_克(f) f("\x8d\x8e", 0x8d8eu)  /* U+514B CJK UNIFIED IDEOGRAPH-514B */
#define SJISLIT_TABLE_兌(f) f("\x99\x5b", 0x995bu)  /* U+514C CJK UNIFIED IDEOGRAPH-514C */
#define SJISLIT_TABLE_免(f) f("\x96\xc6", 0x96c6u)  /* U+514D CJK UNIFIED IDEOGRAPH-514D */
#define SJISLIT_TABLE_兎(f) f("\x93\x65", 0x9365u)  /* U+514E CJK UNIFIED IDEOGRAPH-514E */
#define SJISLIT_TABLE_児(f) f("\x8e\x99", 0x8e99u)  /* U+5150 CJK UNIFIED IDEOGRAPH-5150 */
#define SJISLIT_TABLE_兒(f) f("\x99\x5a", 0x995au)  /* U+5152 CJK UNIFIED IDEOGRAPH-5152 */
#define SJISLIT_TABLE_兔(f) f("\x99\x5c", 0x995cu)  /* U+5154 CJK UNIFIED IDEOGRAPH-5154 */
#define SJISLIT_TABLE_党(f) f("\x93\x7d", 0x937du)  /* U+515A CJK UNIFIED IDEOGRAPH-515A */
#define SJISLIT_TABLE_兜(f) f("\x8a\x95", 0x8a95u)  /* U+515C CJK UNIFIED IDEOGRAPH-515C */
#define SJISLIT_TABLE_兢(f) f("\x99\x5d", 0x995du)  /* U+5162 CJK UNIFIED IDEOGRAPH-5162 */
#define SJISLIT_TABLE_兤(f) f("\xed\x63", 0xed63u)  /* U+5164 CJK UNIFIED IDEOGRAPH-5164 */
#define SJISLIT_TABLE_入(f) f("\x93\xfc", 0x93fcu)  /* U+5165 CJK UNIFIED IDEOGRAPH-5165 */
#define SJISLIT_TABLE_全(f) f("\x91\x53", 0x9153u)  /* U+5168 CJK UNIFIED IDEOGRAPH-5168 */
#define SJISLIT_TABLE_兩(f) f("\x99\x5f", 0x995fu)  /* U+5169 CJK UNIFIED IDEOGRAPH-5169 */
#define SJISLIT_TABLE_兪(f) f("\x99\x60", 0x9960u)  /* U+516A CJK UNIFIED IDEOGRAPH-516A */
#define SJISLIT_TABLE_八(f) f("\x94\xaa", 0x94aau)  /* U+516B CJK UNIFIED IDEOGRAPH-516B */
#define SJISLIT_TABLE_公(f) f("\x8c\xf6", 0x8cf6u)  /* U+516C CJK UNIFIED IDEOGRAPH-516C */
#define SJISLIT_TABLE_六(f) f("\x98\x5a", 0x985au)  /* U+516D CJK UNIFIED IDEOGRAPH-516D */
#define SJISLIT_TABLE_兮(f) f("\x99\x61", 0x9961u)  /* U+516E CJK UNIFIED IDEOGRAPH-516E */
#define SJISLIT_TABLE_共(f) f("\x8b\xa4", 0x8ba4u)  /* U+5171 CJK UNIFIED IDEOGRAPH-5171 */
#define SJISLIT_TABLE_兵(f) f("\x95\xba", 0x95bau)  /* U+5175 CJK UNIFIED IDEOGRAPH-5175 */
#define SJISLIT_TABLE_其(f) f("\x91\xb4", 0x91b4u)  /* U+5176 CJK UNIFIED IDEOGRAPH-5176 */
#define SJISLIT_TABLE_具(f) f("\x8b\xef", 0x8befu)  /* U+5177 CJK UNIFIED IDEOGRAPH-5177 */
#define SJISLIT_TABLE_典(f) f("\x93\x54", 0x9354u)  /* U+5178 CJK UNIFIED IDEOGRAPH-5178 */
#define SJISLIT_TABLE_兼(f) f("\x8c\x93", 0x8c93u)  /* U+517C CJK UNIFIED IDEOGRAPH-517C */
#define SJISLIT_TABLE_冀(f) f("\x99\x62", 0x9962u)  /* U+5180 CJK UNIFIED IDEOGRAPH-5180 */
#define SJISLIT_TABLE_冂(f) f("\x99\x63", 0x9963u)  /* U+5182 CJK UNIFIED IDEOGRAPH-5182 */
#define SJISLIT_TABLE_内(f) f("\x93\xe0", 0x93e0u)  /* U+5185 CJK UNIFIED IDEOGRAPH-5185 */
#define SJISLIT_TABLE_円(f) f("\x89\x7e", 0x897eu)  /* U+5186 CJK UNIFIED IDEOGRAPH-5186 */
#define SJISLIT_TABLE_冉(f) f("\x99\x66", 0x9966u)  /* U+5189 CJK UNIFIED IDEOGRAPH-5189 */
#define SJISLIT_TABLE_冊(f) f("\x8d\xfb", 0x8dfbu)  /* U+518A CJK UNIFIED IDEOGRAPH-518A */
#define SJISLIT_TABLE_册(f) f("\x99\x65", 0x9965u)  /* U+518C CJK UNIFIED IDEOGRAPH-518C */
#define SJISLIT_TABLE_再(f) f("\x8d\xc4", 0x8dc4u)  /* U+518D CJK UNIFIED IDEOGRAPH-518D */
#define SJISLIT_TABLE_冏(f) f("\x99\x67", 0x9967u)  /* U+518F CJK UNIFIED IDEOGRAPH-518F */
#define SJISLIT_TABLE_冐(f) f("\xe3\xec", 0xe3ecu)  /* U+5190 CJK UNIFIED IDEOGRAPH-5190 */
#define SJISLIT_TABLE_冑(f) f("\x99\x68", 0x9968u)  /* U+5191 CJK UNIFIED IDEOGRAPH-5191 */
#define SJISLIT_TABLE_冒(f) f("\x96\x60", 0x9660u)  /* U+5192 CJK UNIFIED IDEOGRAPH-5192 */
#define SJISLIT_TABLE_冓(f) f("\x99\x69", 0x9969u)  /* U+5193 CJK UNIFIED IDEOGRAPH-5193 */
#define SJISLIT_TABLE_冕(f) f("\x99\x6a", 0x996au)  /* U+5195 CJK UNIFIED IDEOGRAPH-5195 */
#define SJISLIT_TABLE_冖(f) f("\x99\x6b", 0x996bu)  /* U+5196 CJK UNIFIED IDEOGRAPH-5196 */
#define SJISLIT_TABLE_冗(f) f("\x8f\xe7", 0x8fe7u)  /* U+5197 CJK UNIFIED IDEOGRAPH-5197 */
#define SJISLIT_TABLE_写(f) f("\x8e\xca", 0x8ecau)  /* U+5199 CJK UNIFIED IDEOGRAPH-5199 */
#define SJISLIT_TABLE_冝(f) f("\xed\x64", 0xed64u)  /* U+519D CJK UNIFIED IDEOGRAPH-519D */
#define SJISLIT_TABLE_冠(f) f("\x8a\xa5", 0x8aa5u)  /* U+51A0 CJK UNIFIED IDEOGRAPH-51A0 */
#define SJISLIT_TABLE_冢(f) f("\x99\x6e", 0x996eu)  /* U+51A2 CJK UNIFIED IDEOGRAPH-51A2 */
#define SJISLIT_TABLE_冤(f) f("\x99\x6c", 0x996cu)  /* U+51A4 CJK UNIFIED IDEOGRAPH-51A4 */
#define SJISLIT_TABLE_冥(f) f("\x96\xbb", 0x96bbu)  /* U+51A5 CJK UNIFIED IDEOGRAPH-51A5 */
#define SJISLIT_TABLE_冦(f) f("\x99\x6d", 0x996du)  /* U+51A6 CJK UNIFIED IDEOGRAPH-51A6 */
#define SJISLIT_TABLE_冨(f) f("\x95\x79", 0x9579u)  /* U+51A8 CJK UNIFIED IDEOGRAPH-51A8 */
#define SJISLIT_TABLE_冩(f) f("\x99\x6f", 0x996fu)  /* U+51A9 CJK UNIFIED IDEOGRAPH-51A9 */
#define SJISLIT_TABLE_冪(f) f("\x99\x70", 0x9970u)  /* U+51AA CJK UNIFIED IDEOGRAPH-51AA */
#define SJISLIT_TABLE_冫(f) f("\x99\x71", 0x9971u)  /* U+51AB CJK UNIFIED IDEOGRAPH-51AB */
#define SJISLIT_TABLE_冬(f) f("\x93\x7e", 0x937eu)  /* U+51AC CJK UNIFIED IDEOGRAPH-51AC */
#define SJISLIT_TABLE_冰(f) f("\x99\x75", 0x9975u)  /* U+51B0 CJK UNIFIED IDEOGRAPH-51B0 */
#define SJISLIT_TABLE_冱(f) f("\x99\x73", 0x9973u)  /* U+51B1 CJK UNIFIED IDEOGRAPH-51B1 */
#define SJISLIT_TABLE_冲(f) f("\x99\x74", 0x9974u)  /* U+51B2 CJK UNIFIED IDEOGRAPH-51B2 */
#define SJISLIT_TABLE_决(f) f("\x99\x72", 0x9972u)  /* U+51B3 CJK UNIFIED IDEOGRAPH-51B3 */
#define SJISLIT_TABLE_冴(f) f("\x8d\xe1", 0x8de1u)  /* U+51B4 CJK UNIFIED IDEOGRAPH-51B4 */
#define SJISLIT_TABLE_况(f) f("\x99\x76", 0x9976u)  /* U+51B5 CJK UNIFIED IDEOGRAPH-51B5 */
#define SJISLIT_TABLE_冶(f) f("\x96\xe8", 0x96e8u)  /* U+51B6 CJK UNIFIED IDEOGRAPH-51B6 */
#define SJISLIT_TABLE_冷(f) f("\x97\xe2", 0x97e2u)  /* U+51B7 CJK UNIFIED IDEOGRAPH-51B7 */
#define SJISLIT_TABLE_冽(f) f("\x99\x77", 0x9977u)  /* U+51BD CJK UNIFIED IDEOGRAPH-51BD */
#define SJISLIT_TABLE_冾(f) f("\xed\x65", 0xed65u)  /* U+51BE CJK UNIFIED IDEOGRAPH-51BE */
#define SJISLIT_TABLE_凄(f) f("\x90\xa6", 0x90a6u)  /* U+51C4 CJK UNIFIED IDEOGRAPH-51C4 */
#define SJISLIT_TABLE_凅(f) f("\x99\x78", 0x9978u)  /* U+51C5 CJK UNIFIED IDEOGRAPH-51C5 */
#define SJISLIT_TABLE_准(f) f("\x8f\x79", 0x8f79u)  /* U+51C6 CJK UNIFIED IDEOGRAPH-51C6 */
#define SJISLIT_TABLE_凉(f) f("\x99\x79", 0x9979u)  /* U+51C9 CJK UNIFIED IDEOGRAPH-51C9 */
#define SJISLIT_TABLE_凋(f) f("\x92\x9c", 0x929cu)  /* U+51CB CJK UNIFIED IDEOGRAPH-51CB */
#define SJISLIT_TABLE_凌(f) f("\x97\xbd", 0x97bdu)  /* U+51CC CJK UNIFIED IDEOGRAPH-51CC */
#define SJISLIT_TABLE_凍(f) f("\x93\x80", 0x9380u)  /* U+51CD CJK UNIFIED IDEOGRAPH-51CD */
#define SJISLIT_TABLE_凖(f) f("\x99\xc3", 0x99c3u)  /* U+51D6 CJK UNIFIED IDEOGRAPH-51D6 */
#define SJISLIT_TABLE_凛(f) f("\x99\x7a", 0x997au)  /* U+51DB CJK UNIFIED IDEOGRAPH-51DB */
#define SJISLIT_TABLE_凜(f) f("\xea\xa3", 0xeaa3u)  /* U+51DC CJK UNIFIED IDEOGRAPH-51DC */
#define SJISLIT_TABLE_凝(f) f("\x8b\xc3", 0x8bc3u)  /* U+51DD CJK UNIFIED IDEOGRAPH-51DD */
#define SJISLIT_TABLE_几(f) f("\x99\x7b", 0x997bu)  /* U+51E0 CJK UNIFIED IDEOGRAPH-51E0 */
#define SJISLIT_TABLE_凡(f) f("\x96\x7d", 0x967du)  /* U+51E1 CJK UNIFIED IDEOGRAPH-51E1 */
#define SJISLIT_TABLE_処(f) f("\x8f\x88", 0x8f88u)  /* U+51E6 CJK UNIFIED IDEOGRAPH-51E6 */
#define SJISLIT_TABLE_凧(f) f("\x91\xfa", 0x91fau)  /* U+51E7 CJK UNIFIED IDEOGRAPH-51E7 */
#define SJISLIT_TABLE_凩(f) f("\x99\x7d", 0x997du)  /* U+51E9 CJK UNIFIED IDEOGRAPH-51E9 */
#define SJISLIT_TABLE_凪(f) f("\x93\xe2", 0x93e2u)  /* U+51EA CJK UNIFIED IDEOGRAPH-51EA */
#define SJISLIT_TABLE_凬(f) f("\xed\x66", 0xed66u)  /* U+51EC CJK UNIFIED IDEOGRAPH-51EC */
#define SJISLIT_TABLE_凭(f) f("\x99\x7e", 0x997eu)  /* U+51ED CJK UNIFIED IDEOGRAPH-51ED */
#define SJISLIT_TABLE_凰(f) f("\x99\x80", 0x9980u)  /* U+51F0 CJK UNIFIED IDEOGRAPH-51F0 */
#define SJISLIT_TABLE_凱(f) f("\x8a\x4d", 0x8a4du)  /* U+51F1 CJK UNIFIED IDEOGRAPH-51F1 */
#define SJISLIT_TABLE_凵(f) f("\x99\x81", 0x9981u)  /* U+51F5 CJK UNIFIED IDEOGRAPH-51F5 */
#define SJISLIT_TABLE_凶(f) f("\x8b\xa5", 0x8ba5u)  /* U+51F6 CJK UNIFIED IDEOGRAPH-51F6 */
#define SJISLIT_TABLE_凸(f) f("\x93\xca", 0x93cau)  /* U+51F8 CJK UNIFIED IDEOGRAPH-51F8 */
#define SJISLIT_TABLE_凹(f) f("\x89\x9a", 0x899au)  /* U+51F9 CJK UNIFIED IDEOGRAPH-51F9 */
#define SJISLIT_TABLE_出(f) f("\x8f\x6f", 0x8f6fu)  /* U+51FA CJK UNIFIED IDEOGRAPH-51FA */
#define SJISLIT_TABLE_函(f) f("\x94\x9f", 0x949fu)  /* U+51FD CJK UNIFIED IDEOGRAPH-51FD */
#define SJISLIT_TABLE_凾(f) f("\x99\x82", 0x9982u)  /* U+51FE CJK UNIFIED IDEOGRAPH-51FE */
#define SJISLIT_TABLE_刀(f) f("\x93\x81", 0x9381u)  /* U+5200 CJK UNIFIED IDEOGRAPH-5200 */
#define SJISLIT_TABLE_刃(f) f("\x90\x6e", 0x906eu)  /* U+5203 CJK UNIFIED IDEOGRAPH-5203 */
#define SJISLIT_TABLE_刄(f) f("\x99\x83", 0x9983u)  /* U+5204 CJK UNIFIED IDEOGRAPH-5204 */
#define SJISLIT_TABLE_分(f) f("\x95\xaa", 0x95aau)  /* U+5206 CJK UNIFIED IDEOGRAPH-5206 */
#define SJISLIT_TABLE_切(f) f("\x90\xd8", 0x90d8u)  /* U+5207 CJK UNIFIED IDEOGRAPH-5207 */
#define SJISLIT_TABLE_刈(f) f("\x8a\xa0", 0x8aa0u)  /* U+5208 CJK UNIFIED IDEOGRAPH-5208 */
#define SJISLIT_TABLE_刊(f) f("\x8a\xa7", 0x8aa7u)  /* U+520A CJK UNIFIED IDEOGRAPH-520A */
#define SJISLIT_TABLE_刋(f) f("\x99\x84", 0x9984u)  /* U+520B CJK UNIFIED IDEOGRAPH-520B */
#define SJISLIT_TABLE_刎(f) f("\x99\x86", 0x9986u)  /* U+520E CJK UNIFIED IDEOGRAPH-520E */
#define SJISLIT_TABLE_刑(f) f("\x8c\x59", 0x8c59u)  /* U+5211 CJK UNIFIED IDEOGRAPH-5211 */
#define SJISLIT_TABLE_刔(f) f("\x99\x85", 0x9985u)  /* U+5214 CJK UNIFIED IDEOGRAPH-5214 */
#define SJISLIT_TABLE_刕(f) f("\xed\x67", 0xed67u)  /* U+5215 CJK UNIFIED IDEOGRAPH-5215 */
#define SJISLIT_TABLE_列(f) f("\x97\xf1", 0x97f1u)  /* U+5217 CJK UNIFIED IDEOGRAPH-5217 */
#define SJISLIT_TABLE_初(f) f("\x8f\x89", 0x8f89u)  /* U+521D CJK UNIFIED IDEOGRAPH-521D */
#define SJISLIT_TABLE_判(f) f("\x94\xbb", 0x94bbu)  /* U+5224 CJK UNIFIED IDEOGRAPH-5224 */
#define SJISLIT_TABLE_別(f) f("\x95\xca", 0x95cau)  /* U+5225 CJK UNIFIED IDEOGRAPH-5225 */
#define SJISLIT_TABLE_刧(f) f("\x99\x87", 0x9987u)  /* U+5227 CJK UNIFIED IDEOGRAPH-5227 */
#define SJISLIT_TABLE_利(f) f("\x97\x98", 0x9798u)  /* U+5229 CJK UNIFIED IDEOGRAPH-5229 */
#define SJISLIT_TABLE_刪(f) f("\x99\x88", 0x9988u)  /* U+522A CJK UNIFIED IDEOGRAPH-522A */
#define SJISLIT_TABLE_刮(f) f("\x99\x89", 0x9989u)  /* U+522E CJK UNIFIED IDEOGRAPH-522E */
#define SJISLIT_TABLE_到(f) f("\x93\x9e", 0x939eu)  /* U+5230 CJK UNIFIED IDEOGRAPH-5230 */
#define SJISLIT_TABLE_刳(f) f("\x99\x8a", 0x998au)  /* U+5233 CJK UNIFIED IDEOGRAPH-5233 */
#define SJISLIT_TABLE_制(f) f("\x90\xa7", 0x90a7u)  /* U+5236 CJK UNIFIED IDEOGRAPH-5236 */
#define SJISLIT_TABLE_刷(f) f("\x8d\xfc", 0x8dfcu)  /* U+5237 CJK UNIFIED IDEOGRAPH-5237 */
#define SJISLIT_TABLE_券(f) f("\x8c\x94", 0x8c94u)  /* U+5238 CJK UNIFIED IDEOGRAPH-5238 */
#define SJISLIT_TABLE_刹(f) f("\x99\x8b", 0x998bu)  /* U+5239 CJK UNIFIED IDEOGRAPH-5239 */
#define SJISLIT_TABLE_刺(f) f("\x8e\x68", 0x8e68u)  /* U+523A CJK UNIFIED IDEOGRAPH-523A */
#define SJISLIT_TABLE_刻(f) f("\x8d\x8f", 0x8d8fu)  /* U+523B CJK UNIFIED IDEOGRAPH-523B */
#define SJISLIT_TABLE_剃(f) f("\x92\xe4", 0x92e4u)  /* U+5243 CJK UNIFIED IDEOGRAPH-5243 */
#define SJISLIT_TABLE_剄(f) f("\x99\x8d", 0x998du)  /* U+5244 CJK UNIFIED IDEOGRAPH-5244 */
#define SJISLIT_TABLE_則(f) f("\x91\xa5", 0x91a5u)  /* U+5247 CJK UNIFIED IDEOGRAPH-5247 */
#define SJISLIT_TABLE_削(f) f("\x8d\xed", 0x8dedu)  /* U+524A CJK UNIFIED IDEOGRAPH-524A */
#define SJISLIT_TABLE_剋(f) f("\x99\x8e", 0x998eu)  /* U+524B CJK UNIFIED IDEOGRAPH-524B */
#define SJISLIT_TABLE_剌(f) f("\x99\x8f", 0x998fu)  /* U+524C CJK UNIFIED IDEOGRAPH-524C */
#define SJISLIT_TABLE_前(f) f("\x91\x4f", 0x914fu)  /* U+524D CJK UNIFIED IDEOGRAPH-524D */
#define SJISLIT_TABLE_剏(f) f("\x99\x8c", 0x998cu)  /* U+524F CJK UNIFIED IDEOGRAPH-524F */
#define SJISLIT_TABLE_剔(f) f("\x99\x91", 0x9991u)  /* U+5254 CJK UNIFIED IDEOGRAPH-5254 */
#define SJISLIT_TABLE_剖(f) f("\x96\x55", 0x9655u)  /* U+5256 CJK UNIFIED IDEOGRAPH-5256 */
#define SJISLIT_TABLE_剛(f) f("\x8d\x84", 0x8d84u)  /* U+525B CJK UNIFIED IDEOGRAPH-525B */
#define SJISLIT_TABLE_剞(f) f("\x99\x90", 0x9990u)  /* U+525E CJK UNIFIED IDEOGRAPH-525E */
#define SJISLIT_TABLE_剣(f) f("\x8c\x95", 0x8c95u)  /* U+5263 CJK UNIFIED IDEOGRAPH-5263 */
#define SJISLIT_TABLE_剤(f) f("\x8d\xdc", 0x8ddcu)  /* U+5264 CJK UNIFIED IDEOGRAPH-5264 */
#define SJISLIT_TABLE_剥(f) f("\x94\x8d", 0x948du)  /* U+5265 CJK UNIFIED IDEOGRAPH-5265 */
#define SJISLIT_TABLE_剩(f) f("\x99\x94", 0x9994u)  /* U+5269 CJK UNIFIED IDEOGRAPH-5269 */
#define SJISLIT_TABLE_剪(f) f("\x99\x92", 0x9992u)  /* U+526A CJK UNIFIED IDEOGRAPH-526A */
#define SJISLIT_TABLE_副(f) f("\x95\x9b", 0x959bu)  /* U+526F CJK UNIFIED IDEOGRAPH-526F */
#define SJISLIT_TABLE_剰(f) f("\x8f\xe8", 0x8fe8u)  /* U+5270 CJK UNIFIED IDEOGRAPH-5270 */
#define SJISLIT_TABLE_剱(f) f("\x99\x9b", 0x999bu)  /* U+5271 CJK UNIFIED IDEOGRAPH-5271 */
#define SJISLIT_TABLE_割(f) f("\x8a\x84", 0x8a84u)  /* U+5272 CJK UNIFIED IDEOGRAPH-5272 */
#define SJISLIT_TABLE_剳(f) f("\x99\x95", 0x9995u)  /* U+5273 CJK UNIFIED IDEOGRAPH-5273 */
#define SJISLIT_TABLE_剴(f) f("\x99\x93", 0x9993u)  /* U+5274 CJK UNIFIED IDEOGRAPH-5274 */
#define SJISLIT_TABLE_創(f) f("\x91\x6e", 0x916eu)  /* U+5275 CJK UNIFIED IDEOGRAPH-5275 */
#define SJISLIT_TABLE_剽(f) f("\x99\x97", 0x9997u)  /* U+527D CJK UNIFIED IDEOGRAPH-527D */
#define SJISLIT_TABLE_剿(f) f("\x99\x96", 0x9996u)  /* U+527F CJK UNIFIED IDEOGRAPH-527F */
#define SJISLIT_TABLE_劃(f) f("\x8a\x63", 0x8a63u)  /* U+5283 CJK UNIFIED IDEOGRAPH-5283 */
#define SJISLIT_TABLE_劇(f) f("\x8c\x80", 0x8c80u)  /* U+5287 CJK UNIFIED IDEOGRAPH-5287 */
#define SJISLIT_TABLE_劈(f) f("\x99\x9c", 0x999cu)  /* U+5288 CJK UNIFIED IDEOGRAPH-5288 */
#define SJISLIT_TABLE_劉(f) f("\x97\xab", 0x97abu)  /* U+5289 CJK UNIFIED IDEOGRAPH-5289 */
#define SJISLIT_TABLE_劍(f) f("\x99\x98", 0x9998u)  /* U+528D CJK UNIFIED IDEOGRAPH-528D */
#define SJISLIT_TABLE_劑(f) f("\x99\x9d", 0x999du)  /* U+5291 CJK UNIFIED IDEOGRAPH-5291 */
#define SJISLIT_TABLE_劒(f) f("\x99\x9a", 0x999au)  /* U+5292 CJK UNIFIED IDEOGRAPH-5292 */
#define SJISLIT_TABLE_劔(f) f("\x99\x99", 0x9999u)  /* U+5294 CJK UNIFIED IDEOGRAPH-5294 */
#define SJISLIT_TABLE_力(f) f("\x97\xcd", 0x97cdu)  /* U+529B CJK UNIFIED IDEOGRAPH-529B */
#define SJISLIT_TABLE_劜(f) f("\xed\x68", 0xed68u)  /* U+529C CJK UNIFIED IDEOGRAPH-529C */
#define SJISLIT_TABLE_功(f) f("\x8c\xf7", 0x8cf7u)  /* U+529F CJK UNIFIED IDEOGRAPH-529F */
#define SJISLIT_TABLE_加(f) f("\x89\xc1", 0x89c1u)  /* U+52A0 CJK UNIFIED IDEOGRAPH-52A0 */
#define SJISLIT_TABLE_劣(f) f("\x97\xf2", 0x97f2u)  /* U+52A3 CJK UNIFIED IDEOGRAPH-52A3 */
#define SJISLIT_TABLE_劦(f) f("\xed\x69", 0xed69u)  /* U+52A6 CJK UNIFIED IDEOGRAPH-52A6 */
#define SJISLIT_TABLE_助(f) f("\x8f\x95", 0x8f95u)  /* U+52A9 CJK UNIFIED IDEOGRAPH-52A9 */
#define SJISLIT_TABLE_努(f) f("\x93\x77", 0x9377u)  /* U+52AA CJK UNIFIED IDEOGRAPH-52AA */
#define SJISLIT_TABLE_劫(f) f("\x8d\x85", 0x8d85u)  /* U+52AB CJK UNIFIED IDEOGRAPH-52AB */
#define SJISLIT_TABLE_劬(f) f("\x99\xa0", 0x99a0u)  /* U+52AC CJK UNIFIED IDEOGRAPH-52AC */
#define SJISLIT_TABLE_劭(f) f("\x99\xa1", 0x99a1u)  /* U+52AD CJK UNIFIED IDEOGRAPH-52AD */
#define SJISLIT_TABLE_劯(f) f("\xee\x5b", 0xee5bu)  /* U+52AF CJK UNIFIED IDEOGRAPH-52AF */
#define SJISLIT_TABLE_励(f) f("\x97\xe3", 0x97e3u)  /* U+52B1 CJK UNIFIED IDEOGRAPH-52B1 */
#define SJISLIT_TABLE_労(f) f("\x98\x4a", 0x984au)  /* U+52B4 CJK UNIFIED IDEOGRAPH-52B4 */
#define SJISLIT_TABLE_劵(f) f("\x99\xa3", 0x99a3u)  /* U+52B5 CJK UNIFIED IDEOGRAPH-52B5 */
#define SJISLIT_TABLE_効(f) f("\x8c\xf8", 0x8cf8u)  /* U+52B9 CJK UNIFIED IDEOGRAPH-52B9 */
#define SJISLIT_TABLE_劼(f) f("\x99\xa2", 0x99a2u)  /* U+52BC CJK UNIFIED IDEOGRAPH-52BC */
#define SJISLIT_TABLE_劾(f) f("\x8a\x4e", 0x8a4eu)  /* U+52BE CJK UNIFIED IDEOGRAPH-52BE */
#define SJISLIT_TABLE_勀(f) f("\xed\x6a", 0xed6au)  /* U+52C0 CJK UNIFIED IDEOGRAPH-52C0 */
#define SJISLIT_TABLE_勁(f) f("\x99\xa4", 0x99a4u)  /* U+52C1 CJK UNIFIED IDEOGRAPH-52C1 */
#define SJISLIT_TABLE_勃(f) f("\x96\x75", 0x9675u)  /* U+52C3 CJK UNIFIED IDEOGRAPH-52C3 */
#define SJISLIT_TABLE_勅(f) f("\x92\xba", 0x92bau)  /* U+52C5 CJK UNIFIED IDEOGRAPH-52C5 */
#define SJISLIT_TABLE_勇(f) f("\x97\x45", 0x9745u)  /* U+52C7 CJK UNIFIED IDEOGRAPH-52C7 */
#define SJISLIT_TABLE_勉(f) f("\x95\xd7", 0x95d7u)  /* U+52C9 CJK UNIFIED IDEOGRAPH-52C9 */
#define SJISLIT_TABLE_勍(f) f("\x99\xa5", 0x99a5u)  /* U+52CD CJK UNIFIED IDEOGRAPH-52CD */
#define SJISLIT_TABLE_勒(f) f("\xe8\xd3", 0xe8d3u)  /* U+52D2 CJK UNIFIED IDEOGRAPH-52D2 */
#define SJISLIT_TABLE_動(f) f("\x93\xae", 0x93aeu)  /* U+52D5 CJK UNIFIED IDEOGRAPH-52D5 */
#define SJISLIT_TABLE_勗(f) f("\x99\xa6", 0x99a6u)  /* U+52D7 CJK UNIFIED IDEOGRAPH-52D7 */
#define SJISLIT_TABLE_勘(f) f("\x8a\xa8", 0x8aa8u)  /* U+52D8 CJK UNIFIED IDEOGRAPH-52D8 */
#define SJISLIT_TABLE_務(f) f("\x96\xb1", 0x96b1u)  /* U+52D9 CJK UNIFIED IDEOGRAPH-52D9 */
#define SJISLIT_TABLE_勛(f) f("\xed\x6b", 0xed6bu)  /* U+52DB CJK UNIFIED IDEOGRAPH-52DB */
#define SJISLIT_TABLE_勝(f) f("\x8f\x9f", 0x8f9fu)  /* U+52DD CJK UNIFIED IDEOGRAPH-52DD */
#define SJISLIT_TABLE_勞(f) f("\x99\xa7", 0x99a7u)  /* U+52DE CJK UNIFIED IDEOGRAPH-52DE */
#define SJISLIT_TABLE_募(f) f("\x95\xe5", 0x95e5u)  /* U+52DF CJK UNIFIED IDEOGRAPH-52DF */
#define SJISLIT_TABLE_勠(f) f("\x99\xab", 0x99abu)  /* U+52E0 CJK UNIFIED IDEOGRAPH-52E0 */
#define SJISLIT_TABLE_勢(f) f("\x90\xa8", 0x90a8u)  /* U+52E2 CJK UNIFIED IDEOGRAPH-52E2 */
#define SJISLIT_TABLE_勣(f) f("\x99\xa8", 0x99a8u)  /* U+52E3 CJK UNIFIED IDEOGRAPH-52E3 */
#define SJISLIT_TABLE_勤(f) f("\x8b\xce", 0x8bceu)  /* U+52E4 CJK UNIFIED IDEOGRAPH-52E4 */
#define SJISLIT_TABLE_勦(f) f("\x99\xa9", 0x99a9u)  /* U+52E6 CJK UNIFIED IDEOGRAPH-52E6 */
#define SJISLIT_TABLE_勧(f) f("\x8a\xa9", 0x8aa9u)  /* U+52E7 CJK UNIFIED IDEOGRAPH-52E7 */
#define SJISLIT_TABLE_勲(f) f("\x8c\x4d", 0x8c4du)  /* U+52F2 CJK UNIFIED IDEOGRAPH-52F2 */
#define SJISLIT_TABLE_勳(f) f("\x99\xac", 0x99acu)  /* U+52F3 CJK UNIFIED IDEOGRAPH-52F3 */
#define SJISLIT_TABLE_勵(f) f("\x99\xad", 0x99adu)  /* U+52F5 CJK UNIFIED IDEOGRAPH-52F5 */
#define SJISLIT_TABLE_勸(f) f("\x99\xae", 0x99aeu)  /* U+52F8 CJK UNIFIED IDEOGRAPH-52F8 */
#define SJISLIT_TABLE_勹(f) f("\x99\xaf", 0x99afu)  /* U+52F9 CJK UNIFIED IDEOGRAPH-52F9 */
#define SJISLIT_TABLE_勺(f) f("\x8e\xd9", 0x8ed9u)  /* U+52FA CJK UNIFIED IDEOGRAPH-52FA */
#define SJISLIT_TABLE_勾(f) f("\x8c\xf9", 0x8cf9u)  /* U+52FE CJK UNIFIED IDEOGRAPH-52FE */
#define SJISLIT_TABLE_勿(f) f("\x96\xdc", 0x96dcu)  /* U+52FF CJK UNIFIED IDEOGRAPH-52FF */
#define SJISLIT_TABLE_匀(f) f("\xed\x6c", 0xed6cu)  /* U+5300 CJK UNIFIED IDEOGRAPH-5300 */
#define SJISLIT_TABLE_匁(f) f("\x96\xe6", 0x96e6u)  /* U+5301 CJK UNIFIED IDEOGRAPH-5301 */
#define SJISLIT_TABLE_匂(f) f("\x93\xf5", 0x93f5u)  /* U+5302 CJK UNIFIED IDEOGRAPH-5302 */
#define SJISLIT_TABLE_包(f) f("\x95\xef", 0x95efu)  /* U+5305 CJK UNIFIED IDEOGRAPH-5305 */
#define SJISLIT_TABLE_匆(f) f("\x99\xb0", 0x99b0u)  /* U+5306 CJK UNIFIED IDEOGRAPH-5306 */
#define SJISLIT_TABLE_匇(f) f("\xed\x6d", 0xed6du)  /* U+5307 CJK UNIFIED IDEOGRAPH-5307 */
#define SJISLIT_TABLE_匈(f) f("\x99\xb1", 0x99b1u)  /* U+5308 CJK UNIFIED IDEOGRAPH-5308 */
#define SJISLIT_TABLE_匍(f) f("\x99\xb3", 0x99b3u)  /* U+530D CJK UNIFIED IDEOGRAPH-530D */
#define SJISLIT_TABLE_匏(f) f("\x99\xb5", 0x99b5u)  /* U+530F CJK UNIFIED IDEOGRAPH-530F */
#define SJISLIT_TABLE_匐(f) f("\x99\xb4", 0x99b4u)  /* U+5310 CJK UNIFIED IDEOGRAPH-5310 */
#define SJISLIT_TABLE_匕(f) f("\x99\xb6", 0x99b6u)  /* U+5315 CJK UNIFIED IDEOGRAPH-5315 */
#define SJISLIT_TABLE_化(f) f("\x89\xbb", 0x89bbu)  /* U+5316 CJK UNIFIED IDEOGRAPH-5316 */
#define SJISLIT_TABLE_北(f) f("\x96\x6b", 0x966bu)  /* U+5317 CJK UNIFIED IDEOGRAPH-5317 */
#define SJISLIT_TABLE_匙(f) f("\x8d\xfa", 0x8dfau)  /* U+5319 CJK UNIFIED IDEOGRAPH-5319 */
#define SJISLIT_TABLE_匚(f) f("\x99\xb7", 0x99b7u)  /* U+531A CJK UNIFIED IDEOGRAPH-531A */
#define SJISLIT_TABLE_匝(f) f("\x91\x78", 0x9178u)  /* U+531D CJK UNIFIED IDEOGRAPH-531D */
#define SJISLIT_TABLE_匠(f) f("\x8f\xa0", 0x8fa0u)  /* U+5320 CJK UNIFIED IDEOGRAPH-5320 */
#define SJISLIT_TABLE_匡(f) f("\x8b\xa7", 0x8ba7u)  /* U+5321 CJK UNIFIED IDEOGRAPH-5321 */
#define SJISLIT_TABLE_匣(f) f("\x99\xb8", 0x99b8u)  /* U+5323 CJK UNIFIED IDEOGRAPH-5323 */
#define SJISLIT_TABLE_匤(f) f("\xed\x6e", 0xed6eu)  /* U+5324 CJK UNIFIED IDEOGRAPH-5324 */
#define SJISLIT_TABLE_匪(f) f("\x94\xd9", 0x94d9u)  /* U+532A CJK UNIFIED IDEOGRAPH-532A */
#define SJISLIT_TABLE_匯(f) f("\x99\xb9", 0x99b9u)  /* U+532F CJK UNIFIED IDEOGRAPH-532F */
#define SJISLIT_TABLE_匱(f) f("\x99\xba", 0x99bau)  /* U+5331 CJK UNIFIED IDEOGRAPH-5331 */
#define SJISLIT_TABLE_匳(f) f("\x99\xbb", 0x99bbu)  /* U+5333 CJK UNIFIED IDEOGRAPH-5333 */
#define SJISLIT_TABLE_匸(f) f("\x99\xbc", 0x99bcu)  /* U+5338 CJK UNIFIED IDEOGRAPH-5338 */
#define SJISLIT_TABLE_匹(f) f("\x95\x43", 0x9543u)  /* U+5339 CJK UNIFIED IDEOGRAPH-5339 */
#define SJISLIT_TABLE_区(f) f("\x8b\xe6", 0x8be6u)  /* U+533A CJK UNIFIED IDEOGRAPH-533A */
#define SJISLIT_TABLE_医(f) f("\x88\xe3", 0x88e3u)  /* U+533B CJK UNIFIED IDEOGRAPH-533B */
#define SJISLIT_TABLE_匿(f) f("\x93\xbd", 0x93bdu)  /* U+533F CJK UNIFIED IDEOGRAPH-533F */
#define SJISLIT_TABLE_區(f) f("\x99\xbd", 0x99bdu)  /* U+5340 CJK UNIFIED IDEOGRAPH-5340 */
#define SJISLIT_TABLE_十(f) f("\x8f\x5c", 0x8f5cu)  /* U+5341 CJK UNIFIED IDEOGRAPH-5341 */
#define SJISLIT_TABLE_千(f) f("\x90\xe7", 0x90e7u)  /* U+5343 CJK UNIFIED IDEOGRAPH-5343 */
#define SJISLIT_TABLE_卅(f) f("\x99\xbf", 0x99bfu)  /* U+5345 CJK UNIFIED IDEOGRAPH-5345 */
#define SJISLIT_TABLE_卆(f) f("\x99\xbe", 0x99beu)  /* U+5346 CJK UNIFIED IDEOGRAPH-5346 */
#define SJISLIT_TABLE_升(f) f("\x8f\xa1", 0x8fa1u)  /* U+5347 CJK UNIFIED IDEOGRAPH-5347 */
#define SJISLIT_TABLE_午(f) f("\x8c\xdf", 0x8cdfu)  /* U+5348 CJK UNIFIED IDEOGRAPH-5348 */
#define SJISLIT_TABLE_卉(f) f("\x99\xc1", 0x99c1u)  /* U+5349 CJK UNIFIED IDEOGRAPH-5349 */
#define SJISLIT_TABLE_半(f) f("\x94\xbc", 0x94bcu)  /* U+534A CJK UNIFIED IDEOGRAPH-534A */
#define SJISLIT_TABLE_卍(f) f("\x99\xc2", 0x99c2u)  /* U+534D CJK UNIFIED IDEOGRAPH-534D */
#define SJISLIT_TABLE_卑(f) f("\x94\xda", 0x94dau)  /* U+5351 CJK UNIFIED IDEOGRAPH-5351 */
#define SJISLIT_TABLE_卒(f) f("\x91\xb2", 0x91b2u)  /* U+5352 CJK UNIFIED IDEOGRAPH-5352 */
#define SJISLIT_TABLE_卓(f) f("\x91\xec", 0x91ecu)  /* U+5353 CJK UNIFIED IDEOGRAPH-5353 */
#define SJISLIT_TABLE_協(f) f("\x8b\xa6", 0x8ba6u)  /* U+5354 CJK UNIFIED IDEOGRAPH-5354 */
#define SJISLIT_TABLE_南(f) f("\x93\xec", 0x93ecu)  /* U+5357 CJK UNIFIED IDEOGRAPH-5357 */
#define SJISLIT_TABLE_単(f) f("\x92\x50", 0x9250u)  /* U+5358 CJK UNIFIED IDEOGRAPH-5358 */
#define SJISLIT_TABLE_博(f) f("\x94\x8e", 0x948eu)  /* U+535A CJK UNIFIED IDEOGRAPH-535A */
#define SJISLIT_TABLE_卜(f) f("\x96\x6d", 0x966du)  /* U+535C CJK UNIFIED IDEOGRAPH-535C */
#define SJISLIT_TABLE_卞(f) f("\x99\xc4", 0x99c4u)  /* U+535E CJK UNIFIED IDEOGRAPH-535E */
#define SJISLIT_TABLE_占(f) f("\x90\xe8", 0x90e8u)  /* U+5360 CJK UNIFIED IDEOGRAPH-5360 */
#define SJISLIT_TABLE_卦(f) f("\x8c\x54", 0x8c54u)  /* U+5366 CJK UNIFIED IDEOGRAPH-5366 */
#define SJISLIT_TABLE_卩(f) f("\x99\xc5", 0x99c5u)  /* U+5369 CJK UNIFIED IDEOGRAPH-5369 */
#define SJISLIT_TABLE_卮(f) f("\x99\xc6", 0x99c6u)  /* U+536E CJK UNIFIED IDEOGRAPH-536E */
#define SJISLIT_TABLE_卯(f) f("\x89\x4b", 0x894bu)  /* U+536F CJK UNIFIED IDEOGRAPH-536F */
#define SJISLIT_TABLE_印(f) f("\x88\xf3", 0x88f3u)  /* U+5370 CJK UNIFIED IDEOGRAPH-5370 */
#define SJISLIT_TABLE_危(f) f("\x8a\xeb", 0x8aebu)  /* U+5371 CJK UNIFIED IDEOGRAPH-5371 */
#define SJISLIT_TABLE_卲(f) f("\xed\x6f", 0xed6fu)  /* U+5372 CJK UNIFIED IDEOGRAPH-5372 */
#define SJISLIT_TABLE_即(f) f("\x91\xa6", 0x91a6u)  /* U+5373 CJK UNIFIED IDEOGRAPH-5373 */
#define SJISLIT_TABLE_却(f) f("\x8b\x70", 0x8b70u)  /* U+5374 CJK UNIFIED IDEOGRAPH-5374 */
#define SJISLIT_TABLE_卵(f) f("\x97\x91", 0x9791u)  /* U+5375 CJK UNIFIED IDEOGRAPH-5375 */
#define SJISLIT_TABLE_卷(f) f("\x99\xc9", 0x99c9u)  /* U+5377 CJK UNIFIED IDEOGRAPH-5377 */
#define SJISLIT_TABLE_卸(f) f("\x89\xb5", 0x89b5u)  /* U+5378 CJK UNIFIED IDEOGRAPH-5378 */
#define SJISLIT_TABLE_卻(f) f("\x99\xc8", 0x99c8u)  /* U+537B CJK UNIFIED IDEOGRAPH-537B */
#define SJISLIT_TABLE_卿(f) f("\x8b\xa8", 0x8ba8u)  /* U+537F CJK UNIFIED IDEOGRAPH-537F */
#define SJISLIT_TABLE_厂(f) f("\x99\xca", 0x99cau)  /* U+5382 CJK UNIFIED IDEOGRAPH-5382 */
#define SJISLIT_TABLE_厄(f) f("\x96\xef", 0x96efu)  /* U+5384 CJK UNIFIED IDEOGRAPH-5384 */
#define SJISLIT_TABLE_厓(f) f("\xed\x70", 0xed70u)  /* U+5393 CJK UNIFIED IDEOGRAPH-5393 */
#define SJISLIT_TABLE_厖(f) f("\x99\xcb", 0x99cbu)  /* U+5396 CJK UNIFIED IDEOGRAPH-5396 */
#define SJISLIT_TABLE_厘(f) f("\x97\xd0", 0x97d0u)  /* U+5398 CJK UNIFIED IDEOGRAPH-5398 */
#define SJISLIT_TABLE_厚(f) f("\x8c\xfa", 0x8cfau)  /* U+539A CJK UNIFIED IDEOGRAPH-539A */
#define SJISLIT_TABLE_原(f) f("\x8c\xb4", 0x8cb4u)  /* U+539F CJK UNIFIED IDEOGRAPH-539F */
#define SJISLIT_TABLE_厠(f) f("\x99\xcc", 0x99ccu)  /* U+53A0 CJK UNIFIED IDEOGRAPH-53A0 */
#define SJISLIT_TABLE_厥(f) f("\x99\xce", 0x99ceu)  /* U+53A5 CJK UNIFIED IDEOGRAPH-53A5 */
#define SJISLIT_TABLE_厦(f) f("\x99\xcd", 0x99cdu)  /* U+53A6 CJK UNIFIED IDEOGRAPH-53A6 */
#define SJISLIT_TABLE_厨(f) f("\x90\x7e", 0x907eu)  /* U+53A8 CJK UNIFIED IDEOGRAPH-53A8 */
#define SJISLIT_TABLE_厩(f) f("\x89\x58", 0x8958u)  /* U+53A9 CJK UNIFIED IDEOGRAPH-53A9 */
#define SJISLIT_TABLE_厭(f) f("\x89\x7d", 0x897du)  /* U+53AD CJK UNIFIED IDEOGRAPH-53AD */
#define SJISLIT_TABLE_厮(f) f("\x99\xcf", 0x99cfu)  /* U+53AE CJK UNIFIED IDEOGRAPH-53AE */
#define SJISLIT_TABLE_厰(f) f("\x99\xd0", 0x99d0u)  /* U+53B0 CJK UNIFIED IDEOGRAPH-53B0 */
#define SJISLIT_TABLE_厲(f) f("\xed\x71", 0xed71u)  /* U+53B2 CJK UNIFIED IDEOGRAPH-53B2 */
#define SJISLIT_TABLE_厳(f) f("\x8c\xb5", 0x8cb5u)  /* U+53B3 CJK UNIFIED IDEOGRAPH-53B3 */
#define SJISLIT_TABLE_厶(f) f("\x99\xd1", 0x99d1u)  /* U+53B6 CJK UNIFIED IDEOGRAPH-53B6 */
#define SJISLIT_TABLE_去(f) f("\x8b\x8e", 0x8b8eu)  /* U+53BB CJK UNIFIED IDEOGRAPH-53BB */
#define SJISLIT_TABLE_参(f) f("\x8e\x51", 0x8e51u)  /* U+53C2 CJK UNIFIED IDEOGRAPH-53C2 */
#define SJISLIT_TABLE_參(f) f("\x99\xd2", 0x99d2u)  /* U+53C3 CJK UNIFIED IDEOGRAPH-53C3 */
#define SJISLIT_TABLE_又(f) f("\x96\x94", 0x9694u)  /* U+53C8 CJK UNIFIED IDEOGRAPH-53C8 */
#define SJISLIT_TABLE_叉(f) f("\x8d\xb3", 0x8db3u)  /* U+53C9 CJK UNIFIED IDEOGRAPH-53C9 */
#define SJISLIT_TABLE_及(f) f("\x8b\x79", 0x8b79u)  /* U+53CA CJK UNIFIED IDEOGRAPH-53CA */
#define SJISLIT_TABLE_友(f) f("\x97\x46", 0x9746u)  /* U+53CB CJK UNIFIED IDEOGRAPH-53CB */
#define SJISLIT_TABLE_双(f) f("\x91\x6f", 0x916fu)  /* U+53CC CJK UNIFIED IDEOGRAPH-53CC */
#define SJISLIT_TABLE_反(f) f("\x94\xbd", 0x94bdu)  /* U+53CD CJK UNIFIED IDEOGRAPH-53CD */
#define SJISLIT_TABLE_収(f) f("\x8e\xfb", 0x8efbu)  /* U+53CE CJK UNIFIED IDEOGRAPH-53CE */
#define SJISLIT_TABLE_叔(f) f("\x8f\x66", 0x8f66u)  /* U+53D4 CJK UNIFIED IDEOGRAPH-53D4 */
#define SJISLIT_TABLE_取(f) f("\x8e\xe6", 0x8ee6u)  /* U+53D6 CJK UNIFIED IDEOGRAPH-53D6 */
#define SJISLIT_TABLE_受(f) f("\x8e\xf3", 0x8ef3u)  /* U+53D7 CJK UNIFIED IDEOGRAPH-53D7 */
#define SJISLIT_TABLE_叙(f) f("\x8f\x96", 0x8f96u)  /* U+53D9 CJK UNIFIED IDEOGRAPH-53D9 */
#define SJISLIT_TABLE_叛(f) f("\x94\xbe", 0x94beu)  /* U+53DB CJK UNIFIED IDEOGRAPH-53DB */
#define SJISLIT_TABLE_叝(f) f("\xed\x72", 0xed72u)  /* U+53DD CJK UNIFIED IDEOGRAPH-53DD */
#define SJISLIT_TABLE_叟(f) f("\x99\xd5", 0x99d5u)  /* U+53DF CJK UNIFIED IDEOGRAPH-53DF */
#define SJISLIT_TABLE_叡(f) f("\x89\x62", 0x8962u)  /* U+53E1 CJK UNIFIED IDEOGRAPH-53E1 */
#define SJISLIT_TABLE_叢(f) f("\x91\x70", 0x9170u)  /* U+53E2 CJK UNIFIED IDEOGRAPH-53E2 */
#define SJISLIT_TABLE_口(f) f("\x8c\xfb", 0x8cfbu)  /* U+53E3 CJK UNIFIED IDEOGRAPH-53E3 */
#define SJISLIT_TABLE_古(f) f("\x8c\xc3", 0x8cc3u)  /* U+53E4 CJK UNIFIED IDEOGRAPH-53E4 */
#define SJISLIT_TABLE_句(f) f("\x8b\xe5", 0x8be5u)  /* U+53E5 CJK UNIFIED IDEOGRAPH-53E5 */
#define SJISLIT_TABLE_叨(f) f("\x99\xd9", 0x99d9u)  /* U+53E8 CJK UNIFIED IDEOGRAPH-53E8 */
#define SJISLIT_TABLE_叩(f) f("\x92\x40", 0x9240u)  /* U+53E9 CJK UNIFIED IDEOGRAPH-53E9 */
#define SJISLIT_TABLE_只(f) f("\x91\xfc", 0x91fcu)  /* U+53EA CJK UNIFIED IDEOGRAPH-53EA */
#define SJISLIT_TABLE_叫(f) f("\x8b\xa9", 0x8ba9u)  /* U+53EB CJK UNIFIED IDEOGRAPH-53EB */
#define SJISLIT_TABLE_召(f) f("\x8f\xa2", 0x8fa2u)  /* U+53EC CJK UNIFIED IDEOGRAPH-53EC */
#define SJISLIT_TABLE_叭(f) f("\x99\xda", 0x99dau)  /* U+53ED CJK UNIFIED IDEOGRAPH-53ED */
#define SJISLIT_TABLE_叮(f) f("\x99\xd8", 0x99d8u)  /* U+53EE CJK UNIFIED IDEOGRAPH-53EE */
#define SJISLIT_TABLE_可(f) f("\x89\xc2", 0x89c2u)  /* U+53EF CJK UNIFIED IDEOGRAPH-53EF */
#define SJISLIT_TABLE_台(f) f("\x91\xe4", 0x91e4u)  /* U+53F0 CJK UNIFIED IDEOGRAPH-53F0 */
#define SJISLIT_TABLE_叱(f) f("\x8e\xb6", 0x8eb6u)  /* U+53F1 CJK UNIFIED IDEOGRAPH-53F1 */
#define SJISLIT_TABLE_史(f) f("\x8e\x6a", 0x8e6au)  /* U+53F2 CJK UNIFIED IDEOGRAPH-53F2 */
#define SJISLIT_TABLE_右(f) f("\x89\x45", 0x8945u)  /* U+53F3 CJK UNIFIED IDEOGRAPH-53F3 */
#define SJISLIT_TABLE_叶(f) f("\x8a\x90", 0x8a90u)  /* U+53F6 CJK UNIFIED IDEOGRAPH-53F6 */
#define SJISLIT_TABLE_号(f) f("\x8d\x86", 0x8d86u)  /* U+53F7 CJK UNIFIED IDEOGRAPH-53F7 */
#define SJISLIT_TABLE_司(f) f("\x8e\x69", 0x8e69u)  /* U+53F8 CJK UNIFIED IDEOGRAPH-53F8 */
#define SJISLIT_TABLE_叺(f) f("\x99\xdb", 0x99dbu)  /* U+53FA CJK UNIFIED IDEOGRAPH-53FA */
#define SJISLIT_TABLE_吁(f) f("\x99\xdc", 0x99dcu)  /* U+5401 CJK UNIFIED IDEOGRAPH-5401 */
#define SJISLIT_TABLE_吃(f) f("\x8b\x68", 0x8b68u)  /* U+5403 CJK UNIFIED IDEOGRAPH-5403 */
#define SJISLIT_TABLE_各(f) f("\x8a\x65", 0x8a65u)  /* U+5404 CJK UNIFIED IDEOGRAPH-5404 */
#define SJISLIT_TABLE_合(f) f("\x8d\x87", 0x8d87u)  /* U+5408 CJK UNIFIED IDEOGRAPH-5408 */
#define SJISLIT_TABLE_吉(f) f("\x8b\x67", 0x8b67u)  /* U+5409 CJK UNIFIED IDEOGRAPH-5409 */
#define SJISLIT_TABLE_吊(f) f("\x92\xdd", 0x92ddu)  /* U+540A CJK UNIFIED IDEOGRAPH-540A */
#define SJISLIT_TABLE_吋(f) f("\x89\x44", 0x8944u)  /* U+540B CJK UNIFIED IDEOGRAPH-540B */
#define SJISLIT_TABLE_同(f) f("\x93\xaf", 0x93afu)  /* U+540C CJK UNIFIED IDEOGRAPH-540C */
#define SJISLIT_TABLE_名(f) f("\x96\xbc", 0x96bcu)  /* U+540D CJK UNIFIED IDEOGRAPH-540D */
#define SJISLIT_TABLE_后(f) f("\x8d\x40", 0x8d40u)  /* U+540E CJK UNIFIED IDEOGRAPH-540E */
#define SJISLIT_TABLE_吏(f) f("\x97\x99", 0x9799u)  /* U+540F CJK UNIFIED IDEOGRAPH-540F */
#define SJISLIT_TABLE_吐(f) f("\x93\x66", 0x9366u)  /* U+5410 CJK UNIFIED IDEOGRAPH-5410 */
#define SJISLIT_TABLE_向(f) f("\x8c\xfc", 0x8cfcu)  /* U+5411 CJK UNIFIED IDEOGRAPH-5411 */
#define SJISLIT_TABLE_君(f) f("\x8c\x4e", 0x8c4eu)  /* U+541B CJK UNIFIED IDEOGRAPH-541B */
#define SJISLIT_TABLE_吝(f) f("\x99\xe5", 0x99e5u)  /* U+541D CJK UNIFIED IDEOGRAPH-541D */
#define SJISLIT_TABLE_吟(f) f("\x8b\xe1", 0x8be1u)  /* U+541F CJK UNIFIED IDEOGRAPH-541F */
#define SJISLIT_TABLE_吠(f) f("\x96\x69", 0x9669u)  /* U+5420 CJK UNIFIED IDEOGRAPH-5420 */
#define SJISLIT_TABLE_否(f) f("\x94\xdb", 0x94dbu)  /* U+5426 CJK UNIFIED IDEOGRAPH-5426 */
#define SJISLIT_TABLE_吩(f) f("\x99\xe4", 0x99e4u)  /* U+5429 CJK UNIFIED IDEOGRAPH-5429 */
#define SJISLIT_TABLE_含(f) f("\x8a\xdc", 0x8adcu)  /* U+542B CJK UNIFIED IDEOGRAPH-542B */
#define SJISLIT_TABLE_听(f) f("\x99\xdf", 0x99dfu)  /* U+542C CJK UNIFIED IDEOGRAPH-542C */
#define SJISLIT_TABLE_吭(f) f("\x99\xe0", 0x99e0u)  /* U+542D CJK UNIFIED IDEOGRAPH-542D */
#define SJISLIT_TABLE_吮(f) f("\x99\xe2", 0x99e2u)  /* U+542E CJK UNIFIED IDEOGRAPH-542E */
#define SJISLIT_TABLE_吶(f) f("\x99\xe3", 0x99e3u)  /* U+5436 CJK UNIFIED IDEOGRAPH-5436 */
#define SJISLIT_TABLE_吸(f) f("\x8b\x7a", 0x8b7au)  /* U+5438 CJK UNIFIED IDEOGRAPH-5438 */
#define SJISLIT_TABLE_吹(f) f("\x90\x81", 0x9081u)  /* U+5439 CJK UNIFIED IDEOGRAPH-5439 */
#define SJISLIT_TABLE_吻(f) f("\x95\xab", 0x95abu)  /* U+543B CJK UNIFIED IDEOGRAPH-543B */
#define SJISLIT_TABLE_吼(f) f("\x99\xe1", 0x99e1u)  /* U+543C CJK UNIFIED IDEOGRAPH-543C */
#define SJISLIT_TABLE_吽(f) f("\x99\xdd", 0x99ddu)  /* U+543D CJK UNIFIED IDEOGRAPH-543D */
#define SJISLIT_TABLE_吾(f) f("\x8c\xe1", 0x8ce1u)  /* U+543E CJK UNIFIED IDEOGRAPH-543E */
#define SJISLIT_TABLE_呀(f) f("\x99\xde", 0x99deu)  /* U+5440 CJK UNIFIED IDEOGRAPH-5440 */
#define SJISLIT_TABLE_呂(f) f("\x98\x43", 0x9843u)  /* U+5442 CJK UNIFIED IDEOGRAPH-5442 */
#define SJISLIT_TABLE_呆(f) f("\x95\xf0", 0x95f0u)  /* U+5446 CJK UNIFIED IDEOGRAPH-5446 */
#define SJISLIT_TABLE_呈(f) f("\x92\xe6", 0x92e6u)  /* U+5448 CJK UNIFIED IDEOGRAPH-5448 */
#define SJISLIT_TABLE_呉(f) f("\x8c\xe0", 0x8ce0u)  /* U+5449 CJK UNIFIED IDEOGRAPH-5449 */
#define SJISLIT_TABLE_告(f) f("\x8d\x90", 0x8d90u)  /* U+544A CJK UNIFIED IDEOGRAPH-544A */
#define SJISLIT_TABLE_呎(f) f("\x99\xe6", 0x99e6u)  /* U+544E CJK UNIFIED IDEOGRAPH-544E */
#define SJISLIT_TABLE_呑(f) f("\x93\xdb", 0x93dbu)  /* U+5451 CJK UNIFIED IDEOGRAPH-5451 */
#define SJISLIT_TABLE_呟(f) f("\x99\xea", 0x99eau)  /* U+545F CJK UNIFIED IDEOGRAPH-545F */
#define SJISLIT_TABLE_周(f) f("\x8e\xfc", 0x8efcu)  /* U+5468 CJK UNIFIED IDEOGRAPH-5468 */
#define SJISLIT_TABLE_呪(f) f("\x8e\xf4", 0x8ef4u)  /* U+546A CJK UNIFIED IDEOGRAPH-546A */
#define SJISLIT_TABLE_呰(f) f("\x99\xed", 0x99edu)  /* U+5470 CJK UNIFIED IDEOGRAPH-5470 */
#define SJISLIT_TABLE_呱(f) f("\x99\xeb", 0x99ebu)  /* U+5471 CJK UNIFIED IDEOGRAPH-5471 */
#define SJISLIT_TABLE_味(f) f("\x96\xa1", 0x96a1u)  /* U+5473 CJK UNIFIED IDEOGRAPH-5473 */
#define SJISLIT_TABLE_呵(f) f("\x99\xe8", 0x99e8u)  /* U+5475 CJK UNIFIED IDEOGRAPH-5475 */
#define SJISLIT_TABLE_呶(f) f("\x99\xf1", 0x99f1u)  /* U+5476 CJK UNIFIED IDEOGRAPH-5476 */
#define SJISLIT_TABLE_呷(f) f("\x99\xec", 0x99ecu)  /* U+5477 CJK UNIFIED IDEOGRAPH-5477 */
#define SJISLIT_TABLE_呻(f) f("\x99\xef", 0x99efu)  /* U+547B CJK UNIFIED IDEOGRAPH-547B */
#define SJISLIT_TABLE_呼(f) f("\x8c\xc4", 0x8cc4u)  /* U+547C CJK UNIFIED IDEOGRAPH-547C */
#define SJISLIT_TABLE_命(f) f("\x96\xbd", 0x96bdu)  /* U+547D CJK UNIFIED IDEOGRAPH-547D */
#define SJISLIT_TABLE_咀(f) f("\x99\xf0", 0x99f0u)  /* U+5480 CJK UNIFIED IDEOGRAPH-5480 */
#define SJISLIT_TABLE_咄(f) f("\x99\xf2", 0x99f2u)  /* U+5484 CJK UNIFIED IDEOGRAPH-5484 */
#define SJISLIT_TABLE_咆(f) f("\x99\xf4", 0x99f4u)  /* U+5486 CJK UNIFIED IDEOGRAPH-5486 */
#define SJISLIT_TABLE_咊(f) f("\xed\x75", 0xed75u)  /* U+548A CJK UNIFIED IDEOGRAPH-548A */
#define SJISLIT_TABLE_咋(f) f("\x8d\xee", 0x8deeu)  /* U+548B CJK UNIFIED IDEOGRAPH-548B */
#define SJISLIT_TABLE_和(f) f("\x98\x61", 0x9861u)  /* U+548C CJK UNIFIED IDEOGRAPH-548C */
#define SJISLIT_TABLE_咎(f) f("\x99\xe9", 0x99e9u)  /* U+548E CJK UNIFIED IDEOGRAPH-548E */
#define SJISLIT_TABLE_咏(f) f("\x99\xe7", 0x99e7u)  /* U+548F CJK UNIFIED IDEOGRAPH-548F */
#define SJISLIT_TABLE_咐(f) f("\x99\xf3", 0x99f3u)  /* U+5490 CJK UNIFIED IDEOGRAPH-5490 */
#define SJISLIT_TABLE_咒(f) f("\x99\xee", 0x99eeu)  /* U+5492 CJK UNIFIED IDEOGRAPH-5492 */
#define SJISLIT_TABLE_咜(f) f("\xed\x74", 0xed74u)  /* U+549C CJK UNIFIED IDEOGRAPH-549C */
#define SJISLIT_TABLE_咢(f) f("\x99\xf6", 0x99f6u)  /* U+54A2 CJK UNIFIED IDEOGRAPH-54A2 */
#define SJISLIT_TABLE_咤(f) f("\x9a\x42", 0x9a42u)  /* U+54A4 CJK UNIFIED IDEOGRAPH-54A4 */
#define SJISLIT_TABLE_咥(f) f("\x99\xf8", 0x99f8u)  /* U+54A5 CJK UNIFIED IDEOGRAPH-54A5 */
#define SJISLIT_TABLE_咨(f) f("\x99\xfc", 0x99fcu)  /* U+54A8 CJK UNIFIED IDEOGRAPH-54A8 */
#define SJISLIT_TABLE_咩(f) f("\xed\x76", 0xed76u)  /* U+54A9 CJK UNIFIED IDEOGRAPH-54A9 */
#define SJISLIT_TABLE_咫(f) f("\x9a\x40", 0x9a40u)  /* U+54AB CJK UNIFIED IDEOGRAPH-54AB */
#define SJISLIT_TABLE_咬(f) f("\x99\xf9", 0x99f9u)  /* U+54AC CJK UNIFIED IDEOGRAPH-54AC */
#define SJISLIT_TABLE_咯(f) f("\x9a\x5d", 0x9a5du)  /* U+54AF CJK UNIFIED IDEOGRAPH-54AF */
#define SJISLIT_TABLE_咲(f) f("\x8d\xe7", 0x8de7u)  /* U+54B2 CJK UNIFIED IDEOGRAPH-54B2 */
#define SJISLIT_TABLE_咳(f) f("\x8a\x50", 0x8a50u)  /* U+54B3 CJK UNIFIED IDEOGRAPH-54B3 */
#define SJISLIT_TABLE_咸(f) f("\x99\xf7", 0x99f7u)  /* U+54B8 CJK UNIFIED IDEOGRAPH-54B8 */
#define SJISLIT_TABLE_咼(f) f("\x9a\x44", 0x9a44u)  /* U+54BC CJK UNIFIED IDEOGRAPH-54BC */
#define SJISLIT_TABLE_咽(f) f("\x88\xf4", 0x88f4u)  /* U+54BD CJK UNIFIED IDEOGRAPH-54BD */
#define SJISLIT_TABLE_咾(f) f("\x9a\x43", 0x9a43u)  /* U+54BE CJK UNIFIED IDEOGRAPH-54BE */
#define SJISLIT_TABLE_哀(f) f("\x88\xa3", 0x88a3u)  /* U+54C0 CJK UNIFIED IDEOGRAPH-54C0 */
#define SJISLIT_TABLE_品(f) f("\x95\x69", 0x9569u)  /* U+54C1 CJK UNIFIED IDEOGRAPH-54C1 */
#define SJISLIT_TABLE_哂(f) f("\x9a\x41", 0x9a41u)  /* U+54C2 CJK UNIFIED IDEOGRAPH-54C2 */
#define SJISLIT_TABLE_哄(f) f("\x99\xfa", 0x99fau)  /* U+54C4 CJK UNIFIED IDEOGRAPH-54C4 */
#define SJISLIT_TABLE_哇(f) f("\x99\xf5", 0x99f5u)  /* U+54C7 CJK UNIFIED IDEOGRAPH-54C7 */
#define SJISLIT_TABLE_哈(f) f("\x99\xfb", 0x99fbu)  /* U+54C8 CJK UNIFIED IDEOGRAPH-54C8 */
#define SJISLIT_TABLE_哉(f) f("\x8d\xc6", 0x8dc6u)  /* U+54C9 CJK UNIFIED IDEOGRAPH-54C9 */
#define SJISLIT_TABLE_哘(f) f("\x9a\x45", 0x9a45u)  /* U+54D8 CJK UNIFIED IDEOGRAPH-54D8 */
#define SJISLIT_TABLE_員(f) f("\x88\xf5", 0x88f5u)  /* U+54E1 CJK UNIFIED IDEOGRAPH-54E1 */
#define SJISLIT_TABLE_哢(f) f("\x9a\x4e", 0x9a4eu)  /* U+54E2 CJK UNIFIED IDEOGRAPH-54E2 */
#define SJISLIT_TABLE_哥(f) f("\x9a\x46", 0x9a46u)  /* U+54E5 CJK UNIFIED IDEOGRAPH-54E5 */
#define SJISLIT_TABLE_哦(f) f("\x9a\x47", 0x9a47u)  /* U+54E6 CJK UNIFIED IDEOGRAPH-54E6 */
#define SJISLIT_TABLE_哨(f) f("\x8f\xa3", 0x8fa3u)  /* U+54E8 CJK UNIFIED IDEOGRAPH-54E8 */
#define SJISLIT_TABLE_哩(f) f("\x96\x89", 0x9689u)  /* U+54E9 CJK UNIFIED IDEOGRAPH-54E9 */
#define SJISLIT_TABLE_哭(f) f("\x9a\x4c", 0x9a4cu)  /* U+54ED CJK UNIFIED IDEOGRAPH-54ED */
#define SJISLIT_TABLE_哮(f) f("\x9a\x4b", 0x9a4bu)  /* U+54EE CJK UNIFIED IDEOGRAPH-54EE */
#define SJISLIT_TABLE_哲(f) f("\x93\x4e", 0x934eu)  /* U+54F2 CJK UNIFIED IDEOGRAPH-54F2 */
#define SJISLIT_TABLE_哺(f) f("\x9a\x4d", 0x9a4du)  /* U+54FA CJK UNIFIED IDEOGRAPH-54FA */
#define SJISLIT_TABLE_哽(f) f("\x9a\x4a", 0x9a4au)  /* U+54FD CJK UNIFIED IDEOGRAPH-54FD */
#define SJISLIT_TABLE_哿(f) f("\xed\x77", 0xed77u)  /* U+54FF CJK UNIFIED IDEOGRAPH-54FF */
#define SJISLIT_TABLE_唄(f) f("\x89\x53", 0x8953u)  /* U+5504 CJK UNIFIED IDEOGRAPH-5504 */
#define SJISLIT_TABLE_唆(f) f("\x8d\xb4", 0x8db4u)  /* U+5506 CJK UNIFIED IDEOGRAPH-5506 */
#define SJISLIT_TABLE_唇(f) f("\x90\x4f", 0x904fu)  /* U+5507 CJK UNIFIED IDEOGRAPH-5507 */
#define SJISLIT_TABLE_唏(f) f("\x9a\x48", 0x9a48u)  /* U+550F CJK UNIFIED IDEOGRAPH-550F */
#define SJISLIT_TABLE_唐(f) f("\x93\x82", 0x9382u)  /* U+5510 CJK UNIFIED IDEOGRAPH-5510 */
#define SJISLIT_TABLE_唔(f) f("\x9a\x49", 0x9a49u)  /* U+5514 CJK UNIFIED IDEOGRAPH-5514 */
#define SJISLIT_TABLE_唖(f) f("\x88\xa0", 0x88a0u)  /* U+5516 CJK UNIFIED IDEOGRAPH-5516 */
#define SJISLIT_TABLE_售(f) f("\x9a\x53", 0x9a53u)  /* U+552E CJK UNIFIED IDEOGRAPH-552E */
#define SJISLIT_TABLE_唯(f) f("\x97\x42", 0x9742u)  /* U+552F CJK UNIFIED IDEOGRAPH-552F */
#define SJISLIT_TABLE_唱(f) f("\x8f\xa5", 0x8fa5u)  /* U+5531 CJK UNIFIED IDEOGRAPH-5531 */
#define SJISLIT_TABLE_唳(f) f("\x9a\x59", 0x9a59u)  /* U+5533 CJK UNIFIED IDEOGRAPH-5533 */
#define SJISLIT_TABLE_唸(f) f("\x9a\x58", 0x9a58u)  /* U+5538 CJK UNIFIED IDEOGRAPH-5538 */
#define SJISLIT_TABLE_唹(f) f("\x9a\x4f", 0x9a4fu)  /* U+5539 CJK UNIFIED IDEOGRAPH-5539 */
#define SJISLIT_TABLE_唾(f) f("\x91\xc1", 0x91c1u)  /* U+553E CJK UNIFIED IDEOGRAPH-553E */
#define SJISLIT_TABLE_啀(f) f("\x9a\x50", 0x9a50u)  /* U+5540 CJK UNIFIED IDEOGRAPH-5540 */
#define SJISLIT_TABLE_啄(f) f("\x91\xed", 0x91edu)  /* U+5544 CJK UNIFIED IDEOGRAPH-5544 */
#define SJISLIT_TABLE_啅(f) f("\x9a\x55", 0x9a55u)  /* U+5545 CJK UNIFIED IDEOGRAPH-5545 */
#define SJISLIT_TABLE_商(f) f("\x8f\xa4", 0x8fa4u)  /* U+5546 CJK UNIFIED IDEOGRAPH-5546 */
#define SJISLIT_TABLE_啌(f) f("\x9a\x52", 0x9a52u)  /* U+554C CJK UNIFIED IDEOGRAPH-554C */
#define SJISLIT_TABLE_問(f) f("\x96\xe2", 0x96e2u)  /* U+554F CJK UNIFIED IDEOGRAPH-554F */
#define SJISLIT_TABLE_啓(f) f("\x8c\x5b", 0x8c5bu)  /* U+5553 CJK UNIFIED IDEOGRAPH-5553 */
#define SJISLIT_TABLE_啖(f) f("\x9a\x56", 0x9a56u)  /* U+5556 CJK UNIFIED IDEOGRAPH-5556 */
#define SJISLIT_TABLE_啗(f) f("\x9a\x57", 0x9a57u)  /* U+5557 CJK UNIFIED IDEOGRAPH-5557 */
#define SJISLIT_TABLE_啜(f) f("\x9a\x54", 0x9a54u)  /* U+555C CJK UNIFIED IDEOGRAPH-555C */
#define SJISLIT_TABLE_啝(f) f("\x9a\x5a", 0x9a5au)  /* U+555D CJK UNIFIED IDEOGRAPH-555D */
#define SJISLIT_TABLE_啣(f) f("\x9a\x51", 0x9a51u)  /* U+5563 CJK UNIFIED IDEOGRAPH-5563 */
#define SJISLIT_TABLE_啻(f) f("\x9a\x60", 0x9a60u)  /* U+557B CJK UNIFIED IDEOGRAPH-557B */
#define SJISLIT_TABLE_啼(f) f("\x9a\x65", 0x9a65u)  /* U+557C CJK UNIFIED IDEOGRAPH-557C */
#define SJISLIT_TABLE_啾(f) f("\x9a\x61", 0x9a61u)  /* U+557E CJK UNIFIED IDEOGRAPH-557E */
#define SJISLIT_TABLE_喀(f) f("\x9a\x5c", 0x9a5cu)  /* U+5580 CJK UNIFIED IDEOGRAPH-5580 */
#define SJISLIT_TABLE_喃(f) f("\x9a\x66", 0x9a66u)  /* U+5583 CJK UNIFIED IDEOGRAPH-5583 */
#define SJISLIT_TABLE_善(f) f("\x91\x50", 0x9150u)  /* U+5584 CJK UNIFIED IDEOGRAPH-5584 */
#define SJISLIT_TABLE_喆(f) f("\xed\x78", 0xed78u)  /* U+5586 CJK UNIFIED IDEOGRAPH-5586 */
#define SJISLIT_TABLE_喇(f) f("\x9a\x68", 0x9a68u)  /* U+5587 CJK UNIFIED IDEOGRAPH-5587 */
#define SJISLIT_TABLE_喉(f) f("\x8d\x41", 0x8d41u)  /* U+5589 CJK UNIFIED IDEOGRAPH-5589 */
#define SJISLIT_TABLE_喊(f) f("\x9a\x5e", 0x9a5eu)  /* U+558A CJK UNIFIED IDEOGRAPH-558A */
#define SJISLIT_TABLE_喋(f) f("\x92\x9d", 0x929du)  /* U+558B CJK UNIFIED IDEOGRAPH-558B */
#define SJISLIT_TABLE_喘(f) f("\x9a\x62", 0x9a62u)  /* U+5598 CJK UNIFIED IDEOGRAPH-5598 */
#define SJISLIT_TABLE_喙(f) f("\x9a\x5b", 0x9a5bu)  /* U+5599 CJK UNIFIED IDEOGRAPH-5599 */
#define SJISLIT_TABLE_喚(f) f("\x8a\xab", 0x8aabu)  /* U+559A CJK UNIFIED IDEOGRAPH-559A */
#define SJISLIT_TABLE_喜(f) f("\x8a\xec", 0x8aecu)  /* U+559C CJK UNIFIED IDEOGRAPH-559C */
#define SJISLIT_TABLE_喝(f) f("\x8a\x85", 0x8a85u)  /* U+559D CJK UNIFIED IDEOGRAPH-559D */
#define SJISLIT_TABLE_喞(f) f("\x9a\x63", 0x9a63u)  /* U+559E CJK UNIFIED IDEOGRAPH-559E */
#define SJISLIT_TABLE_喟(f) f("\x9a\x5f", 0x9a5fu)  /* U+559F CJK UNIFIED IDEOGRAPH-559F */
#define SJISLIT_TABLE_喧(f) f("\x8c\x96", 0x8c96u)  /* U+55A7 CJK UNIFIED IDEOGRAPH-55A7 */
#define SJISLIT_TABLE_喨(f) f("\x9a\x69", 0x9a69u)  /* U+55A8 CJK UNIFIED IDEOGRAPH-55A8 */
#define SJISLIT_TABLE_喩(f) f("\x9a\x67", 0x9a67u)  /* U+55A9 CJK UNIFIED IDEOGRAPH-55A9 */
#define SJISLIT_TABLE_喪(f) f("\x91\x72", 0x9172u)  /* U+55AA CJK UNIFIED IDEOGRAPH-55AA */
#define SJISLIT_TABLE_喫(f) f("\x8b\x69", 0x8b69u)  /* U+55AB CJK UNIFIED IDEOGRAPH-55AB */
#define SJISLIT_TABLE_喬(f) f("\x8b\xaa", 0x8baau)  /* U+55AC CJK UNIFIED IDEOGRAPH-55AC */
#define SJISLIT_TABLE_單(f) f("\x9a\x64", 0x9a64u)  /* U+55AE CJK UNIFIED IDEOGRAPH-55AE */
#define SJISLIT_TABLE_喰(f) f("\x8b\xf2", 0x8bf2u)  /* U+55B0 CJK UNIFIED IDEOGRAPH-55B0 */
#define SJISLIT_TABLE_営(f) f("\x89\x63", 0x8963u)  /* U+55B6 CJK UNIFIED IDEOGRAPH-55B6 */
#define SJISLIT_TABLE_嗄(f) f("\x9a\x6d", 0x9a6du)  /* U+55C4 CJK UNIFIED IDEOGRAPH-55C4 */
#define SJISLIT_TABLE_嗅(f) f("\x9a\x6b", 0x9a6bu)  /* U+55C5 CJK UNIFIED IDEOGRAPH-55C5 */
#define SJISLIT_TABLE_嗇(f) f("\x9a\xa5", 0x9aa5u)  /* U+55C7 CJK UNIFIED IDEOGRAPH-55C7 */
#define SJISLIT_TABLE_嗔(f) f("\x9a\x70", 0x9a70u)  /* U+55D4 CJK UNIFIED IDEOGRAPH-55D4 */
#define SJISLIT_TABLE_嗚(f) f("\x9a\x6a", 0x9a6au)  /* U+55DA CJK UNIFIED IDEOGRAPH-55DA */
#define SJISLIT_TABLE_嗜(f) f("\x9a\x6e", 0x9a6eu)  /* U+55DC CJK UNIFIED IDEOGRAPH-55DC */
#define SJISLIT_TABLE_嗟(f) f("\x9a\x6c", 0x9a6cu)  /* U+55DF CJK UNIFIED IDEOGRAPH-55DF */
#define SJISLIT_TABLE_嗣(f) f("\x8e\x6b", 0x8e6bu)  /* U+55E3 CJK UNIFIED IDEOGRAPH-55E3 */
#define SJISLIT_TABLE_嗤(f) f("\x9a\x6f", 0x9a6fu)  /* U+55E4 CJK UNIFIED IDEOGRAPH-55E4 */
#define SJISLIT_TABLE_嗷(f) f("\x9a\x72", 0x9a72u)  /* U+55F7 CJK UNIFIED IDEOGRAPH-55F7 */
#define SJISLIT_TABLE_嗹(f) f("\x9a\x77", 0x9a77u)  /* U+55F9 CJK UNIFIED IDEOGRAPH-55F9 */
#define SJISLIT_TABLE_嗽(f) f("\x9a\x75", 0x9a75u)  /* U+55FD CJK UNIFIED IDEOGRAPH-55FD */
#define SJISLIT_TABLE_嗾(f) f("\x9a\x74", 0x9a74u)  /* U+55FE CJK UNIFIED IDEOGRAPH-55FE */
#define SJISLIT_TABLE_嘆(f) f("\x92\x51", 0x9251u)  /* U+5606 CJK UNIFIED IDEOGRAPH-5606 */
#define SJISLIT_TABLE_嘉(f) f("\x89\xc3", 0x89c3u)  /* U+5609 CJK UNIFIED IDEOGRAPH-5609 */
#define SJISLIT_TABLE_嘔(f) f("\x9a\x71", 0x9a71u)  /* U+5614 CJK UNIFIED IDEOGRAPH-5614 */
#define SJISLIT_TABLE_嘖(f) f("\x9a\x73", 0x9a73u)  /* U+5616 CJK UNIFIED IDEOGRAPH-5616 */
#define SJISLIT_TABLE_嘗(f) f("\x8f\xa6", 0x8fa6u)  /* U+5617 CJK UNIFIED IDEOGRAPH-5617 */
#define SJISLIT_TABLE_嘘(f) f("\x89\x52", 0x8952u)  /* U+5618 CJK UNIFIED IDEOGRAPH-5618 */
#define SJISLIT_TABLE_嘛(f) f("\x9a\x76", 0x9a76u)  /* U+561B CJK UNIFIED IDEOGRAPH-561B */
#define SJISLIT_TABLE_嘩(f) f("\x89\xdc", 0x89dcu)  /* U+5629 CJK UNIFIED IDEOGRAPH-5629 */
#define SJISLIT_TABLE_嘯(f) f("\x9a\x82", 0x9a82u)  /* U+562F CJK UNIFIED IDEOGRAPH-562F */
#define SJISLIT_TABLE_嘱(f) f("\x8f\xfa", 0x8ffau)  /* U+5631 CJK UNIFIED IDEOGRAPH-5631 */
#define SJISLIT_TABLE_嘲(f) f("\x9a\x7d", 0x9a7du)  /* U+5632 CJK UNIFIED IDEOGRAPH-5632 */
#define SJISLIT_TABLE_嘴(f) f("\x9a\x7b", 0x9a7bu)  /* U+5634 CJK UNIFIED IDEOGRAPH-5634 */
#define SJISLIT_TABLE_嘶(f) f("\x9a\x7c", 0x9a7cu)  /* U+5636 CJK UNIFIED IDEOGRAPH-5636 */
#define SJISLIT_TABLE_嘸(f) f("\x9a\x7e", 0x9a7eu)  /* U+5638 CJK UNIFIED IDEOGRAPH-5638 */
#define SJISLIT_TABLE_噂(f) f("\x89\x5c", 0x895cu)  /* U+5642 CJK UNIFIED IDEOGRAPH-5642 */
#define SJISLIT_TABLE_噌(f) f("\x91\x58", 0x9158u)  /* U+564C CJK UNIFIED IDEOGRAPH-564C */
#define SJISLIT_TABLE_噎(f) f("\x9a\x78", 0x9a78u)  /* U+564E CJK UNIFIED IDEOGRAPH-564E */
#define SJISLIT_TABLE_噐(f) f("\x9a\x79", 0x9a79u)  /* U+5650 CJK UNIFIED IDEOGRAPH-5650 */
#define SJISLIT_TABLE_噛(f) f("\x8a\x9a", 0x8a9au)  /* U+565B CJK UNIFIED IDEOGRAPH-565B */
#define SJISLIT_TABLE_噤(f) f("\x9a\x81", 0x9a81u)  /* U+5664 CJK UNIFIED IDEOGRAPH-5664 */
#define SJISLIT_TABLE_器(f) f("\x8a\xed", 0x8aedu)  /* U+5668 CJK UNIFIED IDEOGRAPH-5668 */
#define SJISLIT_TABLE_噪(f) f("\x9a\x84", 0x9a84u)  /* U+566A CJK UNIFIED IDEOGRAPH-566A */
#define SJISLIT_TABLE_噫(f) f("\x9a\x80", 0x9a80u)  /* U+566B CJK UNIFIED IDEOGRAPH-566B */
#define SJISLIT_TABLE_噬(f) f("\x9a\x83", 0x9a83u)  /* U+566C CJK UNIFIED IDEOGRAPH-566C */
#define SJISLIT_TABLE_噴(f) f("\x95\xac", 0x95acu)  /* U+5674 CJK UNIFIED IDEOGRAPH-5674 */
#define SJISLIT_TABLE_噸(f) f("\x93\xd3", 0x93d3u)  /* U+5678 CJK UNIFIED IDEOGRAPH-5678 */
#define SJISLIT_TABLE_噺(f) f("\x94\xb6", 0x94b6u)  /* U+567A CJK UNIFIED IDEOGRAPH-567A */
#define SJISLIT_TABLE_嚀(f) f("\x9a\x86", 0x9a86u)  /* U+5680 CJK UNIFIED IDEOGRAPH-5680 */
#define SJISLIT_TABLE_嚆(f) f("\x9a\x85", 0x9a85u)  /* U+5686 CJK UNIFIED IDEOGRAPH-5686 */
#define SJISLIT_TABLE_嚇(f) f("\x8a\x64", 0x8a64u)  /* U+5687 CJK UNIFIED IDEOGRAPH-5687 */
#define SJISLIT_TABLE_嚊(f) f("\x9a\x87", 0x9a87u)  /* U+568A CJK UNIFIED IDEOGRAPH-568A */
#define SJISLIT_TABLE_嚏(f) f("\x9a\x8a", 0x9a8au)  /* U+568F CJK UNIFIED IDEOGRAPH-568F */
#define SJISLIT_TABLE_嚔(f) f("\x9a\x89", 0x9a89u)  /* U+5694 CJK UNIFIED IDEOGRAPH-5694 */
#define SJISLIT_TABLE_嚠(f) f("\x9a\x88", 0x9a88u)  /* U+56A0 CJK UNIFIED IDEOGRAPH-56A0 */
#define SJISLIT_TABLE_嚢(f) f("\x94\x58", 0x9458u)  /* U+56A2 CJK UNIFIED IDEOGRAPH-56A2 */
#define SJISLIT_TABLE_嚥(f) f("\x9a\x8b", 0x9a8bu)  /* U+56A5 CJK UNIFIED IDEOGRAPH-56A5 */
#define SJISLIT_TABLE_嚮(f) f("\x9a\x8c", 0x9a8cu)  /* U+56AE CJK UNIFIED IDEOGRAPH-56AE */
#define SJISLIT_TABLE_嚴(f) f("\x9a\x8e", 0x9a8eu)  /* U+56B4 CJK UNIFIED IDEOGRAPH-56B4 */
#define SJISLIT_TABLE_嚶(f) f("\x9a\x8d", 0x9a8du)  /* U+56B6 CJK UNIFIED IDEOGRAPH-56B6 */
#define SJISLIT_TABLE_嚼(f) f("\x9a\x90", 0x9a90u)  /* U+56BC CJK UNIFIED IDEOGRAPH-56BC */
#define SJISLIT_TABLE_囀(f) f("\x9a\x93", 0x9a93u)  /* U+56C0 CJK UNIFIED IDEOGRAPH-56C0 */
#define SJISLIT_TABLE_囁(f) f("\x9a\x91", 0x9a91u)  /* U+56C1 CJK UNIFIED IDEOGRAPH-56C1 */
#define SJISLIT_TABLE_囂(f) f("\x9a\x8f", 0x9a8fu)  /* U+56C2 CJK UNIFIED IDEOGRAPH-56C2 */
#define SJISLIT_TABLE_囃(f) f("\x9a\x92", 0x9a92u)  /* U+56C3 CJK UNIFIED IDEOGRAPH-56C3 */
#define SJISLIT_TABLE_囈(f) f("\x9a\x94", 0x9a94u)  /* U+56C8 CJK UNIFIED IDEOGRAPH-56C8 */
#define SJISLIT_TABLE_囎(f) f("\x9a\x95", 0x9a95u)  /* U+56CE CJK UNIFIED IDEOGRAPH-56CE */
#define SJISLIT_TABLE_囑(f) f("\x9a\x96", 0x9a96u)  /* U+56D1 CJK UNIFIED IDEOGRAPH-56D1 */
#define SJISLIT_TABLE_囓(f) f("\x9a\x97", 0x9a97u)  /* U+56D3 CJK UNIFIED IDEOGRAPH-56D3 */
#define SJISLIT_TABLE_囗(f) f("\x9a\x98", 0x9a98u)  /* U+56D7 CJK UNIFIED IDEOGRAPH-56D7 */
#define SJISLIT_TABLE_囘(f) f("\x99\x64", 0x9964u)  /* U+56D8 CJK UNIFIED IDEOGRAPH-56D8 */
#define SJISLIT_TABLE_囚(f) f("\x8e\xfa", 0x8efau)  /* U+56DA CJK UNIFIED IDEOGRAPH-56DA */
#define SJISLIT_TABLE_四(f) f("\x8e\x6c", 0x8e6cu)  /* U+56DB CJK UNIFIED IDEOGRAPH-56DB */
#define SJISLIT_TABLE_回(f) f("\x89\xf1", 0x89f1u)  /* U+56DE CJK UNIFIED IDEOGRAPH-56DE */
#define SJISLIT_TABLE_因(f) f("\x88\xf6", 0x88f6u)  /* U+56E0 CJK UNIFIED IDEOGRAPH-56E0 */
#define SJISLIT_TABLE_団(f) f("\x92\x63", 0x9263u)  /* U+56E3 CJK UNIFIED IDEOGRAPH-56E3 */
#define SJISLIT_TABLE_囮(f) f("\x9a\x99", 0x9a99u)  /* U+56EE CJK UNIFIED IDEOGRAPH-56EE */
#define SJISLIT_TABLE_困(f) f("\x8d\xa2", 0x8da2u)  /* U+56F0 CJK UNIFIED IDEOGRAPH-56F0 */
#define SJISLIT_TABLE_囲(f) f("\x88\xcd", 0x88cdu)  /* U+56F2 CJK UNIFIED IDEOGRAPH-56F2 */
#define SJISLIT_TABLE_図(f) f("\x90\x7d", 0x907du)  /* U+56F3 CJK UNIFIED IDEOGRAPH-56F3 */
#define SJISLIT_TABLE_囹(f) f("\x9a\x9a", 0x9a9au)  /* U+56F9 CJK UNIFIED IDEOGRAPH-56F9 */
#define SJISLIT_TABLE_固(f) f("\x8c\xc5", 0x8cc5u)  /* U+56FA CJK UNIFIED IDEOGRAPH-56FA */
#define SJISLIT_TABLE_国(f) f("\x8d\x91", 0x8d91u)  /* U+56FD CJK UNIFIED IDEOGRAPH-56FD */
#define SJISLIT_TABLE_囿(f) f("\x9a\x9c", 0x9a9cu)  /* U+56FF CJK UNIFIED IDEOGRAPH-56FF */
#define SJISLIT_TABLE_圀(f) f("\x9a\x9b", 0x9a9bu)  /* U+5700 CJK UNIFIED IDEOGRAPH-5700 */
#define SJISLIT_TABLE_圃(f) f("\x95\xde", 0x95deu)  /* U+5703 CJK UNIFIED IDEOGRAPH-5703 */
#define SJISLIT_TABLE_圄(f) f("\x9a\x9d", 0x9a9du)  /* U+5704 CJK UNIFIED IDEOGRAPH-5704 */
#define SJISLIT_TABLE_圈(f) f("\x9a\x9f", 0x9a9fu)  /* U+5708 CJK UNIFIED IDEOGRAPH-5708 */
#define SJISLIT_TABLE_圉(f) f("\x9a\x9e", 0x9a9eu)  /* U+5709 CJK UNIFIED IDEOGRAPH-5709 */
#define SJISLIT_TABLE_國(f) f("\x9a\xa0", 0x9aa0u)  /* U+570B CJK UNIFIED IDEOGRAPH-570B */
#define SJISLIT_TABLE_圍(f) f("\x9a\xa1", 0x9aa1u)  /* U+570D CJK UNIFIED IDEOGRAPH-570D */
#define SJISLIT_TABLE_圏(f) f("\x8c\x97", 0x8c97u)  /* U+570F CJK UNIFIED IDEOGRAPH-570F */
#define SJISLIT_TABLE_園(f) f("\x89\x80", 0x8980u)  /* U+5712 CJK UNIFIED IDEOGRAPH-5712 */
#define SJISLIT_TABLE_圓(f) f("\x9a\xa2", 0x9aa2u)  /* U+5713 CJK UNIFIED IDEOGRAPH-5713 */
#define SJISLIT_TABLE_圖(f) f("\x9a\xa4", 0x9aa4u)  /* U+5716 CJK UNIFIED IDEOGRAPH-5716 */
#define SJISLIT_TABLE_團(f) f("\x9a\xa3", 0x9aa3u)  /* U+5718 CJK UNIFIED IDEOGRAPH-5718 */
#define SJISLIT_TABLE_圜(f) f("\x9a\xa6", 0x9aa6u)  /* U+571C CJK UNIFIED IDEOGRAPH-571C */
#define SJISLIT_TABLE_土(f) f("\x93\x79", 0x9379u)  /* U+571F CJK UNIFIED IDEOGRAPH-571F */
#define SJISLIT_TABLE_圦(f) f("\x9a\xa7", 0x9aa7u)  /* U+5726 CJK UNIFIED IDEOGRAPH-5726 */
#define SJISLIT_TABLE_圧(f) f("\x88\xb3", 0x88b3u)  /* U+5727 CJK UNIFIED IDEOGRAPH-5727 */
#define SJISLIT_TABLE_在(f) f("\x8d\xdd", 0x8dddu)  /* U+5728 CJK UNIFIED IDEOGRAPH-5728 */
#define SJISLIT_TABLE_圭(f) f("\x8c\x5c", 0x8c5cu)  /* U+572D CJK UNIFIED IDEOGRAPH-572D */
#define SJISLIT_TABLE_地(f) f("\x92\x6e", 0x926eu)  /* U+5730 CJK UNIFIED IDEOGRAPH-5730 */
#define SJISLIT_TABLE_圷(f) f("\x9a\xa8", 0x9aa8u)  /* U+5737 CJK UNIFIED IDEOGRAPH-5737 */
#define SJISLIT_TABLE_圸(f) f("\x9a\xa9", 0x9aa9u)  /* U+5738 CJK UNIFIED IDEOGRAPH-5738 */
#define SJISLIT_TABLE_圻(f) f("\x9a\xab", 0x9aabu)  /* U+573B CJK UNIFIED IDEOGRAPH-573B */
#define SJISLIT_TABLE_址(f) f("\x9a\xac", 0x9aacu)  /* U+5740 CJK UNIFIED IDEOGRAPH-5740 */
#define SJISLIT_TABLE_坂(f) f("\x8d\xe2", 0x8de2u)  /* U+5742 CJK UNIFIED IDEOGRAPH-5742 */
#define SJISLIT_TABLE_均(f) f("\x8b\xcf", 0x8bcfu)  /* U+5747 CJK UNIFIED IDEOGRAPH-5747 */
#define SJISLIT_TABLE_坊(f) f("\x96\x56", 0x9656u)  /* U+574A CJK UNIFIED IDEOGRAPH-574A */
#define SJISLIT_TABLE_坎(f) f("\x9a\xaa", 0x9aaau)  /* U+574E CJK UNIFIED IDEOGRAPH-574E */
#define SJISLIT_TABLE_坏(f) f("\x9a\xad", 0x9aadu)  /* U+574F CJK UNIFIED IDEOGRAPH-574F */
#define SJISLIT_TABLE_坐(f) f("\x8d\xbf", 0x8dbfu)  /* U+5750 CJK UNIFIED IDEOGRAPH-5750 */
#define SJISLIT_TABLE_坑(f) f("\x8d\x42", 0x8d42u)  /* U+5751 CJK UNIFIED IDEOGRAPH-5751 */
#define SJISLIT_TABLE_坙(f) f("\xed\x79", 0xed79u)  /* U+5759 CJK UNIFIED IDEOGRAPH-5759 */
#define SJISLIT_TABLE_坡(f) f("\x9a\xb1", 0x9ab1u)  /* U+5761 CJK UNIFIED IDEOGRAPH-5761 */
#define SJISLIT_TABLE_坤(f) f("\x8d\xa3", 0x8da3u)  /* U+5764 CJK UNIFIED IDEOGRAPH-5764 */
#define SJISLIT_TABLE_坥(f) f("\xed\x7a", 0xed7au)  /* U+5765 CJK UNIFIED IDEOGRAPH-5765 */
#define SJISLIT_TABLE_坦(f) f("\x92\x52", 0x9252u)  /* U+5766 CJK UNIFIED IDEOGRAPH-5766 */
#define SJISLIT_TABLE_坩(f) f("\x9a\xae", 0x9aaeu)  /* U+5769 CJK UNIFIED IDEOGRAPH-5769 */
#define SJISLIT_TABLE_坪(f) f("\x92\xd8", 0x92d8u)  /* U+576A CJK UNIFIED IDEOGRAPH-576A */
#define SJISLIT_TABLE_坿(f) f("\x9a\xb2", 0x9ab2u)  /* U+577F CJK UNIFIED IDEOGRAPH-577F */
#define SJISLIT_TABLE_垂(f) f("\x90\x82", 0x9082u)  /* U+5782 CJK UNIFIED IDEOGRAPH-5782 */
#define SJISLIT_TABLE_垈(f) f("\x9a\xb0", 0x9ab0u)  /* U+5788 CJK UNIFIED IDEOGRAPH-5788 */
#define SJISLIT_TABLE_垉(f) f("\x9a\xb3", 0x9ab3u)  /* U+5789 CJK UNIFIED IDEOGRAPH-5789 */
#define SJISLIT_TABLE_型(f) f("\x8c\x5e", 0x8c5eu)  /* U+578B CJK UNIFIED IDEOGRAPH-578B */
#define SJISLIT_TABLE_垓(f) f("\x9a\xb4", 0x9ab4u)  /* U+5793 CJK UNIFIED IDEOGRAPH-5793 */
#define SJISLIT_TABLE_垠(f) f("\x9a\xb5", 0x9ab5u)  /* U+57A0 CJK UNIFIED IDEOGRAPH-57A0 */
#define SJISLIT_TABLE_垢(f) f("\x8d\x43", 0x8d43u)  /* U+57A2 CJK UNIFIED IDEOGRAPH-57A2 */
#define SJISLIT_TABLE_垣(f) f("\x8a\x5f", 0x8a5fu)  /* U+57A3 CJK UNIFIED IDEOGRAPH-57A3 */
#define SJISLIT_TABLE_垤(f) f("\x9a\xb7", 0x9ab7u)  /* U+57A4 CJK UNIFIED IDEOGRAPH-57A4 */
#define SJISLIT_TABLE_垪(f) f("\x9a\xb8", 0x9ab8u)  /* U+57AA CJK UNIFIED IDEOGRAPH-57AA */
#define SJISLIT_TABLE_垬(f) f("\xed\x7b", 0xed7bu)  /* U+57AC CJK UNIFIED IDEOGRAPH-57AC */
#define SJISLIT_TABLE_垰(f) f("\x9a\xb9", 0x9ab9u)  /* U+57B0 CJK UNIFIED IDEOGRAPH-57B0 */
#define SJISLIT_TABLE_垳(f) f("\x9a\xb6", 0x9ab6u)  /* U+57B3 CJK UNIFIED IDEOGRAPH-57B3 */
#define SJISLIT_TABLE_埀(f) f("\x9a\xaf", 0x9aafu)  /* U+57C0 CJK UNIFIED IDEOGRAPH-57C0 */
#define SJISLIT_TABLE_埃(f) f("\x9a\xba", 0x9abau)  /* U+57C3 CJK UNIFIED IDEOGRAPH-57C3 */
#define SJISLIT_TABLE_埆(f) f("\x9a\xbb", 0x9abbu)  /* U+57C6 CJK UNIFIED IDEOGRAPH-57C6 */
#define SJISLIT_TABLE_埇(f) f("\xed\x7d", 0xed7du)  /* U+57C7 CJK UNIFIED IDEOGRAPH-57C7 */
#define SJISLIT_TABLE_埈(f) f("\xed\x7c", 0xed7cu)  /* U+57C8 CJK UNIFIED IDEOGRAPH-57C8 */
#define SJISLIT_TABLE_埋(f) f("\x96\x84", 0x9684u)  /* U+57CB CJK UNIFIED IDEOGRAPH-57CB */
#define SJISLIT_TABLE_城(f) f("\x8f\xe9", 0x8fe9u)  /* U+57CE CJK UNIFIED IDEOGRAPH-57CE */
#define SJISLIT_TABLE_埒(f) f("\x9a\xbd", 0x9abdu)  /* U+57D2 CJK UNIFIED IDEOGRAPH-57D2 */
#define SJISLIT_TABLE_埓(f) f("\x9a\xbe", 0x9abeu)  /* U+57D3 CJK UNIFIED IDEOGRAPH-57D3 */
#define SJISLIT_TABLE_埔(f) f("\x9a\xbc", 0x9abcu)  /* U+57D4 CJK UNIFIED IDEOGRAPH-57D4 */
#define SJISLIT_TABLE_埖(f) f("\x9a\xc0", 0x9ac0u)  /* U+57D6 CJK UNIFIED IDEOGRAPH-57D6 */
#define SJISLIT_TABLE_埜(f) f("\x94\x57", 0x9457u)  /* U+57DC CJK UNIFIED IDEOGRAPH-57DC */
#define SJISLIT_TABLE_域(f) f("\x88\xe6", 0x88e6u)  /* U+57DF CJK UNIFIED IDEOGRAPH-57DF */
#define SJISLIT_TABLE_埠(f) f("\x95\x75", 0x9575u)  /* U+57E0 CJK UNIFIED IDEOGRAPH-57E0 */
#define SJISLIT_TABLE_埣(f) f("\x9a\xc1", 0x9ac1u)  /* U+57E3 CJK UNIFIED IDEOGRAPH-57E3 */
#define SJISLIT_TABLE_埴(f) f("\x8f\xfb", 0x8ffbu)  /* U+57F4 CJK UNIFIED IDEOGRAPH-57F4 */
#define SJISLIT_TABLE_執(f) f("\x8e\xb7", 0x8eb7u)  /* U+57F7 CJK UNIFIED IDEOGRAPH-57F7 */
#define SJISLIT_TABLE_培(f) f("\x94\x7c", 0x947cu)  /* U+57F9 CJK UNIFIED IDEOGRAPH-57F9 */
#define SJISLIT_TABLE_基(f) f("\x8a\xee", 0x8aeeu)  /* U+57FA CJK UNIFIED IDEOGRAPH-57FA */
#define SJISLIT_TABLE_埼(f) f("\x8d\xe9", 0x8de9u)  /* U+57FC CJK UNIFIED IDEOGRAPH-57FC */
#define SJISLIT_TABLE_堀(f) f("\x96\x78", 0x9678u)  /* U+5800 CJK UNIFIED IDEOGRAPH-5800 */
#define SJISLIT_TABLE_堂(f) f("\x93\xb0", 0x93b0u)  /* U+5802 CJK UNIFIED IDEOGRAPH-5802 */
#define SJISLIT_TABLE_堅(f) f("\x8c\x98", 0x8c98u)  /* U+5805 CJK UNIFIED IDEOGRAPH-5805 */
#define SJISLIT_TABLE_堆(f) f("\x91\xcd", 0x91cdu)  /* U+5806 CJK UNIFIED IDEOGRAPH-5806 */
#define SJISLIT_TABLE_堊(f) f("\x9a\xbf", 0x9abfu)  /* U+580A CJK UNIFIED IDEOGRAPH-580A */
#define SJISLIT_TABLE_堋(f) f("\x9a\xc2", 0x9ac2u)  /* U+580B CJK UNIFIED IDEOGRAPH-580B */
#define SJISLIT_TABLE_堕(f) f("\x91\xc2", 0x91c2u)  /* U+5815 CJK UNIFIED IDEOGRAPH-5815 */
#define SJISLIT_TABLE_堙(f) f("\x9a\xc3", 0x9ac3u)  /* U+5819 CJK UNIFIED IDEOGRAPH-5819 */
#define SJISLIT_TABLE_堝(f) f("\x9a\xc4", 0x9ac4u)  /* U+581D CJK UNIFIED IDEOGRAPH-581D */
#define SJISLIT_TABLE_堡(f) f("\x9a\xc6", 0x9ac6u)  /* U+5821 CJK UNIFIED IDEOGRAPH-5821 */
#define SJISLIT_TABLE_堤(f) f("\x92\xe7", 0x92e7u)  /* U+5824 CJK UNIFIED IDEOGRAPH-5824 */
#define SJISLIT_TABLE_堪(f) f("\x8a\xac", 0x8aacu)  /* U+582A CJK UNIFIED IDEOGRAPH-582A */
#define SJISLIT_TABLE_堯(f) f("\xea\x9f", 0xea9fu)  /* U+582F CJK UNIFIED IDEOGRAPH-582F */
#define SJISLIT_TABLE_堰(f) f("\x89\x81", 0x8981u)  /* U+5830 CJK UNIFIED IDEOGRAPH-5830 */
#define SJISLIT_TABLE_報(f) f("\x95\xf1", 0x95f1u)  /* U+5831 CJK UNIFIED IDEOGRAPH-5831 */
#define SJISLIT_TABLE_場(f) f("\x8f\xea", 0x8feau)  /* U+5834 CJK UNIFIED IDEOGRAPH-5834 */
#define SJISLIT_TABLE_堵(f) f("\x93\x67", 0x9367u)  /* U+5835 CJK UNIFIED IDEOGRAPH-5835 */
#define SJISLIT_TABLE_堺(f) f("\x8d\xe4", 0x8de4u)  /* U+583A CJK UNIFIED IDEOGRAPH-583A */
#define SJISLIT_TABLE_堽(f) f("\x9a\xcc", 0x9accu)  /* U+583D CJK UNIFIED IDEOGRAPH-583D */
#define SJISLIT_TABLE_塀(f) f("\x95\xbb", 0x95bbu)  /* U+5840 CJK UNIFIED IDEOGRAPH-5840 */
#define SJISLIT_TABLE_塁(f) f("\x97\xdb", 0x97dbu)  /* U+5841 CJK UNIFIED IDEOGRAPH-5841 */
#define SJISLIT_TABLE_塊(f) f("\x89\xf2", 0x89f2u)  /* U+584A CJK UNIFIED IDEOGRAPH-584A */
#define SJISLIT_TABLE_塋(f) f("\x9a\xc8", 0x9ac8u)  /* U+584B CJK UNIFIED IDEOGRAPH-584B */
#define SJISLIT_TABLE_塑(f) f("\x91\x59", 0x9159u)  /* U+5851 CJK UNIFIED IDEOGRAPH-5851 */
#define SJISLIT_TABLE_塒(f) f("\x9a\xcb", 0x9acbu)  /* U+5852 CJK UNIFIED IDEOGRAPH-5852 */
#define SJISLIT_TABLE_塔(f) f("\x93\x83", 0x9383u)  /* U+5854 CJK UNIFIED IDEOGRAPH-5854 */
#define SJISLIT_TABLE_塗(f) f("\x93\x68", 0x9368u)  /* U+5857 CJK UNIFIED IDEOGRAPH-5857 */
#define SJISLIT_TABLE_塘(f) f("\x93\x84", 0x9384u)  /* U+5858 CJK UNIFIED IDEOGRAPH-5858 */
#define SJISLIT_TABLE_塙(f) f("\x94\xb7", 0x94b7u)  /* U+5859 CJK UNIFIED IDEOGRAPH-5859 */
#define SJISLIT_TABLE_塚(f) f("\x92\xcb", 0x92cbu)  /* U+585A CJK UNIFIED IDEOGRAPH-585A */
#define SJISLIT_TABLE_塞(f) f("\x8d\xc7", 0x8dc7u)  /* U+585E CJK UNIFIED IDEOGRAPH-585E */
#define SJISLIT_TABLE_塢(f) f("\x9a\xc7", 0x9ac7u)  /* U+5862 CJK UNIFIED IDEOGRAPH-5862 */
#define SJISLIT_TABLE_塩(f) f("\x89\x96", 0x8996u)  /* U+5869 CJK UNIFIED IDEOGRAPH-5869 */
#define SJISLIT_TABLE_填(f) f("\x93\x55", 0x9355u)  /* U+586B CJK UNIFIED IDEOGRAPH-586B */
#define SJISLIT_TABLE_塰(f) f("\x9a\xc9", 0x9ac9u)  /* U+5870 CJK UNIFIED IDEOGRAPH-5870 */
#define SJISLIT_TABLE_塲(f) f("\x9a\xc5", 0x9ac5u)  /* U+5872 CJK UNIFIED IDEOGRAPH-5872 */
#define SJISLIT_TABLE_塵(f) f("\x90\x6f", 0x906fu)  /* U+5875 CJK UNIFIED IDEOGRAPH-5875 */
#define SJISLIT_TABLE_塹(f) f("\x9a\xcd", 0x9acdu)  /* U+5879 CJK UNIFIED IDEOGRAPH-5879 */
#define SJISLIT_TABLE_塾(f) f("\x8f\x6d", 0x8f6du)  /* U+587E CJK UNIFIED IDEOGRAPH-587E */
#define SJISLIT_TABLE_境(f) f("\x8b\xab", 0x8babu)  /* U+5883 CJK UNIFIED IDEOGRAPH-5883 */
#define SJISLIT_TABLE_墅(f) f("\x9a\xce", 0x9aceu)  /* U+5885 CJK UNIFIED IDEOGRAPH-5885 */
#define SJISLIT_TABLE_墓(f) f("\x95\xe6", 0x95e6u)  /* U+5893 CJK UNIFIED IDEOGRAPH-5893 */
#define SJISLIT_TABLE_増(f) f("\x91\x9d", 0x919du)  /* U+5897 CJK UNIFIED IDEOGRAPH-5897 */
#define SJISLIT_TABLE_墜(f) f("\x92\xc4", 0x92c4u)  /* U+589C CJK UNIFIED IDEOGRAPH-589C */
#define SJISLIT_TABLE_增(f) f("\xed\x81", 0xed81u)  /* U+589E CJK UNIFIED IDEOGRAPH-589E */
#define SJISLIT_TABLE_墟(f) f("\x9a\xd0", 0x9ad0u)  /* U+589F CJK UNIFIED IDEOGRAPH-589F */
#define SJISLIT_TABLE_墨(f) f("\x96\x6e", 0x966eu)  /* U+58A8 CJK UNIFIED IDEOGRAPH-58A8 */
#define SJISLIT_TABLE_墫(f) f("\x9a\xd1", 0x9ad1u)  /* U+58AB CJK UNIFIED IDEOGRAPH-58AB */
#define SJISLIT_TABLE_墮(f) f("\x9a\xd6", 0x9ad6u)  /* U+58AE CJK UNIFIED IDEOGRAPH-58AE */
#define SJISLIT_TABLE_墲(f) f("\xed\x82", 0xed82u)  /* U+58B2 CJK UNIFIED IDEOGRAPH-58B2 */
#define SJISLIT_TABLE_墳(f) f("\x95\xad", 0x95adu)  /* U+58B3 CJK UNIFIED IDEOGRAPH-58B3 */
#define SJISLIT_TABLE_墸(f) f("\x9a\xd5", 0x9ad5u)  /* U+58B8 CJK UNIFIED IDEOGRAPH-58B8 */
#define SJISLIT_TABLE_墹(f) f("\x9a\xcf", 0x9acfu)  /* U+58B9 CJK UNIFIED IDEOGRAPH-58B9 */
#define SJISLIT_TABLE_墺(f) f("\x9a\xd2", 0x9ad2u)  /* U+58BA CJK UNIFIED IDEOGRAPH-58BA */
#define SJISLIT_TABLE_墻(f) f("\x9a\xd4", 0x9ad4u)  /* U+58BB CJK UNIFIED IDEOGRAPH-58BB */
#define SJISLIT_TABLE_墾(f) f("\x8d\xa4", 0x8da4u)  /* U+58BE CJK UNIFIED IDEOGRAPH-58BE */
#define SJISLIT_TABLE_壁(f) f("\x95\xc7", 0x95c7u)  /* U+58C1 CJK UNIFIED IDEOGRAPH-58C1 */
#define SJISLIT_TABLE_壅(f) f("\x9a\xd7", 0x9ad7u)  /* U+58C5 CJK UNIFIED IDEOGRAPH-58C5 */
#define SJISLIT_TABLE_壇(f) f("\x92\x64", 0x9264u)  /* U+58C7 CJK UNIFIED IDEOGRAPH-58C7 */
#define SJISLIT_TABLE_壊(f) f("\x89\xf3", 0x89f3u)  /* U+58CA CJK UNIFIED IDEOGRAPH-58CA */
#define SJISLIT_TABLE_壌(f) f("\x8f\xeb", 0x8febu)  /* U+58CC CJK UNIFIED IDEOGRAPH-58CC */
#define SJISLIT_TABLE_壑(f) f("\x9a\xd9", 0x9ad9u)  /* U+58D1 CJK UNIFIED IDEOGRAPH-58D1 */
#define SJISLIT_TABLE_壓(f) f("\x9a\xd8", 0x9ad8u)  /* U+58D3 CJK UNIFIED IDEOGRAPH-58D3 */
#define SJISLIT_TABLE_壕(f) f("\x8d\x88", 0x8d88u)  /* U+58D5 CJK UNIFIED IDEOGRAPH-58D5 */
#define SJISLIT_TABLE_壗(f) f("\x9a\xda", 0x9adau)  /* U+58D7 CJK UNIFIED IDEOGRAPH-58D7 */
#define SJISLIT_TABLE_壘(f) f("\x9a\xdc", 0x9adcu)  /* U+58D8 CJK UNIFIED IDEOGRAPH-58D8 */
#define SJISLIT_TABLE_壙(f) f("\x9a\xdb", 0x9adbu)  /* U+58D9 CJK UNIFIED IDEOGRAPH-58D9 */
#define SJISLIT_TABLE_壜(f) f("\x9a\xde", 0x9adeu)  /* U+58DC CJK UNIFIED IDEOGRAPH-58DC */
#define SJISLIT_TABLE_壞(f) f("\x9a\xd3", 0x9ad3u)  /* U+58DE CJK UNIFIED IDEOGRAPH-58DE */
#define SJISLIT_TABLE_壟(f) f("\x9a\xe0", 0x9ae0u)  /* U+58DF CJK UNIFIED IDEOGRAPH-58DF */
#define SJISLIT_TABLE_壤(f) f("\x9a\xdf", 0x9adfu)  /* U+58E4 CJK UNIFIED IDEOGRAPH-58E4 */
#define SJISLIT_TABLE_壥(f) f("\x9a\xdd", 0x9addu)  /* U+58E5 CJK UNIFIED IDEOGRAPH-58E5 */
#define SJISLIT_TABLE_士(f) f("\x8e\x6d", 0x8e6du)  /* U+58EB CJK UNIFIED IDEOGRAPH-58EB */
#define SJISLIT_TABLE_壬(f) f("\x90\x70", 0x9070u)  /* U+58EC CJK UNIFIED IDEOGRAPH-58EC */
#define SJISLIT_TABLE_壮(f) f("\x91\x73", 0x9173u)  /* U+58EE CJK UNIFIED IDEOGRAPH-58EE */
#define SJISLIT_TABLE_壯(f) f("\x9a\xe1", 0x9ae1u)  /* U+58EF CJK UNIFIED IDEOGRAPH-58EF */
#define SJISLIT_TABLE_声(f) f("\x90\xba", 0x90bau)  /* U+58F0 CJK UNIFIED IDEOGRAPH-58F0 */
#define SJISLIT_TABLE_壱(f) f("\x88\xeb", 0x88ebu)  /* U+58F1 CJK UNIFIED IDEOGRAPH-58F1 */
#define SJISLIT_TABLE_売(f) f("\x94\x84", 0x9484u)  /* U+58F2 CJK UNIFIED IDEOGRAPH-58F2 */
#define SJISLIT_TABLE_壷(f) f("\x92\xd9", 0x92d9u)  /* U+58F7 CJK UNIFIED IDEOGRAPH-58F7 */
#define SJISLIT_TABLE_壹(f) f("\x9a\xe3", 0x9ae3u)  /* U+58F9 CJK UNIFIED IDEOGRAPH-58F9 */
#define SJISLIT_TABLE_壺(f) f("\x9a\xe2", 0x9ae2u)  /* U+58FA CJK UNIFIED IDEOGRAPH-58FA */
#define SJISLIT_TABLE_壻(f) f("\x9a\xe4", 0x9ae4u)  /* U+58FB CJK UNIFIED IDEOGRAPH-58FB */
#define SJISLIT_TABLE_壼(f) f("\x9a\xe5", 0x9ae5u)  /* U+58FC CJK UNIFIED IDEOGRAPH-58FC */
#define SJISLIT_TABLE_壽(f) f("\x9a\xe6", 0x9ae6u)  /* U+58FD CJK UNIFIED IDEOGRAPH-58FD */
#define SJISLIT_TABLE_夂(f) f("\x9a\xe7", 0x9ae7u)  /* U+5902 CJK UNIFIED IDEOGRAPH-5902 */
#define SJISLIT_TABLE_変(f) f("\x95\xcf", 0x95cfu)  /* U+5909 CJK UNIFIED IDEOGRAPH-5909 */
#define SJISLIT_TABLE_夊(f) f("\x9a\xe8", 0x9ae8u)  /* U+590A CJK UNIFIED IDEOGRAPH-590A */
#define SJISLIT_TABLE_夋(f) f("\xed\x83", 0xed83u)  /* U+590B CJK UNIFIED IDEOGRAPH-590B */
#define SJISLIT_TABLE_夏(f) f("\x89\xc4", 0x89c4u)  /* U+590F CJK UNIFIED IDEOGRAPH-590F */
#define SJISLIT_TABLE_夐(f) f("\x9a\xe9", 0x9ae9u)  /* U+5910 CJK UNIFIED IDEOGRAPH-5910 */
#define SJISLIT_TABLE_夕(f) f("\x97\x5b", 0x975bu)  /* U+5915 CJK UNIFIED IDEOGRAPH-5915 */
#define SJISLIT_TABLE_外(f) f("\x8a\x4f", 0x8a4fu)  /* U+5916 CJK UNIFIED IDEOGRAPH-5916 */
#define SJISLIT_TABLE_夘(f) f("\x99\xc7", 0x99c7u)  /* U+5918 CJK UNIFIED IDEOGRAPH-5918 */
#define SJISLIT_TABLE_夙(f) f("\x8f\x67", 0x8f67u)  /* U+5919 CJK UNIFIED IDEOGRAPH-5919 */
#define SJISLIT_TABLE_多(f) f("\x91\xbd", 0x91bdu)  /* U+591A CJK UNIFIED IDEOGRAPH-591A */
#define SJISLIT_TABLE_夛(f) f("\x9a\xea", 0x9aeau)  /* U+591B CJK UNIFIED IDEOGRAPH-591B */
#define SJISLIT_TABLE_夜(f) f("\x96\xe9", 0x96e9u)  /* U+591C CJK UNIFIED IDEOGRAPH-591C */
#define SJISLIT_TABLE_夢(f) f("\x96\xb2", 0x96b2u)  /* U+5922 CJK UNIFIED IDEOGRAPH-5922 */
#define SJISLIT_TABLE_夥(f) f("\x9a\xec", 0x9aecu)  /* U+5925 CJK UNIFIED IDEOGRAPH-5925 */
#define SJISLIT_TABLE_大(f) f("\x91\xe5", 0x91e5u)  /* U+5927 CJK UNIFIED IDEOGRAPH-5927 */
#define SJISLIT_TABLE_天(f) f("\x93\x56", 0x9356u)  /* U+5929 CJK UNIFIED IDEOGRAPH-5929 */
#define SJISLIT_TABLE_太(f) f("\x91\xbe", 0x91beu)  /* U+592A CJK UNIFIED IDEOGRAPH-592A */
#define SJISLIT_TABLE_夫(f) f("\x95\x76", 0x9576u)  /* U+592B CJK UNIFIED IDEOGRAPH-592B */
#define SJISLIT_TABLE_夬(f) f("\x9a\xed", 0x9aedu)  /* U+592C CJK UNIFIED IDEOGRAPH-592C */
#define SJISLIT_TABLE_夭(f) f("\x9a\xee", 0x9aeeu)  /* U+592D CJK UNIFIED IDEOGRAPH-592D */
#define SJISLIT_TABLE_央(f) f("\x89\x9b", 0x899bu)  /* U+592E CJK UNIFIED IDEOGRAPH-592E */
#define SJISLIT_TABLE_失(f) f("\x8e\xb8", 0x8eb8u)  /* U+5931 CJK UNIFIED IDEOGRAPH-5931 */
#define SJISLIT_TABLE_夲(f) f("\x9a\xef", 0x9aefu)  /* U+5932 CJK UNIFIED IDEOGRAPH-5932 */
#define SJISLIT_TABLE_夷(f) f("\x88\xce", 0x88ceu)  /* U+5937 CJK UNIFIED IDEOGRAPH-5937 */
#define SJISLIT_TABLE_夸(f) f("\x9a\xf0", 0x9af0u)  /* U+5938 CJK UNIFIED IDEOGRAPH-5938 */
#define SJISLIT_TABLE_夾(f) f("\x9a\xf1", 0x9af1u)  /* U+593E CJK UNIFIED IDEOGRAPH-593E */
#define SJISLIT_TABLE_奄(f) f("\x89\x82", 0x8982u)  /* U+5944 CJK UNIFIED IDEOGRAPH-5944 */
#define SJISLIT_TABLE_奇(f) f("\x8a\xef", 0x8aefu)  /* U+5947 CJK UNIFIED IDEOGRAPH-5947 */
#define SJISLIT_TABLE_奈(f) f("\x93\xde", 0x93deu)  /* U+5948 CJK UNIFIED IDEOGRAPH-5948 */
#define SJISLIT_TABLE_奉(f) f("\x95\xf2", 0x95f2u)  /* U+5949 CJK UNIFIED IDEOGRAPH-5949 */
#define SJISLIT_TABLE_奎(f) f("\x9a\xf5", 0x9af5u)  /* U+594E CJK UNIFIED IDEOGRAPH-594E */
#define SJISLIT_TABLE_奏(f) f("\x91\x74", 0x9174u)  /* U+594F CJK UNIFIED IDEOGRAPH-594F */
#define SJISLIT_TABLE_奐(f) f("\x9a\xf4", 0x9af4u)  /* U+5950 CJK UNIFIED IDEOGRAPH-5950 */
#define SJISLIT_TABLE_契(f) f("\x8c\x5f", 0x8c5fu)  /* U+5951 CJK UNIFIED IDEOGRAPH-5951 */
#define SJISLIT_TABLE_奓(f) f("\xed\x84", 0xed84u)  /* U+5953 CJK UNIFIED IDEOGRAPH-5953 */
#define SJISLIT_TABLE_奔(f) f("\x96\x7a", 0x967au)  /* U+5954 CJK UNIFIED IDEOGRAPH-5954 */
#define SJISLIT_TABLE_奕(f) f("\x9a\xf3", 0x9af3u)  /* U+5955 CJK UNIFIED IDEOGRAPH-5955 */
#define SJISLIT_TABLE_套(f) f("\x93\x85", 0x9385u)  /* U+5957 CJK UNIFIED IDEOGRAPH-5957 */
#define SJISLIT_TABLE_奘(f) f("\x9a\xf7", 0x9af7u)  /* U+5958 CJK UNIFIED IDEOGRAPH-5958 */
#define SJISLIT_TABLE_奚(f) f("\x9a\xf6", 0x9af6u)  /* U+595A CJK UNIFIED IDEOGRAPH-595A */
#define SJISLIT_TABLE_奛(f) f("\xed\x85", 0xed85u)  /* U+595B CJK UNIFIED IDEOGRAPH-595B */
#define SJISLIT_TABLE_奝(f) f("\xed\x86", 0xed86u)  /* U+595D CJK UNIFIED IDEOGRAPH-595D */
#define SJISLIT_TABLE_奠(f) f("\x9a\xf9", 0x9af9u)  /* U+5960 CJK UNIFIED IDEOGRAPH-5960 */
#define SJISLIT_TABLE_奢(f) f("\x9a\xf8", 0x9af8u)  /* U+5962 CJK UNIFIED IDEOGRAPH-5962 */
#define SJISLIT_TABLE_奣(f) f("\xed\x87", 0xed87u)  /* U+5963 CJK UNIFIED IDEOGRAPH-5963 */
#define SJISLIT_TABLE_奥(f) f("\x89\x9c", 0x899cu)  /* U+5965 CJK UNIFIED IDEOGRAPH-5965 */
#define SJISLIT_TABLE_奧(f) f("\x9a\xfa", 0x9afau)  /* U+5967 CJK UNIFIED IDEOGRAPH-5967 */
#define SJISLIT_TABLE_奨(f) f("\x8f\xa7", 0x8fa7u)  /* U+5968 CJK UNIFIED IDEOGRAPH-5968 */
#define SJISLIT_TABLE_奩(f) f("\x9a\xfc", 0x9afcu)  /* U+5969 CJK UNIFIED IDEOGRAPH-5969 */
#define SJISLIT_TABLE_奪(f) f("\x92\x44", 0x9244u)  /* U+596A CJK UNIFIED IDEOGRAPH-596A */
#define SJISLIT_TABLE_奬(f) f("\x9a\xfb", 0x9afbu)  /* U+596C CJK UNIFIED IDEOGRAPH-596C */
#define SJISLIT_TABLE_奮(f) f("\x95\xb1", 0x95b1u)  /* U+596E CJK UNIFIED IDEOGRAPH-596E */
#define SJISLIT_TABLE_女(f) f("\x8f\x97", 0x8f97u)  /* U+5973 CJK UNIFIED IDEOGRAPH-5973 */
#define SJISLIT_TABLE_奴(f) f("\x93\x7a", 0x937au)  /* U+5974 CJK UNIFIED IDEOGRAPH-5974 */
#define SJISLIT_TABLE_奸(f) f("\x9b\x40", 0x9b40u)  /* U+5978 CJK UNIFIED IDEOGRAPH-5978 */
#define SJISLIT_TABLE_好(f) f("\x8d\x44", 0x8d44u)  /* U+597D CJK UNIFIED IDEOGRAPH-597D */
#define SJISLIT_TABLE_妁(f) f("\x9b\x41", 0x9b41u)  /* U+5981 CJK UNIFIED IDEOGRAPH-5981 */
#define SJISLIT_TABLE_如(f) f("\x94\x40", 0x9440u)  /* U+5982 CJK UNIFIED IDEOGRAPH-5982 */
#define SJISLIT_TABLE_妃(f) f("\x94\xdc", 0x94dcu)  /* U+5983 CJK UNIFIED IDEOGRAPH-5983 */
#define SJISLIT_TABLE_妄(f) f("\x96\xcf", 0x96cfu)  /* U+5984 CJK UNIFIED IDEOGRAPH-5984 */
#define SJISLIT_TABLE_妊(f) f("\x94\x44", 0x9444u)  /* U+598A CJK UNIFIED IDEOGRAPH-598A */
#define SJISLIT_TABLE_妍(f) f("\x9b\x4a", 0x9b4au)  /* U+598D CJK UNIFIED IDEOGRAPH-598D */
#define SJISLIT_TABLE_妓(f) f("\x8b\x57", 0x8b57u)  /* U+5993 CJK UNIFIED IDEOGRAPH-5993 */
#define SJISLIT_TABLE_妖(f) f("\x97\x64", 0x9764u)  /* U+5996 CJK UNIFIED IDEOGRAPH-5996 */
#define SJISLIT_TABLE_妙(f) f("\x96\xad", 0x96adu)  /* U+5999 CJK UNIFIED IDEOGRAPH-5999 */
#define SJISLIT_TABLE_妛(f) f("\x9b\xaa", 0x9baau)  /* U+599B CJK UNIFIED IDEOGRAPH-599B */
#define SJISLIT_TABLE_妝(f) f("\x9b\x42", 0x9b42u)  /* U+599D CJK UNIFIED IDEOGRAPH-599D */
#define SJISLIT_TABLE_妣(f) f("\x9b\x45", 0x9b45u)  /* U+59A3 CJK UNIFIED IDEOGRAPH-59A3 */
#define SJISLIT_TABLE_妤(f) f("\xed\x88", 0xed88u)  /* U+59A4 CJK UNIFIED IDEOGRAPH-59A4 */
#define SJISLIT_TABLE_妥(f) f("\x91\xc3", 0x91c3u)  /* U+59A5 CJK UNIFIED IDEOGRAPH-59A5 */
#define SJISLIT_TABLE_妨(f) f("\x96\x57", 0x9657u)  /* U+59A8 CJK UNIFIED IDEOGRAPH-59A8 */
#define SJISLIT_TABLE_妬(f) f("\x93\x69", 0x9369u)  /* U+59AC CJK UNIFIED IDEOGRAPH-59AC */
#define SJISLIT_TABLE_妲(f) f("\x9b\x46", 0x9b46u)  /* U+59B2 CJK UNIFIED IDEOGRAPH-59B2 */
#define SJISLIT_TABLE_妹(f) f("\x96\x85", 0x9685u)  /* U+59B9 CJK UNIFIED IDEOGRAPH-59B9 */
#define SJISLIT_TABLE_妺(f) f("\xed\x89", 0xed89u)  /* U+59BA CJK UNIFIED IDEOGRAPH-59BA */
#define SJISLIT_TABLE_妻(f) f("\x8d\xc8", 0x8dc8u)  /* U+59BB CJK UNIFIED IDEOGRAPH-59BB */
#define SJISLIT_TABLE_妾(f) f("\x8f\xa8", 0x8fa8u)  /* U+59BE CJK UNIFIED IDEOGRAPH-59BE */
#define SJISLIT_TABLE_姆(f) f("\x9b\x47", 0x9b47u)  /* U+59C6 CJK UNIFIED IDEOGRAPH-59C6 */
#define SJISLIT_TABLE_姉(f) f("\x8e\x6f", 0x8e6fu)  /* U+59C9 CJK UNIFIED IDEOGRAPH-59C9 */
#define SJISLIT_TABLE_始(f) f("\x8e\x6e", 0x8e6eu)  /* U+59CB CJK UNIFIED IDEOGRAPH-59CB */
#define SJISLIT_TABLE_姐(f) f("\x88\xb7", 0x88b7u)  /* U+59D0 CJK UNIFIED IDEOGRAPH-59D0 */
#define SJISLIT_TABLE_姑(f) f("\x8c\xc6", 0x8cc6u)  /* U+59D1 CJK UNIFIED IDEOGRAPH-59D1 */
#define SJISLIT_TABLE_姓(f) f("\x90\xa9", 0x90a9u)  /* U+59D3 CJK UNIFIED IDEOGRAPH-59D3 */
#define SJISLIT_TABLE_委(f) f("\x88\xcf", 0x88cfu)  /* U+59D4 CJK UNIFIED IDEOGRAPH-59D4 */
#define SJISLIT_TABLE_姙(f) f("\x9b\x4b", 0x9b4bu)  /* U+59D9 CJK UNIFIED IDEOGRAPH-59D9 */
#define SJISLIT_TABLE_姚(f) f("\x9b\x4c", 0x9b4cu)  /* U+59DA CJK UNIFIED IDEOGRAPH-59DA */
#define SJISLIT_TABLE_姜(f) f("\x9b\x49", 0x9b49u)  /* U+59DC CJK UNIFIED IDEOGRAPH-59DC */
#define SJISLIT_TABLE_姥(f) f("\x89\x57", 0x8957u)  /* U+59E5 CJK UNIFIED IDEOGRAPH-59E5 */
#define SJISLIT_TABLE_姦(f) f("\x8a\xad", 0x8aadu)  /* U+59E6 CJK UNIFIED IDEOGRAPH-59E6 */
#define SJISLIT_TABLE_姨(f) f("\x9b\x48", 0x9b48u)  /* U+59E8 CJK UNIFIED IDEOGRAPH-59E8 */
#define SJISLIT_TABLE_姪(f) f("\x96\xc3", 0x96c3u)  /* U+59EA CJK UNIFIED IDEOGRAPH-59EA */
#define SJISLIT_TABLE_姫(f) f("\x95\x50", 0x9550u)  /* U+59EB CJK UNIFIED IDEOGRAPH-59EB */
#define SJISLIT_TABLE_姶(f) f("\x88\xa6", 0x88a6u)  /* U+59F6 CJK UNIFIED IDEOGRAPH-59F6 */
#define SJISLIT_TABLE_姻(f) f("\x88\xf7", 0x88f7u)  /* U+59FB CJK UNIFIED IDEOGRAPH-59FB */
#define SJISLIT_TABLE_姿(f) f("\x8e\x70", 0x8e70u)  /* U+59FF CJK UNIFIED IDEOGRAPH-59FF */
#define SJISLIT_TABLE_威(f) f("\x88\xd0", 0x88d0u)  /* U+5A01 CJK UNIFIED IDEOGRAPH-5A01 */
#define SJISLIT_TABLE_娃(f) f("\x88\xa1", 0x88a1u)  /* U+5A03 CJK UNIFIED IDEOGRAPH-5A03 */
#define SJISLIT_TABLE_娉(f) f("\x9b\x51", 0x9b51u)  /* U+5A09 CJK UNIFIED IDEOGRAPH-5A09 */
#define SJISLIT_TABLE_娑(f) f("\x9b\x4f", 0x9b4fu)  /* U+5A11 CJK UNIFIED IDEOGRAPH-5A11 */
#define SJISLIT_TABLE_娘(f) f("\x96\xba", 0x96bau)  /* U+5A18 CJK UNIFIED IDEOGRAPH-5A18 */
#define SJISLIT_TABLE_娚(f) f("\x9b\x52", 0x9b52u)  /* U+5A1A CJK UNIFIED IDEOGRAPH-5A1A */
#define SJISLIT_TABLE_娜(f) f("\x9b\x50", 0x9b50u)  /* U+5A1C CJK UNIFIED IDEOGRAPH-5A1C */
#define SJISLIT_TABLE_娟(f) f("\x9b\x4e", 0x9b4eu)  /* U+5A1F CJK UNIFIED IDEOGRAPH-5A1F */
#define SJISLIT_TABLE_娠(f) f("\x90\x50", 0x9050u)  /* U+5A20 CJK UNIFIED IDEOGRAPH-5A20 */
#define SJISLIT_TABLE_娥(f) f("\x9b\x4d", 0x9b4du)  /* U+5A25 CJK UNIFIED IDEOGRAPH-5A25 */
#define SJISLIT_TABLE_娩(f) f("\x95\xd8", 0x95d8u)  /* U+5A29 CJK UNIFIED IDEOGRAPH-5A29 */
#define SJISLIT_TABLE_娯(f) f("\x8c\xe2", 0x8ce2u)  /* U+5A2F CJK UNIFIED IDEOGRAPH-5A2F */
#define SJISLIT_TABLE_娵(f) f("\x9b\x56", 0x9b56u)  /* U+5A35 CJK UNIFIED IDEOGRAPH-5A35 */
#define SJISLIT_TABLE_娶(f) f("\x9b\x57", 0x9b57u)  /* U+5A36 CJK UNIFIED IDEOGRAPH-5A36 */
#define SJISLIT_TABLE_娼(f) f("\x8f\xa9", 0x8fa9u)  /* U+5A3C CJK UNIFIED IDEOGRAPH-5A3C */
#define SJISLIT_TABLE_婀(f) f("\x9b\x53", 0x9b53u)  /* U+5A40 CJK UNIFIED IDEOGRAPH-5A40 */
#define SJISLIT_TABLE_婁(f) f("\x98\x4b", 0x984bu)  /* U+5A41 CJK UNIFIED IDEOGRAPH-5A41 */
#define SJISLIT_TABLE_婆(f) f("\x94\x6b", 0x946bu)  /* U+5A46 CJK UNIFIED IDEOGRAPH-5A46 */
#define SJISLIT_TABLE_婉(f) f("\x9b\x55", 0x9b55u)  /* U+5A49 CJK UNIFIED IDEOGRAPH-5A49 */
#define SJISLIT_TABLE_婚(f) f("\x8d\xa5", 0x8da5u)  /* U+5A5A CJK UNIFIED IDEOGRAPH-5A5A */
#define SJISLIT_TABLE_婢(f) f("\x9b\x58", 0x9b58u)  /* U+5A62 CJK UNIFIED IDEOGRAPH-5A62 */
#define SJISLIT_TABLE_婦(f) f("\x95\x77", 0x9577u)  /* U+5A66 CJK UNIFIED IDEOGRAPH-5A66 */
#define SJISLIT_TABLE_婪(f) f("\x9b\x59", 0x9b59u)  /* U+5A6A CJK UNIFIED IDEOGRAPH-5A6A */
#define SJISLIT_TABLE_婬(f) f("\x9b\x54", 0x9b54u)  /* U+5A6C CJK UNIFIED IDEOGRAPH-5A6C */
#define SJISLIT_TABLE_婿(f) f("\x96\xb9", 0x96b9u)  /* U+5A7F CJK UNIFIED IDEOGRAPH-5A7F */
#define SJISLIT_TABLE_媒(f) f("\x94\x7d", 0x947du)  /* U+5A92 CJK UNIFIED IDEOGRAPH-5A92 */
#define SJISLIT_TABLE_媚(f) f("\x9b\x5a", 0x9b5au)  /* U+5A9A CJK UNIFIED IDEOGRAPH-5A9A */
#define SJISLIT_TABLE_媛(f) f("\x95\x51", 0x9551u)  /* U+5A9B CJK UNIFIED IDEOGRAPH-5A9B */
#define SJISLIT_TABLE_媼(f) f("\x9b\x5b", 0x9b5bu)  /* U+5ABC CJK UNIFIED IDEOGRAPH-5ABC */
#define SJISLIT_TABLE_媽(f) f("\x9b\x5f", 0x9b5fu)  /* U+5ABD CJK UNIFIED IDEOGRAPH-5ABD */
#define SJISLIT_TABLE_媾(f) f("\x9b\x5c", 0x9b5cu)  /* U+5ABE CJK UNIFIED IDEOGRAPH-5ABE */
#define SJISLIT_TABLE_嫁(f) f("\x89\xc5", 0x89c5u)  /* U+5AC1 CJK UNIFIED IDEOGRAPH-5AC1 */
#define SJISLIT_TABLE_嫂(f) f("\x9b\x5e", 0x9b5eu)  /* U+5AC2 CJK UNIFIED IDEOGRAPH-5AC2 */
#define SJISLIT_TABLE_嫉(f) f("\x8e\xb9", 0x8eb9u)  /* U+5AC9 CJK UNIFIED IDEOGRAPH-5AC9 */
#define SJISLIT_TABLE_嫋(f) f("\x9b\x5d", 0x9b5du)  /* U+5ACB CJK UNIFIED IDEOGRAPH-5ACB */
#define SJISLIT_TABLE_嫌(f) f("\x8c\x99", 0x8c99u)  /* U+5ACC CJK UNIFIED IDEOGRAPH-5ACC */
#define SJISLIT_TABLE_嫐(f) f("\x9b\x6b", 0x9b6bu)  /* U+5AD0 CJK UNIFIED IDEOGRAPH-5AD0 */
#define SJISLIT_TABLE_嫖(f) f("\x9b\x64", 0x9b64u)  /* U+5AD6 CJK UNIFIED IDEOGRAPH-5AD6 */
#define SJISLIT_TABLE_嫗(f) f("\x9b\x61", 0x9b61u)  /* U+5AD7 CJK UNIFIED IDEOGRAPH-5AD7 */
#define SJISLIT_TABLE_嫡(f) f("\x92\x84", 0x9284u)  /* U+5AE1 CJK UNIFIED IDEOGRAPH-5AE1 */
#define SJISLIT_TABLE_嫣(f) f("\x9b\x60", 0x9b60u)  /* U+5AE3 CJK UNIFIED IDEOGRAPH-5AE3 */
#define SJISLIT_TABLE_嫦(f) f("\x9b\x62", 0x9b62u)  /* U+5AE6 CJK UNIFIED IDEOGRAPH-5AE6 */
#define SJISLIT_TABLE_嫩(f) f("\x9b\x63", 0x9b63u)  /* U+5AE9 CJK UNIFIED IDEOGRAPH-5AE9 */
#define SJISLIT_TABLE_嫺(f) f("\x9b\x65", 0x9b65u)  /* U+5AFA CJK UNIFIED IDEOGRAPH-5AFA */
#define SJISLIT_TABLE_嫻(f) f("\x9b\x66", 0x9b66u)  /* U+5AFB CJK UNIFIED IDEOGRAPH-5AFB */
#define SJISLIT_TABLE_嬉(f) f("\x8a\xf0", 0x8af0u)  /* U+5B09 CJK UNIFIED IDEOGRAPH-5B09 */
#define SJISLIT_TABLE_嬋(f) f("\x9b\x68", 0x9b68u)  /* U+5B0B CJK UNIFIED IDEOGRAPH-5B0B */
#define SJISLIT_TABLE_嬌(f) f("\x9b\x67", 0x9b67u)  /* U+5B0C CJK UNIFIED IDEOGRAPH-5B0C */
#define SJISLIT_TABLE_嬖(f) f("\x9b\x69", 0x9b69u)  /* U+5B16 CJK UNIFIED IDEOGRAPH-5B16 */
#define SJISLIT_TABLE_嬢(f) f("\x8f\xec", 0x8fecu)  /* U+5B22 CJK UNIFIED IDEOGRAPH-5B22 */
#define SJISLIT_TABLE_嬪(f) f("\x9b\x6c", 0x9b6cu)  /* U+5B2A CJK UNIFIED IDEOGRAPH-5B2A */
#define SJISLIT_TABLE_嬬(f) f("\x92\xda", 0x92dau)  /* U+5B2C CJK UNIFIED IDEOGRAPH-5B2C */
#define SJISLIT_TABLE_嬰(f) f("\x89\x64", 0x8964u)  /* U+5B30 CJK UNIFIED IDEOGRAPH-5B30 */
#define SJISLIT_TABLE_嬲(f) f("\x9b\x6a", 0x9b6au)  /* U+5B32 CJK UNIFIED IDEOGRAPH-5B32 */
#define SJISLIT_TABLE_嬶(f) f("\x9b\x6d", 0x9b6du)  /* U+5B36 CJK UNIFIED IDEOGRAPH-5B36 */
#define SJISLIT_TABLE_嬾(f) f("\x9b\x6e", 0x9b6eu)  /* U+5B3E CJK UNIFIED IDEOGRAPH-5B3E */
#define SJISLIT_TABLE_孀(f) f("\x9b\x71", 0x9b71u)  /* U+5B40 CJK UNIFIED IDEOGRAPH-5B40 */
#define SJISLIT_TABLE_孃(f) f("\x9b\x6f", 0x9b6fu)  /* U+5B43 CJK UNIFIED IDEOGRAPH-5B43 */
#define SJISLIT_TABLE_孅(f) f("\x9b\x70", 0x9b70u)  /* U+5B45 CJK UNIFIED IDEOGRAPH-5B45 */
#define SJISLIT_TABLE_子(f) f("\x8e\x71", 0x8e71u)  /* U+5B50 CJK UNIFIED IDEOGRAPH-5B50 */
#define SJISLIT_TABLE_孑(f) f("\x9b\x72", 0x9b72u)  /* U+5B51 CJK UNIFIED IDEOGRAPH-5B51 */
#define SJISLIT_TABLE_孔(f) f("\x8d\x45", 0x8d45u)  /* U+5B54 CJK UNIFIED IDEOGRAPH-5B54 */
#define SJISLIT_TABLE_孕(f) f("\x9b\x73", 0x9b73u)  /* U+5B55 CJK UNIFIED IDEOGRAPH-5B55 */
#define SJISLIT_TABLE_孖(f) f("\xed\x8a", 0xed8au)  /* U+5B56 CJK UNIFIED IDEOGRAPH-5B56 */
#define SJISLIT_TABLE_字(f) f("\x8e\x9a", 0x8e9au)  /* U+5B57 CJK UNIFIED IDEOGRAPH-5B57 */
#define SJISLIT_TABLE_存(f) f("\x91\xb6", 0x91b6u)  /* U+5B58 CJK UNIFIED IDEOGRAPH-5B58 */
#define SJISLIT_TABLE_孚(f) f("\x9b\x74", 0x9b74u)  /* U+5B5A CJK UNIFIED IDEOGRAPH-5B5A */
#define SJISLIT_TABLE_孛(f) f("\x9b\x75", 0x9b75u)  /* U+5B5B CJK UNIFIED IDEOGRAPH-5B5B */
#define SJISLIT_TABLE_孜(f) f("\x8e\x79", 0x8e79u)  /* U+5B5C CJK UNIFIED IDEOGRAPH-5B5C */
#define SJISLIT_TABLE_孝(f) f("\x8d\x46", 0x8d46u)  /* U+5B5D CJK UNIFIED IDEOGRAPH-5B5D */
#define SJISLIT_TABLE_孟(f) f("\x96\xd0", 0x96d0u)  /* U+5B5F CJK UNIFIED IDEOGRAPH-5B5F */
#define SJISLIT_TABLE_季(f) f("\x8b\x47", 0x8b47u)  /* U+5B63 CJK UNIFIED IDEOGRAPH-5B63 */
#define SJISLIT_TABLE_孤(f) f("\x8c\xc7", 0x8cc7u)  /* U+5B64 CJK UNIFIED IDEOGRAPH-5B64 */
#define SJISLIT_TABLE_孥(f) f("\x9b\x76", 0x9b76u)  /* U+5B65 CJK UNIFIED IDEOGRAPH-5B65 */
#define SJISLIT_TABLE_学(f) f("\x8a\x77", 0x8a77u)  /* U+5B66 CJK UNIFIED IDEOGRAPH-5B66 */
#define SJISLIT_TABLE_孩(f) f("\x9b\x77", 0x9b77u)  /* U+5B69 CJK UNIFIED IDEOGRAPH-5B69 */
#define SJISLIT_TABLE_孫(f) f("\x91\xb7", 0x91b7u)  /* U+5B6B CJK UNIFIED IDEOGRAPH-5B6B */
#define SJISLIT_TABLE_孰(f) f("\x9b\x78", 0x9b78u)  /* U+5B70 CJK UNIFIED IDEOGRAPH-5B70 */
#define SJISLIT_TABLE_孱(f) f("\x9b\xa1", 0x9ba1u)  /* U+5B71 CJK UNIFIED IDEOGRAPH-5B71 */
#define SJISLIT_TABLE_孳(f) f("\x9b\x79", 0x9b79u)  /* U+5B73 CJK UNIFIED IDEOGRAPH-5B73 */
#define SJISLIT_TABLE_孵(f) f("\x9b\x7a", 0x9b7au)  /* U+5B75 CJK UNIFIED IDEOGRAPH-5B75 */
#define SJISLIT_TABLE_學(f) f("\x9b\x7b", 0x9b7bu)  /* U+5B78 CJK UNIFIED IDEOGRAPH-5B78 */
#define SJISLIT_TABLE_孺(f) f("\x9b\x7d", 0x9b7du)  /* U+5B7A CJK UNIFIED IDEOGRAPH-5B7A */
#define SJISLIT_TABLE_宀(f) f("\x9b\x7e", 0x9b7eu)  /* U+5B80 CJK UNIFIED IDEOGRAPH-5B80 */
#define SJISLIT_TABLE_它(f) f("\x9b\x80", 0x9b80u)  /* U+5B83 CJK UNIFIED IDEOGRAPH-5B83 */
#define SJISLIT_TABLE_宅(f) f("\x91\xee", 0x91eeu)  /* U+5B85 CJK UNIFIED IDEOGRAPH-5B85 */
#define SJISLIT_TABLE_宇(f) f("\x89\x46", 0x8946u)  /* U+5B87 CJK UNIFIED IDEOGRAPH-5B87 */
#define SJISLIT_TABLE_守(f) f("\x8e\xe7", 0x8ee7u)  /* U+5B88 CJK UNIFIED IDEOGRAPH-5B88 */
#define SJISLIT_TABLE_安(f) f("\x88\xc0", 0x88c0u)  /* U+5B89 CJK UNIFIED IDEOGRAPH-5B89 */
#define SJISLIT_TABLE_宋(f) f("\x91\x76", 0x9176u)  /* U+5B8B CJK UNIFIED IDEOGRAPH-5B8B */
#define SJISLIT_TABLE_完(f) f("\x8a\xae", 0x8aaeu)  /* U+5B8C CJK UNIFIED IDEOGRAPH-5B8C */
#define SJISLIT_TABLE_宍(f) f("\x8e\xb3", 0x8eb3u)  /* U+5B8D CJK UNIFIED IDEOGRAPH-5B8D */
#define SJISLIT_TABLE_宏(f) f("\x8d\x47", 0x8d47u)  /* U+5B8F CJK UNIFIED IDEOGRAPH-5B8F */
#define SJISLIT_TABLE_宕(f) f("\x93\x86", 0x9386u)  /* U+5B95 CJK UNIFIED IDEOGRAPH-5B95 */
#define SJISLIT_TABLE_宗(f) f("\x8f\x40", 0x8f40u)  /* U+5B97 CJK UNIFIED IDEOGRAPH-5B97 */
#define SJISLIT_TABLE_官(f) f("\x8a\xaf", 0x8aafu)  /* U+5B98 CJK UNIFIED IDEOGRAPH-5B98 */
#define SJISLIT_TABLE_宙(f) f("\x92\x88", 0x9288u)  /* U+5B99 CJK UNIFIED IDEOGRAPH-5B99 */
#define SJISLIT_TABLE_定(f) f("\x92\xe8", 0x92e8u)  /* U+5B9A CJK UNIFIED IDEOGRAPH-5B9A */
#define SJISLIT_TABLE_宛(f) f("\x88\xb6", 0x88b6u)  /* U+5B9B CJK UNIFIED IDEOGRAPH-5B9B */
#define SJISLIT_TABLE_宜(f) f("\x8b\x58", 0x8b58u)  /* U+5B9C CJK UNIFIED IDEOGRAPH-5B9C */
#define SJISLIT_TABLE_宝(f) f("\x95\xf3", 0x95f3u)  /* U+5B9D CJK UNIFIED IDEOGRAPH-5B9D */
#define SJISLIT_TABLE_実(f) f("\x8e\xc0", 0x8ec0u)  /* U+5B9F CJK UNIFIED IDEOGRAPH-5B9F */
#define SJISLIT_TABLE_客(f) f("\x8b\x71", 0x8b71u)  /* U+5BA2 CJK UNIFIED IDEOGRAPH-5BA2 */
#define SJISLIT_TABLE_宣(f) f("\x90\xe9", 0x90e9u)  /* U+5BA3 CJK UNIFIED IDEOGRAPH-5BA3 */
#define SJISLIT_TABLE_室(f) f("\x8e\xba", 0x8ebau)  /* U+5BA4 CJK UNIFIED IDEOGRAPH-5BA4 */
#define SJISLIT_TABLE_宥(f) f("\x97\x47", 0x9747u)  /* U+5BA5 CJK UNIFIED IDEOGRAPH-5BA5 */
#define SJISLIT_TABLE_宦(f) f("\x9b\x81", 0x9b81u)  /* U+5BA6 CJK UNIFIED IDEOGRAPH-5BA6 */
#define SJISLIT_TABLE_宮(f) f("\x8b\x7b", 0x8b7bu)  /* U+5BAE CJK UNIFIED IDEOGRAPH-5BAE */
#define SJISLIT_TABLE_宰(f) f("\x8d\xc9", 0x8dc9u)  /* U+5BB0 CJK UNIFIED IDEOGRAPH-5BB0 */
#define SJISLIT_TABLE_害(f) f("\x8a\x51", 0x8a51u)  /* U+5BB3 CJK UNIFIED IDEOGRAPH-5BB3 */
#define SJISLIT_TABLE_宴(f) f("\x89\x83", 0x8983u)  /* U+5BB4 CJK UNIFIED IDEOGRAPH-5BB4 */
#define SJISLIT_TABLE_宵(f) f("\x8f\xaa", 0x8faau)  /* U+5BB5 CJK UNIFIED IDEOGRAPH-5BB5 */
#define SJISLIT_TABLE_家(f) f("\x89\xc6", 0x89c6u)  /* U+5BB6 CJK UNIFIED IDEOGRAPH-5BB6 */
#define SJISLIT_TABLE_宸(f) f("\x9b\x82", 0x9b82u)  /* U+5BB8 CJK UNIFIED IDEOGRAPH-5BB8 */
#define SJISLIT_TABLE_容(f) f("\x97\x65", 0x9765u)  /* U+5BB9 CJK UNIFIED IDEOGRAPH-5BB9 */
#define SJISLIT_TABLE_宿(f) f("\x8f\x68", 0x8f68u)  /* U+5BBF CJK UNIFIED IDEOGRAPH-5BBF */
#define SJISLIT_TABLE_寀(f) f("\xed\x8b", 0xed8bu)  /* U+5BC0 CJK UNIFIED IDEOGRAPH-5BC0 */
#define SJISLIT_TABLE_寂(f) f("\x8e\xe2", 0x8ee2u)  /* U+5BC2 CJK UNIFIED IDEOGRAPH-5BC2 */
#define SJISLIT_TABLE_寃(f) f("\x9b\x83", 0x9b83u)  /* U+5BC3 CJK UNIFIED IDEOGRAPH-5BC3 */
#define SJISLIT_TABLE_寄(f) f("\x8a\xf1", 0x8af1u)  /* U+5BC4 CJK UNIFIED IDEOGRAPH-5BC4 */
#define SJISLIT_TABLE_寅(f) f("\x93\xd0", 0x93d0u)  /* U+5BC5 CJK UNIFIED IDEOGRAPH-5BC5 */
#define SJISLIT_TABLE_密(f) f("\x96\xa7", 0x96a7u)  /* U+5BC6 CJK UNIFIED IDEOGRAPH-5BC6 */
#define SJISLIT_TABLE_寇(f) f("\x9b\x84", 0x9b84u)  /* U+5BC7 CJK UNIFIED IDEOGRAPH-5BC7 */
#define SJISLIT_TABLE_寉(f) f("\x9b\x85", 0x9b85u)  /* U+5BC9 CJK UNIFIED IDEOGRAPH-5BC9 */
#define SJISLIT_TABLE_富(f) f("\x95\x78", 0x9578u)  /* U+5BCC CJK UNIFIED IDEOGRAPH-5BCC */
#define SJISLIT_TABLE_寐(f) f("\x9b\x87", 0x9b87u)  /* U+5BD0 CJK UNIFIED IDEOGRAPH-5BD0 */
#define SJISLIT_TABLE_寒(f) f("\x8a\xa6", 0x8aa6u)  /* U+5BD2 CJK UNIFIED IDEOGRAPH-5BD2 */
#define SJISLIT_TABLE_寓(f) f("\x8b\xf5", 0x8bf5u)  /* U+5BD3 CJK UNIFIED IDEOGRAPH-5BD3 */
#define SJISLIT_TABLE_寔(f) f("\x9b\x86", 0x9b86u)  /* U+5BD4 CJK UNIFIED IDEOGRAPH-5BD4 */
#define SJISLIT_TABLE_寘(f) f("\xed\x8d", 0xed8du)  /* U+5BD8 CJK UNIFIED IDEOGRAPH-5BD8 */
#define SJISLIT_TABLE_寛(f) f("\x8a\xb0", 0x8ab0u)  /* U+5BDB CJK UNIFIED IDEOGRAPH-5BDB */
#define SJISLIT_TABLE_寝(f) f("\x90\x51", 0x9051u)  /* U+5BDD CJK UNIFIED IDEOGRAPH-5BDD */
#define SJISLIT_TABLE_寞(f) f("\x9b\x8b", 0x9b8bu)  /* U+5BDE CJK UNIFIED IDEOGRAPH-5BDE */
#define SJISLIT_TABLE_察(f) f("\x8e\x40", 0x8e40u)  /* U+5BDF CJK UNIFIED IDEOGRAPH-5BDF */
#define SJISLIT_TABLE_寡(f) f("\x89\xc7", 0x89c7u)  /* U+5BE1 CJK UNIFIED IDEOGRAPH-5BE1 */
#define SJISLIT_TABLE_寢(f) f("\x9b\x8a", 0x9b8au)  /* U+5BE2 CJK UNIFIED IDEOGRAPH-5BE2 */
#define SJISLIT_TABLE_寤(f) f("\x9b\x88", 0x9b88u)  /* U+5BE4 CJK UNIFIED IDEOGRAPH-5BE4 */
#define SJISLIT_TABLE_寥(f) f("\x9b\x8c", 0x9b8cu)  /* U+5BE5 CJK UNIFIED IDEOGRAPH-5BE5 */
#define SJISLIT_TABLE_實(f) f("\x9b\x89", 0x9b89u)  /* U+5BE6 CJK UNIFIED IDEOGRAPH-5BE6 */
#define SJISLIT_TABLE_寧(f) f("\x94\x4a", 0x944au)  /* U+5BE7 CJK UNIFIED IDEOGRAPH-5BE7 */
#define SJISLIT_TABLE_寨(f) f("\x9e\xcb", 0x9ecbu)  /* U+5BE8 CJK UNIFIED IDEOGRAPH-5BE8 */
#define SJISLIT_TABLE_審(f) f("\x90\x52", 0x9052u)  /* U+5BE9 CJK UNIFIED IDEOGRAPH-5BE9 */
#define SJISLIT_TABLE_寫(f) f("\x9b\x8d", 0x9b8du)  /* U+5BEB CJK UNIFIED IDEOGRAPH-5BEB */
#define SJISLIT_TABLE_寬(f) f("\xed\x8e", 0xed8eu)  /* U+5BEC CJK UNIFIED IDEOGRAPH-5BEC */
#define SJISLIT_TABLE_寮(f) f("\x97\xbe", 0x97beu)  /* U+5BEE CJK UNIFIED IDEOGRAPH-5BEE */
#define SJISLIT_TABLE_寰(f) f("\x9b\x8e", 0x9b8eu)  /* U+5BF0 CJK UNIFIED IDEOGRAPH-5BF0 */
#define SJISLIT_TABLE_寳(f) f("\x9b\x90", 0x9b90u)  /* U+5BF3 CJK UNIFIED IDEOGRAPH-5BF3 */
#define SJISLIT_TABLE_寵(f) f("\x92\x9e", 0x929eu)  /* U+5BF5 CJK UNIFIED IDEOGRAPH-5BF5 */
#define SJISLIT_TABLE_寶(f) f("\x9b\x8f", 0x9b8fu)  /* U+5BF6 CJK UNIFIED IDEOGRAPH-5BF6 */
#define SJISLIT_TABLE_寸(f) f("\x90\xa1", 0x90a1u)  /* U+5BF8 CJK UNIFIED IDEOGRAPH-5BF8 */
#define SJISLIT_TABLE_寺(f) f("\x8e\x9b", 0x8e9bu)  /* U+5BFA CJK UNIFIED IDEOGRAPH-5BFA */
#define SJISLIT_TABLE_対(f) f("\x91\xce", 0x91ceu)  /* U+5BFE CJK UNIFIED IDEOGRAPH-5BFE */
#define SJISLIT_TABLE_寿(f) f("\x8e\xf5", 0x8ef5u)  /* U+5BFF CJK UNIFIED IDEOGRAPH-5BFF */
#define SJISLIT_TABLE_封(f) f("\x95\x95", 0x9595u)  /* U+5C01 CJK UNIFIED IDEOGRAPH-5C01 */
#define SJISLIT_TABLE_専(f) f("\x90\xea", 0x90eau)  /* U+5C02 CJK UNIFIED IDEOGRAPH-5C02 */
#define SJISLIT_TABLE_射(f) f("\x8e\xcb", 0x8ecbu)  /* U+5C04 CJK UNIFIED IDEOGRAPH-5C04 */
#define SJISLIT_TABLE_尅(f) f("\x9b\x91", 0x9b91u)  /* U+5C05 CJK UNIFIED IDEOGRAPH-5C05 */
#define SJISLIT_TABLE_将(f) f("\x8f\xab", 0x8fabu)  /* U+5C06 CJK UNIFIED IDEOGRAPH-5C06 */
#define SJISLIT_TABLE_將(f) f("\x9b\x92", 0x9b92u)  /* U+5C07 CJK UNIFIED IDEOGRAPH-5C07 */
#define SJISLIT_TABLE_專(f) f("\x9b\x93", 0x9b93u)  /* U+5C08 CJK UNIFIED IDEOGRAPH-5C08 */
#define SJISLIT_TABLE_尉(f) f("\x88\xd1", 0x88d1u)  /* U+5C09 CJK UNIFIED IDEOGRAPH-5C09 */
#define SJISLIT_TABLE_尊(f) f("\x91\xb8", 0x91b8u)  /* U+5C0A CJK UNIFIED IDEOGRAPH-5C0A */
#define SJISLIT_TABLE_尋(f) f("\x90\x71", 0x9071u)  /* U+5C0B CJK UNIFIED IDEOGRAPH-5C0B */
#define SJISLIT_TABLE_對(f) f("\x9b\x94", 0x9b94u)  /* U+5C0D CJK UNIFIED IDEOGRAPH-5C0D */
#define SJISLIT_TABLE_導(f) f("\x93\xb1", 0x93b1u)  /* U+5C0E CJK UNIFIED IDEOGRAPH-5C0E */
#define SJISLIT_TABLE_小(f) f("\x8f\xac", 0x8facu)  /* U+5C0F CJK UNIFIED IDEOGRAPH-5C0F */
#define SJISLIT_TABLE_少(f) f("\x8f\xad", 0x8fadu)  /* U+5C11 CJK UNIFIED IDEOGRAPH-5C11 */
#define SJISLIT_TABLE_尓(f) f("\x9b\x95", 0x9b95u)  /* U+5C13 CJK UNIFIED IDEOGRAPH-5C13 */
#define SJISLIT_TABLE_尖(f) f("\x90\xeb", 0x90ebu)  /* U+5C16 CJK UNIFIED IDEOGRAPH-5C16 */
#define SJISLIT_TABLE_尚(f) f("\x8f\xae", 0x8faeu)  /* U+5C1A CJK UNIFIED IDEOGRAPH-5C1A */
#define SJISLIT_TABLE_尞(f) f("\xed\x8f", 0xed8fu)  /* U+5C1E CJK UNIFIED IDEOGRAPH-5C1E */
#define SJISLIT_TABLE_尠(f) f("\x9b\x96", 0x9b96u)  /* U+5C20 CJK UNIFIED IDEOGRAPH-5C20 */
#define SJISLIT_TABLE_尢(f) f("\x9b\x97", 0x9b97u)  /* U+5C22 CJK UNIFIED IDEOGRAPH-5C22 */
#define SJISLIT_TABLE_尤(f) f("\x96\xde", 0x96deu)  /* U+5C24 CJK UNIFIED IDEOGRAPH-5C24 */
#define SJISLIT_TABLE_尨(f) f("\x9b\x98", 0x9b98u)  /* U+5C28 CJK UNIFIED IDEOGRAPH-5C28 */
#define SJISLIT_TABLE_尭(f) f("\x8b\xc4", 0x8bc4u)  /* U+5C2D CJK UNIFIED IDEOGRAPH-5C2D */
#define SJISLIT_TABLE_就(f) f("\x8f\x41", 0x8f41u)  /* U+5C31 CJK UNIFIED IDEOGRAPH-5C31 */
#define SJISLIT_TABLE_尸(f) f("\x9b\x99", 0x9b99u)  /* U+5C38 CJK UNIFIED IDEOGRAPH-5C38 */
#define SJISLIT_TABLE_尹(f) f("\x9b\x9a", 0x9b9au)  /* U+5C39 CJK UNIFIED IDEOGRAPH-5C39 */
#define SJISLIT_TABLE_尺(f) f("\x8e\xda", 0x8edau)  /* U+5C3A CJK UNIFIED IDEOGRAPH-5C3A */
#define SJISLIT_TABLE_尻(f) f("\x90\x4b", 0x904bu)  /* U+5C3B CJK UNIFIED IDEOGRAPH-5C3B */
#define SJISLIT_TABLE_尼(f) f("\x93\xf2", 0x93f2u)  /* U+5C3C CJK UNIFIED IDEOGRAPH-5C3C */
#define SJISLIT_TABLE_尽(f) f("\x90\x73", 0x9073u)  /* U+5C3D CJK UNIFIED IDEOGRAPH-5C3D */
#define SJISLIT_TABLE_尾(f) f("\x94\xf6", 0x94f6u)  /* U+5C3E CJK UNIFIED IDEOGRAPH-5C3E */
#define SJISLIT_TABLE_尿(f) f("\x94\x41", 0x9441u)  /* U+5C3F CJK UNIFIED IDEOGRAPH-5C3F */
#define SJISLIT_TABLE_局(f) f("\x8b\xc7", 0x8bc7u)  /* U+5C40 CJK UNIFIED IDEOGRAPH-5C40 */
#define SJISLIT_TABLE_屁(f) f("\x9b\x9b", 0x9b9bu)  /* U+5C41 CJK UNIFIED IDEOGRAPH-5C41 */
#define SJISLIT_TABLE_居(f) f("\x8b\x8f", 0x8b8fu)  /* U+5C45 CJK UNIFIED IDEOGRAPH-5C45 */
#define SJISLIT_TABLE_屆(f) f("\x9b\x9c", 0x9b9cu)  /* U+5C46 CJK UNIFIED IDEOGRAPH-5C46 */
#define SJISLIT_TABLE_屈(f) f("\x8b\xfc", 0x8bfcu)  /* U+5C48 CJK UNIFIED IDEOGRAPH-5C48 */
#define SJISLIT_TABLE_届(f) f("\x93\xcd", 0x93cdu)  /* U+5C4A CJK UNIFIED IDEOGRAPH-5C4A */
#define SJISLIT_TABLE_屋(f) f("\x89\xae", 0x89aeu)  /* U+5C4B CJK UNIFIED IDEOGRAPH-5C4B */
#define SJISLIT_TABLE_屍(f) f("\x8e\x72", 0x8e72u)  /* U+5C4D CJK UNIFIED IDEOGRAPH-5C4D */
#define SJISLIT_TABLE_屎(f) f("\x9b\x9d", 0x9b9du)  /* U+5C4E CJK UNIFIED IDEOGRAPH-5C4E */
#define SJISLIT_TABLE_屏(f) f("\x9b\xa0", 0x9ba0u)  /* U+5C4F CJK UNIFIED IDEOGRAPH-5C4F */
#define SJISLIT_TABLE_屐(f) f("\x9b\x9f", 0x9b9fu)  /* U+5C50 CJK UNIFIED IDEOGRAPH-5C50 */
#define SJISLIT_TABLE_屑(f) f("\x8b\xfb", 0x8bfbu)  /* U+5C51 CJK UNIFIED IDEOGRAPH-5C51 */
#define SJISLIT_TABLE_屓(f) f("\x9b\x9e", 0x9b9eu)  /* U+5C53 CJK UNIFIED IDEOGRAPH-5C53 */
#define SJISLIT_TABLE_展(f) f("\x93\x57", 0x9357u)  /* U+5C55 CJK UNIFIED IDEOGRAPH-5C55 */
#define SJISLIT_TABLE_属(f) f("\x91\xae", 0x91aeu)  /* U+5C5E CJK UNIFIED IDEOGRAPH-5C5E */
#define SJISLIT_TABLE_屠(f) f("\x93\x6a", 0x936au)  /* U+5C60 CJK UNIFIED IDEOGRAPH-5C60 */
#define SJISLIT_TABLE_屡(f) f("\x8e\xc6", 0x8ec6u)  /* U+5C61 CJK UNIFIED IDEOGRAPH-5C61 */
#define SJISLIT_TABLE_層(f) f("\x91\x77", 0x9177u)  /* U+5C64 CJK UNIFIED IDEOGRAPH-5C64 */
#define SJISLIT_TABLE_履(f) f("\x97\x9a", 0x979au)  /* U+5C65 CJK UNIFIED IDEOGRAPH-5C65 */
#define SJISLIT_TABLE_屬(f) f("\x9b\xa2", 0x9ba2u)  /* U+5C6C CJK UNIFIED IDEOGRAPH-5C6C */
#define SJISLIT_TABLE_屮(f) f("\x9b\xa3", 0x9ba3u)  /* U+5C6E CJK UNIFIED IDEOGRAPH-5C6E */
#define SJISLIT_TABLE_屯(f) f("\x93\xd4", 0x93d4u)  /* U+5C6F CJK UNIFIED IDEOGRAPH-5C6F */
#define SJISLIT_TABLE_山(f) f("\x8e\x52", 0x8e52u)  /* U+5C71 CJK UNIFIED IDEOGRAPH-5C71 */
#define SJISLIT_TABLE_屶(f) f("\x9b\xa5", 0x9ba5u)  /* U+5C76 CJK UNIFIED IDEOGRAPH-5C76 */
#define SJISLIT_TABLE_屹(f) f("\x9b\xa6", 0x9ba6u)  /* U+5C79 CJK UNIFIED IDEOGRAPH-5C79 */
#define SJISLIT_TABLE_岌(f) f("\x9b\xa7", 0x9ba7u)  /* U+5C8C CJK UNIFIED IDEOGRAPH-5C8C */
#define SJISLIT_TABLE_岐(f) f("\x8a\xf2", 0x8af2u)  /* U+5C90 CJK UNIFIED IDEOGRAPH-5C90 */
#define SJISLIT_TABLE_岑(f) f("\x9b\xa8", 0x9ba8u)  /* U+5C91 CJK UNIFIED IDEOGRAPH-5C91 */
#define SJISLIT_TABLE_岔(f) f("\x9b\xa9", 0x9ba9u)  /* U+5C94 CJK UNIFIED IDEOGRAPH-5C94 */
#define SJISLIT_TABLE_岡(f) f("\x89\xaa", 0x89aau)  /* U+5CA1 CJK UNIFIED IDEOGRAPH-5CA1 */
#define SJISLIT_TABLE_岦(f) f("\xed\x90", 0xed90u)  /* U+5CA6 CJK UNIFIED IDEOGRAPH-5CA6 */
#define SJISLIT_TABLE_岨(f) f("\x91\x5a", 0x915au)  /* U+5CA8 CJK UNIFIED IDEOGRAPH-5CA8 */
#define SJISLIT_TABLE_岩(f) f("\x8a\xe2", 0x8ae2u)  /* U+5CA9 CJK UNIFIED IDEOGRAPH-5CA9 */
#define SJISLIT_TABLE_岫(f) f("\x9b\xab", 0x9babu)  /* U+5CAB CJK UNIFIED IDEOGRAPH-5CAB */
#define SJISLIT_TABLE_岬(f) f("\x96\xa6", 0x96a6u)  /* U+5CAC CJK UNIFIED IDEOGRAPH-5CAC */
#define SJISLIT_TABLE_岱(f) f("\x91\xd0", 0x91d0u)  /* U+5CB1 CJK UNIFIED IDEOGRAPH-5CB1 */
#define SJISLIT_TABLE_岳(f) f("\x8a\x78", 0x8a78u)  /* U+5CB3 CJK UNIFIED IDEOGRAPH-5CB3 */
#define SJISLIT_TABLE_岶(f) f("\x9b\xad", 0x9badu)  /* U+5CB6 CJK UNIFIED IDEOGRAPH-5CB6 */
#define SJISLIT_TABLE_岷(f) f("\x9b\xaf", 0x9bafu)  /* U+5CB7 CJK UNIFIED IDEOGRAPH-5CB7 */
#define SJISLIT_TABLE_岸(f) f("\x8a\xdd", 0x8addu)  /* U+5CB8 CJK UNIFIED IDEOGRAPH-5CB8 */
#define SJISLIT_TABLE_岺(f) f("\xed\x91", 0xed91u)  /* U+5CBA CJK UNIFIED IDEOGRAPH-5CBA */
#define SJISLIT_TABLE_岻(f) f("\x9b\xac", 0x9bacu)  /* U+5CBB CJK UNIFIED IDEOGRAPH-5CBB */
#define SJISLIT_TABLE_岼(f) f("\x9b\xae", 0x9baeu)  /* U+5CBC CJK UNIFIED IDEOGRAPH-5CBC */
#define SJISLIT_TABLE_岾(f) f("\x9b\xb1", 0x9bb1u)  /* U+5CBE CJK UNIFIED IDEOGRAPH-5CBE */
#define SJISLIT_TABLE_峅(f) f("\x9b\xb0", 0x9bb0u)  /* U+5CC5 CJK UNIFIED IDEOGRAPH-5CC5 */
#define SJISLIT_TABLE_峇(f) f("\x9b\xb2", 0x9bb2u)  /* U+5CC7 CJK UNIFIED IDEOGRAPH-5CC7 */
#define SJISLIT_TABLE_峙(f) f("\x9b\xb3", 0x9bb3u)  /* U+5CD9 CJK UNIFIED IDEOGRAPH-5CD9 */
#define SJISLIT_TABLE_峠(f) f("\x93\xbb", 0x93bbu)  /* U+5CE0 CJK UNIFIED IDEOGRAPH-5CE0 */
#define SJISLIT_TABLE_峡(f) f("\x8b\xac", 0x8bacu)  /* U+5CE1 CJK UNIFIED IDEOGRAPH-5CE1 */
#define SJISLIT_TABLE_峨(f) f("\x89\xe3", 0x89e3u)  /* U+5CE8 CJK UNIFIED IDEOGRAPH-5CE8 */
#define SJISLIT_TABLE_峩(f) f("\x9b\xb4", 0x9bb4u)  /* U+5CE9 CJK UNIFIED IDEOGRAPH-5CE9 */
#define SJISLIT_TABLE_峪(f) f("\x9b\xb9", 0x9bb9u)  /* U+5CEA CJK UNIFIED IDEOGRAPH-5CEA */
#define SJISLIT_TABLE_峭(f) f("\x9b\xb7", 0x9bb7u)  /* U+5CED CJK UNIFIED IDEOGRAPH-5CED */
#define SJISLIT_TABLE_峯(f) f("\x95\xf5", 0x95f5u)  /* U+5CEF CJK UNIFIED IDEOGRAPH-5CEF */
#define SJISLIT_TABLE_峰(f) f("\x95\xf4", 0x95f4u)  /* U+5CF0 CJK UNIFIED IDEOGRAPH-5CF0 */
#define SJISLIT_TABLE_峵(f) f("\xed\x92", 0xed92u)  /* U+5CF5 CJK UNIFIED IDEOGRAPH-5CF5 */
#define SJISLIT_TABLE_島(f) f("\x93\x87", 0x9387u)  /* U+5CF6 CJK UNIFIED IDEOGRAPH-5CF6 */
#define SJISLIT_TABLE_峺(f) f("\x9b\xb6", 0x9bb6u)  /* U+5CFA CJK UNIFIED IDEOGRAPH-5CFA */
#define SJISLIT_TABLE_峻(f) f("\x8f\x73", 0x8f73u)  /* U+5CFB CJK UNIFIED IDEOGRAPH-5CFB */
#define SJISLIT_TABLE_峽(f) f("\x9b\xb5", 0x9bb5u)  /* U+5CFD CJK UNIFIED IDEOGRAPH-5CFD */
#define SJISLIT_TABLE_崇(f) f("\x90\x92", 0x9092u)  /* U+5D07 CJK UNIFIED IDEOGRAPH-5D07 */
#define SJISLIT_TABLE_崋(f) f("\x9b\xba", 0x9bbau)  /* U+5D0B CJK UNIFIED IDEOGRAPH-5D0B */
#define SJISLIT_TABLE_崎(f) f("\x8d\xe8", 0x8de8u)  /* U+5D0E CJK UNIFIED IDEOGRAPH-5D0E */
#define SJISLIT_TABLE_崑(f) f("\x9b\xc0", 0x9bc0u)  /* U+5D11 CJK UNIFIED IDEOGRAPH-5D11 */
#define SJISLIT_TABLE_崔(f) f("\x9b\xc1", 0x9bc1u)  /* U+5D14 CJK UNIFIED IDEOGRAPH-5D14 */
#define SJISLIT_TABLE_崕(f) f("\x9b\xbb", 0x9bbbu)  /* U+5D15 CJK UNIFIED IDEOGRAPH-5D15 */
#define SJISLIT_TABLE_崖(f) f("\x8a\x52", 0x8a52u)  /* U+5D16 CJK UNIFIED IDEOGRAPH-5D16 */
#define SJISLIT_TABLE_崗(f) f("\x9b\xbc", 0x9bbcu)  /* U+5D17 CJK UNIFIED IDEOGRAPH-5D17 */
#define SJISLIT_TABLE_崘(f) f("\x9b\xc5", 0x9bc5u)  /* U+5D18 CJK UNIFIED IDEOGRAPH-5D18 */
#define SJISLIT_TABLE_崙(f) f("\x9b\xc4", 0x9bc4u)  /* U+5D19 CJK UNIFIED IDEOGRAPH-5D19 */
#define SJISLIT_TABLE_崚(f) f("\x9b\xc3", 0x9bc3u)  /* U+5D1A CJK UNIFIED IDEOGRAPH-5D1A */
#define SJISLIT_TABLE_崛(f) f("\x9b\xbf", 0x9bbfu)  /* U+5D1B CJK UNIFIED IDEOGRAPH-5D1B */
#define SJISLIT_TABLE_崟(f) f("\x9b\xbe", 0x9bbeu)  /* U+5D1F CJK UNIFIED IDEOGRAPH-5D1F */
#define SJISLIT_TABLE_崢(f) f("\x9b\xc2", 0x9bc2u)  /* U+5D22 CJK UNIFIED IDEOGRAPH-5D22 */
#define SJISLIT_TABLE_崧(f) f("\xed\x93", 0xed93u)  /* U+5D27 CJK UNIFIED IDEOGRAPH-5D27 */
#define SJISLIT_TABLE_崩(f) f("\x95\xf6", 0x95f6u)  /* U+5D29 CJK UNIFIED IDEOGRAPH-5D29 */
#define SJISLIT_TABLE_嵂(f) f("\xed\x96", 0xed96u)  /* U+5D42 CJK UNIFIED IDEOGRAPH-5D42 */
#define SJISLIT_TABLE_嵋(f) f("\x9b\xc9", 0x9bc9u)  /* U+5D4B CJK UNIFIED IDEOGRAPH-5D4B */
#define SJISLIT_TABLE_嵌(f) f("\x9b\xc6", 0x9bc6u)  /* U+5D4C CJK UNIFIED IDEOGRAPH-5D4C */
#define SJISLIT_TABLE_嵎(f) f("\x9b\xc8", 0x9bc8u)  /* U+5D4E CJK UNIFIED IDEOGRAPH-5D4E */
#define SJISLIT_TABLE_嵐(f) f("\x97\x92", 0x9792u)  /* U+5D50 CJK UNIFIED IDEOGRAPH-5D50 */
#define SJISLIT_TABLE_嵒(f) f("\x9b\xc7", 0x9bc7u)  /* U+5D52 CJK UNIFIED IDEOGRAPH-5D52 */
#define SJISLIT_TABLE_嵓(f) f("\xed\x94", 0xed94u)  /* U+5D53 CJK UNIFIED IDEOGRAPH-5D53 */
#define SJISLIT_TABLE_嵜(f) f("\x9b\xbd", 0x9bbdu)  /* U+5D5C CJK UNIFIED IDEOGRAPH-5D5C */
#define SJISLIT_TABLE_嵩(f) f("\x90\x93", 0x9093u)  /* U+5D69 CJK UNIFIED IDEOGRAPH-5D69 */
#define SJISLIT_TABLE_嵬(f) f("\x9b\xca", 0x9bcau)  /* U+5D6C CJK UNIFIED IDEOGRAPH-5D6C */
#define SJISLIT_TABLE_嵭(f) f("\xed\x97", 0xed97u)  /* U+5D6D CJK UNIFIED IDEOGRAPH-5D6D */
#define SJISLIT_TABLE_嵯(f) f("\x8d\xb5", 0x8db5u)  /* U+5D6F CJK UNIFIED IDEOGRAPH-5D6F */
#define SJISLIT_TABLE_嵳(f) f("\x9b\xcb", 0x9bcbu)  /* U+5D73 CJK UNIFIED IDEOGRAPH-5D73 */
#define SJISLIT_TABLE_嵶(f) f("\x9b\xcc", 0x9bccu)  /* U+5D76 CJK UNIFIED IDEOGRAPH-5D76 */
#define SJISLIT_TABLE_嶂(f) f("\x9b\xcf", 0x9bcfu)  /* U+5D82 CJK UNIFIED IDEOGRAPH-5D82 */
#define SJISLIT_TABLE_嶄(f) f("\x9b\xce", 0x9bceu)  /* U+5D84 CJK UNIFIED IDEOGRAPH-5D84 */
#define SJISLIT_TABLE_嶇(f) f("\x9b\xcd", 0x9bcdu)  /* U+5D87 CJK UNIFIED IDEOGRAPH-5D87 */
#define SJISLIT_TABLE_嶋(f) f("\x93\x88", 0x9388u)  /* U+5D8B CJK UNIFIED IDEOGRAPH-5D8B */
#define SJISLIT_TABLE_嶌(f) f("\x9b\xb8", 0x9bb8u)  /* U+5D8C CJK UNIFIED IDEOGRAPH-5D8C */
#define SJISLIT_TABLE_嶐(f) f("\x9b\xd5", 0x9bd5u)  /* U+5D90 CJK UNIFIED IDEOGRAPH-5D90 */
#define SJISLIT_TABLE_嶝(f) f("\x9b\xd1", 0x9bd1u)  /* U+5D9D CJK UNIFIED IDEOGRAPH-5D9D */
#define SJISLIT_TABLE_嶢(f) f("\x9b\xd0", 0x9bd0u)  /* U+5DA2 CJK UNIFIED IDEOGRAPH-5DA2 */
#define SJISLIT_TABLE_嶬(f) f("\x9b\xd2", 0x9bd2u)  /* U+5DAC CJK UNIFIED IDEOGRAPH-5DAC */
#define SJISLIT_TABLE_嶮(f) f("\x9b\xd3", 0x9bd3u)  /* U+5DAE CJK UNIFIED IDEOGRAPH-5DAE */
#define SJISLIT_TABLE_嶷(f) f("\x9b\xd6", 0x9bd6u)  /* U+5DB7 CJK UNIFIED IDEOGRAPH-5DB7 */
#define SJISLIT_TABLE_嶸(f) f("\xed\x98", 0xed98u)  /* U+5DB8 CJK UNIFIED IDEOGRAPH-5DB8 */
#define SJISLIT_TABLE_嶹(f) f("\xed\x99", 0xed99u)  /* U+5DB9 CJK UNIFIED IDEOGRAPH-5DB9 */
#define SJISLIT_TABLE_嶺(f) f("\x97\xe4", 0x97e4u)  /* U+5DBA CJK UNIFIED IDEOGRAPH-5DBA */
#define SJISLIT_TABLE_嶼(f) f("\x9b\xd7", 0x9bd7u)  /* U+5DBC CJK UNIFIED IDEOGRAPH-5DBC */
#define SJISLIT_TABLE_嶽(f) f("\x9b\xd4", 0x9bd4u)  /* U+5DBD CJK UNIFIED IDEOGRAPH-5DBD */
#define SJISLIT_TABLE_巉(f) f("\x9b\xd8", 0x9bd8u)  /* U+5DC9 CJK UNIFIED IDEOGRAPH-5DC9 */
#define SJISLIT_TABLE_巌(f) f("\x8a\xde", 0x8adeu)  /* U+5DCC CJK UNIFIED IDEOGRAPH-5DCC */
#define SJISLIT_TABLE_巍(f) f("\x9b\xd9", 0x9bd9u)  /* U+5DCD CJK UNIFIED IDEOGRAPH-5DCD */
#define SJISLIT_TABLE_巐(f) f("\xed\x9a", 0xed9au)  /* U+5DD0 CJK UNIFIED IDEOGRAPH-5DD0 */
#define SJISLIT_TABLE_巒(f) f("\x9b\xdb", 0x9bdbu)  /* U+5DD2 CJK UNIFIED IDEOGRAPH-5DD2 */
#define SJISLIT_TABLE_巓(f) f("\x9b\xda", 0x9bdau)  /* U+5DD3 CJK UNIFIED IDEOGRAPH-5DD3 */
#define SJISLIT_TABLE_巖(f) f("\x9b\xdc", 0x9bdcu)  /* U+5DD6 CJK UNIFIED IDEOGRAPH-5DD6 */
#define SJISLIT_TABLE_巛(f) f("\x9b\xdd", 0x9bddu)  /* U+5DDB CJK UNIFIED IDEOGRAPH-5DDB */
#define SJISLIT_TABLE_川(f) f("\x90\xec", 0x90ecu)  /* U+5DDD CJK UNIFIED IDEOGRAPH-5DDD */
#define SJISLIT_TABLE_州(f) f("\x8f\x42", 0x8f42u)  /* U+5DDE CJK UNIFIED IDEOGRAPH-5DDE */
#define SJISLIT_TABLE_巡(f) f("\x8f\x84", 0x8f84u)  /* U+5DE1 CJK UNIFIED IDEOGRAPH-5DE1 */
#define SJISLIT_TABLE_巣(f) f("\x91\x83", 0x9183u)  /* U+5DE3 CJK UNIFIED IDEOGRAPH-5DE3 */
#define SJISLIT_TABLE_工(f) f("\x8d\x48", 0x8d48u)  /* U+5DE5 CJK UNIFIED IDEOGRAPH-5DE5 */
#define SJISLIT_TABLE_左(f) f("\x8d\xb6", 0x8db6u)  /* U+5DE6 CJK UNIFIED IDEOGRAPH-5DE6 */
#define SJISLIT_TABLE_巧(f) f("\x8d\x49", 0x8d49u)  /* U+5DE7 CJK UNIFIED IDEOGRAPH-5DE7 */
#define SJISLIT_TABLE_巨(f) f("\x8b\x90", 0x8b90u)  /* U+5DE8 CJK UNIFIED IDEOGRAPH-5DE8 */
#define SJISLIT_TABLE_巫(f) f("\x9b\xde", 0x9bdeu)  /* U+5DEB CJK UNIFIED IDEOGRAPH-5DEB */
#define SJISLIT_TABLE_差(f) f("\x8d\xb7", 0x8db7u)  /* U+5DEE CJK UNIFIED IDEOGRAPH-5DEE */
#define SJISLIT_TABLE_己(f) f("\x8c\xc8", 0x8cc8u)  /* U+5DF1 CJK UNIFIED IDEOGRAPH-5DF1 */
#define SJISLIT_TABLE_已(f) f("\x9b\xdf", 0x9bdfu)  /* U+5DF2 CJK UNIFIED IDEOGRAPH-5DF2 */
#define SJISLIT_TABLE_巳(f) f("\x96\xa4", 0x96a4u)  /* U+5DF3 CJK UNIFIED IDEOGRAPH-5DF3 */
#define SJISLIT_TABLE_巴(f) f("\x94\x62", 0x9462u)  /* U+5DF4 CJK UNIFIED IDEOGRAPH-5DF4 */
#define SJISLIT_TABLE_巵(f) f("\x9b\xe0", 0x9be0u)  /* U+5DF5 CJK UNIFIED IDEOGRAPH-5DF5 */
#define SJISLIT_TABLE_巷(f) f("\x8d\x4a", 0x8d4au)  /* U+5DF7 CJK UNIFIED IDEOGRAPH-5DF7 */
#define SJISLIT_TABLE_巻(f) f("\x8a\xaa", 0x8aaau)  /* U+5DFB CJK UNIFIED IDEOGRAPH-5DFB */
#define SJISLIT_TABLE_巽(f) f("\x92\x46", 0x9246u)  /* U+5DFD CJK UNIFIED IDEOGRAPH-5DFD */
#define SJISLIT_TABLE_巾(f) f("\x8b\xd0", 0x8bd0u)  /* U+5DFE CJK UNIFIED IDEOGRAPH-5DFE */
#define SJISLIT_TABLE_市(f) f("\x8e\x73", 0x8e73u)  /* U+5E02 CJK UNIFIED IDEOGRAPH-5E02 */
#define SJISLIT_TABLE_布(f) f("\x95\x7a", 0x957au)  /* U+5E03 CJK UNIFIED IDEOGRAPH-5E03 */
#define SJISLIT_TABLE_帆(f) f("\x94\xbf", 0x94bfu)  /* U+5E06 CJK UNIFIED IDEOGRAPH-5E06 */
#define SJISLIT_TABLE_帋(f) f("\x9b\xe1", 0x9be1u)  /* U+5E0B CJK UNIFIED IDEOGRAPH-5E0B */
#define SJISLIT_TABLE_希(f) f("\x8a\xf3", 0x8af3u)  /* U+5E0C CJK UNIFIED IDEOGRAPH-5E0C */
#define SJISLIT_TABLE_帑(f) f("\x9b\xe4", 0x9be4u)  /* U+5E11 CJK UNIFIED IDEOGRAPH-5E11 */
#define SJISLIT_TABLE_帖(f) f("\x92\x9f", 0x929fu)  /* U+5E16 CJK UNIFIED IDEOGRAPH-5E16 */
#define SJISLIT_TABLE_帙(f) f("\x9b\xe3", 0x9be3u)  /* U+5E19 CJK UNIFIED IDEOGRAPH-5E19 */
#define SJISLIT_TABLE_帚(f) f("\x9b\xe2", 0x9be2u)  /* U+5E1A CJK UNIFIED IDEOGRAPH-5E1A */
#define SJISLIT_TABLE_帛(f) f("\x9b\xe5", 0x9be5u)  /* U+5E1B CJK UNIFIED IDEOGRAPH-5E1B */
#define SJISLIT_TABLE_帝(f) f("\x92\xe9", 0x92e9u)  /* U+5E1D CJK UNIFIED IDEOGRAPH-5E1D */
#define SJISLIT_TABLE_帥(f) f("\x90\x83", 0x9083u)  /* U+5E25 CJK UNIFIED IDEOGRAPH-5E25 */
#define SJISLIT_TABLE_師(f) f("\x8e\x74", 0x8e74u)  /* U+5E2B CJK UNIFIED IDEOGRAPH-5E2B */
#define SJISLIT_TABLE_席(f) f("\x90\xc8", 0x90c8u)  /* U+5E2D CJK UNIFIED IDEOGRAPH-5E2D */
#define SJISLIT_TABLE_帯(f) f("\x91\xd1", 0x91d1u)  /* U+5E2F CJK UNIFIED IDEOGRAPH-5E2F */
#define SJISLIT_TABLE_帰(f) f("\x8b\x41", 0x8b41u)  /* U+5E30 CJK UNIFIED IDEOGRAPH-5E30 */
#define SJISLIT_TABLE_帳(f) f("\x92\xa0", 0x92a0u)  /* U+5E33 CJK UNIFIED IDEOGRAPH-5E33 */
#define SJISLIT_TABLE_帶(f) f("\x9b\xe6", 0x9be6u)  /* U+5E36 CJK UNIFIED IDEOGRAPH-5E36 */
#define SJISLIT_TABLE_帷(f) f("\x9b\xe7", 0x9be7u)  /* U+5E37 CJK UNIFIED IDEOGRAPH-5E37 */
#define SJISLIT_TABLE_常(f) f("\x8f\xed", 0x8fedu)  /* U+5E38 CJK UNIFIED IDEOGRAPH-5E38 */
#define SJISLIT_TABLE_帽(f) f("\x96\x58", 0x9658u)  /* U+5E3D CJK UNIFIED IDEOGRAPH-5E3D */
#define SJISLIT_TABLE_幀(f) f("\x9b\xea", 0x9beau)  /* U+5E40 CJK UNIFIED IDEOGRAPH-5E40 */
#define SJISLIT_TABLE_幃(f) f("\x9b\xe9", 0x9be9u)  /* U+5E43 CJK UNIFIED IDEOGRAPH-5E43 */
#define SJISLIT_TABLE_幄(f) f("\x9b\xe8", 0x9be8u)  /* U+5E44 CJK UNIFIED IDEOGRAPH-5E44 */
#define SJISLIT_TABLE_幅(f) f("\x95\x9d", 0x959du)  /* U+5E45 CJK UNIFIED IDEOGRAPH-5E45 */
#define SJISLIT_TABLE_幇(f) f("\x9b\xf1", 0x9bf1u)  /* U+5E47 CJK UNIFIED IDEOGRAPH-5E47 */
#define SJISLIT_TABLE_幌(f) f("\x96\x79", 0x9679u)  /* U+5E4C CJK UNIFIED IDEOGRAPH-5E4C */
#define SJISLIT_TABLE_幎(f) f("\x9b\xeb", 0x9bebu)  /* U+5E4E CJK UNIFIED IDEOGRAPH-5E4E */
#define SJISLIT_TABLE_幔(f) f("\x9b\xed", 0x9bedu)  /* U+5E54 CJK UNIFIED IDEOGRAPH-5E54 */
#define SJISLIT_TABLE_幕(f) f("\x96\x8b", 0x968bu)  /* U+5E55 CJK UNIFIED IDEOGRAPH-5E55 */
#define SJISLIT_TABLE_幗(f) f("\x9b\xec", 0x9becu)  /* U+5E57 CJK UNIFIED IDEOGRAPH-5E57 */
#define SJISLIT_TABLE_幟(f) f("\x9b\xee", 0x9beeu)  /* U+5E5F CJK UNIFIED IDEOGRAPH-5E5F */
#define SJISLIT_TABLE_幡(f) f("\x94\xa6", 0x94a6u)  /* U+5E61 CJK UNIFIED IDEOGRAPH-5E61 */
#define SJISLIT_TABLE_幢(f) f("\x9b\xef", 0x9befu)  /* U+5E62 CJK UNIFIED IDEOGRAPH-5E62 */
#define SJISLIT_TABLE_幣(f) f("\x95\xbc", 0x95bcu)  /* U+5E63 CJK UNIFIED IDEOGRAPH-5E63 */
#define SJISLIT_TABLE_幤(f) f("\x9b\xf0", 0x9bf0u)  /* U+5E64 CJK UNIFIED IDEOGRAPH-5E64 */
#define SJISLIT_TABLE_干(f) f("\x8a\xb1", 0x8ab1u)  /* U+5E72 CJK UNIFIED IDEOGRAPH-5E72 */
#define SJISLIT_TABLE_平(f) f("\x95\xbd", 0x95bdu)  /* U+5E73 CJK UNIFIED IDEOGRAPH-5E73 */
#define SJISLIT_TABLE_年(f) f("\x94\x4e", 0x944eu)  /* U+5E74 CJK UNIFIED IDEOGRAPH-5E74 */
#define SJISLIT_TABLE_幵(f) f("\x9b\xf2", 0x9bf2u)  /* U+5E75 CJK UNIFIED IDEOGRAPH-5E75 */
#define SJISLIT_TABLE_并(f) f("\x9b\xf3", 0x9bf3u)  /* U+5E76 CJK UNIFIED IDEOGRAPH-5E76 */
#define SJISLIT_TABLE_幸(f) f("\x8d\x4b", 0x8d4bu)  /* U+5E78 CJK UNIFIED IDEOGRAPH-5E78 */
#define SJISLIT_TABLE_幹(f) f("\x8a\xb2", 0x8ab2u)  /* U+5E79 CJK UNIFIED IDEOGRAPH-5E79 */
#define SJISLIT_TABLE_幺(f) f("\x9b\xf4", 0x9bf4u)  /* U+5E7A CJK UNIFIED IDEOGRAPH-5E7A */
#define SJISLIT_TABLE_幻(f) f("\x8c\xb6", 0x8cb6u)  /* U+5E7B CJK UNIFIED IDEOGRAPH-5E7B */
#define SJISLIT_TABLE_幼(f) f("\x97\x63", 0x9763u)  /* U+5E7C CJK UNIFIED IDEOGRAPH-5E7C */
#define SJISLIT_TABLE_幽(f) f("\x97\x48", 0x9748u)  /* U+5E7D CJK UNIFIED IDEOGRAPH-5E7D */
#define SJISLIT_TABLE_幾(f) f("\x8a\xf4", 0x8af4u)  /* U+5E7E CJK UNIFIED IDEOGRAPH-5E7E */
#define SJISLIT_TABLE_广(f) f("\x9b\xf6", 0x9bf6u)  /* U+5E7F CJK UNIFIED IDEOGRAPH-5E7F */
#define SJISLIT_TABLE_庁(f) f("\x92\xa1", 0x92a1u)  /* U+5E81 CJK UNIFIED IDEOGRAPH-5E81 */
#define SJISLIT_TABLE_広(f) f("\x8d\x4c", 0x8d4cu)  /* U+5E83 CJK UNIFIED IDEOGRAPH-5E83 */
#define SJISLIT_TABLE_庄(f) f("\x8f\xaf", 0x8fafu)  /* U+5E84 CJK UNIFIED IDEOGRAPH-5E84 */
#define SJISLIT_TABLE_庇(f) f("\x94\xdd", 0x94ddu)  /* U+5E87 CJK UNIFIED IDEOGRAPH-5E87 */
#define SJISLIT_TABLE_床(f) f("\x8f\xb0", 0x8fb0u)  /* U+5E8A CJK UNIFIED IDEOGRAPH-5E8A */
#define SJISLIT_TABLE_序(f) f("\x8f\x98", 0x8f98u)  /* U+5E8F CJK UNIFIED IDEOGRAPH-5E8F */
#define SJISLIT_TABLE_底(f) f("\x92\xea", 0x92eau)  /* U+5E95 CJK UNIFIED IDEOGRAPH-5E95 */
#define SJISLIT_TABLE_庖(f) f("\x95\xf7", 0x95f7u)  /* U+5E96 CJK UNIFIED IDEOGRAPH-5E96 */
#define SJISLIT_TABLE_店(f) f("\x93\x58", 0x9358u)  /* U+5E97 CJK UNIFIED IDEOGRAPH-5E97 */
#define SJISLIT_TABLE_庚(f) f("\x8d\x4d", 0x8d4du)  /* U+5E9A CJK UNIFIED IDEOGRAPH-5E9A */
#define SJISLIT_TABLE_府(f) f("\x95\x7b", 0x957bu)  /* U+5E9C CJK UNIFIED IDEOGRAPH-5E9C */
#define SJISLIT_TABLE_庠(f) f("\x9b\xf7", 0x9bf7u)  /* U+5EA0 CJK UNIFIED IDEOGRAPH-5EA0 */
#define SJISLIT_TABLE_度(f) f("\x93\x78", 0x9378u)  /* U+5EA6 CJK UNIFIED IDEOGRAPH-5EA6 */
#define SJISLIT_TABLE_座(f) f("\x8d\xc0", 0x8dc0u)  /* U+5EA7 CJK UNIFIED IDEOGRAPH-5EA7 */
#define SJISLIT_TABLE_庫(f) f("\x8c\xc9", 0x8cc9u)  /* U+5EAB CJK UNIFIED IDEOGRAPH-5EAB */
#define SJISLIT_TABLE_庭(f) f("\x92\xeb", 0x92ebu)  /* U+5EAD CJK UNIFIED IDEOGRAPH-5EAD */
#define SJISLIT_TABLE_庵(f) f("\x88\xc1", 0x88c1u)  /* U+5EB5 CJK UNIFIED IDEOGRAPH-5EB5 */
#define SJISLIT_TABLE_庶(f) f("\x8f\x8e", 0x8f8eu)  /* U+5EB6 CJK UNIFIED IDEOGRAPH-5EB6 */
#define SJISLIT_TABLE_康(f) f("\x8d\x4e", 0x8d4eu)  /* U+5EB7 CJK UNIFIED IDEOGRAPH-5EB7 */
#define SJISLIT_TABLE_庸(f) f("\x97\x66", 0x9766u)  /* U+5EB8 CJK UNIFIED IDEOGRAPH-5EB8 */
#define SJISLIT_TABLE_廁(f) f("\x9b\xf8", 0x9bf8u)  /* U+5EC1 CJK UNIFIED IDEOGRAPH-5EC1 */
#define SJISLIT_TABLE_廂(f) f("\x9b\xf9", 0x9bf9u)  /* U+5EC2 CJK UNIFIED IDEOGRAPH-5EC2 */
#define SJISLIT_TABLE_廃(f) f("\x94\x70", 0x9470u)  /* U+5EC3 CJK UNIFIED IDEOGRAPH-5EC3 */
#define SJISLIT_TABLE_廈(f) f("\x9b\xfa", 0x9bfau)  /* U+5EC8 CJK UNIFIED IDEOGRAPH-5EC8 */
#define SJISLIT_TABLE_廉(f) f("\x97\xf5", 0x97f5u)  /* U+5EC9 CJK UNIFIED IDEOGRAPH-5EC9 */
#define SJISLIT_TABLE_廊(f) f("\x98\x4c", 0x984cu)  /* U+5ECA CJK UNIFIED IDEOGRAPH-5ECA */
#define SJISLIT_TABLE_廏(f) f("\x9b\xfc", 0x9bfcu)  /* U+5ECF CJK UNIFIED IDEOGRAPH-5ECF */
#define SJISLIT_TABLE_廐(f) f("\x9b\xfb", 0x9bfbu)  /* U+5ED0 CJK UNIFIED IDEOGRAPH-5ED0 */
#define SJISLIT_TABLE_廓(f) f("\x8a\x66", 0x8a66u)  /* U+5ED3 CJK UNIFIED IDEOGRAPH-5ED3 */
#define SJISLIT_TABLE_廖(f) f("\x9c\x40", 0x9c40u)  /* U+5ED6 CJK UNIFIED IDEOGRAPH-5ED6 */
#define SJISLIT_TABLE_廚(f) f("\x9c\x43", 0x9c43u)  /* U+5EDA CJK UNIFIED IDEOGRAPH-5EDA */
#define SJISLIT_TABLE_廛(f) f("\x9c\x44", 0x9c44u)  /* U+5EDB CJK UNIFIED IDEOGRAPH-5EDB */
#define SJISLIT_TABLE_廝(f) f("\x9c\x42", 0x9c42u)  /* U+5EDD CJK UNIFIED IDEOGRAPH-5EDD */
#define SJISLIT_TABLE_廟(f) f("\x95\x5f", 0x955fu)  /* U+5EDF CJK UNIFIED IDEOGRAPH-5EDF */
#define SJISLIT_TABLE_廠(f) f("\x8f\xb1", 0x8fb1u)  /* U+5EE0 CJK UNIFIED IDEOGRAPH-5EE0 */
#define SJISLIT_TABLE_廡(f) f("\x9c\x46", 0x9c46u)  /* U+5EE1 CJK UNIFIED IDEOGRAPH-5EE1 */
#define SJISLIT_TABLE_廢(f) f("\x9c\x45", 0x9c45u)  /* U+5EE2 CJK UNIFIED IDEOGRAPH-5EE2 */
#define SJISLIT_TABLE_廣(f) f("\x9c\x41", 0x9c41u)  /* U+5EE3 CJK UNIFIED IDEOGRAPH-5EE3 */
#define SJISLIT_TABLE_廨(f) f("\x9c\x47", 0x9c47u)  /* U+5EE8 CJK UNIFIED IDEOGRAPH-5EE8 */
#define SJISLIT_TABLE_廩(f) f("\x9c\x48", 0x9c48u)  /* U+5EE9 CJK UNIFIED IDEOGRAPH-5EE9 */
#define SJISLIT_TABLE_廬(f) f("\x9c\x49", 0x9c49u)  /* U+5EEC CJK UNIFIED IDEOGRAPH-5EEC */
#define SJISLIT_TABLE_廰(f) f("\x9c\x4c", 0x9c4cu)  /* U+5EF0 CJK UNIFIED IDEOGRAPH-5EF0 */
#define SJISLIT_TABLE_廱(f) f("\x9c\x4a", 0x9c4au)  /* U+5EF1 CJK UNIFIED IDEOGRAPH-5EF1 */
#define SJISLIT_TABLE_廳(f) f("\x9c\x4b", 0x9c4bu)  /* U+5EF3 CJK UNIFIED IDEOGRAPH-5EF3 */
#define SJISLIT_TABLE_廴(f) f("\x9c\x4d", 0x9c4du)  /* U+5EF4 CJK UNIFIED IDEOGRAPH-5EF4 */
#define SJISLIT_TABLE_延(f) f("\x89\x84", 0x8984u)  /* U+5EF6 CJK UNIFIED IDEOGRAPH-5EF6 */
#define SJISLIT_TABLE_廷(f) f("\x92\xec", 0x92ecu)  /* U+5EF7 CJK UNIFIED IDEOGRAPH-5EF7 */
#define SJISLIT_TABLE_廸(f) f("\x9c\x4e", 0x9c4eu)  /* U+5EF8 CJK UNIFIED IDEOGRAPH-5EF8 */
#define SJISLIT_TABLE_建(f) f("\x8c\x9a", 0x8c9au)  /* U+5EFA CJK UNIFIED IDEOGRAPH-5EFA */
#define SJISLIT_TABLE_廻(f) f("\x89\xf4", 0x89f4u)  /* U+5EFB CJK UNIFIED IDEOGRAPH-5EFB */
#define SJISLIT_TABLE_廼(f) f("\x94\x55", 0x9455u)  /* U+5EFC CJK UNIFIED IDEOGRAPH-5EFC */
#define SJISLIT_TABLE_廾(f) f("\x9c\x4f", 0x9c4fu)  /* U+5EFE CJK UNIFIED IDEOGRAPH-5EFE */
#define SJISLIT_TABLE_廿(f) f("\x93\xf9", 0x93f9u)  /* U+5EFF CJK UNIFIED IDEOGRAPH-5EFF */
#define SJISLIT_TABLE_弁(f) f("\x95\xd9", 0x95d9u)  /* U+5F01 CJK UNIFIED IDEOGRAPH-5F01 */
#define SJISLIT_TABLE_弃(f) f("\x9c\x50", 0x9c50u)  /* U+5F03 CJK UNIFIED IDEOGRAPH-5F03 */
#define SJISLIT_TABLE_弄(f) f("\x98\x4d", 0x984du)  /* U+5F04 CJK UNIFIED IDEOGRAPH-5F04 */
#define SJISLIT_TABLE_弉(f) f("\x9c\x51", 0x9c51u)  /* U+5F09 CJK UNIFIED IDEOGRAPH-5F09 */
#define SJISLIT_TABLE_弊(f) f("\x95\xbe", 0x95beu)  /* U+5F0A CJK UNIFIED IDEOGRAPH-5F0A */
#define SJISLIT_TABLE_弋(f) f("\x9c\x54", 0x9c54u)  /* U+5F0B CJK UNIFIED IDEOGRAPH-5F0B */
#define SJISLIT_TABLE_弌(f) f("\x98\x9f", 0x989fu)  /* U+5F0C CJK UNIFIED IDEOGRAPH-5F0C */
#define SJISLIT_TABLE_弍(f) f("\x98\xaf", 0x98afu)  /* U+5F0D CJK UNIFIED IDEOGRAPH-5F0D */
#define SJISLIT_TABLE_式(f) f("\x8e\xae", 0x8eaeu)  /* U+5F0F CJK UNIFIED IDEOGRAPH-5F0F */
#define SJISLIT_TABLE_弐(f) f("\x93\xf3", 0x93f3u)  /* U+5F10 CJK UNIFIED IDEOGRAPH-5F10 */
#define SJISLIT_TABLE_弑(f) f("\x9c\x55", 0x9c55u)  /* U+5F11 CJK UNIFIED IDEOGRAPH-5F11 */
#define SJISLIT_TABLE_弓(f) f("\x8b\x7c", 0x8b7cu)  /* U+5F13 CJK UNIFIED IDEOGRAPH-5F13 */
#define SJISLIT_TABLE_弔(f) f("\x92\xa2", 0x92a2u)  /* U+5F14 CJK UNIFIED IDEOGRAPH-5F14 */
#define SJISLIT_TABLE_引(f) f("\x88\xf8", 0x88f8u)  /* U+5F15 CJK UNIFIED IDEOGRAPH-5F15 */
#define SJISLIT_TABLE_弖(f) f("\x9c\x56", 0x9c56u)  /* U+5F16 CJK UNIFIED IDEOGRAPH-5F16 */
#define SJISLIT_TABLE_弗(f) f("\x95\xa4", 0x95a4u)  /* U+5F17 CJK UNIFIED IDEOGRAPH-5F17 */
#define SJISLIT_TABLE_弘(f) f("\x8d\x4f", 0x8d4fu)  /* U+5F18 CJK UNIFIED IDEOGRAPH-5F18 */
#define SJISLIT_TABLE_弛(f) f("\x92\x6f", 0x926fu)  /* U+5F1B CJK UNIFIED IDEOGRAPH-5F1B */
#define SJISLIT_TABLE_弟(f) f("\x92\xed", 0x92edu)  /* U+5F1F CJK UNIFIED IDEOGRAPH-5F1F */
#define SJISLIT_TABLE_弡(f) f("\xed\x9b", 0xed9bu)  /* U+5F21 CJK UNIFIED IDEOGRAPH-5F21 */
#define SJISLIT_TABLE_弥(f) f("\x96\xed", 0x96edu)  /* U+5F25 CJK UNIFIED IDEOGRAPH-5F25 */
#define SJISLIT_TABLE_弦(f) f("\x8c\xb7", 0x8cb7u)  /* U+5F26 CJK UNIFIED IDEOGRAPH-5F26 */
#define SJISLIT_TABLE_弧(f) f("\x8c\xca", 0x8ccau)  /* U+5F27 CJK UNIFIED IDEOGRAPH-5F27 */
#define SJISLIT_TABLE_弩(f) f("\x9c\x57", 0x9c57u)  /* U+5F29 CJK UNIFIED IDEOGRAPH-5F29 */
#define SJISLIT_TABLE_弭(f) f("\x9c\x58", 0x9c58u)  /* U+5F2D CJK UNIFIED IDEOGRAPH-5F2D */
#define SJISLIT_TABLE_弯(f) f("\x9c\x5e", 0x9c5eu)  /* U+5F2F CJK UNIFIED IDEOGRAPH-5F2F */
#define SJISLIT_TABLE_弱(f) f("\x8e\xe3", 0x8ee3u)  /* U+5F31 CJK UNIFIED IDEOGRAPH-5F31 */
#define SJISLIT_TABLE_弴(f) f("\xed\x9c", 0xed9cu)  /* U+5F34 CJK UNIFIED IDEOGRAPH-5F34 */
#define SJISLIT_TABLE_張(f) f("\x92\xa3", 0x92a3u)  /* U+5F35 CJK UNIFIED IDEOGRAPH-5F35 */
#define SJISLIT_TABLE_強(f) f("\x8b\xad", 0x8badu)  /* U+5F37 CJK UNIFIED IDEOGRAPH-5F37 */
#define SJISLIT_TABLE_弸(f) f("\x9c\x59", 0x9c59u)  /* U+5F38 CJK UNIFIED IDEOGRAPH-5F38 */
#define SJISLIT_TABLE_弼(f) f("\x95\x4a", 0x954au)  /* U+5F3C CJK UNIFIED IDEOGRAPH-5F3C */
#define SJISLIT_TABLE_弾(f) f("\x92\x65", 0x9265u)  /* U+5F3E CJK UNIFIED IDEOGRAPH-5F3E */
#define SJISLIT_TABLE_彁(f) f("\x9c\x5a", 0x9c5au)  /* U+5F41 CJK UNIFIED IDEOGRAPH-5F41 */
#define SJISLIT_TABLE_彅(f) f("\xed\x4b", 0xed4bu)  /* U+5F45 CJK UNIFIED IDEOGRAPH-5F45 */
#define SJISLIT_TABLE_彈(f) f("\x9c\x5b", 0x9c5bu)  /* U+5F48 CJK UNIFIED IDEOGRAPH-5F48 */
#define SJISLIT_TABLE_彊(f) f("\x8b\xae", 0x8baeu)  /* U+5F4A CJK UNIFIED IDEOGRAPH-5F4A */
#define SJISLIT_TABLE_彌(f) f("\x9c\x5c", 0x9c5cu)  /* U+5F4C CJK UNIFIED IDEOGRAPH-5F4C */
#define SJISLIT_TABLE_彎(f) f("\x9c\x5d", 0x9c5du)  /* U+5F4E CJK UNIFIED IDEOGRAPH-5F4E */
#define SJISLIT_TABLE_彑(f) f("\x9c\x5f", 0x9c5fu)  /* U+5F51 CJK UNIFIED IDEOGRAPH-5F51 */
#define SJISLIT_TABLE_当(f) f("\x93\x96", 0x9396u)  /* U+5F53 CJK UNIFIED IDEOGRAPH-5F53 */
#define SJISLIT_TABLE_彖(f) f("\x9c\x60", 0x9c60u)  /* U+5F56 CJK UNIFIED IDEOGRAPH-5F56 */
#define SJISLIT_TABLE_彗(f) f("\x9c\x61", 0x9c61u)  /* U+5F57 CJK UNIFIED IDEOGRAPH-5F57 */
#define SJISLIT_TABLE_彙(f) f("\x9c\x62", 0x9c62u)  /* U+5F59 CJK UNIFIED IDEOGRAPH-5F59 */
#define SJISLIT_TABLE_彜(f) f("\x9c\x53", 0x9c53u)  /* U+5F5C CJK UNIFIED IDEOGRAPH-5F5C */
#define SJISLIT_TABLE_彝(f) f("\x9c\x52", 0x9c52u)  /* U+5F5D CJK UNIFIED IDEOGRAPH-5F5D */
#define SJISLIT_TABLE_彡(f) f("\x9c\x63", 0x9c63u)  /* U+5F61 CJK UNIFIED IDEOGRAPH-5F61 */
#define SJISLIT_TABLE_形(f) f("\x8c\x60", 0x8c60u)  /* U+5F62 CJK UNIFIED IDEOGRAPH-5F62 */
#define SJISLIT_TABLE_彦(f) f("\x95\x46", 0x9546u)  /* U+5F66 CJK UNIFIED IDEOGRAPH-5F66 */
#define SJISLIT_TABLE_彧(f) f("\xed\x9d", 0xed9du)  /* U+5F67 CJK UNIFIED IDEOGRAPH-5F67 */
#define SJISLIT_TABLE_彩(f) f("\x8d\xca", 0x8dcau)  /* U+5F69 CJK UNIFIED IDEOGRAPH-5F69 */
#define SJISLIT_TABLE_彪(f) f("\x95\x56", 0x9556u)  /* U+5F6A CJK UNIFIED IDEOGRAPH-5F6A */
#define SJISLIT_TABLE_彫(f) f("\x92\xa4", 0x92a4u)  /* U+5F6B CJK UNIFIED IDEOGRAPH-5F6B */
#define SJISLIT_TABLE_彬(f) f("\x95\x6a", 0x956au)  /* U+5F6C CJK UNIFIED IDEOGRAPH-5F6C */
#define SJISLIT_TABLE_彭(f) f("\x9c\x64", 0x9c64u)  /* U+5F6D CJK UNIFIED IDEOGRAPH-5F6D */
#define SJISLIT_TABLE_彰(f) f("\x8f\xb2", 0x8fb2u)  /* U+5F70 CJK UNIFIED IDEOGRAPH-5F70 */
#define SJISLIT_TABLE_影(f) f("\x89\x65", 0x8965u)  /* U+5F71 CJK UNIFIED IDEOGRAPH-5F71 */
#define SJISLIT_TABLE_彳(f) f("\x9c\x65", 0x9c65u)  /* U+5F73 CJK UNIFIED IDEOGRAPH-5F73 */
#define SJISLIT_TABLE_彷(f) f("\x9c\x66", 0x9c66u)  /* U+5F77 CJK UNIFIED IDEOGRAPH-5F77 */
#define SJISLIT_TABLE_役(f) f("\x96\xf0", 0x96f0u)  /* U+5F79 CJK UNIFIED IDEOGRAPH-5F79 */
#define SJISLIT_TABLE_彼(f) f("\x94\xde", 0x94deu)  /* U+5F7C CJK UNIFIED IDEOGRAPH-5F7C */
#define SJISLIT_TABLE_彿(f) f("\x9c\x69", 0x9c69u)  /* U+5F7F CJK UNIFIED IDEOGRAPH-5F7F */
#define SJISLIT_TABLE_往(f) f("\x89\x9d", 0x899du)  /* U+5F80 CJK UNIFIED IDEOGRAPH-5F80 */
#define SJISLIT_TABLE_征(f) f("\x90\xaa", 0x90aau)  /* U+5F81 CJK UNIFIED IDEOGRAPH-5F81 */
#define SJISLIT_TABLE_徂(f) f("\x9c\x68", 0x9c68u)  /* U+5F82 CJK UNIFIED IDEOGRAPH-5F82 */
#define SJISLIT_TABLE_徃(f) f("\x9c\x67", 0x9c67u)  /* U+5F83 CJK UNIFIED IDEOGRAPH-5F83 */
#define SJISLIT_TABLE_径(f) f("\x8c\x61", 0x8c61u)  /* U+5F84 CJK UNIFIED IDEOGRAPH-5F84 */
#define SJISLIT_TABLE_待(f) f("\x91\xd2", 0x91d2u)  /* U+5F85 CJK UNIFIED IDEOGRAPH-5F85 */
#define SJISLIT_TABLE_徇(f) f("\x9c\x6d", 0x9c6du)  /* U+5F87 CJK UNIFIED IDEOGRAPH-5F87 */
#define SJISLIT_TABLE_很(f) f("\x9c\x6b", 0x9c6bu)  /* U+5F88 CJK UNIFIED IDEOGRAPH-5F88 */
#define SJISLIT_TABLE_徊(f) f("\x9c\x6a", 0x9c6au)  /* U+5F8A CJK UNIFIED IDEOGRAPH-5F8A */
#define SJISLIT_TABLE_律(f) f("\x97\xa5", 0x97a5u)  /* U+5F8B CJK UNIFIED IDEOGRAPH-5F8B */
#define SJISLIT_TABLE_後(f) f("\x8c\xe3", 0x8ce3u)  /* U+5F8C CJK UNIFIED IDEOGRAPH-5F8C */
#define SJISLIT_TABLE_徐(f) f("\x8f\x99", 0x8f99u)  /* U+5F90 CJK UNIFIED IDEOGRAPH-5F90 */
#define SJISLIT_TABLE_徑(f) f("\x9c\x6c", 0x9c6cu)  /* U+5F91 CJK UNIFIED IDEOGRAPH-5F91 */
#define SJISLIT_TABLE_徒(f) f("\x93\x6b", 0x936bu)  /* U+5F92 CJK UNIFIED IDEOGRAPH-5F92 */
#define SJISLIT_TABLE_従(f) f("\x8f\x5d", 0x8f5du)  /* U+5F93 CJK UNIFIED IDEOGRAPH-5F93 */
#define SJISLIT_TABLE_得(f) f("\x93\xbe", 0x93beu)  /* U+5F97 CJK UNIFIED IDEOGRAPH-5F97 */
#define SJISLIT_TABLE_徘(f) f("\x9c\x70", 0x9c70u)  /* U+5F98 CJK UNIFIED IDEOGRAPH-5F98 */
#define SJISLIT_TABLE_徙(f) f("\x9c\x6f", 0x9c6fu)  /* U+5F99 CJK UNIFIED IDEOGRAPH-5F99 */
#define SJISLIT_TABLE_從(f) f("\x9c\x6e", 0x9c6eu)  /* U+5F9E CJK UNIFIED IDEOGRAPH-5F9E */
#define SJISLIT_TABLE_徠(f) f("\x9c\x71", 0x9c71u)  /* U+5FA0 CJK UNIFIED IDEOGRAPH-5FA0 */
#define SJISLIT_TABLE_御(f) f("\x8c\xe4", 0x8ce4u)  /* U+5FA1 CJK UNIFIED IDEOGRAPH-5FA1 */
#define SJISLIT_TABLE_徨(f) f("\x9c\x72", 0x9c72u)  /* U+5FA8 CJK UNIFIED IDEOGRAPH-5FA8 */
#define SJISLIT_TABLE_復(f) f("\x95\x9c", 0x959cu)  /* U+5FA9 CJK UNIFIED IDEOGRAPH-5FA9 */
#define SJISLIT_TABLE_循(f) f("\x8f\x7a", 0x8f7au)  /* U+5FAA CJK UNIFIED IDEOGRAPH-5FAA */
#define SJISLIT_TABLE_徭(f) f("\x9c\x73", 0x9c73u)  /* U+5FAD CJK UNIFIED IDEOGRAPH-5FAD */
#define SJISLIT_TABLE_微(f) f("\x94\xf7", 0x94f7u)  /* U+5FAE CJK UNIFIED IDEOGRAPH-5FAE */
#define SJISLIT_TABLE_徳(f) f("\x93\xbf", 0x93bfu)  /* U+5FB3 CJK UNIFIED IDEOGRAPH-5FB3 */
#define SJISLIT_TABLE_徴(f) f("\x92\xa5", 0x92a5u)  /* U+5FB4 CJK UNIFIED IDEOGRAPH-5FB4 */
#define SJISLIT_TABLE_德(f) f("\xed\x9e", 0xed9eu)  /* U+5FB7 CJK UNIFIED IDEOGRAPH-5FB7 */
#define SJISLIT_TABLE_徹(f) f("\x93\x4f", 0x934fu)  /* U+5FB9 CJK UNIFIED IDEOGRAPH-5FB9 */
#define SJISLIT_TABLE_徼(f) f("\x9c\x74", 0x9c74u)  /* U+5FBC CJK UNIFIED IDEOGRAPH-5FBC */
#define SJISLIT_TABLE_徽(f) f("\x8b\x4a", 0x8b4au)  /* U+5FBD CJK UNIFIED IDEOGRAPH-5FBD */
#define SJISLIT_TABLE_心(f) f("\x90\x53", 0x9053u)  /* U+5FC3 CJK UNIFIED IDEOGRAPH-5FC3 */
#define SJISLIT_TABLE_必(f) f("\x95\x4b", 0x954bu)  /* U+5FC5 CJK UNIFIED IDEOGRAPH-5FC5 */
#define SJISLIT_TABLE_忌(f) f("\x8a\xf5", 0x8af5u)  /* U+5FCC CJK UNIFIED IDEOGRAPH-5FCC */
#define SJISLIT_TABLE_忍(f) f("\x94\x45", 0x9445u)  /* U+5FCD CJK UNIFIED IDEOGRAPH-5FCD */
#define SJISLIT_TABLE_忖(f) f("\x9c\x75", 0x9c75u)  /* U+5FD6 CJK UNIFIED IDEOGRAPH-5FD6 */
#define SJISLIT_TABLE_志(f) f("\x8e\x75", 0x8e75u)  /* U+5FD7 CJK UNIFIED IDEOGRAPH-5FD7 */
#define SJISLIT_TABLE_忘(f) f("\x96\x59", 0x9659u)  /* U+5FD8 CJK UNIFIED IDEOGRAPH-5FD8 */
#define SJISLIT_TABLE_忙(f) f("\x96\x5a", 0x965au)  /* U+5FD9 CJK UNIFIED IDEOGRAPH-5FD9 */
#define SJISLIT_TABLE_応(f) f("\x89\x9e", 0x899eu)  /* U+5FDC CJK UNIFIED IDEOGRAPH-5FDC */
#define SJISLIT_TABLE_忝(f) f("\x9c\x7a", 0x9c7au)  /* U+5FDD CJK UNIFIED IDEOGRAPH-5FDD */
#define SJISLIT_TABLE_忞(f) f("\xed\x9f", 0xed9fu)  /* U+5FDE CJK UNIFIED IDEOGRAPH-5FDE */
#define SJISLIT_TABLE_忠(f) f("\x92\x89", 0x9289u)  /* U+5FE0 CJK UNIFIED IDEOGRAPH-5FE0 */
#define SJISLIT_TABLE_忤(f) f("\x9c\x77", 0x9c77u)  /* U+5FE4 CJK UNIFIED IDEOGRAPH-5FE4 */
#define SJISLIT_TABLE_快(f) f("\x89\xf5", 0x89f5u)  /* U+5FEB CJK UNIFIED IDEOGRAPH-5FEB */
#define SJISLIT_TABLE_忰(f) f("\x9c\xab", 0x9cabu)  /* U+5FF0 CJK UNIFIED IDEOGRAPH-5FF0 */
#define SJISLIT_TABLE_忱(f) f("\x9c\x79", 0x9c79u)  /* U+5FF1 CJK UNIFIED IDEOGRAPH-5FF1 */
#define SJISLIT_TABLE_念(f) f("\x94\x4f", 0x944fu)  /* U+5FF5 CJK UNIFIED IDEOGRAPH-5FF5 */
#define SJISLIT_TABLE_忸(f) f("\x9c\x78", 0x9c78u)  /* U+5FF8 CJK UNIFIED IDEOGRAPH-5FF8 */
#define SJISLIT_TABLE_忻(f) f("\x9c\x76", 0x9c76u)  /* U+5FFB CJK UNIFIED IDEOGRAPH-5FFB */
#define SJISLIT_TABLE_忽(f) f("\x8d\x9a", 0x8d9au)  /* U+5FFD CJK UNIFIED IDEOGRAPH-5FFD */
#define SJISLIT_TABLE_忿(f) f("\x9c\x7c", 0x9c7cu)  /* U+5FFF CJK UNIFIED IDEOGRAPH-5FFF */
#define SJISLIT_TABLE_怎(f) f("\x9c\x83", 0x9c83u)  /* U+600E CJK UNIFIED IDEOGRAPH-600E */
#define SJISLIT_TABLE_怏(f) f("\x9c\x89", 0x9c89u)  /* U+600F CJK UNIFIED IDEOGRAPH-600F */
#define SJISLIT_TABLE_怐(f) f("\x9c\x81", 0x9c81u)  /* U+6010 CJK UNIFIED IDEOGRAPH-6010 */
#define SJISLIT_TABLE_怒(f) f("\x93\x7b", 0x937bu)  /* U+6012 CJK UNIFIED IDEOGRAPH-6012 */
#define SJISLIT_TABLE_怕(f) f("\x9c\x86", 0x9c86u)  /* U+6015 CJK UNIFIED IDEOGRAPH-6015 */
#define SJISLIT_TABLE_怖(f) f("\x95\x7c", 0x957cu)  /* U+6016 CJK UNIFIED IDEOGRAPH-6016 */
#define SJISLIT_TABLE_怙(f) f("\x9c\x80", 0x9c80u)  /* U+6019 CJK UNIFIED IDEOGRAPH-6019 */
#define SJISLIT_TABLE_怛(f) f("\x9c\x85", 0x9c85u)  /* U+601B CJK UNIFIED IDEOGRAPH-601B */
#define SJISLIT_TABLE_怜(f) f("\x97\xe5", 0x97e5u)  /* U+601C CJK UNIFIED IDEOGRAPH-601C */
#define SJISLIT_TABLE_思(f) f("\x8e\x76", 0x8e76u)  /* U+601D CJK UNIFIED IDEOGRAPH-601D */
#define SJISLIT_TABLE_怠(f) f("\x91\xd3", 0x91d3u)  /* U+6020 CJK UNIFIED IDEOGRAPH-6020 */
#define SJISLIT_TABLE_怡(f) f("\x9c\x7d", 0x9c7du)  /* U+6021 CJK UNIFIED IDEOGRAPH-6021 */
#define SJISLIT_TABLE_急(f) f("\x8b\x7d", 0x8b7du)  /* U+6025 CJK UNIFIED IDEOGRAPH-6025 */
#define SJISLIT_TABLE_怦(f) f("\x9c\x88", 0x9c88u)  /* U+6026 CJK UNIFIED IDEOGRAPH-6026 */
#define SJISLIT_TABLE_性(f) f("\x90\xab", 0x90abu)  /* U+6027 CJK UNIFIED IDEOGRAPH-6027 */
#define SJISLIT_TABLE_怨(f) f("\x89\x85", 0x8985u)  /* U+6028 CJK UNIFIED IDEOGRAPH-6028 */
#define SJISLIT_TABLE_怩(f) f("\x9c\x82", 0x9c82u)  /* U+6029 CJK UNIFIED IDEOGRAPH-6029 */
#define SJISLIT_TABLE_怪(f) f("\x89\xf6", 0x89f6u)  /* U+602A CJK UNIFIED IDEOGRAPH-602A */
#define SJISLIT_TABLE_怫(f) f("\x9c\x87", 0x9c87u)  /* U+602B CJK UNIFIED IDEOGRAPH-602B */
#define SJISLIT_TABLE_怯(f) f("\x8b\xaf", 0x8bafu)  /* U+602F CJK UNIFIED IDEOGRAPH-602F */
#define SJISLIT_TABLE_怱(f) f("\x9c\x84", 0x9c84u)  /* U+6031 CJK UNIFIED IDEOGRAPH-6031 */
#define SJISLIT_TABLE_怺(f) f("\x9c\x8a", 0x9c8au)  /* U+603A CJK UNIFIED IDEOGRAPH-603A */
#define SJISLIT_TABLE_恁(f) f("\x9c\x8c", 0x9c8cu)  /* U+6041 CJK UNIFIED IDEOGRAPH-6041 */
#define SJISLIT_TABLE_恂(f) f("\x9c\x96", 0x9c96u)  /* U+6042 CJK UNIFIED IDEOGRAPH-6042 */
#define SJISLIT_TABLE_恃(f) f("\x9c\x94", 0x9c94u)  /* U+6043 CJK UNIFIED IDEOGRAPH-6043 */
#define SJISLIT_TABLE_恆(f) f("\x9c\x91", 0x9c91u)  /* U+6046 CJK UNIFIED IDEOGRAPH-6046 */
#define SJISLIT_TABLE_恊(f) f("\x9c\x90", 0x9c90u)  /* U+604A CJK UNIFIED IDEOGRAPH-604A */
#define SJISLIT_TABLE_恋(f) f("\x97\xf6", 0x97f6u)  /* U+604B CJK UNIFIED IDEOGRAPH-604B */
#define SJISLIT_TABLE_恍(f) f("\x9c\x92", 0x9c92u)  /* U+604D CJK UNIFIED IDEOGRAPH-604D */
#define SJISLIT_TABLE_恐(f) f("\x8b\xb0", 0x8bb0u)  /* U+6050 CJK UNIFIED IDEOGRAPH-6050 */
#define SJISLIT_TABLE_恒(f) f("\x8d\x50", 0x8d50u)  /* U+6052 CJK UNIFIED IDEOGRAPH-6052 */
#define SJISLIT_TABLE_恕(f) f("\x8f\x9a", 0x8f9au)  /* U+6055 CJK UNIFIED IDEOGRAPH-6055 */
#define SJISLIT_TABLE_恙(f) f("\x9c\x99", 0x9c99u)  /* U+6059 CJK UNIFIED IDEOGRAPH-6059 */
#define SJISLIT_TABLE_恚(f) f("\x9c\x8b", 0x9c8bu)  /* U+605A CJK UNIFIED IDEOGRAPH-605A */
#define SJISLIT_TABLE_恝(f) f("\xed\xa0", 0xeda0u)  /* U+605D CJK UNIFIED IDEOGRAPH-605D */
#define SJISLIT_TABLE_恟(f) f("\x9c\x8f", 0x9c8fu)  /* U+605F CJK UNIFIED IDEOGRAPH-605F */
#define SJISLIT_TABLE_恠(f) f("\x9c\x7e", 0x9c7eu)  /* U+6060 CJK UNIFIED IDEOGRAPH-6060 */
#define SJISLIT_TABLE_恢(f) f("\x89\xf8", 0x89f8u)  /* U+6062 CJK UNIFIED IDEOGRAPH-6062 */
#define SJISLIT_TABLE_恣(f) f("\x9c\x93", 0x9c93u)  /* U+6063 CJK UNIFIED IDEOGRAPH-6063 */
#define SJISLIT_TABLE_恤(f) f("\x9c\x95", 0x9c95u)  /* U+6064 CJK UNIFIED IDEOGRAPH-6064 */
#define SJISLIT_TABLE_恥(f) f("\x92\x70", 0x9270u)  /* U+6065 CJK UNIFIED IDEOGRAPH-6065 */
#define SJISLIT_TABLE_恨(f) f("\x8d\xa6", 0x8da6u)  /* U+6068 CJK UNIFIED IDEOGRAPH-6068 */
#define SJISLIT_TABLE_恩(f) f("\x89\xb6", 0x89b6u)  /* U+6069 CJK UNIFIED IDEOGRAPH-6069 */
#define SJISLIT_TABLE_恪(f) f("\x9c\x8d", 0x9c8du)  /* U+606A CJK UNIFIED IDEOGRAPH-606A */
#define SJISLIT_TABLE_恫(f) f("\x9c\x98", 0x9c98u)  /* U+606B CJK UNIFIED IDEOGRAPH-606B */
#define SJISLIT_TABLE_恬(f) f("\x9c\x97", 0x9c97u)  /* U+606C CJK UNIFIED IDEOGRAPH-606C */
#define SJISLIT_TABLE_恭(f) f("\x8b\xb1", 0x8bb1u)  /* U+606D CJK UNIFIED IDEOGRAPH-606D */
#define SJISLIT_TABLE_息(f) f("\x91\xa7", 0x91a7u)  /* U+606F CJK UNIFIED IDEOGRAPH-606F */
#define SJISLIT_TABLE_恰(f) f("\x8a\x86", 0x8a86u)  /* U+6070 CJK UNIFIED IDEOGRAPH-6070 */
#define SJISLIT_TABLE_恵(f) f("\x8c\x62", 0x8c62u)  /* U+6075 CJK UNIFIED IDEOGRAPH-6075 */
#define SJISLIT_TABLE_恷(f) f("\x9c\x8e", 0x9c8eu)  /* U+6077 CJK UNIFIED IDEOGRAPH-6077 */
#define SJISLIT_TABLE_悁(f) f("\x9c\x9a", 0x9c9au)  /* U+6081 CJK UNIFIED IDEOGRAPH-6081 */
#define SJISLIT_TABLE_悃(f) f("\x9c\x9d", 0x9c9du)  /* U+6083 CJK UNIFIED IDEOGRAPH-6083 */
#define SJISLIT_TABLE_悄(f) f("\x9c\x9f", 0x9c9fu)  /* U+6084 CJK UNIFIED IDEOGRAPH-6084 */
#define SJISLIT_TABLE_悅(f) f("\xed\xa1", 0xeda1u)  /* U+6085 CJK UNIFIED IDEOGRAPH-6085 */
#define SJISLIT_TABLE_悉(f) f("\x8e\xbb", 0x8ebbu)  /* U+6089 CJK UNIFIED IDEOGRAPH-6089 */
#define SJISLIT_TABLE_悊(f) f("\xed\xa2", 0xeda2u)  /* U+608A CJK UNIFIED IDEOGRAPH-608A */
#define SJISLIT_TABLE_悋(f) f("\x9c\xa5", 0x9ca5u)  /* U+608B CJK UNIFIED IDEOGRAPH-608B */
#define SJISLIT_TABLE_悌(f) f("\x92\xee", 0x92eeu)  /* U+608C CJK UNIFIED IDEOGRAPH-608C */
#define SJISLIT_TABLE_悍(f) f("\x9c\x9b", 0x9c9bu)  /* U+608D CJK UNIFIED IDEOGRAPH-608D */
#define SJISLIT_TABLE_悒(f) f("\x9c\xa3", 0x9ca3u)  /* U+6092 CJK UNIFIED IDEOGRAPH-6092 */
#define SJISLIT_TABLE_悔(f) f("\x89\xf7", 0x89f7u)  /* U+6094 CJK UNIFIED IDEOGRAPH-6094 */
#define SJISLIT_TABLE_悖(f) f("\x9c\xa1", 0x9ca1u)  /* U+6096 CJK UNIFIED IDEOGRAPH-6096 */
#define SJISLIT_TABLE_悗(f) f("\x9c\xa2", 0x9ca2u)  /* U+6097 CJK UNIFIED IDEOGRAPH-6097 */
#define SJISLIT_TABLE_悚(f) f("\x9c\x9e", 0x9c9eu)  /* U+609A CJK UNIFIED IDEOGRAPH-609A */
#define SJISLIT_TABLE_悛(f) f("\x9c\xa0", 0x9ca0u)  /* U+609B CJK UNIFIED IDEOGRAPH-609B */
#define SJISLIT_TABLE_悟(f) f("\x8c\xe5", 0x8ce5u)  /* U+609F CJK UNIFIED IDEOGRAPH-609F */
#define SJISLIT_TABLE_悠(f) f("\x97\x49", 0x9749u)  /* U+60A0 CJK UNIFIED IDEOGRAPH-60A0 */
#define SJISLIT_TABLE_患(f) f("\x8a\xb3", 0x8ab3u)  /* U+60A3 CJK UNIFIED IDEOGRAPH-60A3 */
#define SJISLIT_TABLE_悦(f) f("\x89\x78", 0x8978u)  /* U+60A6 CJK UNIFIED IDEOGRAPH-60A6 */
#define SJISLIT_TABLE_悧(f) f("\x9c\xa4", 0x9ca4u)  /* U+60A7 CJK UNIFIED IDEOGRAPH-60A7 */
#define SJISLIT_TABLE_悩(f) f("\x94\x59", 0x9459u)  /* U+60A9 CJK UNIFIED IDEOGRAPH-60A9 */
#define SJISLIT_TABLE_悪(f) f("\x88\xab", 0x88abu)  /* U+60AA CJK UNIFIED IDEOGRAPH-60AA */
#define SJISLIT_TABLE_悲(f) f("\x94\xdf", 0x94dfu)  /* U+60B2 CJK UNIFIED IDEOGRAPH-60B2 */
#define SJISLIT_TABLE_悳(f) f("\x9c\x7b", 0x9c7bu)  /* U+60B3 CJK UNIFIED IDEOGRAPH-60B3 */
#define SJISLIT_TABLE_悴(f) f("\x9c\xaa", 0x9caau)  /* U+60B4 CJK UNIFIED IDEOGRAPH-60B4 */
#define SJISLIT_TABLE_悵(f) f("\x9c\xae", 0x9caeu)  /* U+60B5 CJK UNIFIED IDEOGRAPH-60B5 */
#define SJISLIT_TABLE_悶(f) f("\x96\xe3", 0x96e3u)  /* U+60B6 CJK UNIFIED IDEOGRAPH-60B6 */
#define SJISLIT_TABLE_悸(f) f("\x9c\xa7", 0x9ca7u)  /* U+60B8 CJK UNIFIED IDEOGRAPH-60B8 */
#define SJISLIT_TABLE_悼(f) f("\x93\x89", 0x9389u)  /* U+60BC CJK UNIFIED IDEOGRAPH-60BC */
#define SJISLIT_TABLE_悽(f) f("\x9c\xac", 0x9cacu)  /* U+60BD CJK UNIFIED IDEOGRAPH-60BD */
#define SJISLIT_TABLE_情(f) f("\x8f\xee", 0x8feeu)  /* U+60C5 CJK UNIFIED IDEOGRAPH-60C5 */
#define SJISLIT_TABLE_惆(f) f("\x9c\xad", 0x9cadu)  /* U+60C6 CJK UNIFIED IDEOGRAPH-60C6 */
#define SJISLIT_TABLE_惇(f) f("\x93\xd5", 0x93d5u)  /* U+60C7 CJK UNIFIED IDEOGRAPH-60C7 */
#define SJISLIT_TABLE_惑(f) f("\x98\x66", 0x9866u)  /* U+60D1 CJK UNIFIED IDEOGRAPH-60D1 */
#define SJISLIT_TABLE_惓(f) f("\x9c\xa9", 0x9ca9u)  /* U+60D3 CJK UNIFIED IDEOGRAPH-60D3 */
#define SJISLIT_TABLE_惕(f) f("\xed\xa4", 0xeda4u)  /* U+60D5 CJK UNIFIED IDEOGRAPH-60D5 */
#define SJISLIT_TABLE_惘(f) f("\x9c\xaf", 0x9cafu)  /* U+60D8 CJK UNIFIED IDEOGRAPH-60D8 */
#define SJISLIT_TABLE_惚(f) f("\x8d\x9b", 0x8d9bu)  /* U+60DA CJK UNIFIED IDEOGRAPH-60DA */
#define SJISLIT_TABLE_惜(f) f("\x90\xc9", 0x90c9u)  /* U+60DC CJK UNIFIED IDEOGRAPH-60DC */
#define SJISLIT_TABLE_惞(f) f("\xed\xa3", 0xeda3u)  /* U+60DE CJK UNIFIED IDEOGRAPH-60DE */
#define SJISLIT_TABLE_惟(f) f("\x88\xd2", 0x88d2u)  /* U+60DF CJK UNIFIED IDEOGRAPH-60DF */
#define SJISLIT_TABLE_惠(f) f("\x9c\xa8", 0x9ca8u)  /* U+60E0 CJK UNIFIED IDEOGRAPH-60E0 */
#define SJISLIT_TABLE_惡(f) f("\x9c\xa6", 0x9ca6u)  /* U+60E1 CJK UNIFIED IDEOGRAPH-60E1 */
#define SJISLIT_TABLE_惣(f) f("\x91\x79", 0x9179u)  /* U+60E3 CJK UNIFIED IDEOGRAPH-60E3 */
#define SJISLIT_TABLE_惧(f) f("\x9c\x9c", 0x9c9cu)  /* U+60E7 CJK UNIFIED IDEOGRAPH-60E7 */
#define SJISLIT_TABLE_惨(f) f("\x8e\x53", 0x8e53u)  /* U+60E8 CJK UNIFIED IDEOGRAPH-60E8 */
#define SJISLIT_TABLE_惰(f) f("\x91\xc4", 0x91c4u)  /* U+60F0 CJK UNIFIED IDEOGRAPH-60F0 */
#define SJISLIT_TABLE_惱(f) f("\x9c\xbb", 0x9cbbu)  /* U+60F1 CJK UNIFIED IDEOGRAPH-60F1 */
#define SJISLIT_TABLE_惲(f) f("\xed\xa6", 0xeda6u)  /* U+60F2 CJK UNIFIED IDEOGRAPH-60F2 */
#define SJISLIT_TABLE_想(f) f("\x91\x7a", 0x917au)  /* U+60F3 CJK UNIFIED IDEOGRAPH-60F3 */
#define SJISLIT_TABLE_惴(f) f("\x9c\xb6", 0x9cb6u)  /* U+60F4 CJK UNIFIED IDEOGRAPH-60F4 */
#define SJISLIT_TABLE_惶(f) f("\x9c\xb3", 0x9cb3u)  /* U+60F6 CJK UNIFIED IDEOGRAPH-60F6 */
#define SJISLIT_TABLE_惷(f) f("\x9c\xb4", 0x9cb4u)  /* U+60F7 CJK UNIFIED IDEOGRAPH-60F7 */
#define SJISLIT_TABLE_惹(f) f("\x8e\xe4", 0x8ee4u)  /* U+60F9 CJK UNIFIED IDEOGRAPH-60F9 */
#define SJISLIT_TABLE_惺(f) f("\x9c\xb7", 0x9cb7u)  /* U+60FA CJK UNIFIED IDEOGRAPH-60FA */
#define SJISLIT_TABLE_惻(f) f("\x9c\xba", 0x9cbau)  /* U+60FB CJK UNIFIED IDEOGRAPH-60FB */
#define SJISLIT_TABLE_愀(f) f("\x9c\xb5", 0x9cb5u)  /* U+6100 CJK UNIFIED IDEOGRAPH-6100 */
#define SJISLIT_TABLE_愁(f) f("\x8f\x44", 0x8f44u)  /* U+6101 CJK UNIFIED IDEOGRAPH-6101 */
#define SJISLIT_TABLE_愃(f) f("\x9c\xb8", 0x9cb8u)  /* U+6103 CJK UNIFIED IDEOGRAPH-6103 */
#define SJISLIT_TABLE_愆(f) f("\x9c\xb2", 0x9cb2u)  /* U+6106 CJK UNIFIED IDEOGRAPH-6106 */
#define SJISLIT_TABLE_愈(f) f("\x96\xfa", 0x96fau)  /* U+6108 CJK UNIFIED IDEOGRAPH-6108 */
#define SJISLIT_TABLE_愉(f) f("\x96\xf9", 0x96f9u)  /* U+6109 CJK UNIFIED IDEOGRAPH-6109 */
#define SJISLIT_TABLE_愍(f) f("\x9c\xbc", 0x9cbcu)  /* U+610D CJK UNIFIED IDEOGRAPH-610D */
#define SJISLIT_TABLE_愎(f) f("\x9c\xbd", 0x9cbdu)  /* U+610E CJK UNIFIED IDEOGRAPH-610E */
#define SJISLIT_TABLE_意(f) f("\x88\xd3", 0x88d3u)  /* U+610F CJK UNIFIED IDEOGRAPH-610F */
#define SJISLIT_TABLE_愑(f) f("\xed\xa7", 0xeda7u)  /* U+6111 CJK UNIFIED IDEOGRAPH-6111 */
#define SJISLIT_TABLE_愕(f) f("\x9c\xb1", 0x9cb1u)  /* U+6115 CJK UNIFIED IDEOGRAPH-6115 */
#define SJISLIT_TABLE_愚(f) f("\x8b\xf0", 0x8bf0u)  /* U+611A CJK UNIFIED IDEOGRAPH-611A */
#define SJISLIT_TABLE_愛(f) f("\x88\xa4", 0x88a4u)  /* U+611B CJK UNIFIED IDEOGRAPH-611B */
#define SJISLIT_TABLE_感(f) f("\x8a\xb4", 0x8ab4u)  /* U+611F CJK UNIFIED IDEOGRAPH-611F */
#define SJISLIT_TABLE_愠(f) f("\xed\xa5", 0xeda5u)  /* U+6120 CJK UNIFIED IDEOGRAPH-6120 */
#define SJISLIT_TABLE_愡(f) f("\x9c\xb9", 0x9cb9u)  /* U+6121 CJK UNIFIED IDEOGRAPH-6121 */
#define SJISLIT_TABLE_愧(f) f("\x9c\xc1", 0x9cc1u)  /* U+6127 CJK UNIFIED IDEOGRAPH-6127 */
#define SJISLIT_TABLE_愨(f) f("\x9c\xc0", 0x9cc0u)  /* U+6128 CJK UNIFIED IDEOGRAPH-6128 */
#define SJISLIT_TABLE_愬(f) f("\x9c\xc5", 0x9cc5u)  /* U+612C CJK UNIFIED IDEOGRAPH-612C */
#define SJISLIT_TABLE_愰(f) f("\xed\xa9", 0xeda9u)  /* U+6130 CJK UNIFIED IDEOGRAPH-6130 */
#define SJISLIT_TABLE_愴(f) f("\x9c\xc6", 0x9cc6u)  /* U+6134 CJK UNIFIED IDEOGRAPH-6134 */
#define SJISLIT_TABLE_愷(f) f("\xed\xa8", 0xeda8u)  /* U+6137 CJK UNIFIED IDEOGRAPH-6137 */
#define SJISLIT_TABLE_愼(f) f("\x9c\xc4", 0x9cc4u)  /* U+613C CJK UNIFIED IDEOGRAPH-613C */
#define SJISLIT_TABLE_愽(f) f("\x9c\xc7", 0x9cc7u)  /* U+613D CJK UNIFIED IDEOGRAPH-613D */
#define SJISLIT_TABLE_愾(f) f("\x9c\xbf", 0x9cbfu)  /* U+613E CJK UNIFIED IDEOGRAPH-613E */
#define SJISLIT_TABLE_愿(f) f("\x9c\xc3", 0x9cc3u)  /* U+613F CJK UNIFIED IDEOGRAPH-613F */
#define SJISLIT_TABLE_慂(f) f("\x9c\xc8", 0x9cc8u)  /* U+6142 CJK UNIFIED IDEOGRAPH-6142 */
#define SJISLIT_TABLE_慄(f) f("\x9c\xc9", 0x9cc9u)  /* U+6144 CJK UNIFIED IDEOGRAPH-6144 */
#define SJISLIT_TABLE_慇(f) f("\x9c\xbe", 0x9cbeu)  /* U+6147 CJK UNIFIED IDEOGRAPH-6147 */
#define SJISLIT_TABLE_慈(f) f("\x8e\x9c", 0x8e9cu)  /* U+6148 CJK UNIFIED IDEOGRAPH-6148 */
#define SJISLIT_TABLE_慊(f) f("\x9c\xc2", 0x9cc2u)  /* U+614A CJK UNIFIED IDEOGRAPH-614A */
#define SJISLIT_TABLE_態(f) f("\x91\xd4", 0x91d4u)  /* U+614B CJK UNIFIED IDEOGRAPH-614B */
#define SJISLIT_TABLE_慌(f) f("\x8d\x51", 0x8d51u)  /* U+614C CJK UNIFIED IDEOGRAPH-614C */
#define SJISLIT_TABLE_慍(f) f("\x9c\xb0", 0x9cb0u)  /* U+614D CJK UNIFIED IDEOGRAPH-614D */
#define SJISLIT_TABLE_慎(f) f("\x90\x54", 0x9054u)  /* U+614E CJK UNIFIED IDEOGRAPH-614E */
#define SJISLIT_TABLE_慓(f) f("\x9c\xd6", 0x9cd6u)  /* U+6153 CJK UNIFIED IDEOGRAPH-6153 */
#define SJISLIT_TABLE_慕(f) f("\x95\xe7", 0x95e7u)  /* U+6155 CJK UNIFIED IDEOGRAPH-6155 */
#define SJISLIT_TABLE_慘(f) f("\x9c\xcc", 0x9cccu)  /* U+6158 CJK UNIFIED IDEOGRAPH-6158 */
#define SJISLIT_TABLE_慙(f) f("\x9c\xcd", 0x9ccdu)  /* U+6159 CJK UNIFIED IDEOGRAPH-6159 */
#define SJISLIT_TABLE_慚(f) f("\x9c\xce", 0x9cceu)  /* U+615A CJK UNIFIED IDEOGRAPH-615A */
#define SJISLIT_TABLE_慝(f) f("\x9c\xd5", 0x9cd5u)  /* U+615D CJK UNIFIED IDEOGRAPH-615D */
#define SJISLIT_TABLE_慟(f) f("\x9c\xd4", 0x9cd4u)  /* U+615F CJK UNIFIED IDEOGRAPH-615F */
#define SJISLIT_TABLE_慢(f) f("\x96\x9d", 0x969du)  /* U+6162 CJK UNIFIED IDEOGRAPH-6162 */
#define SJISLIT_TABLE_慣(f) f("\x8a\xb5", 0x8ab5u)  /* U+6163 CJK UNIFIED IDEOGRAPH-6163 */
#define SJISLIT_TABLE_慥(f) f("\x9c\xd2", 0x9cd2u)  /* U+6165 CJK UNIFIED IDEOGRAPH-6165 */
#define SJISLIT_TABLE_慧(f) f("\x8c\x64", 0x8c64u)  /* U+6167 CJK UNIFIED IDEOGRAPH-6167 */
#define SJISLIT_TABLE_慨(f) f("\x8a\x53", 0x8a53u)  /* U+6168 CJK UNIFIED IDEOGRAPH-6168 */
#define SJISLIT_TABLE_慫(f) f("\x9c\xcf", 0x9ccfu)  /* U+616B CJK UNIFIED IDEOGRAPH-616B */
#define SJISLIT_TABLE_慮(f) f("\x97\xb6", 0x97b6u)  /* U+616E CJK UNIFIED IDEOGRAPH-616E */
#define SJISLIT_TABLE_慯(f) f("\x9c\xd1", 0x9cd1u)  /* U+616F CJK UNIFIED IDEOGRAPH-616F */
#define SJISLIT_TABLE_慰(f) f("\x88\xd4", 0x88d4u)  /* U+6170 CJK UNIFIED IDEOGRAPH-6170 */
#define SJISLIT_TABLE_慱(f) f("\x9c\xd3", 0x9cd3u)  /* U+6171 CJK UNIFIED IDEOGRAPH-6171 */
#define SJISLIT_TABLE_慳(f) f("\x9c\xca", 0x9ccau)  /* U+6173 CJK UNIFIED IDEOGRAPH-6173 */
#define SJISLIT_TABLE_慴(f) f("\x9c\xd0", 0x9cd0u)  /* U+6174 CJK UNIFIED IDEOGRAPH-6174 */
#define SJISLIT_TABLE_慵(f) f("\x9c\xd7", 0x9cd7u)  /* U+6175 CJK UNIFIED IDEOGRAPH-6175 */
#define SJISLIT_TABLE_慶(f) f("\x8c\x63", 0x8c63u)  /* U+6176 CJK UNIFIED IDEOGRAPH-6176 */
#define SJISLIT_TABLE_慷(f) f("\x9c\xcb", 0x9ccbu)  /* U+6177 CJK UNIFIED IDEOGRAPH-6177 */
#define SJISLIT_TABLE_慾(f) f("\x97\x7c", 0x977cu)  /* U+617E CJK UNIFIED IDEOGRAPH-617E */
#define SJISLIT_TABLE_憂(f) f("\x97\x4a", 0x974au)  /* U+6182 CJK UNIFIED IDEOGRAPH-6182 */
#define SJISLIT_TABLE_憇(f) f("\x9c\xda", 0x9cdau)  /* U+6187 CJK UNIFIED IDEOGRAPH-6187 */
#define SJISLIT_TABLE_憊(f) f("\x9c\xde", 0x9cdeu)  /* U+618A CJK UNIFIED IDEOGRAPH-618A */
#define SJISLIT_TABLE_憎(f) f("\x91\x9e", 0x919eu)  /* U+618E CJK UNIFIED IDEOGRAPH-618E */
#define SJISLIT_TABLE_憐(f) f("\x97\xf7", 0x97f7u)  /* U+6190 CJK UNIFIED IDEOGRAPH-6190 */
#define SJISLIT_TABLE_憑(f) f("\x9c\xdf", 0x9cdfu)  /* U+6191 CJK UNIFIED IDEOGRAPH-6191 */
#define SJISLIT_TABLE_憔(f) f("\x9c\xdc", 0x9cdcu)  /* U+6194 CJK UNIFIED IDEOGRAPH-6194 */
#define SJISLIT_TABLE_憖(f) f("\x9c\xd9", 0x9cd9u)  /* U+6196 CJK UNIFIED IDEOGRAPH-6196 */
#define SJISLIT_TABLE_憘(f) f("\xed\xaa", 0xedaau)  /* U+6198 CJK UNIFIED IDEOGRAPH-6198 */
#define SJISLIT_TABLE_憙(f) f("\x9c\xd8", 0x9cd8u)  /* U+6199 CJK UNIFIED IDEOGRAPH-6199 */
#define SJISLIT_TABLE_憚(f) f("\x9c\xdd", 0x9cddu)  /* U+619A CJK UNIFIED IDEOGRAPH-619A */
#define SJISLIT_TABLE_憤(f) f("\x95\xae", 0x95aeu)  /* U+61A4 CJK UNIFIED IDEOGRAPH-61A4 */
#define SJISLIT_TABLE_憧(f) f("\x93\xb2", 0x93b2u)  /* U+61A7 CJK UNIFIED IDEOGRAPH-61A7 */
#define SJISLIT_TABLE_憩(f) f("\x8c\x65", 0x8c65u)  /* U+61A9 CJK UNIFIED IDEOGRAPH-61A9 */
#define SJISLIT_TABLE_憫(f) f("\x9c\xe0", 0x9ce0u)  /* U+61AB CJK UNIFIED IDEOGRAPH-61AB */
#define SJISLIT_TABLE_憬(f) f("\x9c\xdb", 0x9cdbu)  /* U+61AC CJK UNIFIED IDEOGRAPH-61AC */
#define SJISLIT_TABLE_憮(f) f("\x9c\xe1", 0x9ce1u)  /* U+61AE CJK UNIFIED IDEOGRAPH-61AE */
#define SJISLIT_TABLE_憲(f) f("\x8c\x9b", 0x8c9bu)  /* U+61B2 CJK UNIFIED IDEOGRAPH-61B2 */
#define SJISLIT_TABLE_憶(f) f("\x89\xaf", 0x89afu)  /* U+61B6 CJK UNIFIED IDEOGRAPH-61B6 */
#define SJISLIT_TABLE_憺(f) f("\x9c\xe9", 0x9ce9u)  /* U+61BA CJK UNIFIED IDEOGRAPH-61BA */
#define SJISLIT_TABLE_憾(f) f("\x8a\xb6", 0x8ab6u)  /* U+61BE CJK UNIFIED IDEOGRAPH-61BE */
#define SJISLIT_TABLE_懃(f) f("\x9c\xe7", 0x9ce7u)  /* U+61C3 CJK UNIFIED IDEOGRAPH-61C3 */
#define SJISLIT_TABLE_懆(f) f("\x9c\xe8", 0x9ce8u)  /* U+61C6 CJK UNIFIED IDEOGRAPH-61C6 */
#define SJISLIT_TABLE_懇(f) f("\x8d\xa7", 0x8da7u)  /* U+61C7 CJK UNIFIED IDEOGRAPH-61C7 */
#define SJISLIT_TABLE_懈(f) f("\x9c\xe6", 0x9ce6u)  /* U+61C8 CJK UNIFIED IDEOGRAPH-61C8 */
#define SJISLIT_TABLE_應(f) f("\x9c\xe4", 0x9ce4u)  /* U+61C9 CJK UNIFIED IDEOGRAPH-61C9 */
#define SJISLIT_TABLE_懊(f) f("\x9c\xe3", 0x9ce3u)  /* U+61CA CJK UNIFIED IDEOGRAPH-61CA */
#define SJISLIT_TABLE_懋(f) f("\x9c\xea", 0x9ceau)  /* U+61CB CJK UNIFIED IDEOGRAPH-61CB */
#define SJISLIT_TABLE_懌(f) f("\x9c\xe2", 0x9ce2u)  /* U+61CC CJK UNIFIED IDEOGRAPH-61CC */
#define SJISLIT_TABLE_懍(f) f("\x9c\xec", 0x9cecu)  /* U+61CD CJK UNIFIED IDEOGRAPH-61CD */
#define SJISLIT_TABLE_懐(f) f("\x89\xf9", 0x89f9u)  /* U+61D0 CJK UNIFIED IDEOGRAPH-61D0 */
#define SJISLIT_TABLE_懣(f) f("\x9c\xee", 0x9ceeu)  /* U+61E3 CJK UNIFIED IDEOGRAPH-61E3 */
#define SJISLIT_TABLE_懦(f) f("\x9c\xed", 0x9cedu)  /* U+61E6 CJK UNIFIED IDEOGRAPH-61E6 */
#define SJISLIT_TABLE_懲(f) f("\x92\xa6", 0x92a6u)  /* U+61F2 CJK UNIFIED IDEOGRAPH-61F2 */
#define SJISLIT_TABLE_懴(f) f("\x9c\xf1", 0x9cf1u)  /* U+61F4 CJK UNIFIED IDEOGRAPH-61F4 */
#define SJISLIT_TABLE_懶(f) f("\x9c\xef", 0x9cefu)  /* U+61F6 CJK UNIFIED IDEOGRAPH-61F6 */
#define SJISLIT_TABLE_懷(f) f("\x9c\xe5", 0x9ce5u)  /* U+61F7 CJK UNIFIED IDEOGRAPH-61F7 */
#define SJISLIT_TABLE_懸(f) f("\x8c\x9c", 0x8c9cu)  /* U+61F8 CJK UNIFIED IDEOGRAPH-61F8 */
#define SJISLIT_TABLE_懺(f) f("\x9c\xf0", 0x9cf0u)  /* U+61FA CJK UNIFIED IDEOGRAPH-61FA */
#define SJISLIT_TABLE_懼(f) f("\x9c\xf4", 0x9cf4u)  /* U+61FC CJK UNIFIED IDEOGRAPH-61FC */
#define SJISLIT_TABLE_懽(f) f("\x9c\xf3", 0x9cf3u)  /* U+61FD CJK UNIFIED IDEOGRAPH-61FD */
#define SJISLIT_TABLE_懾(f) f("\x9c\xf5", 0x9cf5u)  /* U+61FE CJK UNIFIED IDEOGRAPH-61FE */
#define SJISLIT_TABLE_懿(f) f("\x9c\xf2", 0x9cf2u)  /* U+61FF CJK UNIFIED IDEOGRAPH-61FF */
#define SJISLIT_TABLE_戀(f) f("\x9c\xf6", 0x9cf6u)  /* U+6200 CJK UNIFIED IDEOGRAPH-6200 */
#define SJISLIT_TABLE_戈(f) f("\x9c\xf7", 0x9cf7u)  /* U+6208 CJK UNIFIED IDEOGRAPH-6208 */
#define SJISLIT_TABLE_戉(f) f("\x9c\xf8", 0x9cf8u)  /* U+6209 CJK UNIFIED IDEOGRAPH-6209 */
#define SJISLIT_TABLE_戊(f) f("\x95\xe8", 0x95e8u)  /* U+620A CJK UNIFIED IDEOGRAPH-620A */
#define SJISLIT_TABLE_戌(f) f("\x9c\xfa", 0x9cfau)  /* U+620C CJK UNIFIED IDEOGRAPH-620C */
#define SJISLIT_TABLE_戍(f) f("\x9c\xf9", 0x9cf9u)  /* U+620D CJK UNIFIED IDEOGRAPH-620D */
#define SJISLIT_TABLE_戎(f) f("\x8f\x5e", 0x8f5eu)  /* U+620E CJK UNIFIED IDEOGRAPH-620E */
#define SJISLIT_TABLE_成(f) f("\x90\xac", 0x90acu)  /* U+6210 CJK UNIFIED IDEOGRAPH-6210 */
#define SJISLIT_TABLE_我(f) f("\x89\xe4", 0x89e4u)  /* U+6211 CJK UNIFIED IDEOGRAPH-6211 */
#define SJISLIT_TABLE_戒(f) f("\x89\xfa", 0x89fau)  /* U+6212 CJK UNIFIED IDEOGRAPH-6212 */
#define SJISLIT_TABLE_戓(f) f("\xed\xab", 0xedabu)  /* U+6213 CJK UNIFIED IDEOGRAPH-6213 */
#define SJISLIT_TABLE_戔(f) f("\x9c\xfb", 0x9cfbu)  /* U+6214 CJK UNIFIED IDEOGRAPH-6214 */
#define SJISLIT_TABLE_或(f) f("\x88\xbd", 0x88bdu)  /* U+6216 CJK UNIFIED IDEOGRAPH-6216 */
#define SJISLIT_TABLE_戚(f) f("\x90\xca", 0x90cau)  /* U+621A CJK UNIFIED IDEOGRAPH-621A */
#define SJISLIT_TABLE_戛(f) f("\x9c\xfc", 0x9cfcu)  /* U+621B CJK UNIFIED IDEOGRAPH-621B */
#define SJISLIT_TABLE_戝(f) f("\xe6\xc1", 0xe6c1u)  /* U+621D CJK UNIFIED IDEOGRAPH-621D */
#define SJISLIT_TABLE_戞(f) f("\x9d\x40", 0x9d40u)  /* U+621E CJK UNIFIED IDEOGRAPH-621E */
#define SJISLIT_TABLE_戟(f) f("\x8c\x81", 0x8c81u)  /* U+621F CJK UNIFIED IDEOGRAPH-621F */
#define SJISLIT_TABLE_戡(f) f("\x9d\x41", 0x9d41u)  /* U+6221 CJK UNIFIED IDEOGRAPH-6221 */
#define SJISLIT_TABLE_戦(f) f("\x90\xed", 0x90edu)  /* U+6226 CJK UNIFIED IDEOGRAPH-6226 */
#define SJISLIT_TABLE_截(f) f("\x9d\x42", 0x9d42u)  /* U+622A CJK UNIFIED IDEOGRAPH-622A */
#define SJISLIT_TABLE_戮(f) f("\x9d\x43", 0x9d43u)  /* U+622E CJK UNIFIED IDEOGRAPH-622E */
#define SJISLIT_TABLE_戯(f) f("\x8b\x59", 0x8b59u)  /* U+622F CJK UNIFIED IDEOGRAPH-622F */
#define SJISLIT_TABLE_戰(f) f("\x9d\x44", 0x9d44u)  /* U+6230 CJK UNIFIED IDEOGRAPH-6230 */
#define SJISLIT_TABLE_戲(f) f("\x9d\x45", 0x9d45u)  /* U+6232 CJK UNIFIED IDEOGRAPH-6232 */
#define SJISLIT_TABLE_戳(f) f("\x9d\x46", 0x9d46u)  /* U+6233 CJK UNIFIED IDEOGRAPH-6233 */
#define SJISLIT_TABLE_戴(f) f("\x91\xd5", 0x91d5u)  /* U+6234 CJK UNIFIED IDEOGRAPH-6234 */
#define SJISLIT_TABLE_戸(f) f("\x8c\xcb", 0x8ccbu)  /* U+6238 CJK UNIFIED IDEOGRAPH-6238 */
#define SJISLIT_TABLE_戻(f) f("\x96\xdf", 0x96dfu)  /* U+623B CJK UNIFIED IDEOGRAPH-623B */
#define SJISLIT_TABLE_房(f) f("\x96\x5b", 0x965bu)  /* U+623F CJK UNIFIED IDEOGRAPH-623F */
#define SJISLIT_TABLE_所(f) f("\x8f\x8a", 0x8f8au)  /* U+6240 CJK UNIFIED IDEOGRAPH-6240 */
#define SJISLIT_TABLE_扁(f) f("\x9d\x47", 0x9d47u)  /* U+6241 CJK UNIFIED IDEOGRAPH-6241 */
#define SJISLIT_TABLE_扇(f) f("\x90\xee", 0x90eeu)  /* U+6247 CJK UNIFIED IDEOGRAPH-6247 */
#define SJISLIT_TABLE_扈(f) f("\xe7\xbb", 0xe7bbu)  /* U+6248 CJK UNIFIED IDEOGRAPH-6248 */
#define SJISLIT_TABLE_扉(f) f("\x94\xe0", 0x94e0u)  /* U+6249 CJK UNIFIED IDEOGRAPH-6249 */
#define SJISLIT_TABLE_手(f) f("\x8e\xe8", 0x8ee8u)  /* U+624B CJK UNIFIED IDEOGRAPH-624B */
#define SJISLIT_TABLE_才(f) f("\x8d\xcb", 0x8dcbu)  /* U+624D CJK UNIFIED IDEOGRAPH-624D */
#define SJISLIT_TABLE_扎(f) f("\x9d\x48", 0x9d48u)  /* U+624E CJK UNIFIED IDEOGRAPH-624E */
#define SJISLIT_TABLE_打(f) f("\x91\xc5", 0x91c5u)  /* U+6253 CJK UNIFIED IDEOGRAPH-6253 */
#define SJISLIT_TABLE_払(f) f("\x95\xa5", 0x95a5u)  /* U+6255 CJK UNIFIED IDEOGRAPH-6255 */
#define SJISLIT_TABLE_托(f) f("\x91\xef", 0x91efu)  /* U+6258 CJK UNIFIED IDEOGRAPH-6258 */
#define SJISLIT_TABLE_扛(f) f("\x9d\x4b", 0x9d4bu)  /* U+625B CJK UNIFIED IDEOGRAPH-625B */
#define SJISLIT_TABLE_扞(f) f("\x9d\x49", 0x9d49u)  /* U+625E CJK UNIFIED IDEOGRAPH-625E */
#define SJISLIT_TABLE_扠(f) f("\x9d\x4c", 0x9d4cu)  /* U+6260 CJK UNIFIED IDEOGRAPH-6260 */
#define SJISLIT_TABLE_扣(f) f("\x9d\x4a", 0x9d4au)  /* U+6263 CJK UNIFIED IDEOGRAPH-6263 */
#define SJISLIT_TABLE_扨(f) f("\x9d\x4d", 0x9d4du)  /* U+6268 CJK UNIFIED IDEOGRAPH-6268 */
#define SJISLIT_TABLE_扮(f) f("\x95\xaf", 0x95afu)  /* U+626E CJK UNIFIED IDEOGRAPH-626E */
#define SJISLIT_TABLE_扱(f) f("\x88\xb5", 0x88b5u)  /* U+6271 CJK UNIFIED IDEOGRAPH-6271 */
#define SJISLIT_TABLE_扶(f) f("\x95\x7d", 0x957du)  /* U+6276 CJK UNIFIED IDEOGRAPH-6276 */
#define SJISLIT_TABLE_批(f) f("\x94\xe1", 0x94e1u)  /* U+6279 CJK UNIFIED IDEOGRAPH-6279 */
#define SJISLIT_TABLE_扼(f) f("\x9d\x4e", 0x9d4eu)  /* U+627C CJK UNIFIED IDEOGRAPH-627C */
#define SJISLIT_TABLE_找(f) f("\x9d\x51", 0x9d51u)  /* U+627E CJK UNIFIED IDEOGRAPH-627E */
#define SJISLIT_TABLE_承(f) f("\x8f\xb3", 0x8fb3u)  /* U+627F CJK UNIFIED IDEOGRAPH-627F */
#define SJISLIT_TABLE_技(f) f("\x8b\x5a", 0x8b5au)  /* U+6280 CJK UNIFIED IDEOGRAPH-6280 */
#define SJISLIT_TABLE_抂(f) f("\x9d\x4f", 0x9d4fu)  /* U+6282 CJK UNIFIED IDEOGRAPH-6282 */
#define SJISLIT_TABLE_抃(f) f("\x9d\x56", 0x9d56u)  /* U+6283 CJK UNIFIED IDEOGRAPH-6283 */
#define SJISLIT_TABLE_抄(f) f("\x8f\xb4", 0x8fb4u)  /* U+6284 CJK UNIFIED IDEOGRAPH-6284 */
#define SJISLIT_TABLE_抉(f) f("\x9d\x50", 0x9d50u)  /* U+6289 CJK UNIFIED IDEOGRAPH-6289 */
#define SJISLIT_TABLE_把(f) f("\x94\x63", 0x9463u)  /* U+628A CJK UNIFIED IDEOGRAPH-628A */
#define SJISLIT_TABLE_抑(f) f("\x97\x7d", 0x977du)  /* U+6291 CJK UNIFIED IDEOGRAPH-6291 */
#define SJISLIT_TABLE_抒(f) f("\x9d\x52", 0x9d52u)  /* U+6292 CJK UNIFIED IDEOGRAPH-6292 */
#define SJISLIT_TABLE_抓(f) f("\x9d\x53", 0x9d53u)  /* U+6293 CJK UNIFIED IDEOGRAPH-6293 */
#define SJISLIT_TABLE_抔(f) f("\x9d\x57", 0x9d57u)  /* U+6294 CJK UNIFIED IDEOGRAPH-6294 */
#define SJISLIT_TABLE_投(f) f("\x93\x8a", 0x938au)  /* U+6295 CJK UNIFIED IDEOGRAPH-6295 */
#define SJISLIT_TABLE_抖(f) f("\x9d\x54", 0x9d54u)  /* U+6296 CJK UNIFIED IDEOGRAPH-6296 */
#define SJISLIT_TABLE_抗(f) f("\x8d\x52", 0x8d52u)  /* U+6297 CJK UNIFIED IDEOGRAPH-6297 */
#define SJISLIT_TABLE_折(f) f("\x90\xdc", 0x90dcu)  /* U+6298 CJK UNIFIED IDEOGRAPH-6298 */
#define SJISLIT_TABLE_抛(f) f("\x9d\x65", 0x9d65u)  /* U+629B CJK UNIFIED IDEOGRAPH-629B */
#define SJISLIT_TABLE_抜(f) f("\x94\xb2", 0x94b2u)  /* U+629C CJK UNIFIED IDEOGRAPH-629C */
#define SJISLIT_TABLE_択(f) f("\x91\xf0", 0x91f0u)  /* U+629E CJK UNIFIED IDEOGRAPH-629E */
#define SJISLIT_TABLE_抦(f) f("\xed\xac", 0xedacu)  /* U+62A6 CJK UNIFIED IDEOGRAPH-62A6 */
#define SJISLIT_TABLE_披(f) f("\x94\xe2", 0x94e2u)  /* U+62AB CJK UNIFIED IDEOGRAPH-62AB */
#define SJISLIT_TABLE_抬(f) f("\x9d\xab", 0x9dabu)  /* U+62AC CJK UNIFIED IDEOGRAPH-62AC */
#define SJISLIT_TABLE_抱(f) f("\x95\xf8", 0x95f8u)  /* U+62B1 CJK UNIFIED IDEOGRAPH-62B1 */
#define SJISLIT_TABLE_抵(f) f("\x92\xef", 0x92efu)  /* U+62B5 CJK UNIFIED IDEOGRAPH-62B5 */
#define SJISLIT_TABLE_抹(f) f("\x96\x95", 0x9695u)  /* U+62B9 CJK UNIFIED IDEOGRAPH-62B9 */
#define SJISLIT_TABLE_抻(f) f("\x9d\x5a", 0x9d5au)  /* U+62BB CJK UNIFIED IDEOGRAPH-62BB */
#define SJISLIT_TABLE_押(f) f("\x89\x9f", 0x899fu)  /* U+62BC CJK UNIFIED IDEOGRAPH-62BC */
#define SJISLIT_TABLE_抽(f) f("\x92\x8a", 0x928au)  /* U+62BD CJK UNIFIED IDEOGRAPH-62BD */
#define SJISLIT_TABLE_拂(f) f("\x9d\x63", 0x9d63u)  /* U+62C2 CJK UNIFIED IDEOGRAPH-62C2 */
#define SJISLIT_TABLE_担(f) f("\x92\x53", 0x9253u)  /* U+62C5 CJK UNIFIED IDEOGRAPH-62C5 */
#define SJISLIT_TABLE_拆(f) f("\x9d\x5d", 0x9d5du)  /* U+62C6 CJK UNIFIED IDEOGRAPH-62C6 */
#define SJISLIT_TABLE_拇(f) f("\x9d\x64", 0x9d64u)  /* U+62C7 CJK UNIFIED IDEOGRAPH-62C7 */
#define SJISLIT_TABLE_拈(f) f("\x9d\x5f", 0x9d5fu)  /* U+62C8 CJK UNIFIED IDEOGRAPH-62C8 */
#define SJISLIT_TABLE_拉(f) f("\x9d\x66", 0x9d66u)  /* U+62C9 CJK UNIFIED IDEOGRAPH-62C9 */
#define SJISLIT_TABLE_拊(f) f("\x9d\x62", 0x9d62u)  /* U+62CA CJK UNIFIED IDEOGRAPH-62CA */
#define SJISLIT_TABLE_拌(f) f("\x9d\x61", 0x9d61u)  /* U+62CC CJK UNIFIED IDEOGRAPH-62CC */
#define SJISLIT_TABLE_拍(f) f("\x94\x8f", 0x948fu)  /* U+62CD CJK UNIFIED IDEOGRAPH-62CD */
#define SJISLIT_TABLE_拏(f) f("\x9d\x5b", 0x9d5bu)  /* U+62CF CJK UNIFIED IDEOGRAPH-62CF */
#define SJISLIT_TABLE_拐(f) f("\x89\xfb", 0x89fbu)  /* U+62D0 CJK UNIFIED IDEOGRAPH-62D0 */
#define SJISLIT_TABLE_拑(f) f("\x9d\x59", 0x9d59u)  /* U+62D1 CJK UNIFIED IDEOGRAPH-62D1 */
#define SJISLIT_TABLE_拒(f) f("\x8b\x91", 0x8b91u)  /* U+62D2 CJK UNIFIED IDEOGRAPH-62D2 */
#define SJISLIT_TABLE_拓(f) f("\x91\xf1", 0x91f1u)  /* U+62D3 CJK UNIFIED IDEOGRAPH-62D3 */
#define SJISLIT_TABLE_拔(f) f("\x9d\x55", 0x9d55u)  /* U+62D4 CJK UNIFIED IDEOGRAPH-62D4 */
#define SJISLIT_TABLE_拗(f) f("\x9d\x58", 0x9d58u)  /* U+62D7 CJK UNIFIED IDEOGRAPH-62D7 */
#define SJISLIT_TABLE_拘(f) f("\x8d\x53", 0x8d53u)  /* U+62D8 CJK UNIFIED IDEOGRAPH-62D8 */
#define SJISLIT_TABLE_拙(f) f("\x90\xd9", 0x90d9u)  /* U+62D9 CJK UNIFIED IDEOGRAPH-62D9 */
#define SJISLIT_TABLE_招(f) f("\x8f\xb5", 0x8fb5u)  /* U+62DB CJK UNIFIED IDEOGRAPH-62DB */
#define SJISLIT_TABLE_拜(f) f("\x9d\x60", 0x9d60u)  /* U+62DC CJK UNIFIED IDEOGRAPH-62DC */
#define SJISLIT_TABLE_拝(f) f("\x94\x71", 0x9471u)  /* U+62DD CJK UNIFIED IDEOGRAPH-62DD */
#define SJISLIT_TABLE_拠(f) f("\x8b\x92", 0x8b92u)  /* U+62E0 CJK UNIFIED IDEOGRAPH-62E0 */
#define SJISLIT_TABLE_拡(f) f("\x8a\x67", 0x8a67u)  /* U+62E1 CJK UNIFIED IDEOGRAPH-62E1 */
#define SJISLIT_TABLE_括(f) f("\x8a\x87", 0x8a87u)  /* U+62EC CJK UNIFIED IDEOGRAPH-62EC */
#define SJISLIT_TABLE_拭(f) f("\x90\x40", 0x9040u)  /* U+62ED CJK UNIFIED IDEOGRAPH-62ED */
#define SJISLIT_TABLE_拮(f) f("\x9d\x68", 0x9d68u)  /* U+62EE CJK UNIFIED IDEOGRAPH-62EE */
#define SJISLIT_TABLE_拯(f) f("\x9d\x6d", 0x9d6du)  /* U+62EF CJK UNIFIED IDEOGRAPH-62EF */
#define SJISLIT_TABLE_拱(f) f("\x9d\x69", 0x9d69u)  /* U+62F1 CJK UNIFIED IDEOGRAPH-62F1 */
#define SJISLIT_TABLE_拳(f) f("\x8c\x9d", 0x8c9du)  /* U+62F3 CJK UNIFIED IDEOGRAPH-62F3 */
#define SJISLIT_TABLE_拵(f) f("\x9d\x6e", 0x9d6eu)  /* U+62F5 CJK UNIFIED IDEOGRAPH-62F5 */
#define SJISLIT_TABLE_拶(f) f("\x8e\x41", 0x8e41u)  /* U+62F6 CJK UNIFIED IDEOGRAPH-62F6 */
#define SJISLIT_TABLE_拷(f) f("\x8d\x89", 0x8d89u)  /* U+62F7 CJK UNIFIED IDEOGRAPH-62F7 */
#define SJISLIT_TABLE_拾(f) f("\x8f\x45", 0x8f45u)  /* U+62FE CJK UNIFIED IDEOGRAPH-62FE */
#define SJISLIT_TABLE_拿(f) f("\x9d\x5c", 0x9d5cu)  /* U+62FF CJK UNIFIED IDEOGRAPH-62FF */
#define SJISLIT_TABLE_持(f) f("\x8e\x9d", 0x8e9du)  /* U+6301 CJK UNIFIED IDEOGRAPH-6301 */
#define SJISLIT_TABLE_挂(f) f("\x9d\x6b", 0x9d6bu)  /* U+6302 CJK UNIFIED IDEOGRAPH-6302 */
#define SJISLIT_TABLE_指(f) f("\x8e\x77", 0x8e77u)  /* U+6307 CJK UNIFIED IDEOGRAPH-6307 */
#define SJISLIT_TABLE_挈(f) f("\x9d\x6c", 0x9d6cu)  /* U+6308 CJK UNIFIED IDEOGRAPH-6308 */
#define SJISLIT_TABLE_按(f) f("\x88\xc2", 0x88c2u)  /* U+6309 CJK UNIFIED IDEOGRAPH-6309 */
#define SJISLIT_TABLE_挌(f) f("\x9d\x67", 0x9d67u)  /* U+630C CJK UNIFIED IDEOGRAPH-630C */
#define SJISLIT_TABLE_挑(f) f("\x92\xa7", 0x92a7u)  /* U+6311 CJK UNIFIED IDEOGRAPH-6311 */
#define SJISLIT_TABLE_挙(f) f("\x8b\x93", 0x8b93u)  /* U+6319 CJK UNIFIED IDEOGRAPH-6319 */
#define SJISLIT_TABLE_挟(f) f("\x8b\xb2", 0x8bb2u)  /* U+631F CJK UNIFIED IDEOGRAPH-631F */
#define SJISLIT_TABLE_挧(f) f("\x9d\x6a", 0x9d6au)  /* U+6327 CJK UNIFIED IDEOGRAPH-6327 */
#define SJISLIT_TABLE_挨(f) f("\x88\xa5", 0x88a5u)  /* U+6328 CJK UNIFIED IDEOGRAPH-6328 */
#define SJISLIT_TABLE_挫(f) f("\x8d\xc1", 0x8dc1u)  /* U+632B CJK UNIFIED IDEOGRAPH-632B */
#define SJISLIT_TABLE_振(f) f("\x90\x55", 0x9055u)  /* U+632F CJK UNIFIED IDEOGRAPH-632F */
#define SJISLIT_TABLE_挺(f) f("\x92\xf0", 0x92f0u)  /* U+633A CJK UNIFIED IDEOGRAPH-633A */
#define SJISLIT_TABLE_挽(f) f("\x94\xd2", 0x94d2u)  /* U+633D CJK UNIFIED IDEOGRAPH-633D */
#define SJISLIT_TABLE_挾(f) f("\x9d\x70", 0x9d70u)  /* U+633E CJK UNIFIED IDEOGRAPH-633E */
#define SJISLIT_TABLE_挿(f) f("\x91\x7d", 0x917du)  /* U+633F CJK UNIFIED IDEOGRAPH-633F */
#define SJISLIT_TABLE_捉(f) f("\x91\xa8", 0x91a8u)  /* U+6349 CJK UNIFIED IDEOGRAPH-6349 */
#define SJISLIT_TABLE_捌(f) f("\x8e\x4a", 0x8e4au)  /* U+634C CJK UNIFIED IDEOGRAPH-634C */
#define SJISLIT_TABLE_捍(f) f("\x9d\x71", 0x9d71u)  /* U+634D CJK UNIFIED IDEOGRAPH-634D */
#define SJISLIT_TABLE_捏(f) f("\x9d\x73", 0x9d73u)  /* U+634F CJK UNIFIED IDEOGRAPH-634F */
#define SJISLIT_TABLE_捐(f) f("\x9d\x6f", 0x9d6fu)  /* U+6350 CJK UNIFIED IDEOGRAPH-6350 */
#define SJISLIT_TABLE_捕(f) f("\x95\xdf", 0x95dfu)  /* U+6355 CJK UNIFIED IDEOGRAPH-6355 */
#define SJISLIT_TABLE_捗(f) f("\x92\xbb", 0x92bbu)  /* U+6357 CJK UNIFIED IDEOGRAPH-6357 */
#define SJISLIT_TABLE_捜(f) f("\x91\x7b", 0x917bu)  /* U+635C CJK UNIFIED IDEOGRAPH-635C */
#define SJISLIT_TABLE_捧(f) f("\x95\xf9", 0x95f9u)  /* U+6367 CJK UNIFIED IDEOGRAPH-6367 */
#define SJISLIT_TABLE_捨(f) f("\x8e\xcc", 0x8eccu)  /* U+6368 CJK UNIFIED IDEOGRAPH-6368 */
#define SJISLIT_TABLE_捩(f) f("\x9d\x80", 0x9d80u)  /* U+6369 CJK UNIFIED IDEOGRAPH-6369 */
#define SJISLIT_TABLE_捫(f) f("\x9d\x7e", 0x9d7eu)  /* U+636B CJK UNIFIED IDEOGRAPH-636B */
#define SJISLIT_TABLE_据(f) f("\x90\x98", 0x9098u)  /* U+636E CJK UNIFIED IDEOGRAPH-636E */
#define SJISLIT_TABLE_捲(f) f("\x8c\x9e", 0x8c9eu)  /* U+6372 CJK UNIFIED IDEOGRAPH-6372 */
#define SJISLIT_TABLE_捶(f) f("\x9d\x78", 0x9d78u)  /* U+6376 CJK UNIFIED IDEOGRAPH-6376 */
#define SJISLIT_TABLE_捷(f) f("\x8f\xb7", 0x8fb7u)  /* U+6377 CJK UNIFIED IDEOGRAPH-6377 */
#define SJISLIT_TABLE_捺(f) f("\x93\xe6", 0x93e6u)  /* U+637A CJK UNIFIED IDEOGRAPH-637A */
#define SJISLIT_TABLE_捻(f) f("\x94\x50", 0x9450u)  /* U+637B CJK UNIFIED IDEOGRAPH-637B */
#define SJISLIT_TABLE_掀(f) f("\x9d\x76", 0x9d76u)  /* U+6380 CJK UNIFIED IDEOGRAPH-6380 */
#define SJISLIT_TABLE_掃(f) f("\x91\x7c", 0x917cu)  /* U+6383 CJK UNIFIED IDEOGRAPH-6383 */
#define SJISLIT_TABLE_授(f) f("\x8e\xf6", 0x8ef6u)  /* U+6388 CJK UNIFIED IDEOGRAPH-6388 */
#define SJISLIT_TABLE_掉(f) f("\x9d\x7b", 0x9d7bu)  /* U+6389 CJK UNIFIED IDEOGRAPH-6389 */
#define SJISLIT_TABLE_掌(f) f("\x8f\xb6", 0x8fb6u)  /* U+638C CJK UNIFIED IDEOGRAPH-638C */
#define SJISLIT_TABLE_掎(f) f("\x9d\x75", 0x9d75u)  /* U+638E CJK UNIFIED IDEOGRAPH-638E */
#define SJISLIT_TABLE_掏(f) f("\x9d\x7a", 0x9d7au)  /* U+638F CJK UNIFIED IDEOGRAPH-638F */
#define SJISLIT_TABLE_排(f) f("\x94\x72", 0x9472u)  /* U+6392 CJK UNIFIED IDEOGRAPH-6392 */
#define SJISLIT_TABLE_掖(f) f("\x9d\x74", 0x9d74u)  /* U+6396 CJK UNIFIED IDEOGRAPH-6396 */
#define SJISLIT_TABLE_掘(f) f("\x8c\x40", 0x8c40u)  /* U+6398 CJK UNIFIED IDEOGRAPH-6398 */
#define SJISLIT_TABLE_掛(f) f("\x8a\x7c", 0x8a7cu)  /* U+639B CJK UNIFIED IDEOGRAPH-639B */
#define SJISLIT_TABLE_掟(f) f("\x9d\x7c", 0x9d7cu)  /* U+639F CJK UNIFIED IDEOGRAPH-639F */
#define SJISLIT_TABLE_掠(f) f("\x97\xa9", 0x97a9u)  /* U+63A0 CJK UNIFIED IDEOGRAPH-63A0 */
#define SJISLIT_TABLE_採(f) f("\x8d\xcc", 0x8dccu)  /* U+63A1 CJK UNIFIED IDEOGRAPH-63A1 */
#define SJISLIT_TABLE_探(f) f("\x92\x54", 0x9254u)  /* U+63A2 CJK UNIFIED IDEOGRAPH-63A2 */
#define SJISLIT_TABLE_掣(f) f("\x9d\x79", 0x9d79u)  /* U+63A3 CJK UNIFIED IDEOGRAPH-63A3 */
#define SJISLIT_TABLE_接(f) f("\x90\xda", 0x90dau)  /* U+63A5 CJK UNIFIED IDEOGRAPH-63A5 */
#define SJISLIT_TABLE_控(f) f("\x8d\x54", 0x8d54u)  /* U+63A7 CJK UNIFIED IDEOGRAPH-63A7 */
#define SJISLIT_TABLE_推(f) f("\x90\x84", 0x9084u)  /* U+63A8 CJK UNIFIED IDEOGRAPH-63A8 */
#define SJISLIT_TABLE_掩(f) f("\x89\x86", 0x8986u)  /* U+63A9 CJK UNIFIED IDEOGRAPH-63A9 */
#define SJISLIT_TABLE_措(f) f("\x91\x5b", 0x915bu)  /* U+63AA CJK UNIFIED IDEOGRAPH-63AA */
#define SJISLIT_TABLE_掫(f) f("\x9d\x77", 0x9d77u)  /* U+63AB CJK UNIFIED IDEOGRAPH-63AB */
#define SJISLIT_TABLE_掬(f) f("\x8b\x64", 0x8b64u)  /* U+63AC CJK UNIFIED IDEOGRAPH-63AC */
#define SJISLIT_TABLE_掲(f) f("\x8c\x66", 0x8c66u)  /* U+63B2 CJK UNIFIED IDEOGRAPH-63B2 */
#define SJISLIT_TABLE_掴(f) f("\x92\xcd", 0x92cdu)  /* U+63B4 CJK UNIFIED IDEOGRAPH-63B4 */
#define SJISLIT_TABLE_掵(f) f("\x9d\x7d", 0x9d7du)  /* U+63B5 CJK UNIFIED IDEOGRAPH-63B5 */
#define SJISLIT_TABLE_掻(f) f("\x91\x7e", 0x917eu)  /* U+63BB CJK UNIFIED IDEOGRAPH-63BB */
#define SJISLIT_TABLE_掾(f) f("\x9d\x81", 0x9d81u)  /* U+63BE CJK UNIFIED IDEOGRAPH-63BE */
#define SJISLIT_TABLE_揀(f) f("\x9d\x83", 0x9d83u)  /* U+63C0 CJK UNIFIED IDEOGRAPH-63C0 */
#define SJISLIT_TABLE_揃(f) f("\x91\xb5", 0x91b5u)  /* U+63C3 CJK UNIFIED IDEOGRAPH-63C3 */
#define SJISLIT_TABLE_揄(f) f("\x9d\x89", 0x9d89u)  /* U+63C4 CJK UNIFIED IDEOGRAPH-63C4 */
#define SJISLIT_TABLE_揆(f) f("\x9d\x84", 0x9d84u)  /* U+63C6 CJK UNIFIED IDEOGRAPH-63C6 */
#define SJISLIT_TABLE_揉(f) f("\x9d\x86", 0x9d86u)  /* U+63C9 CJK UNIFIED IDEOGRAPH-63C9 */
#define SJISLIT_TABLE_描(f) f("\x95\x60", 0x9560u)  /* U+63CF CJK UNIFIED IDEOGRAPH-63CF */
#define SJISLIT_TABLE_提(f) f("\x92\xf1", 0x92f1u)  /* U+63D0 CJK UNIFIED IDEOGRAPH-63D0 */
#define SJISLIT_TABLE_插(f) f("\x9d\x87", 0x9d87u)  /* U+63D2 CJK UNIFIED IDEOGRAPH-63D2 */
#define SJISLIT_TABLE_揖(f) f("\x97\x4b", 0x974bu)  /* U+63D6 CJK UNIFIED IDEOGRAPH-63D6 */
#define SJISLIT_TABLE_揚(f) f("\x97\x67", 0x9767u)  /* U+63DA CJK UNIFIED IDEOGRAPH-63DA */
#define SJISLIT_TABLE_換(f) f("\x8a\xb7", 0x8ab7u)  /* U+63DB CJK UNIFIED IDEOGRAPH-63DB */
#define SJISLIT_TABLE_握(f) f("\x88\xac", 0x88acu)  /* U+63E1 CJK UNIFIED IDEOGRAPH-63E1 */
#define SJISLIT_TABLE_揣(f) f("\x9d\x85", 0x9d85u)  /* U+63E3 CJK UNIFIED IDEOGRAPH-63E3 */
#define SJISLIT_TABLE_揩(f) f("\x9d\x82", 0x9d82u)  /* U+63E9 CJK UNIFIED IDEOGRAPH-63E9 */
#define SJISLIT_TABLE_揮(f) f("\x8a\xf6", 0x8af6u)  /* U+63EE CJK UNIFIED IDEOGRAPH-63EE */
#define SJISLIT_TABLE_援(f) f("\x89\x87", 0x8987u)  /* U+63F4 CJK UNIFIED IDEOGRAPH-63F4 */
#define SJISLIT_TABLE_揵(f) f("\xed\xad", 0xedadu)  /* U+63F5 CJK UNIFIED IDEOGRAPH-63F5 */
#define SJISLIT_TABLE_揶(f) f("\x9d\x88", 0x9d88u)  /* U+63F6 CJK UNIFIED IDEOGRAPH-63F6 */
#define SJISLIT_TABLE_揺(f) f("\x97\x68", 0x9768u)  /* U+63FA CJK UNIFIED IDEOGRAPH-63FA */
#define SJISLIT_TABLE_搆(f) f("\x9d\x8c", 0x9d8cu)  /* U+6406 CJK UNIFIED IDEOGRAPH-6406 */
#define SJISLIT_TABLE_損(f) f("\x91\xb9", 0x91b9u)  /* U+640D CJK UNIFIED IDEOGRAPH-640D */
#define SJISLIT_TABLE_搏(f) f("\x9d\x93", 0x9d93u)  /* U+640F CJK UNIFIED IDEOGRAPH-640F */
#define SJISLIT_TABLE_搓(f) f("\x9d\x8d", 0x9d8du)  /* U+6413 CJK UNIFIED IDEOGRAPH-6413 */
#define SJISLIT_TABLE_搖(f) f("\x9d\x8a", 0x9d8au)  /* U+6416 CJK UNIFIED IDEOGRAPH-6416 */
#define SJISLIT_TABLE_搗(f) f("\x9d\x91", 0x9d91u)  /* U+6417 CJK UNIFIED IDEOGRAPH-6417 */
#define SJISLIT_TABLE_搜(f) f("\x9d\x72", 0x9d72u)  /* U+641C CJK UNIFIED IDEOGRAPH-641C */
#define SJISLIT_TABLE_搦(f) f("\x9d\x8e", 0x9d8eu)  /* U+6426 CJK UNIFIED IDEOGRAPH-6426 */
#define SJISLIT_TABLE_搨(f) f("\x9d\x92", 0x9d92u)  /* U+6428 CJK UNIFIED IDEOGRAPH-6428 */
#define SJISLIT_TABLE_搬(f) f("\x94\xc0", 0x94c0u)  /* U+642C CJK UNIFIED IDEOGRAPH-642C */
#define SJISLIT_TABLE_搭(f) f("\x93\x8b", 0x938bu)  /* U+642D CJK UNIFIED IDEOGRAPH-642D */
#define SJISLIT_TABLE_搴(f) f("\x9d\x8b", 0x9d8bu)  /* U+6434 CJK UNIFIED IDEOGRAPH-6434 */
#define SJISLIT_TABLE_搶(f) f("\x9d\x8f", 0x9d8fu)  /* U+6436 CJK UNIFIED IDEOGRAPH-6436 */
#define SJISLIT_TABLE_携(f) f("\x8c\x67", 0x8c67u)  /* U+643A CJK UNIFIED IDEOGRAPH-643A */
#define SJISLIT_TABLE_搾(f) f("\x8d\xef", 0x8defu)  /* U+643E CJK UNIFIED IDEOGRAPH-643E */
#define SJISLIT_TABLE_摂(f) f("\x90\xdb", 0x90dbu)  /* U+6442 CJK UNIFIED IDEOGRAPH-6442 */
#define SJISLIT_TABLE_摎(f) f("\x9d\x97", 0x9d97u)  /* U+644E CJK UNIFIED IDEOGRAPH-644E */
#define SJISLIT_TABLE_摘(f) f("\x93\x45", 0x9345u)  /* U+6458 CJK UNIFIED IDEOGRAPH-6458 */
#define SJISLIT_TABLE_摠(f) f("\xed\xae", 0xedaeu)  /* U+6460 CJK UNIFIED IDEOGRAPH-6460 */
#define SJISLIT_TABLE_摧(f) f("\x9d\x94", 0x9d94u)  /* U+6467 CJK UNIFIED IDEOGRAPH-6467 */
#define SJISLIT_TABLE_摩(f) f("\x96\x80", 0x9680u)  /* U+6469 CJK UNIFIED IDEOGRAPH-6469 */
#define SJISLIT_TABLE_摯(f) f("\x9d\x95", 0x9d95u)  /* U+646F CJK UNIFIED IDEOGRAPH-646F */
#define SJISLIT_TABLE_摶(f) f("\x9d\x96", 0x9d96u)  /* U+6476 CJK UNIFIED IDEOGRAPH-6476 */
#define SJISLIT_TABLE_摸(f) f("\x96\xcc", 0x96ccu)  /* U+6478 CJK UNIFIED IDEOGRAPH-6478 */
#define SJISLIT_TABLE_摺(f) f("\x90\xa0", 0x90a0u)  /* U+647A CJK UNIFIED IDEOGRAPH-647A */
#define SJISLIT_TABLE_撃(f) f("\x8c\x82", 0x8c82u)  /* U+6483 CJK UNIFIED IDEOGRAPH-6483 */
#define SJISLIT_TABLE_撈(f) f("\x9d\x9d", 0x9d9du)  /* U+6488 CJK UNIFIED IDEOGRAPH-6488 */
#define SJISLIT_TABLE_撒(f) f("\x8e\x54", 0x8e54u)  /* U+6492 CJK UNIFIED IDEOGRAPH-6492 */
#define SJISLIT_TABLE_撓(f) f("\x9d\x9a", 0x9d9au)  /* U+6493 CJK UNIFIED IDEOGRAPH-6493 */
#define SJISLIT_TABLE_撕(f) f("\x9d\x99", 0x9d99u)  /* U+6495 CJK UNIFIED IDEOGRAPH-6495 */
#define SJISLIT_TABLE_撚(f) f("\x94\x51", 0x9451u)  /* U+649A CJK UNIFIED IDEOGRAPH-649A */
#define SJISLIT_TABLE_撝(f) f("\xed\xaf", 0xedafu)  /* U+649D CJK UNIFIED IDEOGRAPH-649D */
#define SJISLIT_TABLE_撞(f) f("\x93\xb3", 0x93b3u)  /* U+649E CJK UNIFIED IDEOGRAPH-649E */
#define SJISLIT_TABLE_撤(f) f("\x93\x50", 0x9350u)  /* U+64A4 CJK UNIFIED IDEOGRAPH-64A4 */
#define SJISLIT_TABLE_撥(f) f("\x9d\x9b", 0x9d9bu)  /* U+64A5 CJK UNIFIED IDEOGRAPH-64A5 */
#define SJISLIT_TABLE_撩(f) f("\x9d\x9c", 0x9d9cu)  /* U+64A9 CJK UNIFIED IDEOGRAPH-64A9 */
#define SJISLIT_TABLE_撫(f) f("\x95\x8f", 0x958fu)  /* U+64AB CJK UNIFIED IDEOGRAPH-64AB */
#define SJISLIT_TABLE_播(f) f("\x94\x64", 0x9464u)  /* U+64AD CJK UNIFIED IDEOGRAPH-64AD */
#define SJISLIT_TABLE_撮(f) f("\x8e\x42", 0x8e42u)  /* U+64AE CJK UNIFIED IDEOGRAPH-64AE */
#define SJISLIT_TABLE_撰(f) f("\x90\xef", 0x90efu)  /* U+64B0 CJK UNIFIED IDEOGRAPH-64B0 */
#define SJISLIT_TABLE_撲(f) f("\x96\x6f", 0x966fu)  /* U+64B2 CJK UNIFIED IDEOGRAPH-64B2 */
#define SJISLIT_TABLE_撹(f) f("\x8a\x68", 0x8a68u)  /* U+64B9 CJK UNIFIED IDEOGRAPH-64B9 */
#define SJISLIT_TABLE_撻(f) f("\x9d\xa3", 0x9da3u)  /* U+64BB CJK UNIFIED IDEOGRAPH-64BB */
#define SJISLIT_TABLE_撼(f) f("\x9d\x9e", 0x9d9eu)  /* U+64BC CJK UNIFIED IDEOGRAPH-64BC */
#define SJISLIT_TABLE_擁(f) f("\x97\x69", 0x9769u)  /* U+64C1 CJK UNIFIED IDEOGRAPH-64C1 */
#define SJISLIT_TABLE_擂(f) f("\x9d\xa5", 0x9da5u)  /* U+64C2 CJK UNIFIED IDEOGRAPH-64C2 */
#define SJISLIT_TABLE_擅(f) f("\x9d\xa1", 0x9da1u)  /* U+64C5 CJK UNIFIED IDEOGRAPH-64C5 */
#define SJISLIT_TABLE_擇(f) f("\x9d\xa2", 0x9da2u)  /* U+64C7 CJK UNIFIED IDEOGRAPH-64C7 */
#define SJISLIT_TABLE_操(f) f("\x91\x80", 0x9180u)  /* U+64CD CJK UNIFIED IDEOGRAPH-64CD */
#define SJISLIT_TABLE_擎(f) f("\xed\xb0", 0xedb0u)  /* U+64CE CJK UNIFIED IDEOGRAPH-64CE */
#define SJISLIT_TABLE_擒(f) f("\x9d\xa0", 0x9da0u)  /* U+64D2 CJK UNIFIED IDEOGRAPH-64D2 */
#define SJISLIT_TABLE_擔(f) f("\x9d\x5e", 0x9d5eu)  /* U+64D4 CJK UNIFIED IDEOGRAPH-64D4 */
#define SJISLIT_TABLE_擘(f) f("\x9d\xa4", 0x9da4u)  /* U+64D8 CJK UNIFIED IDEOGRAPH-64D8 */
#define SJISLIT_TABLE_據(f) f("\x9d\x9f", 0x9d9fu)  /* U+64DA CJK UNIFIED IDEOGRAPH-64DA */
#define SJISLIT_TABLE_擠(f) f("\x9d\xa9", 0x9da9u)  /* U+64E0 CJK UNIFIED IDEOGRAPH-64E0 */
#define SJISLIT_TABLE_擡(f) f("\x9d\xaa", 0x9daau)  /* U+64E1 CJK UNIFIED IDEOGRAPH-64E1 */
#define SJISLIT_TABLE_擢(f) f("\x93\x46", 0x9346u)  /* U+64E2 CJK UNIFIED IDEOGRAPH-64E2 */
#define SJISLIT_TABLE_擣(f) f("\x9d\xac", 0x9dacu)  /* U+64E3 CJK UNIFIED IDEOGRAPH-64E3 */
#define SJISLIT_TABLE_擦(f) f("\x8e\x43", 0x8e43u)  /* U+64E6 CJK UNIFIED IDEOGRAPH-64E6 */
#define SJISLIT_TABLE_擧(f) f("\x9d\xa7", 0x9da7u)  /* U+64E7 CJK UNIFIED IDEOGRAPH-64E7 */
#define SJISLIT_TABLE_擬(f) f("\x8b\x5b", 0x8b5bu)  /* U+64EC CJK UNIFIED IDEOGRAPH-64EC */
#define SJISLIT_TABLE_擯(f) f("\x9d\xad", 0x9dadu)  /* U+64EF CJK UNIFIED IDEOGRAPH-64EF */
#define SJISLIT_TABLE_擱(f) f("\x9d\xa6", 0x9da6u)  /* U+64F1 CJK UNIFIED IDEOGRAPH-64F1 */
#define SJISLIT_TABLE_擲(f) f("\x9d\xb1", 0x9db1u)  /* U+64F2 CJK UNIFIED IDEOGRAPH-64F2 */
#define SJISLIT_TABLE_擴(f) f("\x9d\xb0", 0x9db0u)  /* U+64F4 CJK UNIFIED IDEOGRAPH-64F4 */
#define SJISLIT_TABLE_擶(f) f("\x9d\xaf", 0x9dafu)  /* U+64F6 CJK UNIFIED IDEOGRAPH-64F6 */
#define SJISLIT_TABLE_擺(f) f("\x9d\xb2", 0x9db2u)  /* U+64FA CJK UNIFIED IDEOGRAPH-64FA */
#define SJISLIT_TABLE_擽(f) f("\x9d\xb4", 0x9db4u)  /* U+64FD CJK UNIFIED IDEOGRAPH-64FD */
#define SJISLIT_TABLE_擾(f) f("\x8f\xef", 0x8fefu)  /* U+64FE CJK UNIFIED IDEOGRAPH-64FE */
#define SJISLIT_TABLE_攀(f) f("\x9d\xb3", 0x9db3u)  /* U+6500 CJK UNIFIED IDEOGRAPH-6500 */
#define SJISLIT_TABLE_攅(f) f("\x9d\xb7", 0x9db7u)  /* U+6505 CJK UNIFIED IDEOGRAPH-6505 */
#define SJISLIT_TABLE_攘(f) f("\x9d\xb5", 0x9db5u)  /* U+6518 CJK UNIFIED IDEOGRAPH-6518 */
#define SJISLIT_TABLE_攜(f) f("\x9d\xb6", 0x9db6u)  /* U+651C CJK UNIFIED IDEOGRAPH-651C */
#define SJISLIT_TABLE_攝(f) f("\x9d\x90", 0x9d90u)  /* U+651D CJK UNIFIED IDEOGRAPH-651D */
#define SJISLIT_TABLE_攣(f) f("\x9d\xb9", 0x9db9u)  /* U+6523 CJK UNIFIED IDEOGRAPH-6523 */
#define SJISLIT_TABLE_攤(f) f("\x9d\xb8", 0x9db8u)  /* U+6524 CJK UNIFIED IDEOGRAPH-6524 */
#define SJISLIT_TABLE_攪(f) f("\x9d\x98", 0x9d98u)  /* U+652A CJK UNIFIED IDEOGRAPH-652A */
#define SJISLIT_TABLE_攫(f) f("\x9d\xba", 0x9dbau)  /* U+652B CJK UNIFIED IDEOGRAPH-652B */
#define SJISLIT_TABLE_攬(f) f("\x9d\xae", 0x9daeu)  /* U+652C CJK UNIFIED IDEOGRAPH-652C */
#define SJISLIT_TABLE_支(f) f("\x8e\x78", 0x8e78u)  /* U+652F CJK UNIFIED IDEOGRAPH-652F */
#define SJISLIT_TABLE_攴(f) f("\x9d\xbb", 0x9dbbu)  /* U+6534 CJK UNIFIED IDEOGRAPH-6534 */
#define SJISLIT_TABLE_攵(f) f("\x9d\xbc", 0x9dbcu)  /* U+6535 CJK UNIFIED IDEOGRAPH-6535 */
#define SJISLIT_TABLE_收(f) f("\x9d\xbe", 0x9dbeu)  /* U+6536 CJK UNIFIED IDEOGRAPH-6536 */
#define SJISLIT_TABLE_攷(f) f("\x9d\xbd", 0x9dbdu)  /* U+6537 CJK UNIFIED IDEOGRAPH-6537 */
#define SJISLIT_TABLE_攸(f) f("\x9d\xbf", 0x9dbfu)  /* U+6538 CJK UNIFIED IDEOGRAPH-6538 */
#define SJISLIT_TABLE_改(f) f("\x89\xfc", 0x89fcu)  /* U+6539 CJK UNIFIED IDEOGRAPH-6539 */
#define SJISLIT_TABLE_攻(f) f("\x8d\x55", 0x8d55u)  /* U+653B CJK UNIFIED IDEOGRAPH-653B */
#define SJISLIT_TABLE_放(f) f("\x95\xfa", 0x95fau)  /* U+653E CJK UNIFIED IDEOGRAPH-653E */
#define SJISLIT_TABLE_政(f) f("\x90\xad", 0x90adu)  /* U+653F CJK UNIFIED IDEOGRAPH-653F */
#define SJISLIT_TABLE_故(f) f("\x8c\xcc", 0x8cccu)  /* U+6545 CJK UNIFIED IDEOGRAPH-6545 */
#define SJISLIT_TABLE_效(f) f("\x9d\xc1", 0x9dc1u)  /* U+6548 CJK UNIFIED IDEOGRAPH-6548 */
#define SJISLIT_TABLE_敍(f) f("\x9d\xc4", 0x9dc4u)  /* U+654D CJK UNIFIED IDEOGRAPH-654D */
#define SJISLIT_TABLE_敎(f) f("\xed\xb1", 0xedb1u)  /* U+654E CJK UNIFIED IDEOGRAPH-654E */
#define SJISLIT_TABLE_敏(f) f("\x95\x71", 0x9571u)  /* U+654F CJK UNIFIED IDEOGRAPH-654F */
#define SJISLIT_TABLE_救(f) f("\x8b\x7e", 0x8b7eu)  /* U+6551 CJK UNIFIED IDEOGRAPH-6551 */
#define SJISLIT_TABLE_敕(f) f("\x9d\xc3", 0x9dc3u)  /* U+6555 CJK UNIFIED IDEOGRAPH-6555 */
#define SJISLIT_TABLE_敖(f) f("\x9d\xc2", 0x9dc2u)  /* U+6556 CJK UNIFIED IDEOGRAPH-6556 */
#define SJISLIT_TABLE_敗(f) f("\x94\x73", 0x9473u)  /* U+6557 CJK UNIFIED IDEOGRAPH-6557 */
#define SJISLIT_TABLE_敘(f) f("\x9d\xc5", 0x9dc5u)  /* U+6558 CJK UNIFIED IDEOGRAPH-6558 */
#define SJISLIT_TABLE_教(f) f("\x8b\xb3", 0x8bb3u)  /* U+6559 CJK UNIFIED IDEOGRAPH-6559 */
#define SJISLIT_TABLE_敝(f) f("\x9d\xc7", 0x9dc7u)  /* U+655D CJK UNIFIED IDEOGRAPH-655D */
#define SJISLIT_TABLE_敞(f) f("\x9d\xc6", 0x9dc6u)  /* U+655E CJK UNIFIED IDEOGRAPH-655E */
#define SJISLIT_TABLE_敢(f) f("\x8a\xb8", 0x8ab8u)  /* U+6562 CJK UNIFIED IDEOGRAPH-6562 */
#define SJISLIT_TABLE_散(f) f("\x8e\x55", 0x8e55u)  /* U+6563 CJK UNIFIED IDEOGRAPH-6563 */
#define SJISLIT_TABLE_敦(f) f("\x93\xd6", 0x93d6u)  /* U+6566 CJK UNIFIED IDEOGRAPH-6566 */
#define SJISLIT_TABLE_敬(f) f("\x8c\x68", 0x8c68u)  /* U+656C CJK UNIFIED IDEOGRAPH-656C */
#define SJISLIT_TABLE_数(f) f("\x90\x94", 0x9094u)  /* U+6570 CJK UNIFIED IDEOGRAPH-6570 */
#define SJISLIT_TABLE_敲(f) f("\x9d\xc8", 0x9dc8u)  /* U+6572 CJK UNIFIED IDEOGRAPH-6572 */
#define SJISLIT_TABLE_整(f) f("\x90\xae", 0x90aeu)  /* U+6574 CJK UNIFIED IDEOGRAPH-6574 */
#define SJISLIT_TABLE_敵(f) f("\x93\x47", 0x9347u)  /* U+6575 CJK UNIFIED IDEOGRAPH-6575 */
#define SJISLIT_TABLE_敷(f) f("\x95\x7e", 0x957eu)  /* U+6577 CJK UNIFIED IDEOGRAPH-6577 */
#define SJISLIT_TABLE_數(f) f("\x9d\xc9", 0x9dc9u)  /* U+6578 CJK UNIFIED IDEOGRAPH-6578 */
#define SJISLIT_TABLE_斂(f) f("\x9d\xca", 0x9dcau)  /* U+6582 CJK UNIFIED IDEOGRAPH-6582 */
#define SJISLIT_TABLE_斃(f) f("\x9d\xcb", 0x9dcbu)  /* U+6583 CJK UNIFIED IDEOGRAPH-6583 */
#define SJISLIT_TABLE_文(f) f("\x95\xb6", 0x95b6u)  /* U+6587 CJK UNIFIED IDEOGRAPH-6587 */
#define SJISLIT_TABLE_斈(f) f("\x9b\x7c", 0x9b7cu)  /* U+6588 CJK UNIFIED IDEOGRAPH-6588 */
#define SJISLIT_TABLE_斉(f) f("\x90\xc4", 0x90c4u)  /* U+6589 CJK UNIFIED IDEOGRAPH-6589 */
#define SJISLIT_TABLE_斌(f) f("\x95\x6b", 0x956bu)  /* U+658C CJK UNIFIED IDEOGRAPH-658C */
#define SJISLIT_TABLE_斎(f) f("\x8d\xd6", 0x8dd6u)  /* U+658E CJK UNIFIED IDEOGRAPH-658E */
#define SJISLIT_TABLE_斐(f) f("\x94\xe3", 0x94e3u)  /* U+6590 CJK UNIFIED IDEOGRAPH-6590 */
#define SJISLIT_TABLE_斑(f) f("\x94\xc1", 0x94c1u)  /* U+6591 CJK UNIFIED IDEOGRAPH-6591 */
#define SJISLIT_TABLE_斗(f) f("\x93\x6c", 0x936cu)  /* U+6597 CJK UNIFIED IDEOGRAPH-6597 */
#define SJISLIT_TABLE_料(f) f("\x97\xbf", 0x97bfu)  /* U+6599 CJK UNIFIED IDEOGRAPH-6599 */
#define SJISLIT_TABLE_斛(f) f("\x9d\xcd", 0x9dcdu)  /* U+659B CJK UNIFIED IDEOGRAPH-659B */
#define SJISLIT_TABLE_斜(f) f("\x8e\xce", 0x8eceu)  /* U+659C CJK UNIFIED IDEOGRAPH-659C */
#define SJISLIT_TABLE_斟(f) f("\x9d\xce", 0x9dceu)  /* U+659F CJK UNIFIED IDEOGRAPH-659F */
#define SJISLIT_TABLE_斡(f) f("\x88\xb4", 0x88b4u)  /* U+65A1 CJK UNIFIED IDEOGRAPH-65A1 */
#define SJISLIT_TABLE_斤(f) f("\x8b\xd2", 0x8bd2u)  /* U+65A4 CJK UNIFIED IDEOGRAPH-65A4 */
#define SJISLIT_TABLE_斥(f) f("\x90\xcb", 0x90cbu)  /* U+65A5 CJK UNIFIED IDEOGRAPH-65A5 */
#define SJISLIT_TABLE_斧(f) f("\x95\x80", 0x9580u)  /* U+65A7 CJK UNIFIED IDEOGRAPH-65A7 */
#define SJISLIT_TABLE_斫(f) f("\x9d\xcf", 0x9dcfu)  /* U+65AB CJK UNIFIED IDEOGRAPH-65AB */
#define SJISLIT_TABLE_斬(f) f("\x8e\x61", 0x8e61u)  /* U+65AC CJK UNIFIED IDEOGRAPH-65AC */
#define SJISLIT_TABLE_断(f) f("\x92\x66", 0x9266u)  /* U+65AD CJK UNIFIED IDEOGRAPH-65AD */
#define SJISLIT_TABLE_斯(f) f("\x8e\x7a", 0x8e7au)  /* U+65AF CJK UNIFIED IDEOGRAPH-65AF */
#define SJISLIT_TABLE_新(f) f("\x90\x56", 0x9056u)  /* U+65B0 CJK UNIFIED IDEOGRAPH-65B0 */
#define SJISLIT_TABLE_斷(f) f("\x9d\xd0", 0x9dd0u)  /* U+65B7 CJK UNIFIED IDEOGRAPH-65B7 */
#define SJISLIT_TABLE_方(f) f("\x95\xfb", 0x95fbu)  /* U+65B9 CJK UNIFIED IDEOGRAPH-65B9 */
#define SJISLIT_TABLE_於(f) f("\x89\x97", 0x8997u)  /* U+65BC CJK UNIFIED IDEOGRAPH-65BC */
#define SJISLIT_TABLE_施(f) f("\x8e\x7b", 0x8e7bu)  /* U+65BD CJK UNIFIED IDEOGRAPH-65BD */
#define SJISLIT_TABLE_旁(f) f("\x9d\xd3", 0x9dd3u)  /* U+65C1 CJK UNIFIED IDEOGRAPH-65C1 */
#define SJISLIT_TABLE_旃(f) f("\x9d\xd1", 0x9dd1u)  /* U+65C3 CJK UNIFIED IDEOGRAPH-65C3 */
#define SJISLIT_TABLE_旄(f) f("\x9d\xd4", 0x9dd4u)  /* U+65C4 CJK UNIFIED IDEOGRAPH-65C4 */
#define SJISLIT_TABLE_旅(f) f("\x97\xb7", 0x97b7u)  /* U+65C5 CJK UNIFIED IDEOGRAPH-65C5 */
#define SJISLIT_TABLE_旆(f) f("\x9d\xd2", 0x9dd2u)  /* U+65C6 CJK UNIFIED IDEOGRAPH-65C6 */
#define SJISLIT_TABLE_旋(f) f("\x90\xf9", 0x90f9u)  /* U+65CB CJK UNIFIED IDEOGRAPH-65CB */
#define SJISLIT_TABLE_旌(f) f("\x9d\xd5", 0x9dd5u)  /* U+65CC CJK UNIFIED IDEOGRAPH-65CC */
#define SJISLIT_TABLE_族(f) f("\x91\xb0", 0x91b0u)  /* U+65CF CJK UNIFIED IDEOGRAPH-65CF */
#define SJISLIT_TABLE_旒(f) f("\x9d\xd6", 0x9dd6u)  /* U+65D2 CJK UNIFIED IDEOGRAPH-65D2 */
#define SJISLIT_TABLE_旗(f) f("\x8a\xf8", 0x8af8u)  /* U+65D7 CJK UNIFIED IDEOGRAPH-65D7 */
#define SJISLIT_TABLE_旙(f) f("\x9d\xd8", 0x9dd8u)  /* U+65D9 CJK UNIFIED IDEOGRAPH-65D9 */
#define SJISLIT_TABLE_旛(f) f("\x9d\xd7", 0x9dd7u)  /* U+65DB CJK UNIFIED IDEOGRAPH-65DB */
#define SJISLIT_TABLE_无(f) f("\x9d\xd9", 0x9dd9u)  /* U+65E0 CJK UNIFIED IDEOGRAPH-65E0 */
#define SJISLIT_TABLE_旡(f) f("\x9d\xda", 0x9ddau)  /* U+65E1 CJK UNIFIED IDEOGRAPH-65E1 */
#define SJISLIT_TABLE_既(f) f("\x8a\xf9", 0x8af9u)  /* U+65E2 CJK UNIFIED IDEOGRAPH-65E2 */
#define SJISLIT_TABLE_日(f) f("\x93\xfa", 0x93fau)  /* U+65E5 CJK UNIFIED IDEOGRAPH-65E5 */
#define SJISLIT_TABLE_旦(f) f("\x92\x55", 0x9255u)  /* U+65E6 CJK UNIFIED IDEOGRAPH-65E6 */
#define SJISLIT_TABLE_旧(f) f("\x8b\x8c", 0x8b8cu)  /* U+65E7 CJK UNIFIED IDEOGRAPH-65E7 */
#define SJISLIT_TABLE_旨(f) f("\x8e\x7c", 0x8e7cu)  /* U+65E8 CJK UNIFIED IDEOGRAPH-65E8 */
#define SJISLIT_TABLE_早(f) f("\x91\x81", 0x9181u)  /* U+65E9 CJK UNIFIED IDEOGRAPH-65E9 */
#define SJISLIT_TABLE_旬(f) f("\x8f\x7b", 0x8f7bu)  /* U+65EC CJK UNIFIED IDEOGRAPH-65EC */
#define SJISLIT_TABLE_旭(f) f("\x88\xae", 0x88aeu)  /* U+65ED CJK UNIFIED IDEOGRAPH-65ED */
#define SJISLIT_TABLE_旱(f) f("\x9d\xdb", 0x9ddbu)  /* U+65F1 CJK UNIFIED IDEOGRAPH-65F1 */
#define SJISLIT_TABLE_旺(f) f("\x89\xa0", 0x89a0u)  /* U+65FA CJK UNIFIED IDEOGRAPH-65FA */
#define SJISLIT_TABLE_旻(f) f("\x9d\xdf", 0x9ddfu)  /* U+65FB CJK UNIFIED IDEOGRAPH-65FB */
#define SJISLIT_TABLE_昀(f) f("\xed\xb2", 0xedb2u)  /* U+6600 CJK UNIFIED IDEOGRAPH-6600 */
#define SJISLIT_TABLE_昂(f) f("\x8d\x56", 0x8d56u)  /* U+6602 CJK UNIFIED IDEOGRAPH-6602 */
#define SJISLIT_TABLE_昃(f) f("\x9d\xde", 0x9ddeu)  /* U+6603 CJK UNIFIED IDEOGRAPH-6603 */
#define SJISLIT_TABLE_昆(f) f("\x8d\xa9", 0x8da9u)  /* U+6606 CJK UNIFIED IDEOGRAPH-6606 */
#define SJISLIT_TABLE_昇(f) f("\x8f\xb8", 0x8fb8u)  /* U+6607 CJK UNIFIED IDEOGRAPH-6607 */
#define SJISLIT_TABLE_昉(f) f("\xed\xb5", 0xedb5u)  /* U+6609 CJK UNIFIED IDEOGRAPH-6609 */
#define SJISLIT_TABLE_昊(f) f("\x9d\xdd", 0x9dddu)  /* U+660A CJK UNIFIED IDEOGRAPH-660A */
#define SJISLIT_TABLE_昌(f) f("\x8f\xb9", 0x8fb9u)  /* U+660C CJK UNIFIED IDEOGRAPH-660C */
#define SJISLIT_TABLE_明(f) f("\x96\xbe", 0x96beu)  /* U+660E CJK UNIFIED IDEOGRAPH-660E */
#define SJISLIT_TABLE_昏(f) f("\x8d\xa8", 0x8da8u)  /* U+660F CJK UNIFIED IDEOGRAPH-660F */
#define SJISLIT_TABLE_易(f) f("\x88\xd5", 0x88d5u)  /* U+6613 CJK UNIFIED IDEOGRAPH-6613 */
#define SJISLIT_TABLE_昔(f) f("\x90\xcc", 0x90ccu)  /* U+6614 CJK UNIFIED IDEOGRAPH-6614 */
#define SJISLIT_TABLE_昕(f) f("\xed\xb3", 0xedb3u)  /* U+6615 CJK UNIFIED IDEOGRAPH-6615 */
#define SJISLIT_TABLE_昜(f) f("\x9d\xe4", 0x9de4u)  /* U+661C CJK UNIFIED IDEOGRAPH-661C */
#define SJISLIT_TABLE_昞(f) f("\xed\xb7", 0xedb7u)  /* U+661E CJK UNIFIED IDEOGRAPH-661E */
#define SJISLIT_TABLE_星(f) f("\x90\xaf", 0x90afu)  /* U+661F CJK UNIFIED IDEOGRAPH-661F */
#define SJISLIT_TABLE_映(f) f("\x89\x66", 0x8966u)  /* U+6620 CJK UNIFIED IDEOGRAPH-6620 */
#define SJISLIT_TABLE_昤(f) f("\xed\xb8", 0xedb8u)  /* U+6624 CJK UNIFIED IDEOGRAPH-6624 */
#define SJISLIT_TABLE_春(f) f("\x8f\x74", 0x8f74u)  /* U+6625 CJK UNIFIED IDEOGRAPH-6625 */
#define SJISLIT_TABLE_昧(f) f("\x96\x86", 0x9686u)  /* U+6627 CJK UNIFIED IDEOGRAPH-6627 */
#define SJISLIT_TABLE_昨(f) f("\x8d\xf0", 0x8df0u)  /* U+6628 CJK UNIFIED IDEOGRAPH-6628 */
#define SJISLIT_TABLE_昭(f) f("\x8f\xba", 0x8fbau)  /* U+662D CJK UNIFIED IDEOGRAPH-662D */
#define SJISLIT_TABLE_昮(f) f("\xed\xb6", 0xedb6u)  /* U+662E CJK UNIFIED IDEOGRAPH-662E */
#define SJISLIT_TABLE_是(f) f("\x90\xa5", 0x90a5u)  /* U+662F CJK UNIFIED IDEOGRAPH-662F */
#define SJISLIT_TABLE_昱(f) f("\xed\x47", 0xed47u)  /* U+6631 CJK UNIFIED IDEOGRAPH-6631 */
#define SJISLIT_TABLE_昴(f) f("\x9d\xe3", 0x9de3u)  /* U+6634 CJK UNIFIED IDEOGRAPH-6634 */
#define SJISLIT_TABLE_昵(f) f("\x9d\xe1", 0x9de1u)  /* U+6635 CJK UNIFIED IDEOGRAPH-6635 */
#define SJISLIT_TABLE_昶(f) f("\x9d\xe2", 0x9de2u)  /* U+6636 CJK UNIFIED IDEOGRAPH-6636 */
#define SJISLIT_TABLE_昻(f) f("\xed\xb4", 0xedb4u)  /* U+663B CJK UNIFIED IDEOGRAPH-663B */
#define SJISLIT_TABLE_昼(f) f("\x92\x8b", 0x928bu)  /* U+663C CJK UNIFIED IDEOGRAPH-663C */
#define SJISLIT_TABLE_昿(f) f("\x9e\x45", 0x9e45u)  /* U+663F CJK UNIFIED IDEOGRAPH-663F */
#define SJISLIT_TABLE_晁(f) f("\x9d\xe8", 0x9de8u)  /* U+6641 CJK UNIFIED IDEOGRAPH-6641 */
#define SJISLIT_TABLE_時(f) f("\x8e\x9e", 0x8e9eu)  /* U+6642 CJK UNIFIED IDEOGRAPH-6642 */
#define SJISLIT_TABLE_晃(f) f("\x8d\x57", 0x8d57u)  /* U+6643 CJK UNIFIED IDEOGRAPH-6643 */
#define SJISLIT_TABLE_晄(f) f("\x9d\xe6", 0x9de6u)  /* U+6644 CJK UNIFIED IDEOGRAPH-6644 */
#define SJISLIT_TABLE_晉(f) f("\x9d\xe7", 0x9de7u)  /* U+6649 CJK UNIFIED IDEOGRAPH-6649 */
#define SJISLIT_TABLE_晋(f) f("\x90\x57", 0x9057u)  /* U+664B CJK UNIFIED IDEOGRAPH-664B */
#define SJISLIT_TABLE_晏(f) f("\x9d\xe5", 0x9de5u)  /* U+664F CJK UNIFIED IDEOGRAPH-664F */
#define SJISLIT_TABLE_晒(f) f("\x8e\x4e", 0x8e4eu)  /* U+6652 CJK UNIFIED IDEOGRAPH-6652 */
#define SJISLIT_TABLE_晗(f) f("\xed\xba", 0xedbau)  /* U+6657 CJK UNIFIED IDEOGRAPH-6657 */
#define SJISLIT_TABLE_晙(f) f("\xed\xbb", 0xedbbu)  /* U+6659 CJK UNIFIED IDEOGRAPH-6659 */
#define SJISLIT_TABLE_晝(f) f("\x9d\xea", 0x9deau)  /* U+665D CJK UNIFIED IDEOGRAPH-665D */
#define SJISLIT_TABLE_晞(f) f("\x9d\xe9", 0x9de9u)  /* U+665E CJK UNIFIED IDEOGRAPH-665E */
#define SJISLIT_TABLE_晟(f) f("\x9d\xee", 0x9deeu)  /* U+665F CJK UNIFIED IDEOGRAPH-665F */
#define SJISLIT_TABLE_晢(f) f("\x9d\xef", 0x9defu)  /* U+6662 CJK UNIFIED IDEOGRAPH-6662 */
#define SJISLIT_TABLE_晤(f) f("\x9d\xeb", 0x9debu)  /* U+6664 CJK UNIFIED IDEOGRAPH-6664 */
#define SJISLIT_TABLE_晥(f) f("\xed\xb9", 0xedb9u)  /* U+6665 CJK UNIFIED IDEOGRAPH-6665 */
#define SJISLIT_TABLE_晦(f) f("\x8a\x41", 0x8a41u)  /* U+6666 CJK UNIFIED IDEOGRAPH-6666 */
#define SJISLIT_TABLE_晧(f) f("\x9d\xec", 0x9decu)  /* U+6667 CJK UNIFIED IDEOGRAPH-6667 */
#define SJISLIT_TABLE_晨(f) f("\x9d\xed", 0x9dedu)  /* U+6668 CJK UNIFIED IDEOGRAPH-6668 */
#define SJISLIT_TABLE_晩(f) f("\x94\xd3", 0x94d3u)  /* U+6669 CJK UNIFIED IDEOGRAPH-6669 */
#define SJISLIT_TABLE_普(f) f("\x95\x81", 0x9581u)  /* U+666E CJK UNIFIED IDEOGRAPH-666E */
#define SJISLIT_TABLE_景(f) f("\x8c\x69", 0x8c69u)  /* U+666F CJK UNIFIED IDEOGRAPH-666F */
#define SJISLIT_TABLE_晰(f) f("\x9d\xf0", 0x9df0u)  /* U+6670 CJK UNIFIED IDEOGRAPH-6670 */
#define SJISLIT_TABLE_晳(f) f("\xed\xbd", 0xedbdu)  /* U+6673 CJK UNIFIED IDEOGRAPH-6673 */
#define SJISLIT_TABLE_晴(f) f("\x90\xb0", 0x90b0u)  /* U+6674 CJK UNIFIED IDEOGRAPH-6674 */
#define SJISLIT_TABLE_晶(f) f("\x8f\xbb", 0x8fbbu)  /* U+6676 CJK UNIFIED IDEOGRAPH-6676 */
#define SJISLIT_TABLE_智(f) f("\x92\x71", 0x9271u)  /* U+667A CJK UNIFIED IDEOGRAPH-667A */
#define SJISLIT_TABLE_暁(f) f("\x8b\xc5", 0x8bc5u)  /* U+6681 CJK UNIFIED IDEOGRAPH-6681 */
#define SJISLIT_TABLE_暃(f) f("\x9d\xf1", 0x9df1u)  /* U+6683 CJK UNIFIED IDEOGRAPH-6683 */
#define SJISLIT_TABLE_暄(f) f("\x9d\xf5", 0x9df5u)  /* U+6684 CJK UNIFIED IDEOGRAPH-6684 */
#define SJISLIT_TABLE_暇(f) f("\x89\xc9", 0x89c9u)  /* U+6687 CJK UNIFIED IDEOGRAPH-6687 */
#define SJISLIT_TABLE_暈(f) f("\x9d\xf2", 0x9df2u)  /* U+6688 CJK UNIFIED IDEOGRAPH-6688 */
#define SJISLIT_TABLE_暉(f) f("\x9d\xf4", 0x9df4u)  /* U+6689 CJK UNIFIED IDEOGRAPH-6689 */
#define SJISLIT_TABLE_暎(f) f("\x9d\xf3", 0x9df3u)  /* U+668E CJK UNIFIED IDEOGRAPH-668E */
#define SJISLIT_TABLE_暑(f) f("\x8f\x8b", 0x8f8bu)  /* U+6691 CJK UNIFIED IDEOGRAPH-6691 */
#define SJISLIT_TABLE_暖(f) f("\x92\x67", 0x9267u)  /* U+6696 CJK UNIFIED IDEOGRAPH-6696 */
#define SJISLIT_TABLE_暗(f) f("\x88\xc3", 0x88c3u)  /* U+6697 CJK UNIFIED IDEOGRAPH-6697 */
#define SJISLIT_TABLE_暘(f) f("\x9d\xf6", 0x9df6u)  /* U+6698 CJK UNIFIED IDEOGRAPH-6698 */
#define SJISLIT_TABLE_暙(f) f("\xed\xbe", 0xedbeu)  /* U+6699 CJK UNIFIED IDEOGRAPH-6699 */
#define SJISLIT_TABLE_暝(f) f("\x9d\xf7", 0x9df7u)  /* U+669D CJK UNIFIED IDEOGRAPH-669D */
#define SJISLIT_TABLE_暠(f) f("\xed\xbf", 0xedbfu)  /* U+66A0 CJK UNIFIED IDEOGRAPH-66A0 */
#define SJISLIT_TABLE_暢(f) f("\x92\xa8", 0x92a8u)  /* U+66A2 CJK UNIFIED IDEOGRAPH-66A2 */
#define SJISLIT_TABLE_暦(f) f("\x97\xef", 0x97efu)  /* U+66A6 CJK UNIFIED IDEOGRAPH-66A6 */
#define SJISLIT_TABLE_暫(f) f("\x8e\x62", 0x8e62u)  /* U+66AB CJK UNIFIED IDEOGRAPH-66AB */
#define SJISLIT_TABLE_暮(f) f("\x95\xe9", 0x95e9u)  /* U+66AE CJK UNIFIED IDEOGRAPH-66AE */
#define SJISLIT_TABLE_暲(f) f("\xed\xc0", 0xedc0u)  /* U+66B2 CJK UNIFIED IDEOGRAPH-66B2 */
#define SJISLIT_TABLE_暴(f) f("\x96\x5c", 0x965cu)  /* U+66B4 CJK UNIFIED IDEOGRAPH-66B4 */
#define SJISLIT_TABLE_暸(f) f("\x9e\x41", 0x9e41u)  /* U+66B8 CJK UNIFIED IDEOGRAPH-66B8 */
#define SJISLIT_TABLE_暹(f) f("\x9d\xf9", 0x9df9u)  /* U+66B9 CJK UNIFIED IDEOGRAPH-66B9 */
#define SJISLIT_TABLE_暼(f) f("\x9d\xfc", 0x9dfcu)  /* U+66BC CJK UNIFIED IDEOGRAPH-66BC */
#define SJISLIT_TABLE_暾(f) f("\x9d\xfb", 0x9dfbu)  /* U+66BE CJK UNIFIED IDEOGRAPH-66BE */
#define SJISLIT_TABLE_暿(f) f("\xed\xc1", 0xedc1u)  /* U+66BF CJK UNIFIED IDEOGRAPH-66BF */
#define SJISLIT_TABLE_曁(f) f("\x9d\xf8", 0x9df8u)  /* U+66C1 CJK UNIFIED IDEOGRAPH-66C1 */
#define SJISLIT_TABLE_曄(f) f("\x9e\x40", 0x9e40u)  /* U+66C4 CJK UNIFIED IDEOGRAPH-66C4 */
#define SJISLIT_TABLE_曇(f) f("\x93\xdc", 0x93dcu)  /* U+66C7 CJK UNIFIED IDEOGRAPH-66C7 */
#define SJISLIT_TABLE_曉(f) f("\x9d\xfa", 0x9dfau)  /* U+66C9 CJK UNIFIED IDEOGRAPH-66C9 */
#define SJISLIT_TABLE_曖(f) f("\x9e\x42", 0x9e42u)  /* U+66D6 CJK UNIFIED IDEOGRAPH-66D6 */
#define SJISLIT_TABLE_曙(f) f("\x8f\x8c", 0x8f8cu)  /* U+66D9 CJK UNIFIED IDEOGRAPH-66D9 */
#define SJISLIT_TABLE_曚(f) f("\x9e\x43", 0x9e43u)  /* U+66DA CJK UNIFIED IDEOGRAPH-66DA */
#define SJISLIT_TABLE_曜(f) f("\x97\x6a", 0x976au)  /* U+66DC CJK UNIFIED IDEOGRAPH-66DC */
#define SJISLIT_TABLE_曝(f) f("\x94\x98", 0x9498u)  /* U+66DD CJK UNIFIED IDEOGRAPH-66DD */
#define SJISLIT_TABLE_曠(f) f("\x9e\x44", 0x9e44u)  /* U+66E0 CJK UNIFIED IDEOGRAPH-66E0 */
#define SJISLIT_TABLE_曦(f) f("\x9e\x46", 0x9e46u)  /* U+66E6 CJK UNIFIED IDEOGRAPH-66E6 */
#define SJISLIT_TABLE_曩(f) f("\x9e\x47", 0x9e47u)  /* U+66E9 CJK UNIFIED IDEOGRAPH-66E9 */
#define SJISLIT_TABLE_曰(f) f("\x9e\x48", 0x9e48u)  /* U+66F0 CJK UNIFIED IDEOGRAPH-66F0 */
#define SJISLIT_TABLE_曲(f) f("\x8b\xc8", 0x8bc8u)  /* U+66F2 CJK UNIFIED IDEOGRAPH-66F2 */
#define SJISLIT_TABLE_曳(f) f("\x89\x67", 0x8967u)  /* U+66F3 CJK UNIFIED IDEOGRAPH-66F3 */
#define SJISLIT_TABLE_更(f) f("\x8d\x58", 0x8d58u)  /* U+66F4 CJK UNIFIED IDEOGRAPH-66F4 */
#define SJISLIT_TABLE_曵(f) f("\x9e\x49", 0x9e49u)  /* U+66F5 CJK UNIFIED IDEOGRAPH-66F5 */
#define SJISLIT_TABLE_曷(f) f("\x9e\x4a", 0x9e4au)  /* U+66F7 CJK UNIFIED IDEOGRAPH-66F7 */
#define SJISLIT_TABLE_書(f) f("\x8f\x91", 0x8f91u)  /* U+66F8 CJK UNIFIED IDEOGRAPH-66F8 */
#define SJISLIT_TABLE_曹(f) f("\x91\x82", 0x9182u)  /* U+66F9 CJK UNIFIED IDEOGRAPH-66F9 */
#define SJISLIT_TABLE_曺(f) f("\xed\xc2", 0xedc2u)  /* U+66FA CJK UNIFIED IDEOGRAPH-66FA */
#define SJISLIT_TABLE_曻(f) f("\xed\x4a", 0xed4au)  /* U+66FB CJK UNIFIED IDEOGRAPH-66FB */
#define SJISLIT_TABLE_曼(f) f("\x99\xd6", 0x99d6u)  /* U+66FC CJK UNIFIED IDEOGRAPH-66FC */
#define SJISLIT_TABLE_曽(f) f("\x91\x5d", 0x915du)  /* U+66FD CJK UNIFIED IDEOGRAPH-66FD */
#define SJISLIT_TABLE_曾(f) f("\x91\x5c", 0x915cu)  /* U+66FE CJK UNIFIED IDEOGRAPH-66FE */
#define SJISLIT_TABLE_替(f) f("\x91\xd6", 0x91d6u)  /* U+66FF CJK UNIFIED IDEOGRAPH-66FF */
#define SJISLIT_TABLE_最(f) f("\x8d\xc5", 0x8dc5u)  /* U+6700 CJK UNIFIED IDEOGRAPH-6700 */
#define SJISLIT_TABLE_會(f) f("\x98\xf0", 0x98f0u)  /* U+6703 CJK UNIFIED IDEOGRAPH-6703 */
#define SJISLIT_TABLE_月(f) f("\x8c\x8e", 0x8c8eu)  /* U+6708 CJK UNIFIED IDEOGRAPH-6708 */
#define SJISLIT_TABLE_有(f) f("\x97\x4c", 0x974cu)  /* U+6709 CJK UNIFIED IDEOGRAPH-6709 */
#define SJISLIT_TABLE_朋(f) f("\x95\xfc", 0x95fcu)  /* U+670B CJK UNIFIED IDEOGRAPH-670B */
#define SJISLIT_TABLE_服(f) f("\x95\x9e", 0x959eu)  /* U+670D CJK UNIFIED IDEOGRAPH-670D */
#define SJISLIT_TABLE_朎(f) f("\xed\xc3", 0xedc3u)  /* U+670E CJK UNIFIED IDEOGRAPH-670E */
#define SJISLIT_TABLE_朏(f) f("\x9e\x4b", 0x9e4bu)  /* U+670F CJK UNIFIED IDEOGRAPH-670F */
#define SJISLIT_TABLE_朔(f) f("\x8d\xf1", 0x8df1u)  /* U+6714 CJK UNIFIED IDEOGRAPH-6714 */
#define SJISLIT_TABLE_朕(f) f("\x92\xbd", 0x92bdu)  /* U+6715 CJK UNIFIED IDEOGRAPH-6715 */
#define SJISLIT_TABLE_朖(f) f("\x9e\x4c", 0x9e4cu)  /* U+6716 CJK UNIFIED IDEOGRAPH-6716 */
#define SJISLIT_TABLE_朗(f) f("\x98\x4e", 0x984eu)  /* U+6717 CJK UNIFIED IDEOGRAPH-6717 */
#define SJISLIT_TABLE_望(f) f("\x96\x5d", 0x965du)  /* U+671B CJK UNIFIED IDEOGRAPH-671B */
#define SJISLIT_TABLE_朝(f) f("\x92\xa9", 0x92a9u)  /* U+671D CJK UNIFIED IDEOGRAPH-671D */
#define SJISLIT_TABLE_朞(f) f("\x9e\x4d", 0x9e4du)  /* U+671E CJK UNIFIED IDEOGRAPH-671E */
#define SJISLIT_TABLE_期(f) f("\x8a\xfa", 0x8afau)  /* U+671F CJK UNIFIED IDEOGRAPH-671F */
#define SJISLIT_TABLE_朦(f) f("\x9e\x4e", 0x9e4eu)  /* U+6726 CJK UNIFIED IDEOGRAPH-6726 */
#define SJISLIT_TABLE_朧(f) f("\x9e\x4f", 0x9e4fu)  /* U+6727 CJK UNIFIED IDEOGRAPH-6727 */
#define SJISLIT_TABLE_木(f) f("\x96\xd8", 0x96d8u)  /* U+6728 CJK UNIFIED IDEOGRAPH-6728 */
#define SJISLIT_TABLE_未(f) f("\x96\xa2", 0x96a2u)  /* U+672A CJK UNIFIED IDEOGRAPH-672A */
#define SJISLIT_TABLE_末(f) f("\x96\x96", 0x9696u)  /* U+672B CJK UNIFIED IDEOGRAPH-672B */
#define SJISLIT_TABLE_本(f) f("\x96\x7b", 0x967bu)  /* U+672C CJK UNIFIED IDEOGRAPH-672C */
#define SJISLIT_TABLE_札(f) f("\x8e\x44", 0x8e44u)  /* U+672D CJK UNIFIED IDEOGRAPH-672D */
#define SJISLIT_TABLE_朮(f) f("\x9e\x51", 0x9e51u)  /* U+672E CJK UNIFIED IDEOGRAPH-672E */
#define SJISLIT_TABLE_朱(f) f("\x8e\xe9", 0x8ee9u)  /* U+6731 CJK UNIFIED IDEOGRAPH-6731 */
#define SJISLIT_TABLE_朴(f) f("\x96\x70", 0x9670u)  /* U+6734 CJK UNIFIED IDEOGRAPH-6734 */
#define SJISLIT_TABLE_朶(f) f("\x9e\x53", 0x9e53u)  /* U+6736 CJK UNIFIED IDEOGRAPH-6736 */
#define SJISLIT_TABLE_朷(f) f("\x9e\x56", 0x9e56u)  /* U+6737 CJK UNIFIED IDEOGRAPH-6737 */
#define SJISLIT_TABLE_朸(f) f("\x9e\x55", 0x9e55u)  /* U+6738 CJK UNIFIED IDEOGRAPH-6738 */
#define SJISLIT_TABLE_机(f) f("\x8a\xf7", 0x8af7u)  /* U+673A CJK UNIFIED IDEOGRAPH-673A */
#define SJISLIT_TABLE_朽(f) f("\x8b\x80", 0x8b80u)  /* U+673D CJK UNIFIED IDEOGRAPH-673D */
#define SJISLIT_TABLE_朿(f) f("\x9e\x52", 0x9e52u)  /* U+673F CJK UNIFIED IDEOGRAPH-673F */
#define SJISLIT_TABLE_杁(f) f("\x9e\x54", 0x9e54u)  /* U+6741 CJK UNIFIED IDEOGRAPH-6741 */
#define SJISLIT_TABLE_杆(f) f("\x9e\x57", 0x9e57u)  /* U+6746 CJK UNIFIED IDEOGRAPH-6746 */
#define SJISLIT_TABLE_杉(f) f("\x90\x99", 0x9099u)  /* U+6749 CJK UNIFIED IDEOGRAPH-6749 */
#define SJISLIT_TABLE_李(f) f("\x97\x9b", 0x979bu)  /* U+674E CJK UNIFIED IDEOGRAPH-674E */
#define SJISLIT_TABLE_杏(f) f("\x88\xc7", 0x88c7u)  /* U+674F CJK UNIFIED IDEOGRAPH-674F */
#define SJISLIT_TABLE_材(f) f("\x8d\xde", 0x8ddeu)  /* U+6750 CJK UNIFIED IDEOGRAPH-6750 */
#define SJISLIT_TABLE_村(f) f("\x91\xba", 0x91bau)  /* U+6751 CJK UNIFIED IDEOGRAPH-6751 */
#define SJISLIT_TABLE_杓(f) f("\x8e\xdb", 0x8edbu)  /* U+6753 CJK UNIFIED IDEOGRAPH-6753 */
#define SJISLIT_TABLE_杖(f) f("\x8f\xf1", 0x8ff1u)  /* U+6756 CJK UNIFIED IDEOGRAPH-6756 */
#define SJISLIT_TABLE_杙(f) f("\x9e\x5a", 0x9e5au)  /* U+6759 CJK UNIFIED IDEOGRAPH-6759 */
#define SJISLIT_TABLE_杜(f) f("\x93\x6d", 0x936du)  /* U+675C CJK UNIFIED IDEOGRAPH-675C */
#define SJISLIT_TABLE_杞(f) f("\x9e\x58", 0x9e58u)  /* U+675E CJK UNIFIED IDEOGRAPH-675E */
#define SJISLIT_TABLE_束(f) f("\x91\xa9", 0x91a9u)  /* U+675F CJK UNIFIED IDEOGRAPH-675F */
#define SJISLIT_TABLE_杠(f) f("\x9e\x59", 0x9e59u)  /* U+6760 CJK UNIFIED IDEOGRAPH-6760 */
#define SJISLIT_TABLE_条(f) f("\x8f\xf0", 0x8ff0u)  /* U+6761 CJK UNIFIED IDEOGRAPH-6761 */
#define SJISLIT_TABLE_杢(f) f("\x96\xdb", 0x96dbu)  /* U+6762 CJK UNIFIED IDEOGRAPH-6762 */
#define SJISLIT_TABLE_杣(f) f("\x9e\x5b", 0x9e5bu)  /* U+6763 CJK UNIFIED IDEOGRAPH-6763 */
#define SJISLIT_TABLE_杤(f) f("\x9e\x5c", 0x9e5cu)  /* U+6764 CJK UNIFIED IDEOGRAPH-6764 */
#define SJISLIT_TABLE_来(f) f("\x97\x88", 0x9788u)  /* U+6765 CJK UNIFIED IDEOGRAPH-6765 */
#define SJISLIT_TABLE_杦(f) f("\xed\xc5", 0xedc5u)  /* U+6766 CJK UNIFIED IDEOGRAPH-6766 */
#define SJISLIT_TABLE_杪(f) f("\x9e\x61", 0x9e61u)  /* U+676A CJK UNIFIED IDEOGRAPH-676A */
#define SJISLIT_TABLE_杭(f) f("\x8d\x59", 0x8d59u)  /* U+676D CJK UNIFIED IDEOGRAPH-676D */
#define SJISLIT_TABLE_杯(f) f("\x94\x74", 0x9474u)  /* U+676F CJK UNIFIED IDEOGRAPH-676F */
#define SJISLIT_TABLE_杰(f) f("\x9e\x5e", 0x9e5eu)  /* U+6770 CJK UNIFIED IDEOGRAPH-6770 */
#define SJISLIT_TABLE_東(f) f("\x93\x8c", 0x938cu)  /* U+6771 CJK UNIFIED IDEOGRAPH-6771 */
#define SJISLIT_TABLE_杲(f) f("\x9d\xdc", 0x9ddcu)  /* U+6772 CJK UNIFIED IDEOGRAPH-6772 */
#define SJISLIT_TABLE_杳(f) f("\x9d\xe0", 0x9de0u)  /* U+6773 CJK UNIFIED IDEOGRAPH-6773 */
#define SJISLIT_TABLE_杵(f) f("\x8b\x6e", 0x8b6eu)  /* U+6775 CJK UNIFIED IDEOGRAPH-6775 */
#define SJISLIT_TABLE_杷(f) f("\x94\x66", 0x9466u)  /* U+6777 CJK UNIFIED IDEOGRAPH-6777 */
#define SJISLIT_TABLE_杼(f) f("\x9e\x60", 0x9e60u)  /* U+677C CJK UNIFIED IDEOGRAPH-677C */
#define SJISLIT_TABLE_松(f) f("\x8f\xbc", 0x8fbcu)  /* U+677E CJK UNIFIED IDEOGRAPH-677E */
#define SJISLIT_TABLE_板(f) f("\x94\xc2", 0x94c2u)  /* U+677F CJK UNIFIED IDEOGRAPH-677F */
#define SJISLIT_TABLE_枅(f) f("\x9e\x66", 0x9e66u)  /* U+6785 CJK UNIFIED IDEOGRAPH-6785 */
#define SJISLIT_TABLE_枇(f) f("\x94\xf8", 0x94f8u)  /* U+6787 CJK UNIFIED IDEOGRAPH-6787 */
#define SJISLIT_TABLE_枉(f) f("\x9e\x5d", 0x9e5du)  /* U+6789 CJK UNIFIED IDEOGRAPH-6789 */
#define SJISLIT_TABLE_枋(f) f("\x9e\x63", 0x9e63u)  /* U+678B CJK UNIFIED IDEOGRAPH-678B */
#define SJISLIT_TABLE_枌(f) f("\x9e\x62", 0x9e62u)  /* U+678C CJK UNIFIED IDEOGRAPH-678C */
#define SJISLIT_TABLE_析(f) f("\x90\xcd", 0x90cdu)  /* U+6790 CJK UNIFIED IDEOGRAPH-6790 */
#define SJISLIT_TABLE_枕(f) f("\x96\x8d", 0x968du)  /* U+6795 CJK UNIFIED IDEOGRAPH-6795 */
#define SJISLIT_TABLE_林(f) f("\x97\xd1", 0x97d1u)  /* U+6797 CJK UNIFIED IDEOGRAPH-6797 */
#define SJISLIT_TABLE_枚(f) f("\x96\x87", 0x9687u)  /* U+679A CJK UNIFIED IDEOGRAPH-679A */
#define SJISLIT_TABLE_果(f) f("\x89\xca", 0x89cau)  /* U+679C CJK UNIFIED IDEOGRAPH-679C */
#define SJISLIT_TABLE_枝(f) f("\x8e\x7d", 0x8e7du)  /* U+679D CJK UNIFIED IDEOGRAPH-679D */
#define SJISLIT_TABLE_枠(f) f("\x98\x67", 0x9867u)  /* U+67A0 CJK UNIFIED IDEOGRAPH-67A0 */
#define SJISLIT_TABLE_枡(f) f("\x9e\x65", 0x9e65u)  /* U+67A1 CJK UNIFIED IDEOGRAPH-67A1 */
#define SJISLIT_TABLE_枢(f) f("\x90\x95", 0x9095u)  /* U+67A2 CJK UNIFIED IDEOGRAPH-67A2 */
#define SJISLIT_TABLE_枦(f) f("\x9e\x64", 0x9e64u)  /* U+67A6 CJK UNIFIED IDEOGRAPH-67A6 */
#define SJISLIT_TABLE_枩(f) f("\x9e\x5f", 0x9e5fu)  /* U+67A9 CJK UNIFIED IDEOGRAPH-67A9 */
#define SJISLIT_TABLE_枯(f) f("\x8c\xcd", 0x8ccdu)  /* U+67AF CJK UNIFIED IDEOGRAPH-67AF */
#define SJISLIT_TABLE_枳(f) f("\x9e\x6b", 0x9e6bu)  /* U+67B3 CJK UNIFIED IDEOGRAPH-67B3 */
#define SJISLIT_TABLE_枴(f) f("\x9e\x69", 0x9e69u)  /* U+67B4 CJK UNIFIED IDEOGRAPH-67B4 */
#define SJISLIT_TABLE_架(f) f("\x89\xcb", 0x89cbu)  /* U+67B6 CJK UNIFIED IDEOGRAPH-67B6 */
#define SJISLIT_TABLE_枷(f) f("\x9e\x67", 0x9e67u)  /* U+67B7 CJK UNIFIED IDEOGRAPH-67B7 */
#define SJISLIT_TABLE_枸(f) f("\x9e\x6d", 0x9e6du)  /* U+67B8 CJK UNIFIED IDEOGRAPH-67B8 */
#define SJISLIT_TABLE_枹(f) f("\x9e\x73", 0x9e73u)  /* U+67B9 CJK UNIFIED IDEOGRAPH-67B9 */
#define SJISLIT_TABLE_枻(f) f("\xed\xc6", 0xedc6u)  /* U+67BB CJK UNIFIED IDEOGRAPH-67BB */
#define SJISLIT_TABLE_柀(f) f("\xed\xc8", 0xedc8u)  /* U+67C0 CJK UNIFIED IDEOGRAPH-67C0 */
#define SJISLIT_TABLE_柁(f) f("\x91\xc6", 0x91c6u)  /* U+67C1 CJK UNIFIED IDEOGRAPH-67C1 */
#define SJISLIT_TABLE_柄(f) f("\x95\xbf", 0x95bfu)  /* U+67C4 CJK UNIFIED IDEOGRAPH-67C4 */
#define SJISLIT_TABLE_柆(f) f("\x9e\x75", 0x9e75u)  /* U+67C6 CJK UNIFIED IDEOGRAPH-67C6 */
#define SJISLIT_TABLE_柊(f) f("\x95\x41", 0x9541u)  /* U+67CA CJK UNIFIED IDEOGRAPH-67CA */
#define SJISLIT_TABLE_柎(f) f("\x9e\x74", 0x9e74u)  /* U+67CE CJK UNIFIED IDEOGRAPH-67CE */
#define SJISLIT_TABLE_柏(f) f("\x94\x90", 0x9490u)  /* U+67CF CJK UNIFIED IDEOGRAPH-67CF */
#define SJISLIT_TABLE_某(f) f("\x96\x5e", 0x965eu)  /* U+67D0 CJK UNIFIED IDEOGRAPH-67D0 */
#define SJISLIT_TABLE_柑(f) f("\x8a\xb9", 0x8ab9u)  /* U+67D1 CJK UNIFIED IDEOGRAPH-67D1 */
#define SJISLIT_TABLE_染(f) f("\x90\xf5", 0x90f5u)  /* U+67D3 CJK UNIFIED IDEOGRAPH-67D3 */
#define SJISLIT_TABLE_柔(f) f("\x8f\x5f", 0x8f5fu)  /* U+67D4 CJK UNIFIED IDEOGRAPH-67D4 */
#define SJISLIT_TABLE_柘(f) f("\x92\xd1", 0x92d1u)  /* U+67D8 CJK UNIFIED IDEOGRAPH-67D8 */
#define SJISLIT_TABLE_柚(f) f("\x97\x4d", 0x974du)  /* U+67DA CJK UNIFIED IDEOGRAPH-67DA */
#define SJISLIT_TABLE_柝(f) f("\x9e\x70", 0x9e70u)  /* U+67DD CJK UNIFIED IDEOGRAPH-67DD */
#define SJISLIT_TABLE_柞(f) f("\x9e\x6f", 0x9e6fu)  /* U+67DE CJK UNIFIED IDEOGRAPH-67DE */
#define SJISLIT_TABLE_柢(f) f("\x9e\x71", 0x9e71u)  /* U+67E2 CJK UNIFIED IDEOGRAPH-67E2 */
#define SJISLIT_TABLE_柤(f) f("\x9e\x6e", 0x9e6eu)  /* U+67E4 CJK UNIFIED IDEOGRAPH-67E4 */
#define SJISLIT_TABLE_柧(f) f("\x9e\x76", 0x9e76u)  /* U+67E7 CJK UNIFIED IDEOGRAPH-67E7 */
#define SJISLIT_TABLE_柩(f) f("\x9e\x6c", 0x9e6cu)  /* U+67E9 CJK UNIFIED IDEOGRAPH-67E9 */
#define SJISLIT_TABLE_柬(f) f("\x9e\x6a", 0x9e6au)  /* U+67EC CJK UNIFIED IDEOGRAPH-67EC */
#define SJISLIT_TABLE_柮(f) f("\x9e\x72", 0x9e72u)  /* U+67EE CJK UNIFIED IDEOGRAPH-67EE */
#define SJISLIT_TABLE_柯(f) f("\x9e\x68", 0x9e68u)  /* U+67EF CJK UNIFIED IDEOGRAPH-67EF */
#define SJISLIT_TABLE_柱(f) f("\x92\x8c", 0x928cu)  /* U+67F1 CJK UNIFIED IDEOGRAPH-67F1 */
#define SJISLIT_TABLE_柳(f) f("\x96\xf6", 0x96f6u)  /* U+67F3 CJK UNIFIED IDEOGRAPH-67F3 */
#define SJISLIT_TABLE_柴(f) f("\x8e\xc4", 0x8ec4u)  /* U+67F4 CJK UNIFIED IDEOGRAPH-67F4 */
#define SJISLIT_TABLE_柵(f) f("\x8d\xf2", 0x8df2u)  /* U+67F5 CJK UNIFIED IDEOGRAPH-67F5 */
#define SJISLIT_TABLE_査(f) f("\x8d\xb8", 0x8db8u)  /* U+67FB CJK UNIFIED IDEOGRAPH-67FB */
#define SJISLIT_TABLE_柾(f) f("\x96\x8f", 0x968fu)  /* U+67FE CJK UNIFIED IDEOGRAPH-67FE */
#define SJISLIT_TABLE_柿(f) f("\x8a\x60", 0x8a60u)  /* U+67FF CJK UNIFIED IDEOGRAPH-67FF */
#define SJISLIT_TABLE_栁(f) f("\xed\xc9", 0xedc9u)  /* U+6801 CJK UNIFIED IDEOGRAPH-6801 */
#define SJISLIT_TABLE_栂(f) f("\x92\xcc", 0x92ccu)  /* U+6802 CJK UNIFIED IDEOGRAPH-6802 */
#define SJISLIT_TABLE_栃(f) f("\x93\xc8", 0x93c8u)  /* U+6803 CJK UNIFIED IDEOGRAPH-6803 */
#define SJISLIT_TABLE_栄(f) f("\x89\x68", 0x8968u)  /* U+6804 CJK UNIFIED IDEOGRAPH-6804 */
#define SJISLIT_TABLE_栓(f) f("\x90\xf0", 0x90f0u)  /* U+6813 CJK UNIFIED IDEOGRAPH-6813 */
#define SJISLIT_TABLE_栖(f) f("\x90\xb2", 0x90b2u)  /* U+6816 CJK UNIFIED IDEOGRAPH-6816 */
#define SJISLIT_TABLE_栗(f) f("\x8c\x49", 0x8c49u)  /* U+6817 CJK UNIFIED IDEOGRAPH-6817 */
#define SJISLIT_TABLE_栞(f) f("\x9e\x78", 0x9e78u)  /* U+681E CJK UNIFIED IDEOGRAPH-681E */
#define SJISLIT_TABLE_校(f) f("\x8d\x5a", 0x8d5au)  /* U+6821 CJK UNIFIED IDEOGRAPH-6821 */
#define SJISLIT_TABLE_栢(f) f("\x8a\x9c", 0x8a9cu)  /* U+6822 CJK UNIFIED IDEOGRAPH-6822 */
#define SJISLIT_TABLE_栩(f) f("\x9e\x7a", 0x9e7au)  /* U+6829 CJK UNIFIED IDEOGRAPH-6829 */
#define SJISLIT_TABLE_株(f) f("\x8a\x94", 0x8a94u)  /* U+682A CJK UNIFIED IDEOGRAPH-682A */
#define SJISLIT_TABLE_栫(f) f("\x9e\x81", 0x9e81u)  /* U+682B CJK UNIFIED IDEOGRAPH-682B */
#define SJISLIT_TABLE_栲(f) f("\x9e\x7d", 0x9e7du)  /* U+6832 CJK UNIFIED IDEOGRAPH-6832 */
#define SJISLIT_TABLE_栴(f) f("\x90\xf1", 0x90f1u)  /* U+6834 CJK UNIFIED IDEOGRAPH-6834 */
#define SJISLIT_TABLE_核(f) f("\x8a\x6a", 0x8a6au)  /* U+6838 CJK UNIFIED IDEOGRAPH-6838 */
#define SJISLIT_TABLE_根(f) f("\x8d\xaa", 0x8daau)  /* U+6839 CJK UNIFIED IDEOGRAPH-6839 */
#define SJISLIT_TABLE_格(f) f("\x8a\x69", 0x8a69u)  /* U+683C CJK UNIFIED IDEOGRAPH-683C */
#define SJISLIT_TABLE_栽(f) f("\x8d\xcd", 0x8dcdu)  /* U+683D CJK UNIFIED IDEOGRAPH-683D */
#define SJISLIT_TABLE_桀(f) f("\x9e\x7b", 0x9e7bu)  /* U+6840 CJK UNIFIED IDEOGRAPH-6840 */
#define SJISLIT_TABLE_桁(f) f("\x8c\x85", 0x8c85u)  /* U+6841 CJK UNIFIED IDEOGRAPH-6841 */
#define SJISLIT_TABLE_桂(f) f("\x8c\x6a", 0x8c6au)  /* U+6842 CJK UNIFIED IDEOGRAPH-6842 */
#define SJISLIT_TABLE_桃(f) f("\x93\x8d", 0x938du)  /* U+6843 CJK UNIFIED IDEOGRAPH-6843 */
#define SJISLIT_TABLE_桄(f) f("\xed\xca", 0xedcau)  /* U+6844 CJK UNIFIED IDEOGRAPH-6844 */
#define SJISLIT_TABLE_框(f) f("\x9e\x79", 0x9e79u)  /* U+6846 CJK UNIFIED IDEOGRAPH-6846 */
#define SJISLIT_TABLE_案(f) f("\x88\xc4", 0x88c4u)  /* U+6848 CJK UNIFIED IDEOGRAPH-6848 */
#define SJISLIT_TABLE_桍(f) f("\x9e\x7c", 0x9e7cu)  /* U+684D CJK UNIFIED IDEOGRAPH-684D */
#define SJISLIT_TABLE_桎(f) f("\x9e\x7e", 0x9e7eu)  /* U+684E CJK UNIFIED IDEOGRAPH-684E */
#define SJISLIT_TABLE_桐(f) f("\x8b\xcb", 0x8bcbu)  /* U+6850 CJK UNIFIED IDEOGRAPH-6850 */
#define SJISLIT_TABLE_桑(f) f("\x8c\x4b", 0x8c4bu)  /* U+6851 CJK UNIFIED IDEOGRAPH-6851 */
#define SJISLIT_TABLE_桒(f) f("\xed\xc7", 0xedc7u)  /* U+6852 CJK UNIFIED IDEOGRAPH-6852 */
#define SJISLIT_TABLE_桓(f) f("\x8a\xba", 0x8abau)  /* U+6853 CJK UNIFIED IDEOGRAPH-6853 */
#define SJISLIT_TABLE_桔(f) f("\x8b\x6a", 0x8b6au)  /* U+6854 CJK UNIFIED IDEOGRAPH-6854 */
#define SJISLIT_TABLE_桙(f) f("\x9e\x82", 0x9e82u)  /* U+6859 CJK UNIFIED IDEOGRAPH-6859 */
#define SJISLIT_TABLE_桜(f) f("\x8d\xf7", 0x8df7u)  /* U+685C CJK UNIFIED IDEOGRAPH-685C */
#define SJISLIT_TABLE_桝(f) f("\x96\x91", 0x9691u)  /* U+685D CJK UNIFIED IDEOGRAPH-685D */
#define SJISLIT_TABLE_桟(f) f("\x8e\x56", 0x8e56u)  /* U+685F CJK UNIFIED IDEOGRAPH-685F */
#define SJISLIT_TABLE_档(f) f("\x9e\x83", 0x9e83u)  /* U+6863 CJK UNIFIED IDEOGRAPH-6863 */
#define SJISLIT_TABLE_桧(f) f("\x95\x4f", 0x954fu)  /* U+6867 CJK UNIFIED IDEOGRAPH-6867 */
#define SJISLIT_TABLE_桴(f) f("\x9e\x8f", 0x9e8fu)  /* U+6874 CJK UNIFIED IDEOGRAPH-6874 */
#define SJISLIT_TABLE_桶(f) f("\x89\xb1", 0x89b1u)  /* U+6876 CJK UNIFIED IDEOGRAPH-6876 */
#define SJISLIT_TABLE_桷(f) f("\x9e\x84", 0x9e84u)  /* U+6877 CJK UNIFIED IDEOGRAPH-6877 */
#define SJISLIT_TABLE_桾(f) f("\x9e\x95", 0x9e95u)  /* U+687E CJK UNIFIED IDEOGRAPH-687E */
#define SJISLIT_TABLE_桿(f) f("\x9e\x85", 0x9e85u)  /* U+687F CJK UNIFIED IDEOGRAPH-687F */
#define SJISLIT_TABLE_梁(f) f("\x97\xc0", 0x97c0u)  /* U+6881 CJK UNIFIED IDEOGRAPH-6881 */
#define SJISLIT_TABLE_梃(f) f("\x9e\x8c", 0x9e8cu)  /* U+6883 CJK UNIFIED IDEOGRAPH-6883 */
#define SJISLIT_TABLE_梅(f) f("\x94\x7e", 0x947eu)  /* U+6885 CJK UNIFIED IDEOGRAPH-6885 */
#define SJISLIT_TABLE_梍(f) f("\x9e\x94", 0x9e94u)  /* U+688D CJK UNIFIED IDEOGRAPH-688D */
#define SJISLIT_TABLE_梏(f) f("\x9e\x87", 0x9e87u)  /* U+688F CJK UNIFIED IDEOGRAPH-688F */
#define SJISLIT_TABLE_梓(f) f("\x88\xb2", 0x88b2u)  /* U+6893 CJK UNIFIED IDEOGRAPH-6893 */
#define SJISLIT_TABLE_梔(f) f("\x9e\x89", 0x9e89u)  /* U+6894 CJK UNIFIED IDEOGRAPH-6894 */
#define SJISLIT_TABLE_梗(f) f("\x8d\x5b", 0x8d5bu)  /* U+6897 CJK UNIFIED IDEOGRAPH-6897 */
#define SJISLIT_TABLE_梛(f) f("\x9e\x8b", 0x9e8bu)  /* U+689B CJK UNIFIED IDEOGRAPH-689B */
#define SJISLIT_TABLE_條(f) f("\x9e\x8a", 0x9e8au)  /* U+689D CJK UNIFIED IDEOGRAPH-689D */
#define SJISLIT_TABLE_梟(f) f("\x9e\x86", 0x9e86u)  /* U+689F CJK UNIFIED IDEOGRAPH-689F */
#define SJISLIT_TABLE_梠(f) f("\x9e\x91", 0x9e91u)  /* U+68A0 CJK UNIFIED IDEOGRAPH-68A0 */
#define SJISLIT_TABLE_梢(f) f("\x8f\xbd", 0x8fbdu)  /* U+68A2 CJK UNIFIED IDEOGRAPH-68A2 */
#define SJISLIT_TABLE_梦(f) f("\x9a\xeb", 0x9aebu)  /* U+68A6 CJK UNIFIED IDEOGRAPH-68A6 */
#define SJISLIT_TABLE_梧(f) f("\x8c\xe6", 0x8ce6u)  /* U+68A7 CJK UNIFIED IDEOGRAPH-68A7 */
#define SJISLIT_TABLE_梨(f) f("\x97\x9c", 0x979cu)  /* U+68A8 CJK UNIFIED IDEOGRAPH-68A8 */
#define SJISLIT_TABLE_梭(f) f("\x9e\x88", 0x9e88u)  /* U+68AD CJK UNIFIED IDEOGRAPH-68AD */
#define SJISLIT_TABLE_梯(f) f("\x92\xf2", 0x92f2u)  /* U+68AF CJK UNIFIED IDEOGRAPH-68AF */
#define SJISLIT_TABLE_械(f) f("\x8a\x42", 0x8a42u)  /* U+68B0 CJK UNIFIED IDEOGRAPH-68B0 */
#define SJISLIT_TABLE_梱(f) f("\x8d\xab", 0x8dabu)  /* U+68B1 CJK UNIFIED IDEOGRAPH-68B1 */
#define SJISLIT_TABLE_梳(f) f("\x9e\x80", 0x9e80u)  /* U+68B3 CJK UNIFIED IDEOGRAPH-68B3 */
#define SJISLIT_TABLE_梵(f) f("\x9e\x90", 0x9e90u)  /* U+68B5 CJK UNIFIED IDEOGRAPH-68B5 */
#define SJISLIT_TABLE_梶(f) f("\x8a\x81", 0x8a81u)  /* U+68B6 CJK UNIFIED IDEOGRAPH-68B6 */
#define SJISLIT_TABLE_梹(f) f("\x9e\x8e", 0x9e8eu)  /* U+68B9 CJK UNIFIED IDEOGRAPH-68B9 */
#define SJISLIT_TABLE_梺(f) f("\x9e\x92", 0x9e92u)  /* U+68BA CJK UNIFIED IDEOGRAPH-68BA */
#define SJISLIT_TABLE_梼(f) f("\x93\x8e", 0x938eu)  /* U+68BC CJK UNIFIED IDEOGRAPH-68BC */
#define SJISLIT_TABLE_棄(f) f("\x8a\xfc", 0x8afcu)  /* U+68C4 CJK UNIFIED IDEOGRAPH-68C4 */
#define SJISLIT_TABLE_棆(f) f("\x9e\xb0", 0x9eb0u)  /* U+68C6 CJK UNIFIED IDEOGRAPH-68C6 */
#define SJISLIT_TABLE_棈(f) f("\xed\x48", 0xed48u)  /* U+68C8 CJK UNIFIED IDEOGRAPH-68C8 */
#define SJISLIT_TABLE_棉(f) f("\x96\xc7", 0x96c7u)  /* U+68C9 CJK UNIFIED IDEOGRAPH-68C9 */
#define SJISLIT_TABLE_棊(f) f("\x9e\x97", 0x9e97u)  /* U+68CA CJK UNIFIED IDEOGRAPH-68CA */
#define SJISLIT_TABLE_棋(f) f("\x8a\xfb", 0x8afbu)  /* U+68CB CJK UNIFIED IDEOGRAPH-68CB */
#define SJISLIT_TABLE_棍(f) f("\x9e\x9e", 0x9e9eu)  /* U+68CD CJK UNIFIED IDEOGRAPH-68CD */
#define SJISLIT_TABLE_棏(f) f("\xed\xcb", 0xedcbu)  /* U+68CF CJK UNIFIED IDEOGRAPH-68CF */
#define SJISLIT_TABLE_棒(f) f("\x96\x5f", 0x965fu)  /* U+68D2 CJK UNIFIED IDEOGRAPH-68D2 */
#define SJISLIT_TABLE_棔(f) f("\x9e\x9f", 0x9e9fu)  /* U+68D4 CJK UNIFIED IDEOGRAPH-68D4 */
#define SJISLIT_TABLE_棕(f) f("\x9e\xa1", 0x9ea1u)  /* U+68D5 CJK UNIFIED IDEOGRAPH-68D5 */
#define SJISLIT_TABLE_棗(f) f("\x9e\xa5", 0x9ea5u)  /* U+68D7 CJK UNIFIED IDEOGRAPH-68D7 */
#define SJISLIT_TABLE_棘(f) f("\x9e\x99", 0x9e99u)  /* U+68D8 CJK UNIFIED IDEOGRAPH-68D8 */
#define SJISLIT_TABLE_棚(f) f("\x92\x49", 0x9249u)  /* U+68DA CJK UNIFIED IDEOGRAPH-68DA */
#define SJISLIT_TABLE_棟(f) f("\x93\x8f", 0x938fu)  /* U+68DF CJK UNIFIED IDEOGRAPH-68DF */
#define SJISLIT_TABLE_棠(f) f("\x9e\xa9", 0x9ea9u)  /* U+68E0 CJK UNIFIED IDEOGRAPH-68E0 */
#define SJISLIT_TABLE_棡(f) f("\x9e\x9c", 0x9e9cu)  /* U+68E1 CJK UNIFIED IDEOGRAPH-68E1 */
#define SJISLIT_TABLE_棣(f) f("\x9e\xa6", 0x9ea6u)  /* U+68E3 CJK UNIFIED IDEOGRAPH-68E3 */
#define SJISLIT_TABLE_棧(f) f("\x9e\xa0", 0x9ea0u)  /* U+68E7 CJK UNIFIED IDEOGRAPH-68E7 */
#define SJISLIT_TABLE_森(f) f("\x90\x58", 0x9058u)  /* U+68EE CJK UNIFIED IDEOGRAPH-68EE */
#define SJISLIT_TABLE_棯(f) f("\x9e\xaa", 0x9eaau)  /* U+68EF CJK UNIFIED IDEOGRAPH-68EF */
#define SJISLIT_TABLE_棲(f) f("\x90\xb1", 0x90b1u)  /* U+68F2 CJK UNIFIED IDEOGRAPH-68F2 */
#define SJISLIT_TABLE_棹(f) f("\x9e\xa8", 0x9ea8u)  /* U+68F9 CJK UNIFIED IDEOGRAPH-68F9 */
#define SJISLIT_TABLE_棺(f) f("\x8a\xbb", 0x8abbu)  /* U+68FA CJK UNIFIED IDEOGRAPH-68FA */
#define SJISLIT_TABLE_椀(f) f("\x98\x6f", 0x986fu)  /* U+6900 CJK UNIFIED IDEOGRAPH-6900 */
#define SJISLIT_TABLE_椁(f) f("\x9e\x96", 0x9e96u)  /* U+6901 CJK UNIFIED IDEOGRAPH-6901 */
#define SJISLIT_TABLE_椄(f) f("\x9e\xa4", 0x9ea4u)  /* U+6904 CJK UNIFIED IDEOGRAPH-6904 */
#define SJISLIT_TABLE_椅(f) f("\x88\xd6", 0x88d6u)  /* U+6905 CJK UNIFIED IDEOGRAPH-6905 */
#define SJISLIT_TABLE_椈(f) f("\x9e\x98", 0x9e98u)  /* U+6908 CJK UNIFIED IDEOGRAPH-6908 */
#define SJISLIT_TABLE_椋(f) f("\x96\xb8", 0x96b8u)  /* U+690B CJK UNIFIED IDEOGRAPH-690B */
#define SJISLIT_TABLE_椌(f) f("\x9e\x9d", 0x9e9du)  /* U+690C CJK UNIFIED IDEOGRAPH-690C */
#define SJISLIT_TABLE_植(f) f("\x90\x41", 0x9041u)  /* U+690D CJK UNIFIED IDEOGRAPH-690D */
#define SJISLIT_TABLE_椎(f) f("\x92\xc5", 0x92c5u)  /* U+690E CJK UNIFIED IDEOGRAPH-690E */
#define SJISLIT_TABLE_椏(f) f("\x9e\x93", 0x9e93u)  /* U+690F CJK UNIFIED IDEOGRAPH-690F */
#define SJISLIT_TABLE_椒(f) f("\x9e\xa3", 0x9ea3u)  /* U+6912 CJK UNIFIED IDEOGRAPH-6912 */
#define SJISLIT_TABLE_椙(f) f("\x90\x9a", 0x909au)  /* U+6919 CJK UNIFIED IDEOGRAPH-6919 */
#define SJISLIT_TABLE_椚(f) f("\x9e\xad", 0x9eadu)  /* U+691A CJK UNIFIED IDEOGRAPH-691A */
#define SJISLIT_TABLE_椛(f) f("\x8a\x91", 0x8a91u)  /* U+691B CJK UNIFIED IDEOGRAPH-691B */
#define SJISLIT_TABLE_検(f) f("\x8c\x9f", 0x8c9fu)  /* U+691C CJK UNIFIED IDEOGRAPH-691C */
#define SJISLIT_TABLE_椡(f) f("\x9e\xaf", 0x9eafu)  /* U+6921 CJK UNIFIED IDEOGRAPH-6921 */
#define SJISLIT_TABLE_椢(f) f("\x9e\x9a", 0x9e9au)  /* U+6922 CJK UNIFIED IDEOGRAPH-6922 */
#define SJISLIT_TABLE_椣(f) f("\x9e\xae", 0x9eaeu)  /* U+6923 CJK UNIFIED IDEOGRAPH-6923 */
#define SJISLIT_TABLE_椥(f) f("\x9e\xa7", 0x9ea7u)  /* U+6925 CJK UNIFIED IDEOGRAPH-6925 */
#define SJISLIT_TABLE_椦(f) f("\x9e\x9b", 0x9e9bu)  /* U+6926 CJK UNIFIED IDEOGRAPH-6926 */
#define SJISLIT_TABLE_椨(f) f("\x9e\xab", 0x9eabu)  /* U+6928 CJK UNIFIED IDEOGRAPH-6928 */
#define SJISLIT_TABLE_椪(f) f("\x9e\xac", 0x9eacu)  /* U+692A CJK UNIFIED IDEOGRAPH-692A */
#define SJISLIT_TABLE_椰(f) f("\x9e\xbd", 0x9ebdu)  /* U+6930 CJK UNIFIED IDEOGRAPH-6930 */
#define SJISLIT_TABLE_椴(f) f("\x93\xcc", 0x93ccu)  /* U+6934 CJK UNIFIED IDEOGRAPH-6934 */
#define SJISLIT_TABLE_椶(f) f("\x9e\xa2", 0x9ea2u)  /* U+6936 CJK UNIFIED IDEOGRAPH-6936 */
#define SJISLIT_TABLE_椹(f) f("\x9e\xb9", 0x9eb9u)  /* U+6939 CJK UNIFIED IDEOGRAPH-6939 */
#define SJISLIT_TABLE_椽(f) f("\x9e\xbb", 0x9ebbu)  /* U+693D CJK UNIFIED IDEOGRAPH-693D */
#define SJISLIT_TABLE_椿(f) f("\x92\xd6", 0x92d6u)  /* U+693F CJK UNIFIED IDEOGRAPH-693F */
#define SJISLIT_TABLE_楊(f) f("\x97\x6b", 0x976bu)  /* U+694A CJK UNIFIED IDEOGRAPH-694A */
#define SJISLIT_TABLE_楓(f) f("\x95\x96", 0x9596u)  /* U+6953 CJK UNIFIED IDEOGRAPH-6953 */
#define SJISLIT_TABLE_楔(f) f("\x9e\xb6", 0x9eb6u)  /* U+6954 CJK UNIFIED IDEOGRAPH-6954 */
#define SJISLIT_TABLE_楕(f) f("\x91\xc8", 0x91c8u)  /* U+6955 CJK UNIFIED IDEOGRAPH-6955 */
#define SJISLIT_TABLE_楙(f) f("\x9e\xbc", 0x9ebcu)  /* U+6959 CJK UNIFIED IDEOGRAPH-6959 */
#define SJISLIT_TABLE_楚(f) f("\x91\x5e", 0x915eu)  /* U+695A CJK UNIFIED IDEOGRAPH-695A */
#define SJISLIT_TABLE_楜(f) f("\x9e\xb3", 0x9eb3u)  /* U+695C CJK UNIFIED IDEOGRAPH-695C */
#define SJISLIT_TABLE_楝(f) f("\x9e\xc0", 0x9ec0u)  /* U+695D CJK UNIFIED IDEOGRAPH-695D */
#define SJISLIT_TABLE_楞(f) f("\x9e\xbf", 0x9ebfu)  /* U+695E CJK UNIFIED IDEOGRAPH-695E */
#define SJISLIT_TABLE_楠(f) f("\x93\xed", 0x93edu)  /* U+6960 CJK UNIFIED IDEOGRAPH-6960 */
#define SJISLIT_TABLE_楡(f) f("\x9e\xbe", 0x9ebeu)  /* U+6961 CJK UNIFIED IDEOGRAPH-6961 */
#define SJISLIT_TABLE_楢(f) f("\x93\xe8", 0x93e8u)  /* U+6962 CJK UNIFIED IDEOGRAPH-6962 */
#define SJISLIT_TABLE_楨(f) f("\xed\xcd", 0xedcdu)  /* U+6968 CJK UNIFIED IDEOGRAPH-6968 */
#define SJISLIT_TABLE_楪(f) f("\x9e\xc2", 0x9ec2u)  /* U+696A CJK UNIFIED IDEOGRAPH-696A */
#define SJISLIT_TABLE_楫(f) f("\x9e\xb5", 0x9eb5u)  /* U+696B CJK UNIFIED IDEOGRAPH-696B */
#define SJISLIT_TABLE_業(f) f("\x8b\xc6", 0x8bc6u)  /* U+696D CJK UNIFIED IDEOGRAPH-696D */
#define SJISLIT_TABLE_楮(f) f("\x9e\xb8", 0x9eb8u)  /* U+696E CJK UNIFIED IDEOGRAPH-696E */
#define SJISLIT_TABLE_楯(f) f("\x8f\x7c", 0x8f7cu)  /* U+696F CJK UNIFIED IDEOGRAPH-696F */
#define SJISLIT_TABLE_楳(f) f("\x94\x80", 0x9480u)  /* U+6973 CJK UNIFIED IDEOGRAPH-6973 */
#define SJISLIT_TABLE_楴(f) f("\x9e\xba", 0x9ebau)  /* U+6974 CJK UNIFIED IDEOGRAPH-6974 */
#define SJISLIT_TABLE_極(f) f("\x8b\xc9", 0x8bc9u)  /* U+6975 CJK UNIFIED IDEOGRAPH-6975 */
#define SJISLIT_TABLE_楷(f) f("\x9e\xb2", 0x9eb2u)  /* U+6977 CJK UNIFIED IDEOGRAPH-6977 */
#define SJISLIT_TABLE_楸(f) f("\x9e\xb4", 0x9eb4u)  /* U+6978 CJK UNIFIED IDEOGRAPH-6978 */
#define SJISLIT_TABLE_楹(f) f("\x9e\xb1", 0x9eb1u)  /* U+6979 CJK UNIFIED IDEOGRAPH-6979 */
#define SJISLIT_TABLE_楼(f) f("\x98\x4f", 0x984fu)  /* U+697C CJK UNIFIED IDEOGRAPH-697C */
#define SJISLIT_TABLE_楽(f) f("\x8a\x79", 0x8a79u)  /* U+697D CJK UNIFIED IDEOGRAPH-697D */
#define SJISLIT_TABLE_楾(f) f("\x9e\xb7", 0x9eb7u)  /* U+697E CJK UNIFIED IDEOGRAPH-697E */
#define SJISLIT_TABLE_榁(f) f("\x9e\xc1", 0x9ec1u)  /* U+6981 CJK UNIFIED IDEOGRAPH-6981 */
#define SJISLIT_TABLE_概(f) f("\x8a\x54", 0x8a54u)  /* U+6982 CJK UNIFIED IDEOGRAPH-6982 */
#define SJISLIT_TABLE_榊(f) f("\x8d\xe5", 0x8de5u)  /* U+698A CJK UNIFIED IDEOGRAPH-698A */
#define SJISLIT_TABLE_榎(f) f("\x89\x7c", 0x897cu)  /* U+698E CJK UNIFIED IDEOGRAPH-698E */
#define SJISLIT_TABLE_榑(f) f("\x9e\xd2", 0x9ed2u)  /* U+6991 CJK UNIFIED IDEOGRAPH-6991 */
#define SJISLIT_TABLE_榔(f) f("\x98\x50", 0x9850u)  /* U+6994 CJK UNIFIED IDEOGRAPH-6994 */
#define SJISLIT_TABLE_榕(f) f("\x9e\xd5", 0x9ed5u)  /* U+6995 CJK UNIFIED IDEOGRAPH-6995 */
#define SJISLIT_TABLE_榘(f) f("\xed\xcf", 0xedcfu)  /* U+6998 CJK UNIFIED IDEOGRAPH-6998 */
#define SJISLIT_TABLE_榛(f) f("\x90\x59", 0x9059u)  /* U+699B CJK UNIFIED IDEOGRAPH-699B */
#define SJISLIT_TABLE_榜(f) f("\x9e\xd4", 0x9ed4u)  /* U+699C CJK UNIFIED IDEOGRAPH-699C */
#define SJISLIT_TABLE_榠(f) f("\x9e\xd3", 0x9ed3u)  /* U+69A0 CJK UNIFIED IDEOGRAPH-69A0 */
#define SJISLIT_TABLE_榧(f) f("\x9e\xd0", 0x9ed0u)  /* U+69A7 CJK UNIFIED IDEOGRAPH-69A7 */
#define SJISLIT_TABLE_榮(f) f("\x9e\xc4", 0x9ec4u)  /* U+69AE CJK UNIFIED IDEOGRAPH-69AE */
#define SJISLIT_TABLE_榱(f) f("\x9e\xe1", 0x9ee1u)  /* U+69B1 CJK UNIFIED IDEOGRAPH-69B1 */
#define SJISLIT_TABLE_榲(f) f("\x9e\xc3", 0x9ec3u)  /* U+69B2 CJK UNIFIED IDEOGRAPH-69B2 */
#define SJISLIT_TABLE_榴(f) f("\x9e\xd6", 0x9ed6u)  /* U+69B4 CJK UNIFIED IDEOGRAPH-69B4 */
#define SJISLIT_TABLE_榻(f) f("\x9e\xce", 0x9eceu)  /* U+69BB CJK UNIFIED IDEOGRAPH-69BB */
#define SJISLIT_TABLE_榾(f) f("\x9e\xc9", 0x9ec9u)  /* U+69BE CJK UNIFIED IDEOGRAPH-69BE */
#define SJISLIT_TABLE_榿(f) f("\x9e\xc6", 0x9ec6u)  /* U+69BF CJK UNIFIED IDEOGRAPH-69BF */
#define SJISLIT_TABLE_槁(f) f("\x9e\xc7", 0x9ec7u)  /* U+69C1 CJK UNIFIED IDEOGRAPH-69C1 */
#define SJISLIT_TABLE_槃(f) f("\x9e\xcf", 0x9ecfu)  /* U+69C3 CJK UNIFIED IDEOGRAPH-69C3 */
#define SJISLIT_TABLE_槇(f) f("\xea\xa0", 0xeaa0u)  /* U+69C7 CJK UNIFIED IDEOGRAPH-69C7 */
#define SJISLIT_TABLE_槊(f) f("\x9e\xcc", 0x9eccu)  /* U+69CA CJK UNIFIED IDEOGRAPH-69CA */
#define SJISLIT_TABLE_構(f) f("\x8d\x5c", 0x8d5cu)  /* U+69CB CJK UNIFIED IDEOGRAPH-69CB */
#define SJISLIT_TABLE_槌(f) f("\x92\xc6", 0x92c6u)  /* U+69CC CJK UNIFIED IDEOGRAPH-69CC */
#define SJISLIT_TABLE_槍(f) f("\x91\x84", 0x9184u)  /* U+69CD CJK UNIFIED IDEOGRAPH-69CD */
#define SJISLIT_TABLE_槎(f) f("\x9e\xca", 0x9ecau)  /* U+69CE CJK UNIFIED IDEOGRAPH-69CE */
#define SJISLIT_TABLE_槐(f) f("\x9e\xc5", 0x9ec5u)  /* U+69D0 CJK UNIFIED IDEOGRAPH-69D0 */
#define SJISLIT_TABLE_槓(f) f("\x9e\xc8", 0x9ec8u)  /* U+69D3 CJK UNIFIED IDEOGRAPH-69D3 */
#define SJISLIT_TABLE_様(f) f("\x97\x6c", 0x976cu)  /* U+69D8 CJK UNIFIED IDEOGRAPH-69D8 */
#define SJISLIT_TABLE_槙(f) f("\x96\x8a", 0x968au)  /* U+69D9 CJK UNIFIED IDEOGRAPH-69D9 */
#define SJISLIT_TABLE_槝(f) f("\x9e\xcd", 0x9ecdu)  /* U+69DD CJK UNIFIED IDEOGRAPH-69DD */
#define SJISLIT_TABLE_槞(f) f("\x9e\xd7", 0x9ed7u)  /* U+69DE CJK UNIFIED IDEOGRAPH-69DE */
#define SJISLIT_TABLE_槢(f) f("\xed\xd0", 0xedd0u)  /* U+69E2 CJK UNIFIED IDEOGRAPH-69E2 */
#define SJISLIT_TABLE_槧(f) f("\x9e\xdf", 0x9edfu)  /* U+69E7 CJK UNIFIED IDEOGRAPH-69E7 */
#define SJISLIT_TABLE_槨(f) f("\x9e\xd8", 0x9ed8u)  /* U+69E8 CJK UNIFIED IDEOGRAPH-69E8 */
#define SJISLIT_TABLE_槫(f) f("\x9e\xe5", 0x9ee5u)  /* U+69EB CJK UNIFIED IDEOGRAPH-69EB */
#define SJISLIT_TABLE_槭(f) f("\x9e\xe3", 0x9ee3u)  /* U+69ED CJK UNIFIED IDEOGRAPH-69ED */
#define SJISLIT_TABLE_槲(f) f("\x9e\xde", 0x9edeu)  /* U+69F2 CJK UNIFIED IDEOGRAPH-69F2 */
#define SJISLIT_TABLE_槹(f) f("\x9e\xdd", 0x9eddu)  /* U+69F9 CJK UNIFIED IDEOGRAPH-69F9 */
#define SJISLIT_TABLE_槻(f) f("\x92\xce", 0x92ceu)  /* U+69FB CJK UNIFIED IDEOGRAPH-69FB */
#define SJISLIT_TABLE_槽(f) f("\x91\x85", 0x9185u)  /* U+69FD CJK UNIFIED IDEOGRAPH-69FD */
#define SJISLIT_TABLE_槿(f) f("\x9e\xdb", 0x9edbu)  /* U+69FF CJK UNIFIED IDEOGRAPH-69FF */
#define SJISLIT_TABLE_樂(f) f("\x9e\xd9", 0x9ed9u)  /* U+6A02 CJK UNIFIED IDEOGRAPH-6A02 */
#define SJISLIT_TABLE_樅(f) f("\x9e\xe0", 0x9ee0u)  /* U+6A05 CJK UNIFIED IDEOGRAPH-6A05 */
#define SJISLIT_TABLE_樊(f) f("\x9e\xe6", 0x9ee6u)  /* U+6A0A CJK UNIFIED IDEOGRAPH-6A0A */
#define SJISLIT_TABLE_樋(f) f("\x94\xf3", 0x94f3u)  /* U+6A0B CJK UNIFIED IDEOGRAPH-6A0B */
#define SJISLIT_TABLE_樌(f) f("\x9e\xec", 0x9eecu)  /* U+6A0C CJK UNIFIED IDEOGRAPH-6A0C */
#define SJISLIT_TABLE_樒(f) f("\x9e\xe7", 0x9ee7u)  /* U+6A12 CJK UNIFIED IDEOGRAPH-6A12 */
#define SJISLIT_TABLE_樓(f) f("\x9e\xea", 0x9eeau)  /* U+6A13 CJK UNIFIED IDEOGRAPH-6A13 */
#define SJISLIT_TABLE_樔(f) f("\x9e\xe4", 0x9ee4u)  /* U+6A14 CJK UNIFIED IDEOGRAPH-6A14 */
#define SJISLIT_TABLE_樗(f) f("\x92\x94", 0x9294u)  /* U+6A17 CJK UNIFIED IDEOGRAPH-6A17 */
#define SJISLIT_TABLE_標(f) f("\x95\x57", 0x9557u)  /* U+6A19 CJK UNIFIED IDEOGRAPH-6A19 */
#define SJISLIT_TABLE_樛(f) f("\x9e\xda", 0x9edau)  /* U+6A1B CJK UNIFIED IDEOGRAPH-6A1B */
#define SJISLIT_TABLE_樞(f) f("\x9e\xe2", 0x9ee2u)  /* U+6A1E CJK UNIFIED IDEOGRAPH-6A1E */
#define SJISLIT_TABLE_樟(f) f("\x8f\xbe", 0x8fbeu)  /* U+6A1F CJK UNIFIED IDEOGRAPH-6A1F */
#define SJISLIT_TABLE_模(f) f("\x96\xcd", 0x96cdu)  /* U+6A21 CJK UNIFIED IDEOGRAPH-6A21 */
#define SJISLIT_TABLE_樢(f) f("\x9e\xf6", 0x9ef6u)  /* U+6A22 CJK UNIFIED IDEOGRAPH-6A22 */
#define SJISLIT_TABLE_樣(f) f("\x9e\xe9", 0x9ee9u)  /* U+6A23 CJK UNIFIED IDEOGRAPH-6A23 */
#define SJISLIT_TABLE_権(f) f("\x8c\xa0", 0x8ca0u)  /* U+6A29 CJK UNIFIED IDEOGRAPH-6A29 */
#define SJISLIT_TABLE_横(f) f("\x89\xa1", 0x89a1u)  /* U+6A2A CJK UNIFIED IDEOGRAPH-6A2A */
#define SJISLIT_TABLE_樫(f) f("\x8a\x7e", 0x8a7eu)  /* U+6A2B CJK UNIFIED IDEOGRAPH-6A2B */
#define SJISLIT_TABLE_樮(f) f("\x9e\xd1", 0x9ed1u)  /* U+6A2E CJK UNIFIED IDEOGRAPH-6A2E */
#define SJISLIT_TABLE_樰(f) f("\xed\xd1", 0xedd1u)  /* U+6A30 CJK UNIFIED IDEOGRAPH-6A30 */
#define SJISLIT_TABLE_樵(f) f("\x8f\xbf", 0x8fbfu)  /* U+6A35 CJK UNIFIED IDEOGRAPH-6A35 */
#define SJISLIT_TABLE_樶(f) f("\x9e\xee", 0x9eeeu)  /* U+6A36 CJK UNIFIED IDEOGRAPH-6A36 */
#define SJISLIT_TABLE_樸(f) f("\x9e\xf5", 0x9ef5u)  /* U+6A38 CJK UNIFIED IDEOGRAPH-6A38 */
#define SJISLIT_TABLE_樹(f) f("\x8e\xf7", 0x8ef7u)  /* U+6A39 CJK UNIFIED IDEOGRAPH-6A39 */
#define SJISLIT_TABLE_樺(f) f("\x8a\x92", 0x8a92u)  /* U+6A3A CJK UNIFIED IDEOGRAPH-6A3A */
#define SJISLIT_TABLE_樽(f) f("\x92\x4d", 0x924du)  /* U+6A3D CJK UNIFIED IDEOGRAPH-6A3D */
#define SJISLIT_TABLE_橄(f) f("\x9e\xeb", 0x9eebu)  /* U+6A44 CJK UNIFIED IDEOGRAPH-6A44 */
#define SJISLIT_TABLE_橆(f) f("\xed\xd3", 0xedd3u)  /* U+6A46 CJK UNIFIED IDEOGRAPH-6A46 */
#define SJISLIT_TABLE_橇(f) f("\x9e\xf0", 0x9ef0u)  /* U+6A47 CJK UNIFIED IDEOGRAPH-6A47 */
#define SJISLIT_TABLE_橈(f) f("\x9e\xf4", 0x9ef4u)  /* U+6A48 CJK UNIFIED IDEOGRAPH-6A48 */
#define SJISLIT_TABLE_橋(f) f("\x8b\xb4", 0x8bb4u)  /* U+6A4B CJK UNIFIED IDEOGRAPH-6A4B */
#define SJISLIT_TABLE_橘(f) f("\x8b\x6b", 0x8b6bu)  /* U+6A58 CJK UNIFIED IDEOGRAPH-6A58 */
#define SJISLIT_TABLE_橙(f) f("\x9e\xf2", 0x9ef2u)  /* U+6A59 CJK UNIFIED IDEOGRAPH-6A59 */
#define SJISLIT_TABLE_機(f) f("\x8b\x40", 0x8b40u)  /* U+6A5F CJK UNIFIED IDEOGRAPH-6A5F */
#define SJISLIT_TABLE_橡(f) f("\x93\xc9", 0x93c9u)  /* U+6A61 CJK UNIFIED IDEOGRAPH-6A61 */
#define SJISLIT_TABLE_橢(f) f("\x9e\xf1", 0x9ef1u)  /* U+6A62 CJK UNIFIED IDEOGRAPH-6A62 */
#define SJISLIT_TABLE_橦(f) f("\x9e\xf3", 0x9ef3u)  /* U+6A66 CJK UNIFIED IDEOGRAPH-6A66 */
#define SJISLIT_TABLE_橫(f) f("\xed\xd2", 0xedd2u)  /* U+6A6B CJK UNIFIED IDEOGRAPH-6A6B */
#define SJISLIT_TABLE_橲(f) f("\x9e\xed", 0x9eedu)  /* U+6A72 CJK UNIFIED IDEOGRAPH-6A72 */
#define SJISLIT_TABLE_橳(f) f("\xed\xd4", 0xedd4u)  /* U+6A73 CJK UNIFIED IDEOGRAPH-6A73 */
#define SJISLIT_TABLE_橸(f) f("\x9e\xef", 0x9eefu)  /* U+6A78 CJK UNIFIED IDEOGRAPH-6A78 */
#define SJISLIT_TABLE_橾(f) f("\xed\xd5", 0xedd5u)  /* U+6A7E CJK UNIFIED IDEOGRAPH-6A7E */
#define SJISLIT_TABLE_橿(f) f("\x8a\x80", 0x8a80u)  /* U+6A7F CJK UNIFIED IDEOGRAPH-6A7F */
#define SJISLIT_TABLE_檀(f) f("\x92\x68", 0x9268u)  /* U+6A80 CJK UNIFIED IDEOGRAPH-6A80 */
#define SJISLIT_TABLE_檄(f) f("\x9e\xfa", 0x9efau)  /* U+6A84 CJK UNIFIED IDEOGRAPH-6A84 */
#define SJISLIT_TABLE_檍(f) f("\x9e\xf8", 0x9ef8u)  /* U+6A8D CJK UNIFIED IDEOGRAPH-6A8D */
#define SJISLIT_TABLE_檎(f) f("\x8c\xe7", 0x8ce7u)  /* U+6A8E CJK UNIFIED IDEOGRAPH-6A8E */
#define SJISLIT_TABLE_檐(f) f("\x9e\xf7", 0x9ef7u)  /* U+6A90 CJK UNIFIED IDEOGRAPH-6A90 */
#define SJISLIT_TABLE_檗(f) f("\x9f\x40", 0x9f40u)  /* U+6A97 CJK UNIFIED IDEOGRAPH-6A97 */
#define SJISLIT_TABLE_檜(f) f("\x9e\x77", 0x9e77u)  /* U+6A9C CJK UNIFIED IDEOGRAPH-6A9C */
#define SJISLIT_TABLE_檠(f) f("\x9e\xf9", 0x9ef9u)  /* U+6AA0 CJK UNIFIED IDEOGRAPH-6AA0 */
#define SJISLIT_TABLE_檢(f) f("\x9e\xfb", 0x9efbu)  /* U+6AA2 CJK UNIFIED IDEOGRAPH-6AA2 */
#define SJISLIT_TABLE_檣(f) f("\x9e\xfc", 0x9efcu)  /* U+6AA3 CJK UNIFIED IDEOGRAPH-6AA3 */
#define SJISLIT_TABLE_檪(f) f("\x9f\x4b", 0x9f4bu)  /* U+6AAA CJK UNIFIED IDEOGRAPH-6AAA */
#define SJISLIT_TABLE_檬(f) f("\x9f\x47", 0x9f47u)  /* U+6AAC CJK UNIFIED IDEOGRAPH-6AAC */
#define SJISLIT_TABLE_檮(f) f("\x9e\x8d", 0x9e8du)  /* U+6AAE CJK UNIFIED IDEOGRAPH-6AAE */
#define SJISLIT_TABLE_檳(f) f("\x9f\x46", 0x9f46u)  /* U+6AB3 CJK UNIFIED IDEOGRAPH-6AB3 */
#define SJISLIT_TABLE_檸(f) f("\x9f\x45", 0x9f45u)  /* U+6AB8 CJK UNIFIED IDEOGRAPH-6AB8 */
#define SJISLIT_TABLE_檻(f) f("\x9f\x42", 0x9f42u)  /* U+6ABB CJK UNIFIED IDEOGRAPH-6ABB */
#define SJISLIT_TABLE_櫁(f) f("\x9e\xe8", 0x9ee8u)  /* U+6AC1 CJK UNIFIED IDEOGRAPH-6AC1 */
#define SJISLIT_TABLE_櫂(f) f("\x9f\x44", 0x9f44u)  /* U+6AC2 CJK UNIFIED IDEOGRAPH-6AC2 */
#define SJISLIT_TABLE_櫃(f) f("\x9f\x43", 0x9f43u)  /* U+6AC3 CJK UNIFIED IDEOGRAPH-6AC3 */
#define SJISLIT_TABLE_櫑(f) f("\x9f\x49", 0x9f49u)  /* U+6AD1 CJK UNIFIED IDEOGRAPH-6AD1 */
#define SJISLIT_TABLE_櫓(f) f("\x98\x45", 0x9845u)  /* U+6AD3 CJK UNIFIED IDEOGRAPH-6AD3 */
#define SJISLIT_TABLE_櫚(f) f("\x9f\x4c", 0x9f4cu)  /* U+6ADA CJK UNIFIED IDEOGRAPH-6ADA */
#define SJISLIT_TABLE_櫛(f) f("\x8b\xf9", 0x8bf9u)  /* U+6ADB CJK UNIFIED IDEOGRAPH-6ADB */
#define SJISLIT_TABLE_櫞(f) f("\x9f\x48", 0x9f48u)  /* U+6ADE CJK UNIFIED IDEOGRAPH-6ADE */
#define SJISLIT_TABLE_櫟(f) f("\x9f\x4a", 0x9f4au)  /* U+6ADF CJK UNIFIED IDEOGRAPH-6ADF */
#define SJISLIT_TABLE_櫢(f) f("\xed\xd6", 0xedd6u)  /* U+6AE2 CJK UNIFIED IDEOGRAPH-6AE2 */
#define SJISLIT_TABLE_櫤(f) f("\xed\xd7", 0xedd7u)  /* U+6AE4 CJK UNIFIED IDEOGRAPH-6AE4 */
#define SJISLIT_TABLE_櫨(f) f("\x94\xa5", 0x94a5u)  /* U+6AE8 CJK UNIFIED IDEOGRAPH-6AE8 */
#define SJISLIT_TABLE_櫪(f) f("\x9f\x4d", 0x9f4du)  /* U+6AEA CJK UNIFIED IDEOGRAPH-6AEA */
#define SJISLIT_TABLE_櫺(f) f("\x9f\x51", 0x9f51u)  /* U+6AFA CJK UNIFIED IDEOGRAPH-6AFA */
#define SJISLIT_TABLE_櫻(f) f("\x9f\x4e", 0x9f4eu)  /* U+6AFB CJK UNIFIED IDEOGRAPH-6AFB */
#define SJISLIT_TABLE_欄(f) f("\x97\x93", 0x9793u)  /* U+6B04 CJK UNIFIED IDEOGRAPH-6B04 */
#define SJISLIT_TABLE_欅(f) f("\x9f\x4f", 0x9f4fu)  /* U+6B05 CJK UNIFIED IDEOGRAPH-6B05 */
#define SJISLIT_TABLE_權(f) f("\x9e\xdc", 0x9edcu)  /* U+6B0A CJK UNIFIED IDEOGRAPH-6B0A */
#define SJISLIT_TABLE_欒(f) f("\x9f\x52", 0x9f52u)  /* U+6B12 CJK UNIFIED IDEOGRAPH-6B12 */
#define SJISLIT_TABLE_欖(f) f("\x9f\x53", 0x9f53u)  /* U+6B16 CJK UNIFIED IDEOGRAPH-6B16 */
#define SJISLIT_TABLE_欝(f) f("\x89\x54", 0x8954u)  /* U+6B1D CJK UNIFIED IDEOGRAPH-6B1D */
#define SJISLIT_TABLE_欟(f) f("\x9f\x55", 0x9f55u)  /* U+6B1F CJK UNIFIED IDEOGRAPH-6B1F */
#define SJISLIT_TABLE_欠(f) f("\x8c\x87", 0x8c87u)  /* U+6B20 CJK UNIFIED IDEOGRAPH-6B20 */
#define SJISLIT_TABLE_次(f) f("\x8e\x9f", 0x8e9fu)  /* U+6B21 CJK UNIFIED IDEOGRAPH-6B21 */
#define SJISLIT_TABLE_欣(f) f("\x8b\xd3", 0x8bd3u)  /* U+6B23 CJK UNIFIED IDEOGRAPH-6B23 */
#define SJISLIT_TABLE_欧(f) f("\x89\xa2", 0x89a2u)  /* U+6B27 CJK UNIFIED IDEOGRAPH-6B27 */
#define SJISLIT_TABLE_欲(f) f("\x97\x7e", 0x977eu)  /* U+6B32 CJK UNIFIED IDEOGRAPH-6B32 */
#define SJISLIT_TABLE_欷(f) f("\x9f\x57", 0x9f57u)  /* U+6B37 CJK UNIFIED IDEOGRAPH-6B37 */
#define SJISLIT_TABLE_欸(f) f("\x9f\x56", 0x9f56u)  /* U+6B38 CJK UNIFIED IDEOGRAPH-6B38 */
#define SJISLIT_TABLE_欹(f) f("\x9f\x59", 0x9f59u)  /* U+6B39 CJK UNIFIED IDEOGRAPH-6B39 */
#define SJISLIT_TABLE_欺(f) f("\x8b\x5c", 0x8b5cu)  /* U+6B3A CJK UNIFIED IDEOGRAPH-6B3A */
#define SJISLIT_TABLE_欽(f) f("\x8b\xd4", 0x8bd4u)  /* U+6B3D CJK UNIFIED IDEOGRAPH-6B3D */
#define SJISLIT_TABLE_款(f) f("\x8a\xbc", 0x8abcu)  /* U+6B3E CJK UNIFIED IDEOGRAPH-6B3E */
#define SJISLIT_TABLE_歃(f) f("\x9f\x5c", 0x9f5cu)  /* U+6B43 CJK UNIFIED IDEOGRAPH-6B43 */
#define SJISLIT_TABLE_歇(f) f("\x9f\x5b", 0x9f5bu)  /* U+6B47 CJK UNIFIED IDEOGRAPH-6B47 */
#define SJISLIT_TABLE_歉(f) f("\x9f\x5d", 0x9f5du)  /* U+6B49 CJK UNIFIED IDEOGRAPH-6B49 */
#define SJISLIT_TABLE_歌(f) f("\x89\xcc", 0x89ccu)  /* U+6B4C CJK UNIFIED IDEOGRAPH-6B4C */
#define SJISLIT_TABLE_歎(f) f("\x92\x56", 0x9256u)  /* U+6B4E CJK UNIFIED IDEOGRAPH-6B4E */
#define SJISLIT_TABLE_歐(f) f("\x9f\x5e", 0x9f5eu)  /* U+6B50 CJK UNIFIED IDEOGRAPH-6B50 */
#define SJISLIT_TABLE_歓(f) f("\x8a\xbd", 0x8abdu)  /* U+6B53 CJK UNIFIED IDEOGRAPH-6B53 */
#define SJISLIT_TABLE_歔(f) f("\x9f\x60", 0x9f60u)  /* U+6B54 CJK UNIFIED IDEOGRAPH-6B54 */
#define SJISLIT_TABLE_歙(f) f("\x9f\x5f", 0x9f5fu)  /* U+6B59 CJK UNIFIED IDEOGRAPH-6B59 */
#define SJISLIT_TABLE_歛(f) f("\x9f\x61", 0x9f61u)  /* U+6B5B CJK UNIFIED IDEOGRAPH-6B5B */
#define SJISLIT_TABLE_歟(f) f("\x9f\x62", 0x9f62u)  /* U+6B5F CJK UNIFIED IDEOGRAPH-6B5F */
#define SJISLIT_TABLE_歡(f) f("\x9f\x63", 0x9f63u)  /* U+6B61 CJK UNIFIED IDEOGRAPH-6B61 */
#define SJISLIT_TABLE_止(f) f("\x8e\x7e", 0x8e7eu)  /* U+6B62 CJK UNIFIED IDEOGRAPH-6B62 */
#define SJISLIT_TABLE_正(f) f("\x90\xb3", 0x90b3u)  /* U+6B63 CJK UNIFIED IDEOGRAPH-6B63 */
#define SJISLIT_TABLE_此(f) f("\x8d\x9f", 0x8d9fu)  /* U+6B64 CJK UNIFIED IDEOGRAPH-6B64 */
#define SJISLIT_TABLE_武(f) f("\x95\x90", 0x9590u)  /* U+6B66 CJK UNIFIED IDEOGRAPH-6B66 */
#define SJISLIT_TABLE_歩(f) f("\x95\xe0", 0x95e0u)  /* U+6B69 CJK UNIFIED IDEOGRAPH-6B69 */
#define SJISLIT_TABLE_歪(f) f("\x98\x63", 0x9863u)  /* U+6B6A CJK UNIFIED IDEOGRAPH-6B6A */
#define SJISLIT_TABLE_歯(f) f("\x8e\x95", 0x8e95u)  /* U+6B6F CJK UNIFIED IDEOGRAPH-6B6F */
#define SJISLIT_TABLE_歳(f) f("\x8d\xce", 0x8dceu)  /* U+6B73 CJK UNIFIED IDEOGRAPH-6B73 */
#define SJISLIT_TABLE_歴(f) f("\x97\xf0", 0x97f0u)  /* U+6B74 CJK UNIFIED IDEOGRAPH-6B74 */
#define SJISLIT_TABLE_歸(f) f("\x9f\x64", 0x9f64u)  /* U+6B78 CJK UNIFIED IDEOGRAPH-6B78 */
#define SJISLIT_TABLE_歹(f) f("\x9f\x65", 0x9f65u)  /* U+6B79 CJK UNIFIED IDEOGRAPH-6B79 */
#define SJISLIT_TABLE_死(f) f("\x8e\x80", 0x8e80u)  /* U+6B7B CJK UNIFIED IDEOGRAPH-6B7B */
#define SJISLIT_TABLE_歿(f) f("\x9f\x66", 0x9f66u)  /* U+6B7F CJK UNIFIED IDEOGRAPH-6B7F */
#define SJISLIT_TABLE_殀(f) f("\x9f\x67", 0x9f67u)  /* U+6B80 CJK UNIFIED IDEOGRAPH-6B80 */
#define SJISLIT_TABLE_殃(f) f("\x9f\x69", 0x9f69u)  /* U+6B83 CJK UNIFIED IDEOGRAPH-6B83 */
#define SJISLIT_TABLE_殄(f) f("\x9f\x68", 0x9f68u)  /* U+6B84 CJK UNIFIED IDEOGRAPH-6B84 */
#define SJISLIT_TABLE_殆(f) f("\x96\x77", 0x9677u)  /* U+6B86 CJK UNIFIED IDEOGRAPH-6B86 */
#define SJISLIT_TABLE_殉(f) f("\x8f\x7d", 0x8f7du)  /* U+6B89 CJK UNIFIED IDEOGRAPH-6B89 */
#define SJISLIT_TABLE_殊(f) f("\x8e\xea", 0x8eeau)  /* U+6B8A CJK UNIFIED IDEOGRAPH-6B8A */
#define SJISLIT_TABLE_残(f) f("\x8e\x63", 0x8e63u)  /* U+6B8B CJK UNIFIED IDEOGRAPH-6B8B */
#define SJISLIT_TABLE_殍(f) f("\x9f\x6a", 0x9f6au)  /* U+6B8D CJK UNIFIED IDEOGRAPH-6B8D */
#define SJISLIT_TABLE_殕(f) f("\x9f\x6c", 0x9f6cu)  /* U+6B95 CJK UNIFIED IDEOGRAPH-6B95 */
#define SJISLIT_TABLE_殖(f) f("\x90\x42", 0x9042u)  /* U+6B96 CJK UNIFIED IDEOGRAPH-6B96 */
#define SJISLIT_TABLE_殘(f) f("\x9f\x6b", 0x9f6bu)  /* U+6B98 CJK UNIFIED IDEOGRAPH-6B98 */
#define SJISLIT_TABLE_殞(f) f("\x9f\x6d", 0x9f6du)  /* U+6B9E CJK UNIFIED IDEOGRAPH-6B9E */
#define SJISLIT_TABLE_殤(f) f("\x9f\x6e", 0x9f6eu)  /* U+6BA4 CJK UNIFIED IDEOGRAPH-6BA4 */
#define SJISLIT_TABLE_殪(f) f("\x9f\x6f", 0x9f6fu)  /* U+6BAA CJK UNIFIED IDEOGRAPH-6BAA */
#define SJISLIT_TABLE_殫(f) f("\x9f\x70", 0x9f70u)  /* U+6BAB CJK UNIFIED IDEOGRAPH-6BAB */
#define SJISLIT_TABLE_殯(f) f("\x9f\x71", 0x9f71u)  /* U+6BAF CJK UNIFIED IDEOGRAPH-6BAF */
#define SJISLIT_TABLE_殱(f) f("\x9f\x73", 0x9f73u)  /* U+6BB1 CJK UNIFIED IDEOGRAPH-6BB1 */
#define SJISLIT_TABLE_殲(f) f("\x9f\x72", 0x9f72u)  /* U+6BB2 CJK UNIFIED IDEOGRAPH-6BB2 */
#define SJISLIT_TABLE_殳(f) f("\x9f\x74", 0x9f74u)  /* U+6BB3 CJK UNIFIED IDEOGRAPH-6BB3 */
#define SJISLIT_TABLE_殴(f) f("\x89\xa3", 0x89a3u)  /* U+6BB4 CJK UNIFIED IDEOGRAPH-6BB4 */
#define SJISLIT_TABLE_段(f) f("\x92\x69", 0x9269u)  /* U+6BB5 CJK UNIFIED IDEOGRAPH-6BB5 */
#define SJISLIT_TABLE_殷(f) f("\x9f\x75", 0x9f75u)  /* U+6BB7 CJK UNIFIED IDEOGRAPH-6BB7 */
#define SJISLIT_TABLE_殺(f) f("\x8e\x45", 0x8e45u)  /* U+6BBA CJK UNIFIED IDEOGRAPH-6BBA */
#define SJISLIT_TABLE_殻(f) f("\x8a\x6b", 0x8a6bu)  /* U+6BBB CJK UNIFIED IDEOGRAPH-6BBB */
#define SJISLIT_TABLE_殼(f) f("\x9f\x76", 0x9f76u)  /* U+6BBC CJK UNIFIED IDEOGRAPH-6BBC */
#define SJISLIT_TABLE_殿(f) f("\x93\x61", 0x9361u)  /* U+6BBF CJK UNIFIED IDEOGRAPH-6BBF */
#define SJISLIT_TABLE_毀(f) f("\x9a\xca", 0x9acau)  /* U+6BC0 CJK UNIFIED IDEOGRAPH-6BC0 */
#define SJISLIT_TABLE_毅(f) f("\x8b\x42", 0x8b42u)  /* U+6BC5 CJK UNIFIED IDEOGRAPH-6BC5 */
#define SJISLIT_TABLE_毆(f) f("\x9f\x77", 0x9f77u)  /* U+6BC6 CJK UNIFIED IDEOGRAPH-6BC6 */
#define SJISLIT_TABLE_毋(f) f("\x9f\x78", 0x9f78u)  /* U+6BCB CJK UNIFIED IDEOGRAPH-6BCB */
#define SJISLIT_TABLE_母(f) f("\x95\xea", 0x95eau)  /* U+6BCD CJK UNIFIED IDEOGRAPH-6BCD */
#define SJISLIT_TABLE_毎(f) f("\x96\x88", 0x9688u)  /* U+6BCE CJK UNIFIED IDEOGRAPH-6BCE */
#define SJISLIT_TABLE_毒(f) f("\x93\xc5", 0x93c5u)  /* U+6BD2 CJK UNIFIED IDEOGRAPH-6BD2 */
#define SJISLIT_TABLE_毓(f) f("\x9f\x79", 0x9f79u)  /* U+6BD3 CJK UNIFIED IDEOGRAPH-6BD3 */
#define SJISLIT_TABLE_比(f) f("\x94\xe4", 0x94e4u)  /* U+6BD4 CJK UNIFIED IDEOGRAPH-6BD4 */
#define SJISLIT_TABLE_毖(f) f("\xed\xd8", 0xedd8u)  /* U+6BD6 CJK UNIFIED IDEOGRAPH-6BD6 */
#define SJISLIT_TABLE_毘(f) f("\x94\xf9", 0x94f9u)  /* U+6BD8 CJK UNIFIED IDEOGRAPH-6BD8 */
#define SJISLIT_TABLE_毛(f) f("\x96\xd1", 0x96d1u)  /* U+6BDB CJK UNIFIED IDEOGRAPH-6BDB */
#define SJISLIT_TABLE_毟(f) f("\x9f\x7a", 0x9f7au)  /* U+6BDF CJK UNIFIED IDEOGRAPH-6BDF */
#define SJISLIT_TABLE_毫(f) f("\x9f\x7c", 0x9f7cu)  /* U+6BEB CJK UNIFIED IDEOGRAPH-6BEB */
#define SJISLIT_TABLE_毬(f) f("\x9f\x7b", 0x9f7bu)  /* U+6BEC CJK UNIFIED IDEOGRAPH-6BEC */
#define SJISLIT_TABLE_毯(f) f("\x9f\x7e", 0x9f7eu)  /* U+6BEF CJK UNIFIED IDEOGRAPH-6BEF */
#define SJISLIT_TABLE_毳(f) f("\x9f\x7d", 0x9f7du)  /* U+6BF3 CJK UNIFIED IDEOGRAPH-6BF3 */
#define SJISLIT_TABLE_氈(f) f("\x9f\x81", 0x9f81u)  /* U+6C08 CJK UNIFIED IDEOGRAPH-6C08 */
#define SJISLIT_TABLE_氏(f) f("\x8e\x81", 0x8e81u)  /* U+6C0F CJK UNIFIED IDEOGRAPH-6C0F */
#define SJISLIT_TABLE_民(f) f("\x96\xaf", 0x96afu)  /* U+6C11 CJK UNIFIED IDEOGRAPH-6C11 */
#define SJISLIT_TABLE_氓(f) f("\x9f\x82", 0x9f82u)  /* U+6C13 CJK UNIFIED IDEOGRAPH-6C13 */
#define SJISLIT_TABLE_气(f) f("\x9f\x83", 0x9f83u)  /* U+6C14 CJK UNIFIED IDEOGRAPH-6C14 */
#define SJISLIT_TABLE_気(f) f("\x8b\x43", 0x8b43u)  /* U+6C17 CJK UNIFIED IDEOGRAPH-6C17 */
#define SJISLIT_TABLE_氛(f) f("\x9f\x84", 0x9f84u)  /* U+6C1B CJK UNIFIED IDEOGRAPH-6C1B */
#define SJISLIT_TABLE_氣(f) f("\x9f\x86", 0x9f86u)  /* U+6C23 CJK UNIFIED IDEOGRAPH-6C23 */
#define SJISLIT_TABLE_氤(f) f("\x9f\x85", 0x9f85u)  /* U+6C24 CJK UNIFIED IDEOGRAPH-6C24 */
#define SJISLIT_TABLE_水(f) f("\x90\x85", 0x9085u)  /* U+6C34 CJK UNIFIED IDEOGRAPH-6C34 */
#define SJISLIT_TABLE_氷(f) f("\x95\x58", 0x9558u)  /* U+6C37 CJK UNIFIED IDEOGRAPH-6C37 */
#define SJISLIT_TABLE_永(f) f("\x89\x69", 0x8969u)  /* U+6C38 CJK UNIFIED IDEOGRAPH-6C38 */
#define SJISLIT_TABLE_氾(f) f("\x94\xc3", 0x94c3u)  /* U+6C3E CJK UNIFIED IDEOGRAPH-6C3E */
#define SJISLIT_TABLE_氿(f) f("\xed\xd9", 0xedd9u)  /* U+6C3F CJK UNIFIED IDEOGRAPH-6C3F */
#define SJISLIT_TABLE_汀(f) f("\x92\xf3", 0x92f3u)  /* U+6C40 CJK UNIFIED IDEOGRAPH-6C40 */
#define SJISLIT_TABLE_汁(f) f("\x8f\x60", 0x8f60u)  /* U+6C41 CJK UNIFIED IDEOGRAPH-6C41 */
#define SJISLIT_TABLE_求(f) f("\x8b\x81", 0x8b81u)  /* U+6C42 CJK UNIFIED IDEOGRAPH-6C42 */
#define SJISLIT_TABLE_汎(f) f("\x94\xc4", 0x94c4u)  /* U+6C4E CJK UNIFIED IDEOGRAPH-6C4E */
#define SJISLIT_TABLE_汐(f) f("\x8e\xac", 0x8eacu)  /* U+6C50 CJK UNIFIED IDEOGRAPH-6C50 */
#define SJISLIT_TABLE_汕(f) f("\x9f\x88", 0x9f88u)  /* U+6C55 CJK UNIFIED IDEOGRAPH-6C55 */
#define SJISLIT_TABLE_汗(f) f("\x8a\xbe", 0x8abeu)  /* U+6C57 CJK UNIFIED IDEOGRAPH-6C57 */
#define SJISLIT_TABLE_汚(f) f("\x89\x98", 0x8998u)  /* U+6C5A CJK UNIFIED IDEOGRAPH-6C5A */
#define SJISLIT_TABLE_汜(f) f("\xed\xda", 0xeddau)  /* U+6C5C CJK UNIFIED IDEOGRAPH-6C5C */
#define SJISLIT_TABLE_汝(f) f("\x93\xf0", 0x93f0u)  /* U+6C5D CJK UNIFIED IDEOGRAPH-6C5D */
#define SJISLIT_TABLE_汞(f) f("\x9f\x87", 0x9f87u)  /* U+6C5E CJK UNIFIED IDEOGRAPH-6C5E */
#define SJISLIT_TABLE_江(f) f("\x8d\x5d", 0x8d5du)  /* U+6C5F CJK UNIFIED IDEOGRAPH-6C5F */
#define SJISLIT_TABLE_池(f) f("\x92\x72", 0x9272u)  /* U+6C60 CJK UNIFIED IDEOGRAPH-6C60 */
#define SJISLIT_TABLE_汢(f) f("\x9f\x89", 0x9f89u)  /* U+6C62 CJK UNIFIED IDEOGRAPH-6C62 */
#define SJISLIT_TABLE_汨(f) f("\x9f\x91", 0x9f91u)  /* U+6C68 CJK UNIFIED IDEOGRAPH-6C68 */
#define SJISLIT_TABLE_汪(f) f("\x9f\x8a", 0x9f8au)  /* U+6C6A CJK UNIFIED IDEOGRAPH-6C6A */
#define SJISLIT_TABLE_汯(f) f("\xed\xdc", 0xeddcu)  /* U+6C6F CJK UNIFIED IDEOGRAPH-6C6F */
#define SJISLIT_TABLE_汰(f) f("\x91\xbf", 0x91bfu)  /* U+6C70 CJK UNIFIED IDEOGRAPH-6C70 */
#define SJISLIT_TABLE_汲(f) f("\x8b\x82", 0x8b82u)  /* U+6C72 CJK UNIFIED IDEOGRAPH-6C72 */
#define SJISLIT_TABLE_汳(f) f("\x9f\x92", 0x9f92u)  /* U+6C73 CJK UNIFIED IDEOGRAPH-6C73 */
#define SJISLIT_TABLE_決(f) f("\x8c\x88", 0x8c88u)  /* U+6C7A CJK UNIFIED IDEOGRAPH-6C7A */
#define SJISLIT_TABLE_汽(f) f("\x8b\x44", 0x8b44u)  /* U+6C7D CJK UNIFIED IDEOGRAPH-6C7D */
#define SJISLIT_TABLE_汾(f) f("\x9f\x90", 0x9f90u)  /* U+6C7E CJK UNIFIED IDEOGRAPH-6C7E */
#define SJISLIT_TABLE_沁(f) f("\x9f\x8e", 0x9f8eu)  /* U+6C81 CJK UNIFIED IDEOGRAPH-6C81 */
#define SJISLIT_TABLE_沂(f) f("\x9f\x8b", 0x9f8bu)  /* U+6C82 CJK UNIFIED IDEOGRAPH-6C82 */
#define SJISLIT_TABLE_沃(f) f("\x97\x80", 0x9780u)  /* U+6C83 CJK UNIFIED IDEOGRAPH-6C83 */
#define SJISLIT_TABLE_沆(f) f("\xed\xdb", 0xeddbu)  /* U+6C86 CJK UNIFIED IDEOGRAPH-6C86 */
#define SJISLIT_TABLE_沈(f) f("\x92\xbe", 0x92beu)  /* U+6C88 CJK UNIFIED IDEOGRAPH-6C88 */
#define SJISLIT_TABLE_沌(f) f("\x93\xd7", 0x93d7u)  /* U+6C8C CJK UNIFIED IDEOGRAPH-6C8C */
#define SJISLIT_TABLE_沍(f) f("\x9f\x8c", 0x9f8cu)  /* U+6C8D CJK UNIFIED IDEOGRAPH-6C8D */
#define SJISLIT_TABLE_沐(f) f("\x9f\x94", 0x9f94u)  /* U+6C90 CJK UNIFIED IDEOGRAPH-6C90 */
#define SJISLIT_TABLE_沒(f) f("\x9f\x93", 0x9f93u)  /* U+6C92 CJK UNIFIED IDEOGRAPH-6C92 */
#define SJISLIT_TABLE_沓(f) f("\x8c\x42", 0x8c42u)  /* U+6C93 CJK UNIFIED IDEOGRAPH-6C93 */
#define SJISLIT_TABLE_沖(f) f("\x89\xab", 0x89abu)  /* U+6C96 CJK UNIFIED IDEOGRAPH-6C96 */
#define SJISLIT_TABLE_沙(f) f("\x8d\xb9", 0x8db9u)  /* U+6C99 CJK UNIFIED IDEOGRAPH-6C99 */
#define SJISLIT_TABLE_沚(f) f("\x9f\x8d", 0x9f8du)  /* U+6C9A CJK UNIFIED IDEOGRAPH-6C9A */
#define SJISLIT_TABLE_沛(f) f("\x9f\x8f", 0x9f8fu)  /* U+6C9B CJK UNIFIED IDEOGRAPH-6C9B */
#define SJISLIT_TABLE_没(f) f("\x96\x76", 0x9676u)  /* U+6CA1 CJK UNIFIED IDEOGRAPH-6CA1 */
#define SJISLIT_TABLE_沢(f) f("\x91\xf2", 0x91f2u)  /* U+6CA2 CJK UNIFIED IDEOGRAPH-6CA2 */
#define SJISLIT_TABLE_沫(f) f("\x96\x97", 0x9697u)  /* U+6CAB CJK UNIFIED IDEOGRAPH-6CAB */
#define SJISLIT_TABLE_沮(f) f("\x9f\x9c", 0x9f9cu)  /* U+6CAE CJK UNIFIED IDEOGRAPH-6CAE */
#define SJISLIT_TABLE_沱(f) f("\x9f\x9d", 0x9f9du)  /* U+6CB1 CJK UNIFIED IDEOGRAPH-6CB1 */
#define SJISLIT_TABLE_河(f) f("\x89\xcd", 0x89cdu)  /* U+6CB3 CJK UNIFIED IDEOGRAPH-6CB3 */
#define SJISLIT_TABLE_沸(f) f("\x95\xa6", 0x95a6u)  /* U+6CB8 CJK UNIFIED IDEOGRAPH-6CB8 */
#define SJISLIT_TABLE_油(f) f("\x96\xfb", 0x96fbu)  /* U+6CB9 CJK UNIFIED IDEOGRAPH-6CB9 */
#define SJISLIT_TABLE_沺(f) f("\x9f\x9f", 0x9f9fu)  /* U+6CBA CJK UNIFIED IDEOGRAPH-6CBA */
#define SJISLIT_TABLE_治(f) f("\x8e\xa1", 0x8ea1u)  /* U+6CBB CJK UNIFIED IDEOGRAPH-6CBB */
#define SJISLIT_TABLE_沼(f) f("\x8f\xc0", 0x8fc0u)  /* U+6CBC CJK UNIFIED IDEOGRAPH-6CBC */
#define SJISLIT_TABLE_沽(f) f("\x9f\x98", 0x9f98u)  /* U+6CBD CJK UNIFIED IDEOGRAPH-6CBD */
#define SJISLIT_TABLE_沾(f) f("\x9f\x9e", 0x9f9eu)  /* U+6CBE CJK UNIFIED IDEOGRAPH-6CBE */
#define SJISLIT_TABLE_沿(f) f("\x89\x88", 0x8988u)  /* U+6CBF CJK UNIFIED IDEOGRAPH-6CBF */
#define SJISLIT_TABLE_況(f) f("\x8b\xb5", 0x8bb5u)  /* U+6CC1 CJK UNIFIED IDEOGRAPH-6CC1 */
#define SJISLIT_TABLE_泄(f) f("\x9f\x95", 0x9f95u)  /* U+6CC4 CJK UNIFIED IDEOGRAPH-6CC4 */
#define SJISLIT_TABLE_泅(f) f("\x9f\x9a", 0x9f9au)  /* U+6CC5 CJK UNIFIED IDEOGRAPH-6CC5 */
#define SJISLIT_TABLE_泉(f) f("\x90\xf2", 0x90f2u)  /* U+6CC9 CJK UNIFIED IDEOGRAPH-6CC9 */
#define SJISLIT_TABLE_泊(f) f("\x94\x91", 0x9491u)  /* U+6CCA CJK UNIFIED IDEOGRAPH-6CCA */
#define SJISLIT_TABLE_泌(f) f("\x94\xe5", 0x94e5u)  /* U+6CCC CJK UNIFIED IDEOGRAPH-6CCC */
#define SJISLIT_TABLE_泓(f) f("\x9f\x97", 0x9f97u)  /* U+6CD3 CJK UNIFIED IDEOGRAPH-6CD3 */
#define SJISLIT_TABLE_法(f) f("\x96\x40", 0x9640u)  /* U+6CD5 CJK UNIFIED IDEOGRAPH-6CD5 */
#define SJISLIT_TABLE_泗(f) f("\x9f\x99", 0x9f99u)  /* U+6CD7 CJK UNIFIED IDEOGRAPH-6CD7 */
#define SJISLIT_TABLE_泙(f) f("\x9f\xa2", 0x9fa2u)  /* U+6CD9 CJK UNIFIED IDEOGRAPH-6CD9 */
#define SJISLIT_TABLE_泚(f) f("\xed\xdd", 0xedddu)  /* U+6CDA CJK UNIFIED IDEOGRAPH-6CDA */
#define SJISLIT_TABLE_泛(f) f("\x9f\xa0", 0x9fa0u)  /* U+6CDB CJK UNIFIED IDEOGRAPH-6CDB */
#define SJISLIT_TABLE_泝(f) f("\x9f\x9b", 0x9f9bu)  /* U+6CDD CJK UNIFIED IDEOGRAPH-6CDD */
#define SJISLIT_TABLE_泡(f) f("\x96\x41", 0x9641u)  /* U+6CE1 CJK UNIFIED IDEOGRAPH-6CE1 */
#define SJISLIT_TABLE_波(f) f("\x94\x67", 0x9467u)  /* U+6CE2 CJK UNIFIED IDEOGRAPH-6CE2 */
#define SJISLIT_TABLE_泣(f) f("\x8b\x83", 0x8b83u)  /* U+6CE3 CJK UNIFIED IDEOGRAPH-6CE3 */
#define SJISLIT_TABLE_泥(f) f("\x93\x44", 0x9344u)  /* U+6CE5 CJK UNIFIED IDEOGRAPH-6CE5 */
#define SJISLIT_TABLE_注(f) f("\x92\x8d", 0x928du)  /* U+6CE8 CJK UNIFIED IDEOGRAPH-6CE8 */
#define SJISLIT_TABLE_泪(f) f("\x9f\xa3", 0x9fa3u)  /* U+6CEA CJK UNIFIED IDEOGRAPH-6CEA */
#define SJISLIT_TABLE_泯(f) f("\x9f\xa1", 0x9fa1u)  /* U+6CEF CJK UNIFIED IDEOGRAPH-6CEF */
#define SJISLIT_TABLE_泰(f) f("\x91\xd7", 0x91d7u)  /* U+6CF0 CJK UNIFIED IDEOGRAPH-6CF0 */
#define SJISLIT_TABLE_泱(f) f("\x9f\x96", 0x9f96u)  /* U+6CF1 CJK UNIFIED IDEOGRAPH-6CF1 */
#define SJISLIT_TABLE_泳(f) f("\x89\x6a", 0x896au)  /* U+6CF3 CJK UNIFIED IDEOGRAPH-6CF3 */
#define SJISLIT_TABLE_洄(f) f("\xed\xde", 0xeddeu)  /* U+6D04 CJK UNIFIED IDEOGRAPH-6D04 */
#define SJISLIT_TABLE_洋(f) f("\x97\x6d", 0x976du)  /* U+6D0B CJK UNIFIED IDEOGRAPH-6D0B */
#define SJISLIT_TABLE_洌(f) f("\x9f\xae", 0x9faeu)  /* U+6D0C CJK UNIFIED IDEOGRAPH-6D0C */
#define SJISLIT_TABLE_洒(f) f("\x9f\xad", 0x9fadu)  /* U+6D12 CJK UNIFIED IDEOGRAPH-6D12 */
#define SJISLIT_TABLE_洗(f) f("\x90\xf4", 0x90f4u)  /* U+6D17 CJK UNIFIED IDEOGRAPH-6D17 */
#define SJISLIT_TABLE_洙(f) f("\x9f\xaa", 0x9faau)  /* U+6D19 CJK UNIFIED IDEOGRAPH-6D19 */
#define SJISLIT_TABLE_洛(f) f("\x97\x8c", 0x978cu)  /* U+6D1B CJK UNIFIED IDEOGRAPH-6D1B */
#define SJISLIT_TABLE_洞(f) f("\x93\xb4", 0x93b4u)  /* U+6D1E CJK UNIFIED IDEOGRAPH-6D1E */
#define SJISLIT_TABLE_洟(f) f("\x9f\xa4", 0x9fa4u)  /* U+6D1F CJK UNIFIED IDEOGRAPH-6D1F */
#define SJISLIT_TABLE_津(f) f("\x92\xc3", 0x92c3u)  /* U+6D25 CJK UNIFIED IDEOGRAPH-6D25 */
#define SJISLIT_TABLE_洩(f) f("\x89\x6b", 0x896bu)  /* U+6D29 CJK UNIFIED IDEOGRAPH-6D29 */
#define SJISLIT_TABLE_洪(f) f("\x8d\x5e", 0x8d5eu)  /* U+6D2A CJK UNIFIED IDEOGRAPH-6D2A */
#define SJISLIT_TABLE_洫(f) f("\x9f\xa7", 0x9fa7u)  /* U+6D2B CJK UNIFIED IDEOGRAPH-6D2B */
#define SJISLIT_TABLE_洲(f) f("\x8f\x46", 0x8f46u)  /* U+6D32 CJK UNIFIED IDEOGRAPH-6D32 */
#define SJISLIT_TABLE_洳(f) f("\x9f\xac", 0x9facu)  /* U+6D33 CJK UNIFIED IDEOGRAPH-6D33 */
#define SJISLIT_TABLE_洵(f) f("\x9f\xab", 0x9fabu)  /* U+6D35 CJK UNIFIED IDEOGRAPH-6D35 */
#define SJISLIT_TABLE_洶(f) f("\x9f\xa6", 0x9fa6u)  /* U+6D36 CJK UNIFIED IDEOGRAPH-6D36 */
#define SJISLIT_TABLE_洸(f) f("\x9f\xa9", 0x9fa9u)  /* U+6D38 CJK UNIFIED IDEOGRAPH-6D38 */
#define SJISLIT_TABLE_活(f) f("\x8a\x88", 0x8a88u)  /* U+6D3B CJK UNIFIED IDEOGRAPH-6D3B */
#define SJISLIT_TABLE_洽(f) f("\x9f\xa8", 0x9fa8u)  /* U+6D3D CJK UNIFIED IDEOGRAPH-6D3D */
#define SJISLIT_TABLE_派(f) f("\x94\x68", 0x9468u)  /* U+6D3E CJK UNIFIED IDEOGRAPH-6D3E */
#define SJISLIT_TABLE_流(f) f("\x97\xac", 0x97acu)  /* U+6D41 CJK UNIFIED IDEOGRAPH-6D41 */
#define SJISLIT_TABLE_浄(f) f("\x8f\xf2", 0x8ff2u)  /* U+6D44 CJK UNIFIED IDEOGRAPH-6D44 */
#define SJISLIT_TABLE_浅(f) f("\x90\xf3", 0x90f3u)  /* U+6D45 CJK UNIFIED IDEOGRAPH-6D45 */
#define SJISLIT_TABLE_浙(f) f("\x9f\xb4", 0x9fb4u)  /* U+6D59 CJK UNIFIED IDEOGRAPH-6D59 */
#define SJISLIT_TABLE_浚(f) f("\x9f\xb2", 0x9fb2u)  /* U+6D5A CJK UNIFIED IDEOGRAPH-6D5A */
#define SJISLIT_TABLE_浜(f) f("\x95\x6c", 0x956cu)  /* U+6D5C CJK UNIFIED IDEOGRAPH-6D5C */
#define SJISLIT_TABLE_浣(f) f("\x9f\xaf", 0x9fafu)  /* U+6D63 CJK UNIFIED IDEOGRAPH-6D63 */
#define SJISLIT_TABLE_浤(f) f("\x9f\xb1", 0x9fb1u)  /* U+6D64 CJK UNIFIED IDEOGRAPH-6D64 */
#define SJISLIT_TABLE_浦(f) f("\x89\x59", 0x8959u)  /* U+6D66 CJK UNIFIED IDEOGRAPH-6D66 */
#define SJISLIT_TABLE_浩(f) f("\x8d\x5f", 0x8d5fu)  /* U+6D69 CJK UNIFIED IDEOGRAPH-6D69 */
#define SJISLIT_TABLE_浪(f) f("\x98\x51", 0x9851u)  /* U+6D6A CJK UNIFIED IDEOGRAPH-6D6A */
#define SJISLIT_TABLE_浬(f) f("\x8a\x5c", 0x8a5cu)  /* U+6D6C CJK UNIFIED IDEOGRAPH-6D6C */
#define SJISLIT_TABLE_浮(f) f("\x95\x82", 0x9582u)  /* U+6D6E CJK UNIFIED IDEOGRAPH-6D6E */
#define SJISLIT_TABLE_浯(f) f("\xed\xe0", 0xede0u)  /* U+6D6F CJK UNIFIED IDEOGRAPH-6D6F */
#define SJISLIT_TABLE_浴(f) f("\x97\x81", 0x9781u)  /* U+6D74 CJK UNIFIED IDEOGRAPH-6D74 */
#define SJISLIT_TABLE_海(f) f("\x8a\x43", 0x8a43u)  /* U+6D77 CJK UNIFIED IDEOGRAPH-6D77 */
#define SJISLIT_TABLE_浸(f) f("\x90\x5a", 0x905au)  /* U+6D78 CJK UNIFIED IDEOGRAPH-6D78 */
#define SJISLIT_TABLE_浹(f) f("\x9f\xb3", 0x9fb3u)  /* U+6D79 CJK UNIFIED IDEOGRAPH-6D79 */
#define SJISLIT_TABLE_涅(f) f("\x9f\xb8", 0x9fb8u)  /* U+6D85 CJK UNIFIED IDEOGRAPH-6D85 */
#define SJISLIT_TABLE_涇(f) f("\xed\xdf", 0xeddfu)  /* U+6D87 CJK UNIFIED IDEOGRAPH-6D87 */
#define SJISLIT_TABLE_消(f) f("\x8f\xc1", 0x8fc1u)  /* U+6D88 CJK UNIFIED IDEOGRAPH-6D88 */
#define SJISLIT_TABLE_涌(f) f("\x97\x4f", 0x974fu)  /* U+6D8C CJK UNIFIED IDEOGRAPH-6D8C */
#define SJISLIT_TABLE_涎(f) f("\x9f\xb5", 0x9fb5u)  /* U+6D8E CJK UNIFIED IDEOGRAPH-6D8E */
#define SJISLIT_TABLE_涓(f) f("\x9f\xb0", 0x9fb0u)  /* U+6D93 CJK UNIFIED IDEOGRAPH-6D93 */
#define SJISLIT_TABLE_涕(f) f("\x9f\xb6", 0x9fb6u)  /* U+6D95 CJK UNIFIED IDEOGRAPH-6D95 */
#define SJISLIT_TABLE_涖(f) f("\xed\xe1", 0xede1u)  /* U+6D96 CJK UNIFIED IDEOGRAPH-6D96 */
#define SJISLIT_TABLE_涙(f) f("\x97\xdc", 0x97dcu)  /* U+6D99 CJK UNIFIED IDEOGRAPH-6D99 */
#define SJISLIT_TABLE_涛(f) f("\x93\x93", 0x9393u)  /* U+6D9B CJK UNIFIED IDEOGRAPH-6D9B */
#define SJISLIT_TABLE_涜(f) f("\x93\xc0", 0x93c0u)  /* U+6D9C CJK UNIFIED IDEOGRAPH-6D9C */
#define SJISLIT_TABLE_涬(f) f("\xed\xe2", 0xede2u)  /* U+6DAC CJK UNIFIED IDEOGRAPH-6DAC */
#define SJISLIT_TABLE_涯(f) f("\x8a\x55", 0x8a55u)  /* U+6DAF CJK UNIFIED IDEOGRAPH-6DAF */
#define SJISLIT_TABLE_液(f) f("\x89\x74", 0x8974u)  /* U+6DB2 CJK UNIFIED IDEOGRAPH-6DB2 */
#define SJISLIT_TABLE_涵(f) f("\x9f\xbc", 0x9fbcu)  /* U+6DB5 CJK UNIFIED IDEOGRAPH-6DB5 */
#define SJISLIT_TABLE_涸(f) f("\x9f\xbf", 0x9fbfu)  /* U+6DB8 CJK UNIFIED IDEOGRAPH-6DB8 */
#define SJISLIT_TABLE_涼(f) f("\x97\xc1", 0x97c1u)  /* U+6DBC CJK UNIFIED IDEOGRAPH-6DBC */
#define SJISLIT_TABLE_淀(f) f("\x97\x84", 0x9784u)  /* U+6DC0 CJK UNIFIED IDEOGRAPH-6DC0 */
#define SJISLIT_TABLE_淅(f) f("\x9f\xc6", 0x9fc6u)  /* U+6DC5 CJK UNIFIED IDEOGRAPH-6DC5 */
#define SJISLIT_TABLE_淆(f) f("\x9f\xc0", 0x9fc0u)  /* U+6DC6 CJK UNIFIED IDEOGRAPH-6DC6 */
#define SJISLIT_TABLE_淇(f) f("\x9f\xbd", 0x9fbdu)  /* U+6DC7 CJK UNIFIED IDEOGRAPH-6DC7 */
#define SJISLIT_TABLE_淋(f) f("\x97\xd2", 0x97d2u)  /* U+6DCB CJK UNIFIED IDEOGRAPH-6DCB */
#define SJISLIT_TABLE_淌(f) f("\x9f\xc3", 0x9fc3u)  /* U+6DCC CJK UNIFIED IDEOGRAPH-6DCC */
#define SJISLIT_TABLE_淏(f) f("\xed\xe3", 0xede3u)  /* U+6DCF CJK UNIFIED IDEOGRAPH-6DCF */
#define SJISLIT_TABLE_淑(f) f("\x8f\x69", 0x8f69u)  /* U+6DD1 CJK UNIFIED IDEOGRAPH-6DD1 */
#define SJISLIT_TABLE_淒(f) f("\x9f\xc5", 0x9fc5u)  /* U+6DD2 CJK UNIFIED IDEOGRAPH-6DD2 */
#define SJISLIT_TABLE_淕(f) f("\x9f\xca", 0x9fcau)  /* U+6DD5 CJK UNIFIED IDEOGRAPH-6DD5 */
#define SJISLIT_TABLE_淘(f) f("\x93\x91", 0x9391u)  /* U+6DD8 CJK UNIFIED IDEOGRAPH-6DD8 */
#define SJISLIT_TABLE_淙(f) f("\x9f\xc8", 0x9fc8u)  /* U+6DD9 CJK UNIFIED IDEOGRAPH-6DD9 */
#define SJISLIT_TABLE_淞(f) f("\x9f\xc2", 0x9fc2u)  /* U+6DDE CJK UNIFIED IDEOGRAPH-6DDE */
#define SJISLIT_TABLE_淡(f) f("\x92\x57", 0x9257u)  /* U+6DE1 CJK UNIFIED IDEOGRAPH-6DE1 */
#define SJISLIT_TABLE_淤(f) f("\x9f\xc9", 0x9fc9u)  /* U+6DE4 CJK UNIFIED IDEOGRAPH-6DE4 */
#define SJISLIT_TABLE_淦(f) f("\x9f\xbe", 0x9fbeu)  /* U+6DE6 CJK UNIFIED IDEOGRAPH-6DE6 */
#define SJISLIT_TABLE_淨(f) f("\x9f\xc4", 0x9fc4u)  /* U+6DE8 CJK UNIFIED IDEOGRAPH-6DE8 */
#define SJISLIT_TABLE_淪(f) f("\x9f\xcb", 0x9fcbu)  /* U+6DEA CJK UNIFIED IDEOGRAPH-6DEA */
#define SJISLIT_TABLE_淫(f) f("\x88\xfa", 0x88fau)  /* U+6DEB CJK UNIFIED IDEOGRAPH-6DEB */
#define SJISLIT_TABLE_淬(f) f("\x9f\xc1", 0x9fc1u)  /* U+6DEC CJK UNIFIED IDEOGRAPH-6DEC */
#define SJISLIT_TABLE_淮(f) f("\x9f\xcc", 0x9fccu)  /* U+6DEE CJK UNIFIED IDEOGRAPH-6DEE */
#define SJISLIT_TABLE_深(f) f("\x90\x5b", 0x905bu)  /* U+6DF1 CJK UNIFIED IDEOGRAPH-6DF1 */
#define SJISLIT_TABLE_淲(f) f("\xed\xe5", 0xede5u)  /* U+6DF2 CJK UNIFIED IDEOGRAPH-6DF2 */
#define SJISLIT_TABLE_淳(f) f("\x8f\x7e", 0x8f7eu)  /* U+6DF3 CJK UNIFIED IDEOGRAPH-6DF3 */
#define SJISLIT_TABLE_淵(f) f("\x95\xa3", 0x95a3u)  /* U+6DF5 CJK UNIFIED IDEOGRAPH-6DF5 */
#define SJISLIT_TABLE_混(f) f("\x8d\xac", 0x8dacu)  /* U+6DF7 CJK UNIFIED IDEOGRAPH-6DF7 */
#define SJISLIT_TABLE_淸(f) f("\xed\xe4", 0xede4u)  /* U+6DF8 CJK UNIFIED IDEOGRAPH-6DF8 */
#define SJISLIT_TABLE_淹(f) f("\x9f\xb9", 0x9fb9u)  /* U+6DF9 CJK UNIFIED IDEOGRAPH-6DF9 */
#define SJISLIT_TABLE_淺(f) f("\x9f\xc7", 0x9fc7u)  /* U+6DFA CJK UNIFIED IDEOGRAPH-6DFA */
#define SJISLIT_TABLE_添(f) f("\x93\x59", 0x9359u)  /* U+6DFB CJK UNIFIED IDEOGRAPH-6DFB */
#define SJISLIT_TABLE_淼(f) f("\xed\xe6", 0xede6u)  /* U+6DFC CJK UNIFIED IDEOGRAPH-6DFC */
#define SJISLIT_TABLE_清(f) f("\x90\xb4", 0x90b4u)  /* U+6E05 CJK UNIFIED IDEOGRAPH-6E05 */
#define SJISLIT_TABLE_渇(f) f("\x8a\x89", 0x8a89u)  /* U+6E07 CJK UNIFIED IDEOGRAPH-6E07 */
#define SJISLIT_TABLE_済(f) f("\x8d\xcf", 0x8dcfu)  /* U+6E08 CJK UNIFIED IDEOGRAPH-6E08 */
#define SJISLIT_TABLE_渉(f) f("\x8f\xc2", 0x8fc2u)  /* U+6E09 CJK UNIFIED IDEOGRAPH-6E09 */
#define SJISLIT_TABLE_渊(f) f("\x9f\xbb", 0x9fbbu)  /* U+6E0A CJK UNIFIED IDEOGRAPH-6E0A */
#define SJISLIT_TABLE_渋(f) f("\x8f\x61", 0x8f61u)  /* U+6E0B CJK UNIFIED IDEOGRAPH-6E0B */
#define SJISLIT_TABLE_渓(f) f("\x8c\x6b", 0x8c6bu)  /* U+6E13 CJK UNIFIED IDEOGRAPH-6E13 */
#define SJISLIT_TABLE_渕(f) f("\x9f\xba", 0x9fbau)  /* U+6E15 CJK UNIFIED IDEOGRAPH-6E15 */
#define SJISLIT_TABLE_渙(f) f("\x9f\xd0", 0x9fd0u)  /* U+6E19 CJK UNIFIED IDEOGRAPH-6E19 */
#define SJISLIT_TABLE_渚(f) f("\x8f\x8d", 0x8f8du)  /* U+6E1A CJK UNIFIED IDEOGRAPH-6E1A */
#define SJISLIT_TABLE_減(f) f("\x8c\xb8", 0x8cb8u)  /* U+6E1B CJK UNIFIED IDEOGRAPH-6E1B */
#define SJISLIT_TABLE_渝(f) f("\x9f\xdf", 0x9fdfu)  /* U+6E1D CJK UNIFIED IDEOGRAPH-6E1D */
#define SJISLIT_TABLE_渟(f) f("\x9f\xd9", 0x9fd9u)  /* U+6E1F CJK UNIFIED IDEOGRAPH-6E1F */
#define SJISLIT_TABLE_渠(f) f("\x8b\x94", 0x8b94u)  /* U+6E20 CJK UNIFIED IDEOGRAPH-6E20 */
#define SJISLIT_TABLE_渡(f) f("\x93\x6e", 0x936eu)  /* U+6E21 CJK UNIFIED IDEOGRAPH-6E21 */
#define SJISLIT_TABLE_渣(f) f("\x9f\xd4", 0x9fd4u)  /* U+6E23 CJK UNIFIED IDEOGRAPH-6E23 */
#define SJISLIT_TABLE_渤(f) f("\x9f\xdd", 0x9fddu)  /* U+6E24 CJK UNIFIED IDEOGRAPH-6E24 */
#define SJISLIT_TABLE_渥(f) f("\x88\xad", 0x88adu)  /* U+6E25 CJK UNIFIED IDEOGRAPH-6E25 */
#define SJISLIT_TABLE_渦(f) f("\x89\x51", 0x8951u)  /* U+6E26 CJK UNIFIED IDEOGRAPH-6E26 */
#define SJISLIT_TABLE_渧(f) f("\xed\xe9", 0xede9u)  /* U+6E27 CJK UNIFIED IDEOGRAPH-6E27 */
#define SJISLIT_TABLE_温(f) f("\x89\xb7", 0x89b7u)  /* U+6E29 CJK UNIFIED IDEOGRAPH-6E29 */
#define SJISLIT_TABLE_渫(f) f("\x9f\xd6", 0x9fd6u)  /* U+6E2B CJK UNIFIED IDEOGRAPH-6E2B */
#define SJISLIT_TABLE_測(f) f("\x91\xaa", 0x91aau)  /* U+6E2C CJK UNIFIED IDEOGRAPH-6E2C */
#define SJISLIT_TABLE_渭(f) f("\x9f\xcd", 0x9fcdu)  /* U+6E2D CJK UNIFIED IDEOGRAPH-6E2D */
#define SJISLIT_TABLE_渮(f) f("\x9f\xcf", 0x9fcfu)  /* U+6E2E CJK UNIFIED IDEOGRAPH-6E2E */
#define SJISLIT_TABLE_港(f) f("\x8d\x60", 0x8d60u)  /* U+6E2F CJK UNIFIED IDEOGRAPH-6E2F */
#define SJISLIT_TABLE_游(f) f("\x9f\xe0", 0x9fe0u)  /* U+6E38 CJK UNIFIED IDEOGRAPH-6E38 */
#define SJISLIT_TABLE_渹(f) f("\xed\xe7", 0xede7u)  /* U+6E39 CJK UNIFIED IDEOGRAPH-6E39 */
#define SJISLIT_TABLE_渺(f) f("\x9f\xdb", 0x9fdbu)  /* U+6E3A CJK UNIFIED IDEOGRAPH-6E3A */
#define SJISLIT_TABLE_渼(f) f("\xed\xea", 0xedeau)  /* U+6E3C CJK UNIFIED IDEOGRAPH-6E3C */
#define SJISLIT_TABLE_渾(f) f("\x9f\xd3", 0x9fd3u)  /* U+6E3E CJK UNIFIED IDEOGRAPH-6E3E */
#define SJISLIT_TABLE_湃(f) f("\x9f\xda", 0x9fdau)  /* U+6E43 CJK UNIFIED IDEOGRAPH-6E43 */
#define SJISLIT_TABLE_湊(f) f("\x96\xa9", 0x96a9u)  /* U+6E4A CJK UNIFIED IDEOGRAPH-6E4A */
#define SJISLIT_TABLE_湍(f) f("\x9f\xd8", 0x9fd8u)  /* U+6E4D CJK UNIFIED IDEOGRAPH-6E4D */
#define SJISLIT_TABLE_湎(f) f("\x9f\xdc", 0x9fdcu)  /* U+6E4E CJK UNIFIED IDEOGRAPH-6E4E */
#define SJISLIT_TABLE_湖(f) f("\x8c\xce", 0x8cceu)  /* U+6E56 CJK UNIFIED IDEOGRAPH-6E56 */
#define SJISLIT_TABLE_湘(f) f("\x8f\xc3", 0x8fc3u)  /* U+6E58 CJK UNIFIED IDEOGRAPH-6E58 */
#define SJISLIT_TABLE_湛(f) f("\x92\x58", 0x9258u)  /* U+6E5B CJK UNIFIED IDEOGRAPH-6E5B */
#define SJISLIT_TABLE_湜(f) f("\xed\xe8", 0xede8u)  /* U+6E5C CJK UNIFIED IDEOGRAPH-6E5C */
#define SJISLIT_TABLE_湟(f) f("\x9f\xd2", 0x9fd2u)  /* U+6E5F CJK UNIFIED IDEOGRAPH-6E5F */
#define SJISLIT_TABLE_湧(f) f("\x97\x4e", 0x974eu)  /* U+6E67 CJK UNIFIED IDEOGRAPH-6E67 */
#define SJISLIT_TABLE_湫(f) f("\x9f\xd5", 0x9fd5u)  /* U+6E6B CJK UNIFIED IDEOGRAPH-6E6B */
#define SJISLIT_TABLE_湮(f) f("\x9f\xce", 0x9fceu)  /* U+6E6E CJK UNIFIED IDEOGRAPH-6E6E */
#define SJISLIT_TABLE_湯(f) f("\x93\x92", 0x9392u)  /* U+6E6F CJK UNIFIED IDEOGRAPH-6E6F */
#define SJISLIT_TABLE_湲(f) f("\x9f\xd1", 0x9fd1u)  /* U+6E72 CJK UNIFIED IDEOGRAPH-6E72 */
#define SJISLIT_TABLE_湶(f) f("\x9f\xd7", 0x9fd7u)  /* U+6E76 CJK UNIFIED IDEOGRAPH-6E76 */
#define SJISLIT_TABLE_湾(f) f("\x98\x70", 0x9870u)  /* U+6E7E CJK UNIFIED IDEOGRAPH-6E7E */
#define SJISLIT_TABLE_湿(f) f("\x8e\xbc", 0x8ebcu)  /* U+6E7F CJK UNIFIED IDEOGRAPH-6E7F */
#define SJISLIT_TABLE_満(f) f("\x96\x9e", 0x969eu)  /* U+6E80 CJK UNIFIED IDEOGRAPH-6E80 */
#define SJISLIT_TABLE_溂(f) f("\x9f\xe1", 0x9fe1u)  /* U+6E82 CJK UNIFIED IDEOGRAPH-6E82 */
#define SJISLIT_TABLE_溌(f) f("\x94\xac", 0x94acu)  /* U+6E8C CJK UNIFIED IDEOGRAPH-6E8C */
#define SJISLIT_TABLE_溏(f) f("\x9f\xed", 0x9fedu)  /* U+6E8F CJK UNIFIED IDEOGRAPH-6E8F */
#define SJISLIT_TABLE_源(f) f("\x8c\xb9", 0x8cb9u)  /* U+6E90 CJK UNIFIED IDEOGRAPH-6E90 */
#define SJISLIT_TABLE_準(f) f("\x8f\x80", 0x8f80u)  /* U+6E96 CJK UNIFIED IDEOGRAPH-6E96 */
#define SJISLIT_TABLE_溘(f) f("\x9f\xe3", 0x9fe3u)  /* U+6E98 CJK UNIFIED IDEOGRAPH-6E98 */
#define SJISLIT_TABLE_溜(f) f("\x97\xad", 0x97adu)  /* U+6E9C CJK UNIFIED IDEOGRAPH-6E9C */
#define SJISLIT_TABLE_溝(f) f("\x8d\x61", 0x8d61u)  /* U+6E9D CJK UNIFIED IDEOGRAPH-6E9D */
#define SJISLIT_TABLE_溟(f) f("\x9f\xf0", 0x9ff0u)  /* U+6E9F CJK UNIFIED IDEOGRAPH-6E9F */
#define SJISLIT_TABLE_溢(f) f("\x88\xec", 0x88ecu)  /* U+6EA2 CJK UNIFIED IDEOGRAPH-6EA2 */
#define SJISLIT_TABLE_溥(f) f("\x9f\xee", 0x9feeu)  /* U+6EA5 CJK UNIFIED IDEOGRAPH-6EA5 */
#define SJISLIT_TABLE_溪(f) f("\x9f\xe2", 0x9fe2u)  /* U+6EAA CJK UNIFIED IDEOGRAPH-6EAA */
#define SJISLIT_TABLE_溯(f) f("\x9f\xe8", 0x9fe8u)  /* U+6EAF CJK UNIFIED IDEOGRAPH-6EAF */
#define SJISLIT_TABLE_溲(f) f("\x9f\xea", 0x9feau)  /* U+6EB2 CJK UNIFIED IDEOGRAPH-6EB2 */
#define SJISLIT_TABLE_溶(f) f("\x97\x6e", 0x976eu)  /* U+6EB6 CJK UNIFIED IDEOGRAPH-6EB6 */
#define SJISLIT_TABLE_溷(f) f("\x9f\xe5", 0x9fe5u)  /* U+6EB7 CJK UNIFIED IDEOGRAPH-6EB7 */
#define SJISLIT_TABLE_溺(f) f("\x93\x4d", 0x934du)  /* U+6EBA CJK UNIFIED IDEOGRAPH-6EBA */
#define SJISLIT_TABLE_溽(f) f("\x9f\xe7", 0x9fe7u)  /* U+6EBD CJK UNIFIED IDEOGRAPH-6EBD */
#define SJISLIT_TABLE_溿(f) f("\xed\xeb", 0xedebu)  /* U+6EBF CJK UNIFIED IDEOGRAPH-6EBF */
#define SJISLIT_TABLE_滂(f) f("\x9f\xef", 0x9fefu)  /* U+6EC2 CJK UNIFIED IDEOGRAPH-6EC2 */
#define SJISLIT_TABLE_滄(f) f("\x9f\xe9", 0x9fe9u)  /* U+6EC4 CJK UNIFIED IDEOGRAPH-6EC4 */
#define SJISLIT_TABLE_滅(f) f("\x96\xc5", 0x96c5u)  /* U+6EC5 CJK UNIFIED IDEOGRAPH-6EC5 */
#define SJISLIT_TABLE_滉(f) f("\x9f\xe4", 0x9fe4u)  /* U+6EC9 CJK UNIFIED IDEOGRAPH-6EC9 */
#define SJISLIT_TABLE_滋(f) f("\x8e\xa0", 0x8ea0u)  /* U+6ECB CJK UNIFIED IDEOGRAPH-6ECB */
#define SJISLIT_TABLE_滌(f) f("\x9f\xfc", 0x9ffcu)  /* U+6ECC CJK UNIFIED IDEOGRAPH-6ECC */
#define SJISLIT_TABLE_滑(f) f("\x8a\x8a", 0x8a8au)  /* U+6ED1 CJK UNIFIED IDEOGRAPH-6ED1 */
#define SJISLIT_TABLE_滓(f) f("\x9f\xe6", 0x9fe6u)  /* U+6ED3 CJK UNIFIED IDEOGRAPH-6ED3 */
#define SJISLIT_TABLE_滔(f) f("\x9f\xeb", 0x9febu)  /* U+6ED4 CJK UNIFIED IDEOGRAPH-6ED4 */
#define SJISLIT_TABLE_滕(f) f("\x9f\xec", 0x9fecu)  /* U+6ED5 CJK UNIFIED IDEOGRAPH-6ED5 */
#define SJISLIT_TABLE_滝(f) f("\x91\xea", 0x91eau)  /* U+6EDD CJK UNIFIED IDEOGRAPH-6EDD */
#define SJISLIT_TABLE_滞(f) f("\x91\xd8", 0x91d8u)  /* U+6EDE CJK UNIFIED IDEOGRAPH-6EDE */
#define SJISLIT_TABLE_滬(f) f("\x9f\xf4", 0x9ff4u)  /* U+6EEC CJK UNIFIED IDEOGRAPH-6EEC */
#define SJISLIT_TABLE_滯(f) f("\x9f\xfa", 0x9ffau)  /* U+6EEF CJK UNIFIED IDEOGRAPH-6EEF */
#define SJISLIT_TABLE_滲(f) f("\x9f\xf8", 0x9ff8u)  /* U+6EF2 CJK UNIFIED IDEOGRAPH-6EF2 */
#define SJISLIT_TABLE_滴(f) f("\x93\x48", 0x9348u)  /* U+6EF4 CJK UNIFIED IDEOGRAPH-6EF4 */
#define SJISLIT_TABLE_滷(f) f("\xe0\x42", 0xe042u)  /* U+6EF7 CJK UNIFIED IDEOGRAPH-6EF7 */
#define SJISLIT_TABLE_滸(f) f("\x9f\xf5", 0x9ff5u)  /* U+6EF8 CJK UNIFIED IDEOGRAPH-6EF8 */
#define SJISLIT_TABLE_滾(f) f("\x9f\xf6", 0x9ff6u)  /* U+6EFE CJK UNIFIED IDEOGRAPH-6EFE */
#define SJISLIT_TABLE_滿(f) f("\x9f\xde", 0x9fdeu)  /* U+6EFF CJK UNIFIED IDEOGRAPH-6EFF */
#define SJISLIT_TABLE_漁(f) f("\x8b\x99", 0x8b99u)  /* U+6F01 CJK UNIFIED IDEOGRAPH-6F01 */
#define SJISLIT_TABLE_漂(f) f("\x95\x59", 0x9559u)  /* U+6F02 CJK UNIFIED IDEOGRAPH-6F02 */
#define SJISLIT_TABLE_漆(f) f("\x8e\xbd", 0x8ebdu)  /* U+6F06 CJK UNIFIED IDEOGRAPH-6F06 */
#define SJISLIT_TABLE_漉(f) f("\x8d\x97", 0x8d97u)  /* U+6F09 CJK UNIFIED IDEOGRAPH-6F09 */
#define SJISLIT_TABLE_漏(f) f("\x98\x52", 0x9852u)  /* U+6F0F CJK UNIFIED IDEOGRAPH-6F0F */
#define SJISLIT_TABLE_漑(f) f("\x9f\xf2", 0x9ff2u)  /* U+6F11 CJK UNIFIED IDEOGRAPH-6F11 */
#define SJISLIT_TABLE_漓(f) f("\xe0\x41", 0xe041u)  /* U+6F13 CJK UNIFIED IDEOGRAPH-6F13 */
#define SJISLIT_TABLE_演(f) f("\x89\x89", 0x8989u)  /* U+6F14 CJK UNIFIED IDEOGRAPH-6F14 */
#define SJISLIT_TABLE_漕(f) f("\x91\x86", 0x9186u)  /* U+6F15 CJK UNIFIED IDEOGRAPH-6F15 */
#define SJISLIT_TABLE_漠(f) f("\x94\x99", 0x9499u)  /* U+6F20 CJK UNIFIED IDEOGRAPH-6F20 */
#define SJISLIT_TABLE_漢(f) f("\x8a\xbf", 0x8abfu)  /* U+6F22 CJK UNIFIED IDEOGRAPH-6F22 */
#define SJISLIT_TABLE_漣(f) f("\x97\xf8", 0x97f8u)  /* U+6F23 CJK UNIFIED IDEOGRAPH-6F23 */
#define SJISLIT_TABLE_漫(f) f("\x96\x9f", 0x969fu)  /* U+6F2B CJK UNIFIED IDEOGRAPH-6F2B */
#define SJISLIT_TABLE_漬(f) f("\x92\xd0", 0x92d0u)  /* U+6F2C CJK UNIFIED IDEOGRAPH-6F2C */
#define SJISLIT_TABLE_漱(f) f("\x9f\xf9", 0x9ff9u)  /* U+6F31 CJK UNIFIED IDEOGRAPH-6F31 */
#define SJISLIT_TABLE_漲(f) f("\x9f\xfb", 0x9ffbu)  /* U+6F32 CJK UNIFIED IDEOGRAPH-6F32 */
#define SJISLIT_TABLE_漸(f) f("\x91\x51", 0x9151u)  /* U+6F38 CJK UNIFIED IDEOGRAPH-6F38 */
#define SJISLIT_TABLE_漾(f) f("\xe0\x40", 0xe040u)  /* U+6F3E CJK UNIFIED IDEOGRAPH-6F3E */
#define SJISLIT_TABLE_漿(f) f("\x9f\xf7", 0x9ff7u)  /* U+6F3F CJK UNIFIED IDEOGRAPH-6F3F */
#define SJISLIT_TABLE_潁(f) f("\x9f\xf1", 0x9ff1u)  /* U+6F41 CJK UNIFIED IDEOGRAPH-6F41 */
#define SJISLIT_TABLE_潅(f) f("\x8a\xc1", 0x8ac1u)  /* U+6F45 CJK UNIFIED IDEOGRAPH-6F45 */
#define SJISLIT_TABLE_潔(f) f("\x8c\x89", 0x8c89u)  /* U+6F54 CJK UNIFIED IDEOGRAPH-6F54 */
#define SJISLIT_TABLE_潘(f) f("\xe0\x4e", 0xe04eu)  /* U+6F58 CJK UNIFIED IDEOGRAPH-6F58 */
#define SJISLIT_TABLE_潛(f) f("\xe0\x49", 0xe049u)  /* U+6F5B CJK UNIFIED IDEOGRAPH-6F5B */
#define SJISLIT_TABLE_潜(f) f("\x90\xf6", 0x90f6u)  /* U+6F5C CJK UNIFIED IDEOGRAPH-6F5C */
#define SJISLIT_TABLE_潟(f) f("\x8a\x83", 0x8a83u)  /* U+6F5F CJK UNIFIED IDEOGRAPH-6F5F */
#define SJISLIT_TABLE_潤(f) f("\x8f\x81", 0x8f81u)  /* U+6F64 CJK UNIFIED IDEOGRAPH-6F64 */
#define SJISLIT_TABLE_潦(f) f("\xe0\x52", 0xe052u)  /* U+6F66 CJK UNIFIED IDEOGRAPH-6F66 */
#define SJISLIT_TABLE_潭(f) f("\xe0\x4b", 0xe04bu)  /* U+6F6D CJK UNIFIED IDEOGRAPH-6F6D */
#define SJISLIT_TABLE_潮(f) f("\x92\xaa", 0x92aau)  /* U+6F6E CJK UNIFIED IDEOGRAPH-6F6E */
#define SJISLIT_TABLE_潯(f) f("\xe0\x48", 0xe048u)  /* U+6F6F CJK UNIFIED IDEOGRAPH-6F6F */
#define SJISLIT_TABLE_潰(f) f("\x92\xd7", 0x92d7u)  /* U+6F70 CJK UNIFIED IDEOGRAPH-6F70 */
#define SJISLIT_TABLE_潴(f) f("\xe0\x6b", 0xe06bu)  /* U+6F74 CJK UNIFIED IDEOGRAPH-6F74 */
#define SJISLIT_TABLE_潸(f) f("\xe0\x45", 0xe045u)  /* U+6F78 CJK UNIFIED IDEOGRAPH-6F78 */
#define SJISLIT_TABLE_潺(f) f("\xe0\x44", 0xe044u)  /* U+6F7A CJK UNIFIED IDEOGRAPH-6F7A */
#define SJISLIT_TABLE_潼(f) f("\xe0\x4d", 0xe04du)  /* U+6F7C CJK UNIFIED IDEOGRAPH-6F7C */
#define SJISLIT_TABLE_澀(f) f("\xe0\x47", 0xe047u)  /* U+6F80 CJK UNIFIED IDEOGRAPH-6F80 */
#define SJISLIT_TABLE_澁(f) f("\xe0\x46", 0xe046u)  /* U+6F81 CJK UNIFIED IDEOGRAPH-6F81 */
#define SJISLIT_TABLE_澂(f) f("\xe0\x4c", 0xe04cu)  /* U+6F82 CJK UNIFIED IDEOGRAPH-6F82 */
#define SJISLIT_TABLE_澄(f) f("\x90\x9f", 0x909fu)  /* U+6F84 CJK UNIFIED IDEOGRAPH-6F84 */
#define SJISLIT_TABLE_澆(f) f("\xe0\x43", 0xe043u)  /* U+6F86 CJK UNIFIED IDEOGRAPH-6F86 */
#define SJISLIT_TABLE_澈(f) f("\xed\xec", 0xedecu)  /* U+6F88 CJK UNIFIED IDEOGRAPH-6F88 */
#define SJISLIT_TABLE_澎(f) f("\xe0\x4f", 0xe04fu)  /* U+6F8E CJK UNIFIED IDEOGRAPH-6F8E */
#define SJISLIT_TABLE_澑(f) f("\xe0\x50", 0xe050u)  /* U+6F91 CJK UNIFIED IDEOGRAPH-6F91 */
#define SJISLIT_TABLE_澗(f) f("\x8a\xc0", 0x8ac0u)  /* U+6F97 CJK UNIFIED IDEOGRAPH-6F97 */
#define SJISLIT_TABLE_澡(f) f("\xe0\x55", 0xe055u)  /* U+6FA1 CJK UNIFIED IDEOGRAPH-6FA1 */
#define SJISLIT_TABLE_澣(f) f("\xe0\x54", 0xe054u)  /* U+6FA3 CJK UNIFIED IDEOGRAPH-6FA3 */
#define SJISLIT_TABLE_澤(f) f("\xe0\x56", 0xe056u)  /* U+6FA4 CJK UNIFIED IDEOGRAPH-6FA4 */
#define SJISLIT_TABLE_澪(f) f("\xe0\x59", 0xe059u)  /* U+6FAA CJK UNIFIED IDEOGRAPH-6FAA */
#define SJISLIT_TABLE_澱(f) f("\x93\x62", 0x9362u)  /* U+6FB1 CJK UNIFIED IDEOGRAPH-6FB1 */
#define SJISLIT_TABLE_澳(f) f("\xe0\x53", 0xe053u)  /* U+6FB3 CJK UNIFIED IDEOGRAPH-6FB3 */
#define SJISLIT_TABLE_澵(f) f("\xed\xed", 0xededu)  /* U+6FB5 CJK UNIFIED IDEOGRAPH-6FB5 */
#define SJISLIT_TABLE_澹(f) f("\xe0\x57", 0xe057u)  /* U+6FB9 CJK UNIFIED IDEOGRAPH-6FB9 */
#define SJISLIT_TABLE_激(f) f("\x8c\x83", 0x8c83u)  /* U+6FC0 CJK UNIFIED IDEOGRAPH-6FC0 */
#define SJISLIT_TABLE_濁(f) f("\x91\xf7", 0x91f7u)  /* U+6FC1 CJK UNIFIED IDEOGRAPH-6FC1 */
#define SJISLIT_TABLE_濂(f) f("\xe0\x51", 0xe051u)  /* U+6FC2 CJK UNIFIED IDEOGRAPH-6FC2 */
#define SJISLIT_TABLE_濃(f) f("\x94\x5a", 0x945au)  /* U+6FC3 CJK UNIFIED IDEOGRAPH-6FC3 */
#define SJISLIT_TABLE_濆(f) f("\xe0\x58", 0xe058u)  /* U+6FC6 CJK UNIFIED IDEOGRAPH-6FC6 */
#define SJISLIT_TABLE_濔(f) f("\xe0\x5d", 0xe05du)  /* U+6FD4 CJK UNIFIED IDEOGRAPH-6FD4 */
#define SJISLIT_TABLE_濕(f) f("\xe0\x5b", 0xe05bu)  /* U+6FD5 CJK UNIFIED IDEOGRAPH-6FD5 */
#define SJISLIT_TABLE_濘(f) f("\xe0\x5e", 0xe05eu)  /* U+6FD8 CJK UNIFIED IDEOGRAPH-6FD8 */
#define SJISLIT_TABLE_濛(f) f("\xe0\x61", 0xe061u)  /* U+6FDB CJK UNIFIED IDEOGRAPH-6FDB */
#define SJISLIT_TABLE_濟(f) f("\xe0\x5a", 0xe05au)  /* U+6FDF CJK UNIFIED IDEOGRAPH-6FDF */
#define SJISLIT_TABLE_濠(f) f("\x8d\x8a", 0x8d8au)  /* U+6FE0 CJK UNIFIED IDEOGRAPH-6FE0 */
#define SJISLIT_TABLE_濡(f) f("\x94\x47", 0x9447u)  /* U+6FE1 CJK UNIFIED IDEOGRAPH-6FE1 */
#define SJISLIT_TABLE_濤(f) f("\x9f\xb7", 0x9fb7u)  /* U+6FE4 CJK UNIFIED IDEOGRAPH-6FE4 */
#define SJISLIT_TABLE_濫(f) f("\x97\x94", 0x9794u)  /* U+6FEB CJK UNIFIED IDEOGRAPH-6FEB */
#define SJISLIT_TABLE_濬(f) f("\xe0\x5c", 0xe05cu)  /* U+6FEC CJK UNIFIED IDEOGRAPH-6FEC */
#define SJISLIT_TABLE_濮(f) f("\xe0\x60", 0xe060u)  /* U+6FEE CJK UNIFIED IDEOGRAPH-6FEE */
#define SJISLIT_TABLE_濯(f) f("\x91\xf3", 0x91f3u)  /* U+6FEF CJK UNIFIED IDEOGRAPH-6FEF */
#define SJISLIT_TABLE_濱(f) f("\xe0\x5f", 0xe05fu)  /* U+6FF1 CJK UNIFIED IDEOGRAPH-6FF1 */
#define SJISLIT_TABLE_濳(f) f("\xe0\x4a", 0xe04au)  /* U+6FF3 CJK UNIFIED IDEOGRAPH-6FF3 */
#define SJISLIT_TABLE_濵(f) f("\xed\xee", 0xedeeu)  /* U+6FF5 CJK UNIFIED IDEOGRAPH-6FF5 */
#define SJISLIT_TABLE_濶(f) f("\xe8\x89", 0xe889u)  /* U+6FF6 CJK UNIFIED IDEOGRAPH-6FF6 */
#define SJISLIT_TABLE_濺(f) f("\xe0\x64", 0xe064u)  /* U+6FFA CJK UNIFIED IDEOGRAPH-6FFA */
#define SJISLIT_TABLE_濾(f) f("\xe0\x68", 0xe068u)  /* U+6FFE CJK UNIFIED IDEOGRAPH-6FFE */
#define SJISLIT_TABLE_瀁(f) f("\xe0\x66", 0xe066u)  /* U+7001 CJK UNIFIED IDEOGRAPH-7001 */
#define SJISLIT_TABLE_瀅(f) f("\xed\xef", 0xedefu)  /* U+7005 CJK UNIFIED IDEOGRAPH-7005 */
#define SJISLIT_TABLE_瀇(f) f("\xed\xf0", 0xedf0u)  /* U+7007 CJK UNIFIED IDEOGRAPH-7007 */
#define SJISLIT_TABLE_瀉(f) f("\xe0\x62", 0xe062u)  /* U+7009 CJK UNIFIED IDEOGRAPH-7009 */
#define SJISLIT_TABLE_瀋(f) f("\xe0\x63", 0xe063u)  /* U+700B CJK UNIFIED IDEOGRAPH-700B */
#define SJISLIT_TABLE_瀏(f) f("\xe0\x67", 0xe067u)  /* U+700F CJK UNIFIED IDEOGRAPH-700F */
#define SJISLIT_TABLE_瀑(f) f("\xe0\x65", 0xe065u)  /* U+7011 CJK UNIFIED IDEOGRAPH-7011 */
#define SJISLIT_TABLE_瀕(f) f("\x95\x6d", 0x956du)  /* U+7015 CJK UNIFIED IDEOGRAPH-7015 */
#define SJISLIT_TABLE_瀘(f) f("\xe0\x6d", 0xe06du)  /* U+7018 CJK UNIFIED IDEOGRAPH-7018 */
#define SJISLIT_TABLE_瀚(f) f("\xe0\x6a", 0xe06au)  /* U+701A CJK UNIFIED IDEOGRAPH-701A */
#define SJISLIT_TABLE_瀛(f) f("\xe0\x69", 0xe069u)  /* U+701B CJK UNIFIED IDEOGRAPH-701B */
#define SJISLIT_TABLE_瀝(f) f("\xe0\x6c", 0xe06cu)  /* U+701D CJK UNIFIED IDEOGRAPH-701D */
#define SJISLIT_TABLE_瀞(f) f("\x93\xd2", 0x93d2u)  /* U+701E CJK UNIFIED IDEOGRAPH-701E */
#define SJISLIT_TABLE_瀟(f) f("\xe0\x6e", 0xe06eu)  /* U+701F CJK UNIFIED IDEOGRAPH-701F */
#define SJISLIT_TABLE_瀦(f) f("\x92\x95", 0x9295u)  /* U+7026 CJK UNIFIED IDEOGRAPH-7026 */
#define SJISLIT_TABLE_瀧(f) f("\x91\xeb", 0x91ebu)  /* U+7027 CJK UNIFIED IDEOGRAPH-7027 */
#define SJISLIT_TABLE_瀨(f) f("\xed\xf1", 0xedf1u)  /* U+7028 CJK UNIFIED IDEOGRAPH-7028 */
#define SJISLIT_TABLE_瀬(f) f("\x90\xa3", 0x90a3u)  /* U+702C CJK UNIFIED IDEOGRAPH-702C */
#define SJISLIT_TABLE_瀰(f) f("\xe0\x6f", 0xe06fu)  /* U+7030 CJK UNIFIED IDEOGRAPH-7030 */
#define SJISLIT_TABLE_瀲(f) f("\xe0\x71", 0xe071u)  /* U+7032 CJK UNIFIED IDEOGRAPH-7032 */
#define SJISLIT_TABLE_瀾(f) f("\xe0\x70", 0xe070u)  /* U+703E CJK UNIFIED IDEOGRAPH-703E */
#define SJISLIT_TABLE_灌(f) f("\x9f\xf3", 0x9ff3u)  /* U+704C CJK UNIFIED IDEOGRAPH-704C */
#define SJISLIT_TABLE_灑(f) f("\xe0\x72", 0xe072u)  /* U+7051 CJK UNIFIED IDEOGRAPH-7051 */
#define SJISLIT_TABLE_灘(f) f("\x93\xe5", 0x93e5u)  /* U+7058 CJK UNIFIED IDEOGRAPH-7058 */
#define SJISLIT_TABLE_灣(f) f("\xe0\x73", 0xe073u)  /* U+7063 CJK UNIFIED IDEOGRAPH-7063 */
#define SJISLIT_TABLE_火(f) f("\x89\xce", 0x89ceu)  /* U+706B CJK UNIFIED IDEOGRAPH-706B */
#define SJISLIT_TABLE_灯(f) f("\x93\x94", 0x9394u)  /* U+706F CJK UNIFIED IDEOGRAPH-706F */
#define SJISLIT_TABLE_灰(f) f("\x8a\x44", 0x8a44u)  /* U+7070 CJK UNIFIED IDEOGRAPH-7070 */
#define SJISLIT_TABLE_灸(f) f("\x8b\x84", 0x8b84u)  /* U+7078 CJK UNIFIED IDEOGRAPH-7078 */
#define SJISLIT_TABLE_灼(f) f("\x8e\xdc", 0x8edcu)  /* U+707C CJK UNIFIED IDEOGRAPH-707C */
#define SJISLIT_TABLE_災(f) f("\x8d\xd0", 0x8dd0u)  /* U+707D CJK UNIFIED IDEOGRAPH-707D */
#define SJISLIT_TABLE_炅(f) f("\xed\xf2", 0xedf2u)  /* U+7085 CJK UNIFIED IDEOGRAPH-7085 */
#define SJISLIT_TABLE_炉(f) f("\x98\x46", 0x9846u)  /* U+7089 CJK UNIFIED IDEOGRAPH-7089 */
#define SJISLIT_TABLE_炊(f) f("\x90\x86", 0x9086u)  /* U+708A CJK UNIFIED IDEOGRAPH-708A */
#define SJISLIT_TABLE_炎(f) f("\x89\x8a", 0x898au)  /* U+708E CJK UNIFIED IDEOGRAPH-708E */
#define SJISLIT_TABLE_炒(f) f("\xe0\x75", 0xe075u)  /* U+7092 CJK UNIFIED IDEOGRAPH-7092 */
#define SJISLIT_TABLE_炙(f) f("\xe0\x74", 0xe074u)  /* U+7099 CJK UNIFIED IDEOGRAPH-7099 */
#define SJISLIT_TABLE_炫(f) f("\xed\xf3", 0xedf3u)  /* U+70AB CJK UNIFIED IDEOGRAPH-70AB */
#define SJISLIT_TABLE_炬(f) f("\xe0\x78", 0xe078u)  /* U+70AC CJK UNIFIED IDEOGRAPH-70AC */
#define SJISLIT_TABLE_炭(f) f("\x92\x59", 0x9259u)  /* U+70AD CJK UNIFIED IDEOGRAPH-70AD */
#define SJISLIT_TABLE_炮(f) f("\xe0\x7b", 0xe07bu)  /* U+70AE CJK UNIFIED IDEOGRAPH-70AE */
#define SJISLIT_TABLE_炯(f) f("\xe0\x76", 0xe076u)  /* U+70AF CJK UNIFIED IDEOGRAPH-70AF */
#define SJISLIT_TABLE_炳(f) f("\xe0\x7a", 0xe07au)  /* U+70B3 CJK UNIFIED IDEOGRAPH-70B3 */
#define SJISLIT_TABLE_炸(f) f("\xe0\x79", 0xe079u)  /* U+70B8 CJK UNIFIED IDEOGRAPH-70B8 */
#define SJISLIT_TABLE_点(f) f("\x93\x5f", 0x935fu)  /* U+70B9 CJK UNIFIED IDEOGRAPH-70B9 */
#define SJISLIT_TABLE_為(f) f("\x88\xd7", 0x88d7u)  /* U+70BA CJK UNIFIED IDEOGRAPH-70BA */
#define SJISLIT_TABLE_炻(f) f("\xed\x46", 0xed46u)  /* U+70BB CJK UNIFIED IDEOGRAPH-70BB */
#define SJISLIT_TABLE_烈(f) f("\x97\xf3", 0x97f3u)  /* U+70C8 CJK UNIFIED IDEOGRAPH-70C8 */
#define SJISLIT_TABLE_烋(f) f("\xe0\x7d", 0xe07du)  /* U+70CB CJK UNIFIED IDEOGRAPH-70CB */
#define SJISLIT_TABLE_烏(f) f("\x89\x47", 0x8947u)  /* U+70CF CJK UNIFIED IDEOGRAPH-70CF */
#define SJISLIT_TABLE_烙(f) f("\xe0\x80", 0xe080u)  /* U+70D9 CJK UNIFIED IDEOGRAPH-70D9 */
#define SJISLIT_TABLE_烝(f) f("\xe0\x7e", 0xe07eu)  /* U+70DD CJK UNIFIED IDEOGRAPH-70DD */
#define SJISLIT_TABLE_烟(f) f("\xe0\x7c", 0xe07cu)  /* U+70DF CJK UNIFIED IDEOGRAPH-70DF */
#define SJISLIT_TABLE_烱(f) f("\xe0\x77", 0xe077u)  /* U+70F1 CJK UNIFIED IDEOGRAPH-70F1 */
#define SJISLIT_TABLE_烹(f) f("\x96\x42", 0x9642u)  /* U+70F9 CJK UNIFIED IDEOGRAPH-70F9 */
#define SJISLIT_TABLE_烽(f) f("\xe0\x82", 0xe082u)  /* U+70FD CJK UNIFIED IDEOGRAPH-70FD */
#define SJISLIT_TABLE_焄(f) f("\xed\xf5", 0xedf5u)  /* U+7104 CJK UNIFIED IDEOGRAPH-7104 */
#define SJISLIT_TABLE_焉(f) f("\xe0\x81", 0xe081u)  /* U+7109 CJK UNIFIED IDEOGRAPH-7109 */
#define SJISLIT_TABLE_焏(f) f("\xed\xf4", 0xedf4u)  /* U+710F CJK UNIFIED IDEOGRAPH-710F */
#define SJISLIT_TABLE_焔(f) f("\x89\x8b", 0x898bu)  /* U+7114 CJK UNIFIED IDEOGRAPH-7114 */
#define SJISLIT_TABLE_焙(f) f("\xe0\x84", 0xe084u)  /* U+7119 CJK UNIFIED IDEOGRAPH-7119 */
#define SJISLIT_TABLE_焚(f) f("\x95\xb0", 0x95b0u)  /* U+711A CJK UNIFIED IDEOGRAPH-711A */
#define SJISLIT_TABLE_焜(f) f("\xe0\x83", 0xe083u)  /* U+711C CJK UNIFIED IDEOGRAPH-711C */
#define SJISLIT_TABLE_無(f) f("\x96\xb3", 0x96b3u)  /* U+7121 CJK UNIFIED IDEOGRAPH-7121 */
#define SJISLIT_TABLE_焦(f) f("\x8f\xc5", 0x8fc5u)  /* U+7126 CJK UNIFIED IDEOGRAPH-7126 */
#define SJISLIT_TABLE_然(f) f("\x91\x52", 0x9152u)  /* U+7136 CJK UNIFIED IDEOGRAPH-7136 */
#define SJISLIT_TABLE_焼(f) f("\x8f\xc4", 0x8fc4u)  /* U+713C CJK UNIFIED IDEOGRAPH-713C */
#define SJISLIT_TABLE_煆(f) f("\xed\xf7", 0xedf7u)  /* U+7146 CJK UNIFIED IDEOGRAPH-7146 */
#define SJISLIT_TABLE_煇(f) f("\xed\xf8", 0xedf8u)  /* U+7147 CJK UNIFIED IDEOGRAPH-7147 */
#define SJISLIT_TABLE_煉(f) f("\x97\xf9", 0x97f9u)  /* U+7149 CJK UNIFIED IDEOGRAPH-7149 */
#define SJISLIT_TABLE_煌(f) f("\xe0\x8a", 0xe08au)  /* U+714C CJK UNIFIED IDEOGRAPH-714C */
#define SJISLIT_TABLE_煎(f) f("\x90\xf7", 0x90f7u)  /* U+714E CJK UNIFIED IDEOGRAPH-714E */
#define SJISLIT_TABLE_煕(f) f("\xe0\x86", 0xe086u)  /* U+7155 CJK UNIFIED IDEOGRAPH-7155 */
#define SJISLIT_TABLE_煖(f) f("\xe0\x8b", 0xe08bu)  /* U+7156 CJK UNIFIED IDEOGRAPH-7156 */
#define SJISLIT_TABLE_煙(f) f("\x89\x8c", 0x898cu)  /* U+7159 CJK UNIFIED IDEOGRAPH-7159 */
#define SJISLIT_TABLE_煜(f) f("\xed\xf6", 0xedf6u)  /* U+715C CJK UNIFIED IDEOGRAPH-715C */
#define SJISLIT_TABLE_煢(f) f("\xe0\x89", 0xe089u)  /* U+7162 CJK UNIFIED IDEOGRAPH-7162 */
#define SJISLIT_TABLE_煤(f) f("\x94\x81", 0x9481u)  /* U+7164 CJK UNIFIED IDEOGRAPH-7164 */
#define SJISLIT_TABLE_煥(f) f("\xe0\x85", 0xe085u)  /* U+7165 CJK UNIFIED IDEOGRAPH-7165 */
#define SJISLIT_TABLE_煦(f) f("\xe0\x88", 0xe088u)  /* U+7166 CJK UNIFIED IDEOGRAPH-7166 */
#define SJISLIT_TABLE_照(f) f("\x8f\xc6", 0x8fc6u)  /* U+7167 CJK UNIFIED IDEOGRAPH-7167 */
#define SJISLIT_TABLE_煩(f) f("\x94\xcf", 0x94cfu)  /* U+7169 CJK UNIFIED IDEOGRAPH-7169 */
#define SJISLIT_TABLE_煬(f) f("\xe0\x8c", 0xe08cu)  /* U+716C CJK UNIFIED IDEOGRAPH-716C */
#define SJISLIT_TABLE_煮(f) f("\x8e\xcf", 0x8ecfu)  /* U+716E CJK UNIFIED IDEOGRAPH-716E */
#define SJISLIT_TABLE_煽(f) f("\x90\xf8", 0x90f8u)  /* U+717D CJK UNIFIED IDEOGRAPH-717D */
#define SJISLIT_TABLE_熄(f) f("\xe0\x8f", 0xe08fu)  /* U+7184 CJK UNIFIED IDEOGRAPH-7184 */
#define SJISLIT_TABLE_熈(f) f("\xe0\x87", 0xe087u)  /* U+7188 CJK UNIFIED IDEOGRAPH-7188 */
#define SJISLIT_TABLE_熊(f) f("\x8c\x46", 0x8c46u)  /* U+718A CJK UNIFIED IDEOGRAPH-718A */
#define SJISLIT_TABLE_熏(f) f("\xe0\x8d", 0xe08du)  /* U+718F CJK UNIFIED IDEOGRAPH-718F */
#define SJISLIT_TABLE_熔(f) f("\x97\x6f", 0x976fu)  /* U+7194 CJK UNIFIED IDEOGRAPH-7194 */
#define SJISLIT_TABLE_熕(f) f("\xe0\x90", 0xe090u)  /* U+7195 CJK UNIFIED IDEOGRAPH-7195 */
#define SJISLIT_TABLE_熙(f) f("\xea\xa4", 0xeaa4u)  /* U+7199 CJK UNIFIED IDEOGRAPH-7199 */
#define SJISLIT_TABLE_熟(f) f("\x8f\x6e", 0x8f6eu)  /* U+719F CJK UNIFIED IDEOGRAPH-719F */
#define SJISLIT_TABLE_熨(f) f("\xe0\x91", 0xe091u)  /* U+71A8 CJK UNIFIED IDEOGRAPH-71A8 */
#define SJISLIT_TABLE_熬(f) f("\xe0\x92", 0xe092u)  /* U+71AC CJK UNIFIED IDEOGRAPH-71AC */
#define SJISLIT_TABLE_熱(f) f("\x94\x4d", 0x944du)  /* U+71B1 CJK UNIFIED IDEOGRAPH-71B1 */
#define SJISLIT_TABLE_熹(f) f("\xe0\x94", 0xe094u)  /* U+71B9 CJK UNIFIED IDEOGRAPH-71B9 */
#define SJISLIT_TABLE_熾(f) f("\xe0\x95", 0xe095u)  /* U+71BE CJK UNIFIED IDEOGRAPH-71BE */
#define SJISLIT_TABLE_燁(f) f("\xed\xfa", 0xedfau)  /* U+71C1 CJK UNIFIED IDEOGRAPH-71C1 */
#define SJISLIT_TABLE_燃(f) f("\x94\x52", 0x9452u)  /* U+71C3 CJK UNIFIED IDEOGRAPH-71C3 */
#define SJISLIT_TABLE_燈(f) f("\x93\x95", 0x9395u)  /* U+71C8 CJK UNIFIED IDEOGRAPH-71C8 */
#define SJISLIT_TABLE_燉(f) f("\xe0\x97", 0xe097u)  /* U+71C9 CJK UNIFIED IDEOGRAPH-71C9 */
#define SJISLIT_TABLE_燎(f) f("\xe0\x99", 0xe099u)  /* U+71CE CJK UNIFIED IDEOGRAPH-71CE */
#define SJISLIT_TABLE_燐(f) f("\x97\xd3", 0x97d3u)  /* U+71D0 CJK UNIFIED IDEOGRAPH-71D0 */
#define SJISLIT_TABLE_燒(f) f("\xe0\x96", 0xe096u)  /* U+71D2 CJK UNIFIED IDEOGRAPH-71D2 */
#define SJISLIT_TABLE_燔(f) f("\xe0\x98", 0xe098u)  /* U+71D4 CJK UNIFIED IDEOGRAPH-71D4 */
#define SJISLIT_TABLE_燕(f) f("\x89\x8d", 0x898du)  /* U+71D5 CJK UNIFIED IDEOGRAPH-71D5 */
#define SJISLIT_TABLE_燗(f) f("\xe0\x93", 0xe093u)  /* U+71D7 CJK UNIFIED IDEOGRAPH-71D7 */
#define SJISLIT_TABLE_營(f) f("\x9a\x7a", 0x9a7au)  /* U+71DF CJK UNIFIED IDEOGRAPH-71DF */
#define SJISLIT_TABLE_燠(f) f("\xe0\x9a", 0xe09au)  /* U+71E0 CJK UNIFIED IDEOGRAPH-71E0 */
#define SJISLIT_TABLE_燥(f) f("\x91\x87", 0x9187u)  /* U+71E5 CJK UNIFIED IDEOGRAPH-71E5 */
#define SJISLIT_TABLE_燦(f) f("\x8e\x57", 0x8e57u)  /* U+71E6 CJK UNIFIED IDEOGRAPH-71E6 */
#define SJISLIT_TABLE_燧(f) f("\xe0\x9c", 0xe09cu)  /* U+71E7 CJK UNIFIED IDEOGRAPH-71E7 */
#define SJISLIT_TABLE_燬(f) f("\xe0\x9b", 0xe09bu)  /* U+71EC CJK UNIFIED IDEOGRAPH-71EC */
#define SJISLIT_TABLE_燭(f) f("\x90\x43", 0x9043u)  /* U+71ED CJK UNIFIED IDEOGRAPH-71ED */
#define SJISLIT_TABLE_燮(f) f("\x99\xd7", 0x99d7u)  /* U+71EE CJK UNIFIED IDEOGRAPH-71EE */
#define SJISLIT_TABLE_燵(f) f("\xe0\x9d", 0xe09du)  /* U+71F5 CJK UNIFIED IDEOGRAPH-71F5 */
#define SJISLIT_TABLE_燹(f) f("\xe0\x9f", 0xe09fu)  /* U+71F9 CJK UNIFIED IDEOGRAPH-71F9 */
#define SJISLIT_TABLE_燻(f) f("\xe0\x8e", 0xe08eu)  /* U+71FB CJK UNIFIED IDEOGRAPH-71FB */
#define SJISLIT_TABLE_燼(f) f("\xe0\x9e", 0xe09eu)  /* U+71FC CJK UNIFIED IDEOGRAPH-71FC */
#define SJISLIT_TABLE_燾(f) f("\xed\xfb", 0xedfbu)  /* U+71FE CJK UNIFIED IDEOGRAPH-71FE */
#define SJISLIT_TABLE_燿(f) f("\xe0\xa0", 0xe0a0u)  /* U+71FF CJK UNIFIED IDEOGRAPH-71FF */
#define SJISLIT_TABLE_爆(f) f("\x94\x9a", 0x949au)  /* U+7206 CJK UNIFIED IDEOGRAPH-7206 */
#define SJISLIT_TABLE_爍(f) f("\xe0\xa1", 0xe0a1u)  /* U+720D CJK UNIFIED IDEOGRAPH-720D */
#define SJISLIT_TABLE_爐(f) f("\xe0\xa2", 0xe0a2u)  /* U+7210 CJK UNIFIED IDEOGRAPH-7210 */
#define SJISLIT_TABLE_爛(f) f("\xe0\xa3", 0xe0a3u)  /* U+721B CJK UNIFIED IDEOGRAPH-721B */
#define SJISLIT_TABLE_爨(f) f("\xe0\xa4", 0xe0a4u)  /* U+7228 CJK UNIFIED IDEOGRAPH-7228 */
#define SJISLIT_TABLE_爪(f) f("\x92\xdc", 0x92dcu)  /* U+722A CJK UNIFIED IDEOGRAPH-722A */
#define SJISLIT_TABLE_爬(f) f("\xe0\xa6", 0xe0a6u)  /* U+722C CJK UNIFIED IDEOGRAPH-722C */
#define SJISLIT_TABLE_爭(f) f("\xe0\xa5", 0xe0a5u)  /* U+722D CJK UNIFIED IDEOGRAPH-722D */
#define SJISLIT_TABLE_爰(f) f("\xe0\xa7", 0xe0a7u)  /* U+7230 CJK UNIFIED IDEOGRAPH-7230 */
#define SJISLIT_TABLE_爲(f) f("\xe0\xa8", 0xe0a8u)  /* U+7232 CJK UNIFIED IDEOGRAPH-7232 */
#define SJISLIT_TABLE_爵(f) f("\x8e\xdd", 0x8eddu)  /* U+7235 CJK UNIFIED IDEOGRAPH-7235 */
#define SJISLIT_TABLE_父(f) f("\x95\x83", 0x9583u)  /* U+7236 CJK UNIFIED IDEOGRAPH-7236 */
#define SJISLIT_TABLE_爺(f) f("\x96\xea", 0x96eau)  /* U+723A CJK UNIFIED IDEOGRAPH-723A */
#define SJISLIT_TABLE_爻(f) f("\xe0\xa9", 0xe0a9u)  /* U+723B CJK UNIFIED IDEOGRAPH-723B */
#define SJISLIT_TABLE_爼(f) f("\xe0\xaa", 0xe0aau)  /* U+723C CJK UNIFIED IDEOGRAPH-723C */
#define SJISLIT_TABLE_爽(f) f("\x91\x75", 0x9175u)  /* U+723D CJK UNIFIED IDEOGRAPH-723D */
#define SJISLIT_TABLE_爾(f) f("\x8e\xa2", 0x8ea2u)  /* U+723E CJK UNIFIED IDEOGRAPH-723E */
#define SJISLIT_TABLE_爿(f) f("\xe0\xab", 0xe0abu)  /* U+723F CJK UNIFIED IDEOGRAPH-723F */
#define SJISLIT_TABLE_牀(f) f("\xe0\xac", 0xe0acu)  /* U+7240 CJK UNIFIED IDEOGRAPH-7240 */
#define SJISLIT_TABLE_牆(f) f("\xe0\xad", 0xe0adu)  /* U+7246 CJK UNIFIED IDEOGRAPH-7246 */
#define SJISLIT_TABLE_片(f) f("\x95\xd0", 0x95d0u)  /* U+7247 CJK UNIFIED IDEOGRAPH-7247 */
#define SJISLIT_TABLE_版(f) f("\x94\xc5", 0x94c5u)  /* U+7248 CJK UNIFIED IDEOGRAPH-7248 */
#define SJISLIT_TABLE_牋(f) f("\xe0\xae", 0xe0aeu)  /* U+724B CJK UNIFIED IDEOGRAPH-724B */
#define SJISLIT_TABLE_牌(f) f("\x94\x76", 0x9476u)  /* U+724C CJK UNIFIED IDEOGRAPH-724C */
#define SJISLIT_TABLE_牒(f) f("\x92\xab", 0x92abu)  /* U+7252 CJK UNIFIED IDEOGRAPH-7252 */
#define SJISLIT_TABLE_牘(f) f("\xe0\xaf", 0xe0afu)  /* U+7258 CJK UNIFIED IDEOGRAPH-7258 */
#define SJISLIT_TABLE_牙(f) f("\x89\xe5", 0x89e5u)  /* U+7259 CJK UNIFIED IDEOGRAPH-7259 */
#define SJISLIT_TABLE_牛(f) f("\x8b\x8d", 0x8b8du)  /* U+725B CJK UNIFIED IDEOGRAPH-725B */
#define SJISLIT_TABLE_牝(f) f("\x96\xc4", 0x96c4u)  /* U+725D CJK UNIFIED IDEOGRAPH-725D */
#define SJISLIT_TABLE_牟(f) f("\x96\xb4", 0x96b4u)  /* U+725F CJK UNIFIED IDEOGRAPH-725F */
#define SJISLIT_TABLE_牡(f) f("\x89\xb2", 0x89b2u)  /* U+7261 CJK UNIFIED IDEOGRAPH-7261 */
#define SJISLIT_TABLE_牢(f) f("\x98\x53", 0x9853u)  /* U+7262 CJK UNIFIED IDEOGRAPH-7262 */
#define SJISLIT_TABLE_牧(f) f("\x96\x71", 0x9671u)  /* U+7267 CJK UNIFIED IDEOGRAPH-7267 */
#define SJISLIT_TABLE_物(f) f("\x95\xa8", 0x95a8u)  /* U+7269 CJK UNIFIED IDEOGRAPH-7269 */
#define SJISLIT_TABLE_牲(f) f("\x90\xb5", 0x90b5u)  /* U+7272 CJK UNIFIED IDEOGRAPH-7272 */
#define SJISLIT_TABLE_牴(f) f("\xe0\xb0", 0xe0b0u)  /* U+7274 CJK UNIFIED IDEOGRAPH-7274 */
#define SJISLIT_TABLE_特(f) f("\x93\xc1", 0x93c1u)  /* U+7279 CJK UNIFIED IDEOGRAPH-7279 */
#define SJISLIT_TABLE_牽(f) f("\x8c\xa1", 0x8ca1u)  /* U+727D CJK UNIFIED IDEOGRAPH-727D */
#define SJISLIT_TABLE_牾(f) f("\xe0\xb1", 0xe0b1u)  /* U+727E CJK UNIFIED IDEOGRAPH-727E */
#define SJISLIT_TABLE_犀(f) f("\x8d\xd2", 0x8dd2u)  /* U+7280 CJK UNIFIED IDEOGRAPH-7280 */
#define SJISLIT_TABLE_犁(f) f("\xe0\xb3", 0xe0b3u)  /* U+7281 CJK UNIFIED IDEOGRAPH-7281 */
#define SJISLIT_TABLE_犂(f) f("\xe0\xb2", 0xe0b2u)  /* U+7282 CJK UNIFIED IDEOGRAPH-7282 */
#define SJISLIT_TABLE_犇(f) f("\xe0\xb4", 0xe0b4u)  /* U+7287 CJK UNIFIED IDEOGRAPH-7287 */
#define SJISLIT_TABLE_犒(f) f("\xe0\xb5", 0xe0b5u)  /* U+7292 CJK UNIFIED IDEOGRAPH-7292 */
#define SJISLIT_TABLE_犖(f) f("\xe0\xb6", 0xe0b6u)  /* U+7296 CJK UNIFIED IDEOGRAPH-7296 */
#define SJISLIT_TABLE_犠(f) f("\x8b\x5d", 0x8b5du)  /* U+72A0 CJK UNIFIED IDEOGRAPH-72A0 */
#define SJISLIT_TABLE_犢(f) f("\xe0\xb7", 0xe0b7u)  /* U+72A2 CJK UNIFIED IDEOGRAPH-72A2 */
#define SJISLIT_TABLE_犧(f) f("\xe0\xb8", 0xe0b8u)  /* U+72A7 CJK UNIFIED IDEOGRAPH-72A7 */
#define SJISLIT_TABLE_犬(f) f("\x8c\xa2", 0x8ca2u)  /* U+72AC CJK UNIFIED IDEOGRAPH-72AC */
#define SJISLIT_TABLE_犯(f) f("\x94\xc6", 0x94c6u)  /* U+72AF CJK UNIFIED IDEOGRAPH-72AF */
#define SJISLIT_TABLE_犱(f) f("\xed\xfc", 0xedfcu)  /* U+72B1 CJK UNIFIED IDEOGRAPH-72B1 */
#define SJISLIT_TABLE_犲(f) f("\xe0\xba", 0xe0bau)  /* U+72B2 CJK UNIFIED IDEOGRAPH-72B2 */
#define SJISLIT_TABLE_状(f) f("\x8f\xf3", 0x8ff3u)  /* U+72B6 CJK UNIFIED IDEOGRAPH-72B6 */
#define SJISLIT_TABLE_犹(f) f("\xe0\xb9", 0xe0b9u)  /* U+72B9 CJK UNIFIED IDEOGRAPH-72B9 */
#define SJISLIT_TABLE_犾(f) f("\xee\x40", 0xee40u)  /* U+72BE CJK UNIFIED IDEOGRAPH-72BE */
#define SJISLIT_TABLE_狂(f) f("\x8b\xb6", 0x8bb6u)  /* U+72C2 CJK UNIFIED IDEOGRAPH-72C2 */
#define SJISLIT_TABLE_狃(f) f("\xe0\xbb", 0xe0bbu)  /* U+72C3 CJK UNIFIED IDEOGRAPH-72C3 */
#define SJISLIT_TABLE_狄(f) f("\xe0\xbd", 0xe0bdu)  /* U+72C4 CJK UNIFIED IDEOGRAPH-72C4 */
#define SJISLIT_TABLE_狆(f) f("\xe0\xbc", 0xe0bcu)  /* U+72C6 CJK UNIFIED IDEOGRAPH-72C6 */
#define SJISLIT_TABLE_狎(f) f("\xe0\xbe", 0xe0beu)  /* U+72CE CJK UNIFIED IDEOGRAPH-72CE */
#define SJISLIT_TABLE_狐(f) f("\x8c\xcf", 0x8ccfu)  /* U+72D0 CJK UNIFIED IDEOGRAPH-72D0 */
#define SJISLIT_TABLE_狒(f) f("\xe0\xbf", 0xe0bfu)  /* U+72D2 CJK UNIFIED IDEOGRAPH-72D2 */
#define SJISLIT_TABLE_狗(f) f("\x8b\xe7", 0x8be7u)  /* U+72D7 CJK UNIFIED IDEOGRAPH-72D7 */
#define SJISLIT_TABLE_狙(f) f("\x91\x5f", 0x915fu)  /* U+72D9 CJK UNIFIED IDEOGRAPH-72D9 */
#define SJISLIT_TABLE_狛(f) f("\x8d\x9d", 0x8d9du)  /* U+72DB CJK UNIFIED IDEOGRAPH-72DB */
#define SJISLIT_TABLE_狠(f) f("\xe0\xc1", 0xe0c1u)  /* U+72E0 CJK UNIFIED IDEOGRAPH-72E0 */
#define SJISLIT_TABLE_狡(f) f("\xe0\xc2", 0xe0c2u)  /* U+72E1 CJK UNIFIED IDEOGRAPH-72E1 */
#define SJISLIT_TABLE_狢(f) f("\xe0\xc0", 0xe0c0u)  /* U+72E2 CJK UNIFIED IDEOGRAPH-72E2 */
#define SJISLIT_TABLE_狩(f) f("\x8e\xeb", 0x8eebu)  /* U+72E9 CJK UNIFIED IDEOGRAPH-72E9 */
#define SJISLIT_TABLE_独(f) f("\x93\xc6", 0x93c6u)  /* U+72EC CJK UNIFIED IDEOGRAPH-72EC */
#define SJISLIT_TABLE_狭(f) f("\x8b\xb7", 0x8bb7u)  /* U+72ED CJK UNIFIED IDEOGRAPH-72ED */
#define SJISLIT_TABLE_狷(f) f("\xe0\xc4", 0xe0c4u)  /* U+72F7 CJK UNIFIED IDEOGRAPH-72F7 */
#define SJISLIT_TABLE_狸(f) f("\x92\x4b", 0x924bu)  /* U+72F8 CJK UNIFIED IDEOGRAPH-72F8 */
#define SJISLIT_TABLE_狹(f) f("\xe0\xc3", 0xe0c3u)  /* U+72F9 CJK UNIFIED IDEOGRAPH-72F9 */
#define SJISLIT_TABLE_狼(f) f("\x98\x54", 0x9854u)  /* U+72FC CJK UNIFIED IDEOGRAPH-72FC */
#define SJISLIT_TABLE_狽(f) f("\x94\x82", 0x9482u)  /* U+72FD CJK UNIFIED IDEOGRAPH-72FD */
#define SJISLIT_TABLE_猊(f) f("\xe0\xc7", 0xe0c7u)  /* U+730A CJK UNIFIED IDEOGRAPH-730A */
#define SJISLIT_TABLE_猖(f) f("\xe0\xc9", 0xe0c9u)  /* U+7316 CJK UNIFIED IDEOGRAPH-7316 */
#define SJISLIT_TABLE_猗(f) f("\xe0\xc6", 0xe0c6u)  /* U+7317 CJK UNIFIED IDEOGRAPH-7317 */
#define SJISLIT_TABLE_猛(f) f("\x96\xd2", 0x96d2u)  /* U+731B CJK UNIFIED IDEOGRAPH-731B */
#define SJISLIT_TABLE_猜(f) f("\xe0\xc8", 0xe0c8u)  /* U+731C CJK UNIFIED IDEOGRAPH-731C */
#define SJISLIT_TABLE_猝(f) f("\xe0\xca", 0xe0cau)  /* U+731D CJK UNIFIED IDEOGRAPH-731D */
#define SJISLIT_TABLE_猟(f) f("\x97\xc2", 0x97c2u)  /* U+731F CJK UNIFIED IDEOGRAPH-731F */
#define SJISLIT_TABLE_猤(f) f("\xee\x41", 0xee41u)  /* U+7324 CJK UNIFIED IDEOGRAPH-7324 */
#define SJISLIT_TABLE_猥(f) f("\xe0\xce", 0xe0ceu)  /* U+7325 CJK UNIFIED IDEOGRAPH-7325 */
#define SJISLIT_TABLE_猩(f) f("\xe0\xcd", 0xe0cdu)  /* U+7329 CJK UNIFIED IDEOGRAPH-7329 */
#define SJISLIT_TABLE_猪(f) f("\x92\x96", 0x9296u)  /* U+732A CJK UNIFIED IDEOGRAPH-732A */
#define SJISLIT_TABLE_猫(f) f("\x94\x4c", 0x944cu)  /* U+732B CJK UNIFIED IDEOGRAPH-732B */
#define SJISLIT_TABLE_献(f) f("\x8c\xa3", 0x8ca3u)  /* U+732E CJK UNIFIED IDEOGRAPH-732E */
#define SJISLIT_TABLE_猯(f) f("\xe0\xcc", 0xe0ccu)  /* U+732F CJK UNIFIED IDEOGRAPH-732F */
#define SJISLIT_TABLE_猴(f) f("\xe0\xcb", 0xe0cbu)  /* U+7334 CJK UNIFIED IDEOGRAPH-7334 */
#define SJISLIT_TABLE_猶(f) f("\x97\x50", 0x9750u)  /* U+7336 CJK UNIFIED IDEOGRAPH-7336 */
#define SJISLIT_TABLE_猷(f) f("\x97\x51", 0x9751u)  /* U+7337 CJK UNIFIED IDEOGRAPH-7337 */
#define SJISLIT_TABLE_猾(f) f("\xe0\xcf", 0xe0cfu)  /* U+733E CJK UNIFIED IDEOGRAPH-733E */
#define SJISLIT_TABLE_猿(f) f("\x89\x8e", 0x898eu)  /* U+733F CJK UNIFIED IDEOGRAPH-733F */
#define SJISLIT_TABLE_獄(f) f("\x8d\x96", 0x8d96u)  /* U+7344 CJK UNIFIED IDEOGRAPH-7344 */
#define SJISLIT_TABLE_獅(f) f("\x8e\x82", 0x8e82u)  /* U+7345 CJK UNIFIED IDEOGRAPH-7345 */
#define SJISLIT_TABLE_獎(f) f("\xe0\xd0", 0xe0d0u)  /* U+734E CJK UNIFIED IDEOGRAPH-734E */
#define SJISLIT_TABLE_獏(f) f("\xe0\xd1", 0xe0d1u)  /* U+734F CJK UNIFIED IDEOGRAPH-734F */
#define SJISLIT_TABLE_獗(f) f("\xe0\xd3", 0xe0d3u)  /* U+7357 CJK UNIFIED IDEOGRAPH-7357 */
#define SJISLIT_TABLE_獣(f) f("\x8f\x62", 0x8f62u)  /* U+7363 CJK UNIFIED IDEOGRAPH-7363 */
#define SJISLIT_TABLE_獨(f) f("\xe0\xd5", 0xe0d5u)  /* U+7368 CJK UNIFIED IDEOGRAPH-7368 */
#define SJISLIT_TABLE_獪(f) f("\xe0\xd4", 0xe0d4u)  /* U+736A CJK UNIFIED IDEOGRAPH-736A */
#define SJISLIT_TABLE_獰(f) f("\xe0\xd6", 0xe0d6u)  /* U+7370 CJK UNIFIED IDEOGRAPH-7370 */
#define SJISLIT_TABLE_獲(f) f("\x8a\x6c", 0x8a6cu)  /* U+7372 CJK UNIFIED IDEOGRAPH-7372 */
#define SJISLIT_TABLE_獵(f) f("\xe0\xd8", 0xe0d8u)  /* U+7375 CJK UNIFIED IDEOGRAPH-7375 */
#define SJISLIT_TABLE_獷(f) f("\xee\x43", 0xee43u)  /* U+7377 CJK UNIFIED IDEOGRAPH-7377 */
#define SJISLIT_TABLE_獸(f) f("\xe0\xd7", 0xe0d7u)  /* U+7378 CJK UNIFIED IDEOGRAPH-7378 */
#define SJISLIT_TABLE_獺(f) f("\xe0\xda", 0xe0dau)  /* U+737A CJK UNIFIED IDEOGRAPH-737A */
#define SJISLIT_TABLE_獻(f) f("\xe0\xd9", 0xe0d9u)  /* U+737B CJK UNIFIED IDEOGRAPH-737B */
#define SJISLIT_TABLE_玄(f) f("\x8c\xba", 0x8cbau)  /* U+7384 CJK UNIFIED IDEOGRAPH-7384 */
#define SJISLIT_TABLE_率(f) f("\x97\xa6", 0x97a6u)  /* U+7387 CJK UNIFIED IDEOGRAPH-7387 */
#define SJISLIT_TABLE_玉(f) f("\x8b\xca", 0x8bcau)  /* U+7389 CJK UNIFIED IDEOGRAPH-7389 */
#define SJISLIT_TABLE_王(f) f("\x89\xa4", 0x89a4u)  /* U+738B CJK UNIFIED IDEOGRAPH-738B */
#define SJISLIT_TABLE_玖(f) f("\x8b\xe8", 0x8be8u)  /* U+7396 CJK UNIFIED IDEOGRAPH-7396 */
#define SJISLIT_TABLE_玩(f) f("\x8a\xdf", 0x8adfu)  /* U+73A9 CJK UNIFIED IDEOGRAPH-73A9 */
#define SJISLIT_TABLE_玲(f) f("\x97\xe6", 0x97e6u)  /* U+73B2 CJK UNIFIED IDEOGRAPH-73B2 */
#define SJISLIT_TABLE_玳(f) f("\xe0\xdc", 0xe0dcu)  /* U+73B3 CJK UNIFIED IDEOGRAPH-73B3 */
#define SJISLIT_TABLE_玻(f) f("\xe0\xde", 0xe0deu)  /* U+73BB CJK UNIFIED IDEOGRAPH-73BB */
#define SJISLIT_TABLE_玽(f) f("\xee\x44", 0xee44u)  /* U+73BD CJK UNIFIED IDEOGRAPH-73BD */
#define SJISLIT_TABLE_珀(f) f("\xe0\xdf", 0xe0dfu)  /* U+73C0 CJK UNIFIED IDEOGRAPH-73C0 */
#define SJISLIT_TABLE_珂(f) f("\x89\xcf", 0x89cfu)  /* U+73C2 CJK UNIFIED IDEOGRAPH-73C2 */
#define SJISLIT_TABLE_珈(f) f("\xe0\xdb", 0xe0dbu)  /* U+73C8 CJK UNIFIED IDEOGRAPH-73C8 */
#define SJISLIT_TABLE_珉(f) f("\xee\x45", 0xee45u)  /* U+73C9 CJK UNIFIED IDEOGRAPH-73C9 */
#define SJISLIT_TABLE_珊(f) f("\x8e\x58", 0x8e58u)  /* U+73CA CJK UNIFIED IDEOGRAPH-73CA */
#define SJISLIT_TABLE_珍(f) f("\x92\xbf", 0x92bfu)  /* U+73CD CJK UNIFIED IDEOGRAPH-73CD */
#define SJISLIT_TABLE_珎(f) f("\xe0\xdd", 0xe0ddu)  /* U+73CE CJK UNIFIED IDEOGRAPH-73CE */
#define SJISLIT_TABLE_珒(f) f("\xee\x48", 0xee48u)  /* U+73D2 CJK UNIFIED IDEOGRAPH-73D2 */
#define SJISLIT_TABLE_珖(f) f("\xee\x46", 0xee46u)  /* U+73D6 CJK UNIFIED IDEOGRAPH-73D6 */
#define SJISLIT_TABLE_珞(f) f("\xe0\xe2", 0xe0e2u)  /* U+73DE CJK UNIFIED IDEOGRAPH-73DE */
#define SJISLIT_TABLE_珠(f) f("\x8e\xec", 0x8eecu)  /* U+73E0 CJK UNIFIED IDEOGRAPH-73E0 */
#define SJISLIT_TABLE_珣(f) f("\xee\x47", 0xee47u)  /* U+73E3 CJK UNIFIED IDEOGRAPH-73E3 */
#define SJISLIT_TABLE_珥(f) f("\xe0\xe0", 0xe0e0u)  /* U+73E5 CJK UNIFIED IDEOGRAPH-73E5 */
#define SJISLIT_TABLE_珪(f) f("\x8c\x5d", 0x8c5du)  /* U+73EA CJK UNIFIED IDEOGRAPH-73EA */
#define SJISLIT_TABLE_班(f) f("\x94\xc7", 0x94c7u)  /* U+73ED CJK UNIFIED IDEOGRAPH-73ED */
#define SJISLIT_TABLE_珮(f) f("\xe0\xe1", 0xe0e1u)  /* U+73EE CJK UNIFIED IDEOGRAPH-73EE */
#define SJISLIT_TABLE_珱(f) f("\xe0\xfc", 0xe0fcu)  /* U+73F1 CJK UNIFIED IDEOGRAPH-73F1 */
#define SJISLIT_TABLE_珵(f) f("\xee\x4a", 0xee4au)  /* U+73F5 CJK UNIFIED IDEOGRAPH-73F5 */
#define SJISLIT_TABLE_珸(f) f("\xe0\xe7", 0xe0e7u)  /* U+73F8 CJK UNIFIED IDEOGRAPH-73F8 */
#define SJISLIT_TABLE_現(f) f("\x8c\xbb", 0x8cbbu)  /* U+73FE CJK UNIFIED IDEOGRAPH-73FE */
#define SJISLIT_TABLE_球(f) f("\x8b\x85", 0x8b85u)  /* U+7403 CJK UNIFIED IDEOGRAPH-7403 */
#define SJISLIT_TABLE_琅(f) f("\xe0\xe4", 0xe0e4u)  /* U+7405 CJK UNIFIED IDEOGRAPH-7405 */
#define SJISLIT_TABLE_理(f) f("\x97\x9d", 0x979du)  /* U+7406 CJK UNIFIED IDEOGRAPH-7406 */
#define SJISLIT_TABLE_琇(f) f("\xee\x49", 0xee49u)  /* U+7407 CJK UNIFIED IDEOGRAPH-7407 */
#define SJISLIT_TABLE_琉(f) f("\x97\xae", 0x97aeu)  /* U+7409 CJK UNIFIED IDEOGRAPH-7409 */
#define SJISLIT_TABLE_琢(f) f("\x91\xf4", 0x91f4u)  /* U+7422 CJK UNIFIED IDEOGRAPH-7422 */
#define SJISLIT_TABLE_琥(f) f("\xe0\xe6", 0xe0e6u)  /* U+7425 CJK UNIFIED IDEOGRAPH-7425 */
#define SJISLIT_TABLE_琦(f) f("\xee\x4b", 0xee4bu)  /* U+7426 CJK UNIFIED IDEOGRAPH-7426 */
#define SJISLIT_TABLE_琩(f) f("\xee\x4d", 0xee4du)  /* U+7429 CJK UNIFIED IDEOGRAPH-7429 */
#define SJISLIT_TABLE_琪(f) f("\xee\x4c", 0xee4cu)  /* U+742A CJK UNIFIED IDEOGRAPH-742A */
#define SJISLIT_TABLE_琮(f) f("\xee\x4e", 0xee4eu)  /* U+742E CJK UNIFIED IDEOGRAPH-742E */
#define SJISLIT_TABLE_琲(f) f("\xe0\xe8", 0xe0e8u)  /* U+7432 CJK UNIFIED IDEOGRAPH-7432 */
#define SJISLIT_TABLE_琳(f) f("\x97\xd4", 0x97d4u)  /* U+7433 CJK UNIFIED IDEOGRAPH-7433 */
#define SJISLIT_TABLE_琴(f) f("\x8b\xd5", 0x8bd5u)  /* U+7434 CJK UNIFIED IDEOGRAPH-7434 */
#define SJISLIT_TABLE_琵(f) f("\x94\xfa", 0x94fau)  /* U+7435 CJK UNIFIED IDEOGRAPH-7435 */
#define SJISLIT_TABLE_琶(f) f("\x94\x69", 0x9469u)  /* U+7436 CJK UNIFIED IDEOGRAPH-7436 */
#define SJISLIT_TABLE_琺(f) f("\xe0\xe9", 0xe0e9u)  /* U+743A CJK UNIFIED IDEOGRAPH-743A */
#define SJISLIT_TABLE_琿(f) f("\xe0\xeb", 0xe0ebu)  /* U+743F CJK UNIFIED IDEOGRAPH-743F */
#define SJISLIT_TABLE_瑁(f) f("\xe0\xee", 0xe0eeu)  /* U+7441 CJK UNIFIED IDEOGRAPH-7441 */
#define SJISLIT_TABLE_瑕(f) f("\xe0\xea", 0xe0eau)  /* U+7455 CJK UNIFIED IDEOGRAPH-7455 */
#define SJISLIT_TABLE_瑙(f) f("\xe0\xed", 0xe0edu)  /* U+7459 CJK UNIFIED IDEOGRAPH-7459 */
#define SJISLIT_TABLE_瑚(f) f("\x8c\xe8", 0x8ce8u)  /* U+745A CJK UNIFIED IDEOGRAPH-745A */
#define SJISLIT_TABLE_瑛(f) f("\x89\x6c", 0x896cu)  /* U+745B CJK UNIFIED IDEOGRAPH-745B */
#define SJISLIT_TABLE_瑜(f) f("\xe0\xef", 0xe0efu)  /* U+745C CJK UNIFIED IDEOGRAPH-745C */
#define SJISLIT_TABLE_瑞(f) f("\x90\x90", 0x9090u)  /* U+745E CJK UNIFIED IDEOGRAPH-745E */
#define SJISLIT_TABLE_瑟(f) f("\xe0\xec", 0xe0ecu)  /* U+745F CJK UNIFIED IDEOGRAPH-745F */
#define SJISLIT_TABLE_瑠(f) f("\x97\xda", 0x97dau)  /* U+7460 CJK UNIFIED IDEOGRAPH-7460 */
#define SJISLIT_TABLE_瑢(f) f("\xee\x4f", 0xee4fu)  /* U+7462 CJK UNIFIED IDEOGRAPH-7462 */
#define SJISLIT_TABLE_瑣(f) f("\xe0\xf2", 0xe0f2u)  /* U+7463 CJK UNIFIED IDEOGRAPH-7463 */
#define SJISLIT_TABLE_瑤(f) f("\xea\xa2", 0xeaa2u)  /* U+7464 CJK UNIFIED IDEOGRAPH-7464 */
#define SJISLIT_TABLE_瑩(f) f("\xe0\xf0", 0xe0f0u)  /* U+7469 CJK UNIFIED IDEOGRAPH-7469 */
#define SJISLIT_TABLE_瑪(f) f("\xe0\xf3", 0xe0f3u)  /* U+746A CJK UNIFIED IDEOGRAPH-746A */
#define SJISLIT_TABLE_瑯(f) f("\xe0\xe5", 0xe0e5u)  /* U+746F CJK UNIFIED IDEOGRAPH-746F */
#define SJISLIT_TABLE_瑰(f) f("\xe0\xf1", 0xe0f1u)  /* U+7470 CJK UNIFIED IDEOGRAPH-7470 */
#define SJISLIT_TABLE_瑳(f) f("\x8d\xba", 0x8dbau)  /* U+7473 CJK UNIFIED IDEOGRAPH-7473 */
#define SJISLIT_TABLE_瑶(f) f("\xe0\xf4", 0xe0f4u)  /* U+7476 CJK UNIFIED IDEOGRAPH-7476 */
#define SJISLIT_TABLE_瑾(f) f("\xe0\xf5", 0xe0f5u)  /* U+747E CJK UNIFIED IDEOGRAPH-747E */
#define SJISLIT_TABLE_璃(f) f("\x97\x9e", 0x979eu)  /* U+7483 CJK UNIFIED IDEOGRAPH-7483 */
#define SJISLIT_TABLE_璉(f) f("\xee\x50", 0xee50u)  /* U+7489 CJK UNIFIED IDEOGRAPH-7489 */
#define SJISLIT_TABLE_璋(f) f("\xe0\xf6", 0xe0f6u)  /* U+748B CJK UNIFIED IDEOGRAPH-748B */
#define SJISLIT_TABLE_璞(f) f("\xe0\xf7", 0xe0f7u)  /* U+749E CJK UNIFIED IDEOGRAPH-749E */
#define SJISLIT_TABLE_璟(f) f("\xee\x51", 0xee51u)  /* U+749F CJK UNIFIED IDEOGRAPH-749F */
#define SJISLIT_TABLE_璢(f) f("\xe0\xe3", 0xe0e3u)  /* U+74A2 CJK UNIFIED IDEOGRAPH-74A2 */
#define SJISLIT_TABLE_璧(f) f("\xe0\xf8", 0xe0f8u)  /* U+74A7 CJK UNIFIED IDEOGRAPH-74A7 */
#define SJISLIT_TABLE_環(f) f("\x8a\xc2", 0x8ac2u)  /* U+74B0 CJK UNIFIED IDEOGRAPH-74B0 */
#define SJISLIT_TABLE_璽(f) f("\x8e\xa3", 0x8ea3u)  /* U+74BD CJK UNIFIED IDEOGRAPH-74BD */
#define SJISLIT_TABLE_瓊(f) f("\xe0\xf9", 0xe0f9u)  /* U+74CA CJK UNIFIED IDEOGRAPH-74CA */
#define SJISLIT_TABLE_瓏(f) f("\xe0\xfa", 0xe0fau)  /* U+74CF CJK UNIFIED IDEOGRAPH-74CF */
#define SJISLIT_TABLE_瓔(f) f("\xe0\xfb", 0xe0fbu)  /* U+74D4 CJK UNIFIED IDEOGRAPH-74D4 */
#define SJISLIT_TABLE_瓜(f) f("\x89\x5a", 0x895au)  /* U+74DC CJK UNIFIED IDEOGRAPH-74DC */
#define SJISLIT_TABLE_瓠(f) f("\xe1\x40", 0xe140u)  /* U+74E0 CJK UNIFIED IDEOGRAPH-74E0 */
#define SJISLIT_TABLE_瓢(f) f("\x95\x5a", 0x955au)  /* U+74E2 CJK UNIFIED IDEOGRAPH-74E2 */
#define SJISLIT_TABLE_瓣(f) f("\xe1\x41", 0xe141u)  /* U+74E3 CJK UNIFIED IDEOGRAPH-74E3 */
#define SJISLIT_TABLE_瓦(f) f("\x8a\xa2", 0x8aa2u)  /* U+74E6 CJK UNIFIED IDEOGRAPH-74E6 */
#define SJISLIT_TABLE_瓧(f) f("\xe1\x42", 0xe142u)  /* U+74E7 CJK UNIFIED IDEOGRAPH-74E7 */
#define SJISLIT_TABLE_瓩(f) f("\xe1\x43", 0xe143u)  /* U+74E9 CJK UNIFIED IDEOGRAPH-74E9 */
#define SJISLIT_TABLE_瓮(f) f("\xe1\x44", 0xe144u)  /* U+74EE CJK UNIFIED IDEOGRAPH-74EE */
#define SJISLIT_TABLE_瓰(f) f("\xe1\x46", 0xe146u)  /* U+74F0 CJK UNIFIED IDEOGRAPH-74F0 */
#define SJISLIT_TABLE_瓱(f) f("\xe1\x47", 0xe147u)  /* U+74F1 CJK UNIFIED IDEOGRAPH-74F1 */
#define SJISLIT_TABLE_瓲(f) f("\xe1\x45", 0xe145u)  /* U+74F2 CJK UNIFIED IDEOGRAPH-74F2 */
#define SJISLIT_TABLE_瓶(f) f("\x95\x72", 0x9572u)  /* U+74F6 CJK UNIFIED IDEOGRAPH-74F6 */
#define SJISLIT_TABLE_瓷(f) f("\xe1\x49", 0xe149u)  /* U+74F7 CJK UNIFIED IDEOGRAPH-74F7 */
#define SJISLIT_TABLE_瓸(f) f("\xe1\x48", 0xe148u)  /* U+74F8 CJK UNIFIED IDEOGRAPH-74F8 */
#define SJISLIT_TABLE_甁(f) f("\xee\x52", 0xee52u)  /* U+7501 CJK UNIFIED IDEOGRAPH-7501 */
#define SJISLIT_TABLE_甃(f) f("\xe1\x4b", 0xe14bu)  /* U+7503 CJK UNIFIED IDEOGRAPH-7503 */
#define SJISLIT_TABLE_甄(f) f("\xe1\x4a", 0xe14au)  /* U+7504 CJK UNIFIED IDEOGRAPH-7504 */
#define SJISLIT_TABLE_甅(f) f("\xe1\x4c", 0xe14cu)  /* U+7505 CJK UNIFIED IDEOGRAPH-7505 */
#define SJISLIT_TABLE_甌(f) f("\xe1\x4d", 0xe14du)  /* U+750C CJK UNIFIED IDEOGRAPH-750C */
#define SJISLIT_TABLE_甍(f) f("\xe1\x4f", 0xe14fu)  /* U+750D CJK UNIFIED IDEOGRAPH-750D */
#define SJISLIT_TABLE_甎(f) f("\xe1\x4e", 0xe14eu)  /* U+750E CJK UNIFIED IDEOGRAPH-750E */
#define SJISLIT_TABLE_甑(f) f("\x8d\x99", 0x8d99u)  /* U+7511 CJK UNIFIED IDEOGRAPH-7511 */
#define SJISLIT_TABLE_甓(f) f("\xe1\x51", 0xe151u)  /* U+7513 CJK UNIFIED IDEOGRAPH-7513 */
#define SJISLIT_TABLE_甕(f) f("\xe1\x50", 0xe150u)  /* U+7515 CJK UNIFIED IDEOGRAPH-7515 */
#define SJISLIT_TABLE_甘(f) f("\x8a\xc3", 0x8ac3u)  /* U+7518 CJK UNIFIED IDEOGRAPH-7518 */
#define SJISLIT_TABLE_甚(f) f("\x90\x72", 0x9072u)  /* U+751A CJK UNIFIED IDEOGRAPH-751A */
#define SJISLIT_TABLE_甜(f) f("\x93\x5b", 0x935bu)  /* U+751C CJK UNIFIED IDEOGRAPH-751C */
#define SJISLIT_TABLE_甞(f) f("\xe1\x52", 0xe152u)  /* U+751E CJK UNIFIED IDEOGRAPH-751E */
#define SJISLIT_TABLE_生(f) f("\x90\xb6", 0x90b6u)  /* U+751F CJK UNIFIED IDEOGRAPH-751F */
#define SJISLIT_TABLE_産(f) f("\x8e\x59", 0x8e59u)  /* U+7523 CJK UNIFIED IDEOGRAPH-7523 */
#define SJISLIT_TABLE_甥(f) f("\x89\x99", 0x8999u)  /* U+7525 CJK UNIFIED IDEOGRAPH-7525 */
#define SJISLIT_TABLE_甦(f) f("\xe1\x53", 0xe153u)  /* U+7526 CJK UNIFIED IDEOGRAPH-7526 */
#define SJISLIT_TABLE_用(f) f("\x97\x70", 0x9770u)  /* U+7528 CJK UNIFIED IDEOGRAPH-7528 */
#define SJISLIT_TABLE_甫(f) f("\x95\xe1", 0x95e1u)  /* U+752B CJK UNIFIED IDEOGRAPH-752B */
#define SJISLIT_TABLE_甬(f) f("\xe1\x54", 0xe154u)  /* U+752C CJK UNIFIED IDEOGRAPH-752C */
#define SJISLIT_TABLE_甯(f) f("\xed\x8c", 0xed8cu)  /* U+752F CJK UNIFIED IDEOGRAPH-752F */
#define SJISLIT_TABLE_田(f) f("\x93\x63", 0x9363u)  /* U+7530 CJK UNIFIED IDEOGRAPH-7530 */
#define SJISLIT_TABLE_由(f) f("\x97\x52", 0x9752u)  /* U+7531 CJK UNIFIED IDEOGRAPH-7531 */
#define SJISLIT_TABLE_甲(f) f("\x8d\x62", 0x8d62u)  /* U+7532 CJK UNIFIED IDEOGRAPH-7532 */
#define SJISLIT_TABLE_申(f) f("\x90\x5c", 0x905cu)  /* U+7533 CJK UNIFIED IDEOGRAPH-7533 */
#define SJISLIT_TABLE_男(f) f("\x92\x6a", 0x926au)  /* U+7537 CJK UNIFIED IDEOGRAPH-7537 */
#define SJISLIT_TABLE_甸(f) f("\x99\xb2", 0x99b2u)  /* U+7538 CJK UNIFIED IDEOGRAPH-7538 */
#define SJISLIT_TABLE_町(f) f("\x92\xac", 0x92acu)  /* U+753A CJK UNIFIED IDEOGRAPH-753A */
#define SJISLIT_TABLE_画(f) f("\x89\xe6", 0x89e6u)  /* U+753B CJK UNIFIED IDEOGRAPH-753B */
#define SJISLIT_TABLE_甼(f) f("\xe1\x55", 0xe155u)  /* U+753C CJK UNIFIED IDEOGRAPH-753C */
#define SJISLIT_TABLE_畄(f) f("\xe1\x56", 0xe156u)  /* U+7544 CJK UNIFIED IDEOGRAPH-7544 */
#define SJISLIT_TABLE_畆(f) f("\xe1\x5b", 0xe15bu)  /* U+7546 CJK UNIFIED IDEOGRAPH-7546 */
#define SJISLIT_TABLE_畉(f) f("\xe1\x59", 0xe159u)  /* U+7549 CJK UNIFIED IDEOGRAPH-7549 */
#define SJISLIT_TABLE_畊(f) f("\xe1\x58", 0xe158u)  /* U+754A CJK UNIFIED IDEOGRAPH-754A */
#define SJISLIT_TABLE_畋(f) f("\x9d\xc0", 0x9dc0u)  /* U+754B CJK UNIFIED IDEOGRAPH-754B */
#define SJISLIT_TABLE_界(f) f("\x8a\x45", 0x8a45u)  /* U+754C CJK UNIFIED IDEOGRAPH-754C */
#define SJISLIT_TABLE_畍(f) f("\xe1\x57", 0xe157u)  /* U+754D CJK UNIFIED IDEOGRAPH-754D */
#define SJISLIT_TABLE_畏(f) f("\x88\xd8", 0x88d8u)  /* U+754F CJK UNIFIED IDEOGRAPH-754F */
#define SJISLIT_TABLE_畑(f) f("\x94\xa8", 0x94a8u)  /* U+7551 CJK UNIFIED IDEOGRAPH-7551 */
#define SJISLIT_TABLE_畔(f) f("\x94\xc8", 0x94c8u)  /* U+7554 CJK UNIFIED IDEOGRAPH-7554 */
#define SJISLIT_TABLE_留(f) f("\x97\xaf", 0x97afu)  /* U+7559 CJK UNIFIED IDEOGRAPH-7559 */
#define SJISLIT_TABLE_畚(f) f("\xe1\x5c", 0xe15cu)  /* U+755A CJK UNIFIED IDEOGRAPH-755A */
#define SJISLIT_TABLE_畛(f) f("\xe1\x5a", 0xe15au)  /* U+755B CJK UNIFIED IDEOGRAPH-755B */
#define SJISLIT_TABLE_畜(f) f("\x92\x7b", 0x927bu)  /* U+755C CJK UNIFIED IDEOGRAPH-755C */
#define SJISLIT_TABLE_畝(f) f("\x90\xa4", 0x90a4u)  /* U+755D CJK UNIFIED IDEOGRAPH-755D */
#define SJISLIT_TABLE_畠(f) f("\x94\xa9", 0x94a9u)  /* U+7560 CJK UNIFIED IDEOGRAPH-7560 */
#define SJISLIT_TABLE_畢(f) f("\x95\x4c", 0x954cu)  /* U+7562 CJK UNIFIED IDEOGRAPH-7562 */
#define SJISLIT_TABLE_畤(f) f("\xe1\x5e", 0xe15eu)  /* U+7564 CJK UNIFIED IDEOGRAPH-7564 */
#define SJISLIT_TABLE_略(f) f("\x97\xaa", 0x97aau)  /* U+7565 CJK UNIFIED IDEOGRAPH-7565 */
#define SJISLIT_TABLE_畦(f) f("\x8c\x6c", 0x8c6cu)  /* U+7566 CJK UNIFIED IDEOGRAPH-7566 */
#define SJISLIT_TABLE_畧(f) f("\xe1\x5f", 0xe15fu)  /* U+7567 CJK UNIFIED IDEOGRAPH-7567 */
#define SJISLIT_TABLE_畩(f) f("\xe1\x5d", 0xe15du)  /* U+7569 CJK UNIFIED IDEOGRAPH-7569 */
#define SJISLIT_TABLE_番(f) f("\x94\xd4", 0x94d4u)  /* U+756A CJK UNIFIED IDEOGRAPH-756A */
#define SJISLIT_TABLE_畫(f) f("\xe1\x60", 0xe160u)  /* U+756B CJK UNIFIED IDEOGRAPH-756B */
#define SJISLIT_TABLE_畭(f) f("\xe1\x61", 0xe161u)  /* U+756D CJK UNIFIED IDEOGRAPH-756D */
#define SJISLIT_TABLE_畯(f) f("\xee\x53", 0xee53u)  /* U+756F CJK UNIFIED IDEOGRAPH-756F */
#define SJISLIT_TABLE_異(f) f("\x88\xd9", 0x88d9u)  /* U+7570 CJK UNIFIED IDEOGRAPH-7570 */
#define SJISLIT_TABLE_畳(f) f("\x8f\xf4", 0x8ff4u)  /* U+7573 CJK UNIFIED IDEOGRAPH-7573 */
#define SJISLIT_TABLE_畴(f) f("\xe1\x66", 0xe166u)  /* U+7574 CJK UNIFIED IDEOGRAPH-7574 */
#define SJISLIT_TABLE_當(f) f("\xe1\x63", 0xe163u)  /* U+7576 CJK UNIFIED IDEOGRAPH-7576 */
#define SJISLIT_TABLE_畷(f) f("\x93\xeb", 0x93ebu)  /* U+7577 CJK UNIFIED IDEOGRAPH-7577 */
#define SJISLIT_TABLE_畸(f) f("\xe1\x62", 0xe162u)  /* U+7578 CJK UNIFIED IDEOGRAPH-7578 */
#define SJISLIT_TABLE_畿(f) f("\x8b\x45", 0x8b45u)  /* U+757F CJK UNIFIED IDEOGRAPH-757F */
#define SJISLIT_TABLE_疂(f) f("\xe1\x69", 0xe169u)  /* U+7582 CJK UNIFIED IDEOGRAPH-7582 */
#define SJISLIT_TABLE_疆(f) f("\xe1\x64", 0xe164u)  /* U+7586 CJK UNIFIED IDEOGRAPH-7586 */
#define SJISLIT_TABLE_疇(f) f("\xe1\x65", 0xe165u)  /* U+7587 CJK UNIFIED IDEOGRAPH-7587 */
#define SJISLIT_TABLE_疉(f) f("\xe1\x68", 0xe168u)  /* U+7589 CJK UNIFIED IDEOGRAPH-7589 */
#define SJISLIT_TABLE_疊(f) f("\xe1\x67", 0xe167u)  /* U+758A CJK UNIFIED IDEOGRAPH-758A */
#define SJISLIT_TABLE_疋(f) f("\x95\x44", 0x9544u)  /* U+758B CJK UNIFIED IDEOGRAPH-758B */
#define SJISLIT_TABLE_疎(f) f("\x91\x61", 0x9161u)  /* U+758E CJK UNIFIED IDEOGRAPH-758E */
#define SJISLIT_TABLE_疏(f) f("\x91\x60", 0x9160u)  /* U+758F CJK UNIFIED IDEOGRAPH-758F */
#define SJISLIT_TABLE_疑(f) f("\x8b\x5e", 0x8b5eu)  /* U+7591 CJK UNIFIED IDEOGRAPH-7591 */
#define SJISLIT_TABLE_疔(f) f("\xe1\x6a", 0xe16au)  /* U+7594 CJK UNIFIED IDEOGRAPH-7594 */
#define SJISLIT_TABLE_疚(f) f("\xe1\x6b", 0xe16bu)  /* U+759A CJK UNIFIED IDEOGRAPH-759A */
#define SJISLIT_TABLE_疝(f) f("\xe1\x6c", 0xe16cu)  /* U+759D CJK UNIFIED IDEOGRAPH-759D */
#define SJISLIT_TABLE_疣(f) f("\xe1\x6e", 0xe16eu)  /* U+75A3 CJK UNIFIED IDEOGRAPH-75A3 */
#define SJISLIT_TABLE_疥(f) f("\xe1\x6d", 0xe16du)  /* U+75A5 CJK UNIFIED IDEOGRAPH-75A5 */
#define SJISLIT_TABLE_疫(f) f("\x89\x75", 0x8975u)  /* U+75AB CJK UNIFIED IDEOGRAPH-75AB */
#define SJISLIT_TABLE_疱(f) f("\xe1\x76", 0xe176u)  /* U+75B1 CJK UNIFIED IDEOGRAPH-75B1 */
#define SJISLIT_TABLE_疲(f) f("\x94\xe6", 0x94e6u)  /* U+75B2 CJK UNIFIED IDEOGRAPH-75B2 */
#define SJISLIT_TABLE_疳(f) f("\xe1\x70", 0xe170u)  /* U+75B3 CJK UNIFIED IDEOGRAPH-75B3 */
#define SJISLIT_TABLE_疵(f) f("\xe1\x72", 0xe172u)  /* U+75B5 CJK UNIFIED IDEOGRAPH-75B5 */
#define SJISLIT_TABLE_疸(f) f("\xe1\x74", 0xe174u)  /* U+75B8 CJK UNIFIED IDEOGRAPH-75B8 */
#define SJISLIT_TABLE_疹(f) f("\x90\x5d", 0x905du)  /* U+75B9 CJK UNIFIED IDEOGRAPH-75B9 */
#define SJISLIT_TABLE_疼(f) f("\xe1\x75", 0xe175u)  /* U+75BC CJK UNIFIED IDEOGRAPH-75BC */
#define SJISLIT_TABLE_疽(f) f("\xe1\x73", 0xe173u)  /* U+75BD CJK UNIFIED IDEOGRAPH-75BD */
#define SJISLIT_TABLE_疾(f) f("\x8e\xbe", 0x8ebeu)  /* U+75BE CJK UNIFIED IDEOGRAPH-75BE */
#define SJISLIT_TABLE_痂(f) f("\xe1\x6f", 0xe16fu)  /* U+75C2 CJK UNIFIED IDEOGRAPH-75C2 */
#define SJISLIT_TABLE_痃(f) f("\xe1\x71", 0xe171u)  /* U+75C3 CJK UNIFIED IDEOGRAPH-75C3 */
#define SJISLIT_TABLE_病(f) f("\x95\x61", 0x9561u)  /* U+75C5 CJK UNIFIED IDEOGRAPH-75C5 */
#define SJISLIT_TABLE_症(f) f("\x8f\xc7", 0x8fc7u)  /* U+75C7 CJK UNIFIED IDEOGRAPH-75C7 */
#define SJISLIT_TABLE_痊(f) f("\xe1\x78", 0xe178u)  /* U+75CA CJK UNIFIED IDEOGRAPH-75CA */
#define SJISLIT_TABLE_痍(f) f("\xe1\x77", 0xe177u)  /* U+75CD CJK UNIFIED IDEOGRAPH-75CD */
#define SJISLIT_TABLE_痒(f) f("\xe1\x79", 0xe179u)  /* U+75D2 CJK UNIFIED IDEOGRAPH-75D2 */
#define SJISLIT_TABLE_痔(f) f("\x8e\xa4", 0x8ea4u)  /* U+75D4 CJK UNIFIED IDEOGRAPH-75D4 */
#define SJISLIT_TABLE_痕(f) f("\x8d\xad", 0x8dadu)  /* U+75D5 CJK UNIFIED IDEOGRAPH-75D5 */
#define SJISLIT_TABLE_痘(f) f("\x93\x97", 0x9397u)  /* U+75D8 CJK UNIFIED IDEOGRAPH-75D8 */
#define SJISLIT_TABLE_痙(f) f("\xe1\x7a", 0xe17au)  /* U+75D9 CJK UNIFIED IDEOGRAPH-75D9 */
#define SJISLIT_TABLE_痛(f) f("\x92\xc9", 0x92c9u)  /* U+75DB CJK UNIFIED IDEOGRAPH-75DB */
#define SJISLIT_TABLE_痞(f) f("\xe1\x7c", 0xe17cu)  /* U+75DE CJK UNIFIED IDEOGRAPH-75DE */
#define SJISLIT_TABLE_痢(f) f("\x97\x9f", 0x979fu)  /* U+75E2 CJK UNIFIED IDEOGRAPH-75E2 */
#define SJISLIT_TABLE_痣(f) f("\xe1\x7b", 0xe17bu)  /* U+75E3 CJK UNIFIED IDEOGRAPH-75E3 */
#define SJISLIT_TABLE_痩(f) f("\x91\x89", 0x9189u)  /* U+75E9 CJK UNIFIED IDEOGRAPH-75E9 */
#define SJISLIT_TABLE_痰(f) f("\xe1\x82", 0xe182u)  /* U+75F0 CJK UNIFIED IDEOGRAPH-75F0 */
#define SJISLIT_TABLE_痲(f) f("\xe1\x84", 0xe184u)  /* U+75F2 CJK UNIFIED IDEOGRAPH-75F2 */
#define SJISLIT_TABLE_痳(f) f("\xe1\x85", 0xe185u)  /* U+75F3 CJK UNIFIED IDEOGRAPH-75F3 */
#define SJISLIT_TABLE_痴(f) f("\x92\x73", 0x9273u)  /* U+75F4 CJK UNIFIED IDEOGRAPH-75F4 */
#define SJISLIT_TABLE_痺(f) f("\xe1\x83", 0xe183u)  /* U+75FA CJK UNIFIED IDEOGRAPH-75FA */
#define SJISLIT_TABLE_痼(f) f("\xe1\x80", 0xe180u)  /* U+75FC CJK UNIFIED IDEOGRAPH-75FC */
#define SJISLIT_TABLE_痾(f) f("\xe1\x7d", 0xe17du)  /* U+75FE CJK UNIFIED IDEOGRAPH-75FE */
#define SJISLIT_TABLE_痿(f) f("\xe1\x7e", 0xe17eu)  /* U+75FF CJK UNIFIED IDEOGRAPH-75FF */
#define SJISLIT_TABLE_瘁(f) f("\xe1\x81", 0xe181u)  /* U+7601 CJK UNIFIED IDEOGRAPH-7601 */
#define SJISLIT_TABLE_瘉(f) f("\xe1\x88", 0xe188u)  /* U+7609 CJK UNIFIED IDEOGRAPH-7609 */
#define SJISLIT_TABLE_瘋(f) f("\xe1\x86", 0xe186u)  /* U+760B CJK UNIFIED IDEOGRAPH-760B */
#define SJISLIT_TABLE_瘍(f) f("\xe1\x87", 0xe187u)  /* U+760D CJK UNIFIED IDEOGRAPH-760D */
#define SJISLIT_TABLE_瘟(f) f("\xe1\x89", 0xe189u)  /* U+761F CJK UNIFIED IDEOGRAPH-761F */
#define SJISLIT_TABLE_瘠(f) f("\xe1\x8b", 0xe18bu)  /* U+7620 CJK UNIFIED IDEOGRAPH-7620 */
#define SJISLIT_TABLE_瘡(f) f("\xe1\x8c", 0xe18cu)  /* U+7621 CJK UNIFIED IDEOGRAPH-7621 */
#define SJISLIT_TABLE_瘢(f) f("\xe1\x8d", 0xe18du)  /* U+7622 CJK UNIFIED IDEOGRAPH-7622 */
#define SJISLIT_TABLE_瘤(f) f("\xe1\x8e", 0xe18eu)  /* U+7624 CJK UNIFIED IDEOGRAPH-7624 */
#define SJISLIT_TABLE_瘧(f) f("\xe1\x8a", 0xe18au)  /* U+7627 CJK UNIFIED IDEOGRAPH-7627 */
#define SJISLIT_TABLE_瘰(f) f("\xe1\x90", 0xe190u)  /* U+7630 CJK UNIFIED IDEOGRAPH-7630 */
#define SJISLIT_TABLE_瘴(f) f("\xe1\x8f", 0xe18fu)  /* U+7634 CJK UNIFIED IDEOGRAPH-7634 */
#define SJISLIT_TABLE_瘻(f) f("\xe1\x91", 0xe191u)  /* U+763B CJK UNIFIED IDEOGRAPH-763B */
#define SJISLIT_TABLE_療(f) f("\x97\xc3", 0x97c3u)  /* U+7642 CJK UNIFIED IDEOGRAPH-7642 */
#define SJISLIT_TABLE_癆(f) f("\xe1\x94", 0xe194u)  /* U+7646 CJK UNIFIED IDEOGRAPH-7646 */
#define SJISLIT_TABLE_癇(f) f("\xe1\x92", 0xe192u)  /* U+7647 CJK UNIFIED IDEOGRAPH-7647 */
#define SJISLIT_TABLE_癈(f) f("\xe1\x93", 0xe193u)  /* U+7648 CJK UNIFIED IDEOGRAPH-7648 */
#define SJISLIT_TABLE_癌(f) f("\x8a\xe0", 0x8ae0u)  /* U+764C CJK UNIFIED IDEOGRAPH-764C */
#define SJISLIT_TABLE_癒(f) f("\x96\xfc", 0x96fcu)  /* U+7652 CJK UNIFIED IDEOGRAPH-7652 */
#define SJISLIT_TABLE_癖(f) f("\x95\xc8", 0x95c8u)  /* U+7656 CJK UNIFIED IDEOGRAPH-7656 */
#define SJISLIT_TABLE_癘(f) f("\xe1\x96", 0xe196u)  /* U+7658 CJK UNIFIED IDEOGRAPH-7658 */
#define SJISLIT_TABLE_癜(f) f("\xe1\x95", 0xe195u)  /* U+765C CJK UNIFIED IDEOGRAPH-765C */
#define SJISLIT_TABLE_癡(f) f("\xe1\x97", 0xe197u)  /* U+7661 CJK UNIFIED IDEOGRAPH-7661 */
#define SJISLIT_TABLE_癢(f) f("\xe1\x98", 0xe198u)  /* U+7662 CJK UNIFIED IDEOGRAPH-7662 */
#define SJISLIT_TABLE_癧(f) f("\xe1\x9c", 0xe19cu)  /* U+7667 CJK UNIFIED IDEOGRAPH-7667 */
#define SJISLIT_TABLE_癨(f) f("\xe1\x99", 0xe199u)  /* U+7668 CJK UNIFIED IDEOGRAPH-7668 */
#define SJISLIT_TABLE_癩(f) f("\xe1\x9a", 0xe19au)  /* U+7669 CJK UNIFIED IDEOGRAPH-7669 */
#define SJISLIT_TABLE_癪(f) f("\xe1\x9b", 0xe19bu)  /* U+766A CJK UNIFIED IDEOGRAPH-766A */
#define SJISLIT_TABLE_癬(f) f("\xe1\x9d", 0xe19du)  /* U+766C CJK UNIFIED IDEOGRAPH-766C */
#define SJISLIT_TABLE_癰(f) f("\xe1\x9e", 0xe19eu)  /* U+7670 CJK UNIFIED IDEOGRAPH-7670 */
#define SJISLIT_TABLE_癲(f) f("\xe1\x9f", 0xe19fu)  /* U+7672 CJK UNIFIED IDEOGRAPH-7672 */
#define SJISLIT_TABLE_癶(f) f("\xe1\xa0", 0xe1a0u)  /* U+7676 CJK UNIFIED IDEOGRAPH-7676 */
#define SJISLIT_TABLE_癸(f) f("\xe1\xa1", 0xe1a1u)  /* U+7678 CJK UNIFIED IDEOGRAPH-7678 */
#define SJISLIT_TABLE_発(f) f("\x94\xad", 0x94adu)  /* U+767A CJK UNIFIED IDEOGRAPH-767A */
#define SJISLIT_TABLE_登(f) f("\x93\x6f", 0x936fu)  /* U+767B CJK UNIFIED IDEOGRAPH-767B */
#define SJISLIT_TABLE_發(f) f("\xe1\xa2", 0xe1a2u)  /* U+767C CJK UNIFIED IDEOGRAPH-767C */
#define SJISLIT_TABLE_白(f) f("\x94\x92", 0x9492u)  /* U+767D CJK UNIFIED IDEOGRAPH-767D */
#define SJISLIT_TABLE_百(f) f("\x95\x53", 0x9553u)  /* U+767E CJK UNIFIED IDEOGRAPH-767E */
#define SJISLIT_TABLE_皀(f) f("\xe1\xa3", 0xe1a3u)  /* U+7680 CJK UNIFIED IDEOGRAPH-7680 */
#define SJISLIT_TABLE_皂(f) f("\xee\x54", 0xee54u)  /* U+7682 CJK UNIFIED IDEOGRAPH-7682 */
#define SJISLIT_TABLE_皃(f) f("\xe1\xa4", 0xe1a4u)  /* U+7683 CJK UNIFIED IDEOGRAPH-7683 */
#define SJISLIT_TABLE_的(f) f("\x93\x49", 0x9349u)  /* U+7684 CJK UNIFIED IDEOGRAPH-7684 */
#define SJISLIT_TABLE_皆(f) f("\x8a\x46", 0x8a46u)  /* U+7686 CJK UNIFIED IDEOGRAPH-7686 */
#define SJISLIT_TABLE_皇(f) f("\x8d\x63", 0x8d63u)  /* U+7687 CJK UNIFIED IDEOGRAPH-7687 */
#define SJISLIT_TABLE_皈(f) f("\xe1\xa5", 0xe1a5u)  /* U+7688 CJK UNIFIED IDEOGRAPH-7688 */
#define SJISLIT_TABLE_皋(f) f("\xe1\xa6", 0xe1a6u)  /* U+768B CJK UNIFIED IDEOGRAPH-768B */
#define SJISLIT_TABLE_皎(f) f("\xe1\xa7", 0xe1a7u)  /* U+768E CJK UNIFIED IDEOGRAPH-768E */
#define SJISLIT_TABLE_皐(f) f("\x8e\x48", 0x8e48u)  /* U+7690 CJK UNIFIED IDEOGRAPH-7690 */
#define SJISLIT_TABLE_皓(f) f("\xe1\xa9", 0xe1a9u)  /* U+7693 CJK UNIFIED IDEOGRAPH-7693 */
#define SJISLIT_TABLE_皖(f) f("\xe1\xa8", 0xe1a8u)  /* U+7696 CJK UNIFIED IDEOGRAPH-7696 */
#define SJISLIT_TABLE_皙(f) f("\xe1\xaa", 0xe1aau)  /* U+7699 CJK UNIFIED IDEOGRAPH-7699 */
#define SJISLIT_TABLE_皚(f) f("\xe1\xab", 0xe1abu)  /* U+769A CJK UNIFIED IDEOGRAPH-769A */
#define SJISLIT_TABLE_皛(f) f("\xee\x57", 0xee57u)  /* U+769B CJK UNIFIED IDEOGRAPH-769B */
#define SJISLIT_TABLE_皜(f) f("\xee\x55", 0xee55u)  /* U+769C CJK UNIFIED IDEOGRAPH-769C */
#define SJISLIT_TABLE_皞(f) f("\xee\x56", 0xee56u)  /* U+769E CJK UNIFIED IDEOGRAPH-769E */
#define SJISLIT_TABLE_皦(f) f("\xee\x58", 0xee58u)  /* U+76A6 CJK UNIFIED IDEOGRAPH-76A6 */
#define SJISLIT_TABLE_皮(f) f("\x94\xe7", 0x94e7u)  /* U+76AE CJK UNIFIED IDEOGRAPH-76AE */
#define SJISLIT_TABLE_皰(f) f("\xe1\xac", 0xe1acu)  /* U+76B0 CJK UNIFIED IDEOGRAPH-76B0 */
#define SJISLIT_TABLE_皴(f) f("\xe1\xad", 0xe1adu)  /* U+76B4 CJK UNIFIED IDEOGRAPH-76B4 */
#define SJISLIT_TABLE_皷(f) f("\xea\x89", 0xea89u)  /* U+76B7 CJK UNIFIED IDEOGRAPH-76B7 */
#define SJISLIT_TABLE_皸(f) f("\xe1\xae", 0xe1aeu)  /* U+76B8 CJK UNIFIED IDEOGRAPH-76B8 */
#define SJISLIT_TABLE_皹(f) f("\xe1\xaf", 0xe1afu)  /* U+76B9 CJK UNIFIED IDEOGRAPH-76B9 */
#define SJISLIT_TABLE_皺(f) f("\xe1\xb0", 0xe1b0u)  /* U+76BA CJK UNIFIED IDEOGRAPH-76BA */
#define SJISLIT_TABLE_皿(f) f("\x8e\x4d", 0x8e4du)  /* U+76BF CJK UNIFIED IDEOGRAPH-76BF */
#define SJISLIT_TABLE_盂(f) f("\xe1\xb1", 0xe1b1u)  /* U+76C2 CJK UNIFIED IDEOGRAPH-76C2 */
#define SJISLIT_TABLE_盃(f) f("\x94\x75", 0x9475u)  /* U+76C3 CJK UNIFIED IDEOGRAPH-76C3 */
#define SJISLIT_TABLE_盆(f) f("\x96\x7e", 0x967eu)  /* U+76C6 CJK UNIFIED IDEOGRAPH-76C6 */
#define SJISLIT_TABLE_盈(f) f("\x89\x6d", 0x896du)  /* U+76C8 CJK UNIFIED IDEOGRAPH-76C8 */
#define SJISLIT_TABLE_益(f) f("\x89\x76", 0x8976u)  /* U+76CA CJK UNIFIED IDEOGRAPH-76CA */
#define SJISLIT_TABLE_盍(f) f("\xe1\xb2", 0xe1b2u)  /* U+76CD CJK UNIFIED IDEOGRAPH-76CD */
#define SJISLIT_TABLE_盒(f) f("\xe1\xb4", 0xe1b4u)  /* U+76D2 CJK UNIFIED IDEOGRAPH-76D2 */
#define SJISLIT_TABLE_盖(f) f("\xe1\xb3", 0xe1b3u)  /* U+76D6 CJK UNIFIED IDEOGRAPH-76D6 */
#define SJISLIT_TABLE_盗(f) f("\x93\x90", 0x9390u)  /* U+76D7 CJK UNIFIED IDEOGRAPH-76D7 */
#define SJISLIT_TABLE_盛(f) f("\x90\xb7", 0x90b7u)  /* U+76DB CJK UNIFIED IDEOGRAPH-76DB */
#define SJISLIT_TABLE_盜(f) f("\x9f\x58", 0x9f58u)  /* U+76DC CJK UNIFIED IDEOGRAPH-76DC */
#define SJISLIT_TABLE_盞(f) f("\xe1\xb5", 0xe1b5u)  /* U+76DE CJK UNIFIED IDEOGRAPH-76DE */
#define SJISLIT_TABLE_盟(f) f("\x96\xbf", 0x96bfu)  /* U+76DF CJK UNIFIED IDEOGRAPH-76DF */
#define SJISLIT_TABLE_盡(f) f("\xe1\xb6", 0xe1b6u)  /* U+76E1 CJK UNIFIED IDEOGRAPH-76E1 */
#define SJISLIT_TABLE_監(f) f("\x8a\xc4", 0x8ac4u)  /* U+76E3 CJK UNIFIED IDEOGRAPH-76E3 */
#define SJISLIT_TABLE_盤(f) f("\x94\xd5", 0x94d5u)  /* U+76E4 CJK UNIFIED IDEOGRAPH-76E4 */
#define SJISLIT_TABLE_盥(f) f("\xe1\xb7", 0xe1b7u)  /* U+76E5 CJK UNIFIED IDEOGRAPH-76E5 */
#define SJISLIT_TABLE_盧(f) f("\xe1\xb8", 0xe1b8u)  /* U+76E7 CJK UNIFIED IDEOGRAPH-76E7 */
#define SJISLIT_TABLE_盪(f) f("\xe1\xb9", 0xe1b9u)  /* U+76EA CJK UNIFIED IDEOGRAPH-76EA */
#define SJISLIT_TABLE_目(f) f("\x96\xda", 0x96dau)  /* U+76EE CJK UNIFIED IDEOGRAPH-76EE */
#define SJISLIT_TABLE_盲(f) f("\x96\xd3", 0x96d3u)  /* U+76F2 CJK UNIFIED IDEOGRAPH-76F2 */
#define SJISLIT_TABLE_直(f) f("\x92\xbc", 0x92bcu)  /* U+76F4 CJK UNIFIED IDEOGRAPH-76F4 */
#define SJISLIT_TABLE_相(f) f("\x91\x8a", 0x918au)  /* U+76F8 CJK UNIFIED IDEOGRAPH-76F8 */
#define SJISLIT_TABLE_盻(f) f("\xe1\xbb", 0xe1bbu)  /* U+76FB CJK UNIFIED IDEOGRAPH-76FB */
#define SJISLIT_TABLE_盾(f) f("\x8f\x82", 0x8f82u)  /* U+76FE CJK UNIFIED IDEOGRAPH-76FE */
#define SJISLIT_TABLE_省(f) f("\x8f\xc8", 0x8fc8u)  /* U+7701 CJK UNIFIED IDEOGRAPH-7701 */
#define SJISLIT_TABLE_眄(f) f("\xe1\xbe", 0xe1beu)  /* U+7704 CJK UNIFIED IDEOGRAPH-7704 */
#define SJISLIT_TABLE_眇(f) f("\xe1\xbd", 0xe1bdu)  /* U+7707 CJK UNIFIED IDEOGRAPH-7707 */
#define SJISLIT_TABLE_眈(f) f("\xe1\xbc", 0xe1bcu)  /* U+7708 CJK UNIFIED IDEOGRAPH-7708 */
#define SJISLIT_TABLE_眉(f) f("\x94\xfb", 0x94fbu)  /* U+7709 CJK UNIFIED IDEOGRAPH-7709 */
#define SJISLIT_TABLE_看(f) f("\x8a\xc5", 0x8ac5u)  /* U+770B CJK UNIFIED IDEOGRAPH-770B */
#define SJISLIT_TABLE_県(f) f("\x8c\xa7", 0x8ca7u)  /* U+770C CJK UNIFIED IDEOGRAPH-770C */
#define SJISLIT_TABLE_眛(f) f("\xe1\xc4", 0xe1c4u)  /* U+771B CJK UNIFIED IDEOGRAPH-771B */
#define SJISLIT_TABLE_眞(f) f("\xe1\xc1", 0xe1c1u)  /* U+771E CJK UNIFIED IDEOGRAPH-771E */
#define SJISLIT_TABLE_真(f) f("\x90\x5e", 0x905eu)  /* U+771F CJK UNIFIED IDEOGRAPH-771F */
#define SJISLIT_TABLE_眠(f) f("\x96\xb0", 0x96b0u)  /* U+7720 CJK UNIFIED IDEOGRAPH-7720 */
#define SJISLIT_TABLE_眤(f) f("\xe1\xc0", 0xe1c0u)  /* U+7724 CJK UNIFIED IDEOGRAPH-7724 */
#define SJISLIT_TABLE_眥(f) f("\xe1\xc2", 0xe1c2u)  /* U+7725 CJK UNIFIED IDEOGRAPH-7725 */
#define SJISLIT_TABLE_眦(f) f("\xe1\xc3", 0xe1c3u)  /* U+7726 CJK UNIFIED IDEOGRAPH-7726 */
#define SJISLIT_TABLE_眩(f) f("\xe1\xbf", 0xe1bfu)  /* U+7729 CJK UNIFIED IDEOGRAPH-7729 */
#define SJISLIT_TABLE_眷(f) f("\xe1\xc5", 0xe1c5u)  /* U+7737 CJK UNIFIED IDEOGRAPH-7737 */
#define SJISLIT_TABLE_眸(f) f("\xe1\xc6", 0xe1c6u)  /* U+7738 CJK UNIFIED IDEOGRAPH-7738 */
#define SJISLIT_TABLE_眺(f) f("\x92\xad", 0x92adu)  /* U+773A CJK UNIFIED IDEOGRAPH-773A */
#define SJISLIT_TABLE_眼(f) f("\x8a\xe1", 0x8ae1u)  /* U+773C CJK UNIFIED IDEOGRAPH-773C */
#define SJISLIT_TABLE_着(f) f("\x92\x85", 0x9285u)  /* U+7740 CJK UNIFIED IDEOGRAPH-7740 */
#define SJISLIT_TABLE_睆(f) f("\xee\x5a", 0xee5au)  /* U+7746 CJK UNIFIED IDEOGRAPH-7746 */
#define SJISLIT_TABLE_睇(f) f("\xe1\xc7", 0xe1c7u)  /* U+7747 CJK UNIFIED IDEOGRAPH-7747 */
#define SJISLIT_TABLE_睚(f) f("\xe1\xc8", 0xe1c8u)  /* U+775A CJK UNIFIED IDEOGRAPH-775A */
#define SJISLIT_TABLE_睛(f) f("\xe1\xcb", 0xe1cbu)  /* U+775B CJK UNIFIED IDEOGRAPH-775B */
#define SJISLIT_TABLE_睡(f) f("\x90\x87", 0x9087u)  /* U+7761 CJK UNIFIED IDEOGRAPH-7761 */
#define SJISLIT_TABLE_督(f) f("\x93\xc2", 0x93c2u)  /* U+7763 CJK UNIFIED IDEOGRAPH-7763 */
#define SJISLIT_TABLE_睥(f) f("\xe1\xcc", 0xe1ccu)  /* U+7765 CJK UNIFIED IDEOGRAPH-7765 */
#define SJISLIT_TABLE_睦(f) f("\x96\x72", 0x9672u)  /* U+7766 CJK UNIFIED IDEOGRAPH-7766 */
#define SJISLIT_TABLE_睨(f) f("\xe1\xc9", 0xe1c9u)  /* U+7768 CJK UNIFIED IDEOGRAPH-7768 */
#define SJISLIT_TABLE_睫(f) f("\xe1\xca", 0xe1cau)  /* U+776B CJK UNIFIED IDEOGRAPH-776B */
#define SJISLIT_TABLE_睹(f) f("\xe1\xcf", 0xe1cfu)  /* U+7779 CJK UNIFIED IDEOGRAPH-7779 */
#define SJISLIT_TABLE_睾(f) f("\xe1\xce", 0xe1ceu)  /* U+777E CJK UNIFIED IDEOGRAPH-777E */
#define SJISLIT_TABLE_睿(f) f("\xe1\xcd", 0xe1cdu)  /* U+777F CJK UNIFIED IDEOGRAPH-777F */
#define SJISLIT_TABLE_瞋(f) f("\xe1\xd1", 0xe1d1u)  /* U+778B CJK UNIFIED IDEOGRAPH-778B */
#define SJISLIT_TABLE_瞎(f) f("\xe1\xd0", 0xe1d0u)  /* U+778E CJK UNIFIED IDEOGRAPH-778E */
#define SJISLIT_TABLE_瞑(f) f("\xe1\xd2", 0xe1d2u)  /* U+7791 CJK UNIFIED IDEOGRAPH-7791 */
#define SJISLIT_TABLE_瞞(f) f("\xe1\xd4", 0xe1d4u)  /* U+779E CJK UNIFIED IDEOGRAPH-779E */
#define SJISLIT_TABLE_瞠(f) f("\xe1\xd3", 0xe1d3u)  /* U+77A0 CJK UNIFIED IDEOGRAPH-77A0 */
#define SJISLIT_TABLE_瞥(f) f("\x95\xcb", 0x95cbu)  /* U+77A5 CJK UNIFIED IDEOGRAPH-77A5 */
#define SJISLIT_TABLE_瞬(f) f("\x8f\x75", 0x8f75u)  /* U+77AC CJK UNIFIED IDEOGRAPH-77AC */
#define SJISLIT_TABLE_瞭(f) f("\x97\xc4", 0x97c4u)  /* U+77AD CJK UNIFIED IDEOGRAPH-77AD */
#define SJISLIT_TABLE_瞰(f) f("\xe1\xd5", 0xe1d5u)  /* U+77B0 CJK UNIFIED IDEOGRAPH-77B0 */
#define SJISLIT_TABLE_瞳(f) f("\x93\xb5", 0x93b5u)  /* U+77B3 CJK UNIFIED IDEOGRAPH-77B3 */
#define SJISLIT_TABLE_瞶(f) f("\xe1\xd6", 0xe1d6u)  /* U+77B6 CJK UNIFIED IDEOGRAPH-77B6 */
#define SJISLIT_TABLE_瞹(f) f("\xe1\xd7", 0xe1d7u)  /* U+77B9 CJK UNIFIED IDEOGRAPH-77B9 */
#define SJISLIT_TABLE_瞻(f) f("\xe1\xdb", 0xe1dbu)  /* U+77BB CJK UNIFIED IDEOGRAPH-77BB */
#define SJISLIT_TABLE_瞼(f) f("\xe1\xd9", 0xe1d9u)  /* U+77BC CJK UNIFIED IDEOGRAPH-77BC */
#define SJISLIT_TABLE_瞽(f) f("\xe1\xda", 0xe1dau)  /* U+77BD CJK UNIFIED IDEOGRAPH-77BD */
#define SJISLIT_TABLE_瞿(f) f("\xe1\xd8", 0xe1d8u)  /* U+77BF CJK UNIFIED IDEOGRAPH-77BF */
#define SJISLIT_TABLE_矇(f) f("\xe1\xdc", 0xe1dcu)  /* U+77C7 CJK UNIFIED IDEOGRAPH-77C7 */
#define SJISLIT_TABLE_矍(f) f("\xe1\xdd", 0xe1ddu)  /* U+77CD CJK UNIFIED IDEOGRAPH-77CD */
#define SJISLIT_TABLE_矗(f) f("\xe1\xde", 0xe1deu)  /* U+77D7 CJK UNIFIED IDEOGRAPH-77D7 */
#define SJISLIT_TABLE_矚(f) f("\xe1\xdf", 0xe1dfu)  /* U+77DA CJK UNIFIED IDEOGRAPH-77DA */
#define SJISLIT_TABLE_矛(f) f("\x96\xb5", 0x96b5u)  /* U+77DB CJK UNIFIED IDEOGRAPH-77DB */
#define SJISLIT_TABLE_矜(f) f("\xe1\xe0", 0xe1e0u)  /* U+77DC CJK UNIFIED IDEOGRAPH-77DC */
#define SJISLIT_TABLE_矢(f) f("\x96\xee", 0x96eeu)  /* U+77E2 CJK UNIFIED IDEOGRAPH-77E2 */
#define SJISLIT_TABLE_矣(f) f("\xe1\xe1", 0xe1e1u)  /* U+77E3 CJK UNIFIED IDEOGRAPH-77E3 */
#define SJISLIT_TABLE_知(f) f("\x92\x6d", 0x926du)  /* U+77E5 CJK UNIFIED IDEOGRAPH-77E5 */
#define SJISLIT_TABLE_矧(f) f("\x94\x8a", 0x948au)  /* U+77E7 CJK UNIFIED IDEOGRAPH-77E7 */
#define SJISLIT_TABLE_矩(f) f("\x8b\xe9", 0x8be9u)  /* U+77E9 CJK UNIFIED IDEOGRAPH-77E9 */
#define SJISLIT_TABLE_短(f) f("\x92\x5a", 0x925au)  /* U+77ED CJK UNIFIED IDEOGRAPH-77ED */
#define SJISLIT_TABLE_矮(f) f("\xe1\xe2", 0xe1e2u)  /* U+77EE CJK UNIFIED IDEOGRAPH-77EE */
#define SJISLIT_TABLE_矯(f) f("\x8b\xb8", 0x8bb8u)  /* U+77EF CJK UNIFIED IDEOGRAPH-77EF */
#define SJISLIT_TABLE_石(f) f("\x90\xce", 0x90ceu)  /* U+77F3 CJK UNIFIED IDEOGRAPH-77F3 */
#define SJISLIT_TABLE_矼(f) f("\xe1\xe3", 0xe1e3u)  /* U+77FC CJK UNIFIED IDEOGRAPH-77FC */
#define SJISLIT_TABLE_砂(f) f("\x8d\xbb", 0x8dbbu)  /* U+7802 CJK UNIFIED IDEOGRAPH-7802 */
#define SJISLIT_TABLE_砌(f) f("\xe1\xe4", 0xe1e4u)  /* U+780C CJK UNIFIED IDEOGRAPH-780C */
#define SJISLIT_TABLE_砒(f) f("\xe1\xe5", 0xe1e5u)  /* U+7812 CJK UNIFIED IDEOGRAPH-7812 */
#define SJISLIT_TABLE_研(f) f("\x8c\xa4", 0x8ca4u)  /* U+7814 CJK UNIFIED IDEOGRAPH-7814 */
#define SJISLIT_TABLE_砕(f) f("\x8d\xd3", 0x8dd3u)  /* U+7815 CJK UNIFIED IDEOGRAPH-7815 */
#define SJISLIT_TABLE_砠(f) f("\xe1\xe7", 0xe1e7u)  /* U+7820 CJK UNIFIED IDEOGRAPH-7820 */
#define SJISLIT_TABLE_砡(f) f("\xee\x5c", 0xee5cu)  /* U+7821 CJK UNIFIED IDEOGRAPH-7821 */
#define SJISLIT_TABLE_砥(f) f("\x93\x75", 0x9375u)  /* U+7825 CJK UNIFIED IDEOGRAPH-7825 */
#define SJISLIT_TABLE_砦(f) f("\x8d\xd4", 0x8dd4u)  /* U+7826 CJK UNIFIED IDEOGRAPH-7826 */
#define SJISLIT_TABLE_砧(f) f("\x8b\x6d", 0x8b6du)  /* U+7827 CJK UNIFIED IDEOGRAPH-7827 */
#define SJISLIT_TABLE_砲(f) f("\x96\x43", 0x9643u)  /* U+7832 CJK UNIFIED IDEOGRAPH-7832 */
#define SJISLIT_TABLE_破(f) f("\x94\x6a", 0x946au)  /* U+7834 CJK UNIFIED IDEOGRAPH-7834 */
#define SJISLIT_TABLE_砺(f) f("\x93\x76", 0x9376u)  /* U+783A CJK UNIFIED IDEOGRAPH-783A */
#define SJISLIT_TABLE_砿(f) f("\x8d\x7b", 0x8d7bu)  /* U+783F CJK UNIFIED IDEOGRAPH-783F */
#define SJISLIT_TABLE_硅(f) f("\xe1\xe9", 0xe1e9u)  /* U+7845 CJK UNIFIED IDEOGRAPH-7845 */
#define SJISLIT_TABLE_硎(f) f("\xee\x5d", 0xee5du)  /* U+784E CJK UNIFIED IDEOGRAPH-784E */
#define SJISLIT_TABLE_硝(f) f("\x8f\xc9", 0x8fc9u)  /* U+785D CJK UNIFIED IDEOGRAPH-785D */
#define SJISLIT_TABLE_硤(f) f("\xee\x5e", 0xee5eu)  /* U+7864 CJK UNIFIED IDEOGRAPH-7864 */
#define SJISLIT_TABLE_硫(f) f("\x97\xb0", 0x97b0u)  /* U+786B CJK UNIFIED IDEOGRAPH-786B */
#define SJISLIT_TABLE_硬(f) f("\x8d\x64", 0x8d64u)  /* U+786C CJK UNIFIED IDEOGRAPH-786C */
#define SJISLIT_TABLE_硯(f) f("\x8c\xa5", 0x8ca5u)  /* U+786F CJK UNIFIED IDEOGRAPH-786F */
#define SJISLIT_TABLE_硲(f) f("\x94\xa1", 0x94a1u)  /* U+7872 CJK UNIFIED IDEOGRAPH-7872 */
#define SJISLIT_TABLE_硴(f) f("\xe1\xeb", 0xe1ebu)  /* U+7874 CJK UNIFIED IDEOGRAPH-7874 */
#define SJISLIT_TABLE_硺(f) f("\xee\x5f", 0xee5fu)  /* U+787A CJK UNIFIED IDEOGRAPH-787A */
#define SJISLIT_TABLE_硼(f) f("\xe1\xed", 0xe1edu)  /* U+787C CJK UNIFIED IDEOGRAPH-787C */
#define SJISLIT_TABLE_碁(f) f("\x8c\xe9", 0x8ce9u)  /* U+7881 CJK UNIFIED IDEOGRAPH-7881 */
#define SJISLIT_TABLE_碆(f) f("\xe1\xec", 0xe1ecu)  /* U+7886 CJK UNIFIED IDEOGRAPH-7886 */
#define SJISLIT_TABLE_碇(f) f("\x92\xf4", 0x92f4u)  /* U+7887 CJK UNIFIED IDEOGRAPH-7887 */
#define SJISLIT_TABLE_碌(f) f("\xe1\xef", 0xe1efu)  /* U+788C CJK UNIFIED IDEOGRAPH-788C */
#define SJISLIT_TABLE_碍(f) f("\x8a\x56", 0x8a56u)  /* U+788D CJK UNIFIED IDEOGRAPH-788D */
#define SJISLIT_TABLE_碎(f) f("\xe1\xea", 0xe1eau)  /* U+788E CJK UNIFIED IDEOGRAPH-788E */
#define SJISLIT_TABLE_碑(f) f("\x94\xe8", 0x94e8u)  /* U+7891 CJK UNIFIED IDEOGRAPH-7891 */
#define SJISLIT_TABLE_碓(f) f("\x89\x4f", 0x894fu)  /* U+7893 CJK UNIFIED IDEOGRAPH-7893 */
#define SJISLIT_TABLE_碕(f) f("\x8d\xea", 0x8deau)  /* U+7895 CJK UNIFIED IDEOGRAPH-7895 */
#define SJISLIT_TABLE_碗(f) f("\x98\x71", 0x9871u)  /* U+7897 CJK UNIFIED IDEOGRAPH-7897 */
#define SJISLIT_TABLE_碚(f) f("\xe1\xee", 0xe1eeu)  /* U+789A CJK UNIFIED IDEOGRAPH-789A */
#define SJISLIT_TABLE_碣(f) f("\xe1\xf0", 0xe1f0u)  /* U+78A3 CJK UNIFIED IDEOGRAPH-78A3 */
#define SJISLIT_TABLE_碧(f) f("\x95\xc9", 0x95c9u)  /* U+78A7 CJK UNIFIED IDEOGRAPH-78A7 */
#define SJISLIT_TABLE_碩(f) f("\x90\xd7", 0x90d7u)  /* U+78A9 CJK UNIFIED IDEOGRAPH-78A9 */
#define SJISLIT_TABLE_碪(f) f("\xe1\xf2", 0xe1f2u)  /* U+78AA CJK UNIFIED IDEOGRAPH-78AA */
#define SJISLIT_TABLE_碯(f) f("\xe1\xf3", 0xe1f3u)  /* U+78AF CJK UNIFIED IDEOGRAPH-78AF */
#define SJISLIT_TABLE_碵(f) f("\xe1\xf1", 0xe1f1u)  /* U+78B5 CJK UNIFIED IDEOGRAPH-78B5 */
#define SJISLIT_TABLE_確(f) f("\x8a\x6d", 0x8a6du)  /* U+78BA CJK UNIFIED IDEOGRAPH-78BA */
#define SJISLIT_TABLE_碼(f) f("\xe1\xf9", 0xe1f9u)  /* U+78BC CJK UNIFIED IDEOGRAPH-78BC */
#define SJISLIT_TABLE_碾(f) f("\xe1\xf8", 0xe1f8u)  /* U+78BE CJK UNIFIED IDEOGRAPH-78BE */
#define SJISLIT_TABLE_磁(f) f("\x8e\xa5", 0x8ea5u)  /* U+78C1 CJK UNIFIED IDEOGRAPH-78C1 */
#define SJISLIT_TABLE_磅(f) f("\xe1\xfa", 0xe1fau)  /* U+78C5 CJK UNIFIED IDEOGRAPH-78C5 */
#define SJISLIT_TABLE_磆(f) f("\xe1\xf5", 0xe1f5u)  /* U+78C6 CJK UNIFIED IDEOGRAPH-78C6 */
#define SJISLIT_TABLE_磊(f) f("\xe1\xfb", 0xe1fbu)  /* U+78CA CJK UNIFIED IDEOGRAPH-78CA */
#define SJISLIT_TABLE_磋(f) f("\xe1\xf6", 0xe1f6u)  /* U+78CB CJK UNIFIED IDEOGRAPH-78CB */
#define SJISLIT_TABLE_磐(f) f("\x94\xd6", 0x94d6u)  /* U+78D0 CJK UNIFIED IDEOGRAPH-78D0 */
#define SJISLIT_TABLE_磑(f) f("\xe1\xf4", 0xe1f4u)  /* U+78D1 CJK UNIFIED IDEOGRAPH-78D1 */
#define SJISLIT_TABLE_磔(f) f("\xe1\xf7", 0xe1f7u)  /* U+78D4 CJK UNIFIED IDEOGRAPH-78D4 */
#define SJISLIT_TABLE_磚(f) f("\xe2\x41", 0xe241u)  /* U+78DA CJK UNIFIED IDEOGRAPH-78DA */
#define SJISLIT_TABLE_磧(f) f("\xe2\x40", 0xe240u)  /* U+78E7 CJK UNIFIED IDEOGRAPH-78E7 */
#define SJISLIT_TABLE_磨(f) f("\x96\x81", 0x9681u)  /* U+78E8 CJK UNIFIED IDEOGRAPH-78E8 */
#define SJISLIT_TABLE_磬(f) f("\xe1\xfc", 0xe1fcu)  /* U+78EC CJK UNIFIED IDEOGRAPH-78EC */
#define SJISLIT_TABLE_磯(f) f("\x88\xe9", 0x88e9u)  /* U+78EF CJK UNIFIED IDEOGRAPH-78EF */
#define SJISLIT_TABLE_磴(f) f("\xe2\x43", 0xe243u)  /* U+78F4 CJK UNIFIED IDEOGRAPH-78F4 */
#define SJISLIT_TABLE_磽(f) f("\xe2\x42", 0xe242u)  /* U+78FD CJK UNIFIED IDEOGRAPH-78FD */
#define SJISLIT_TABLE_礁(f) f("\x8f\xca", 0x8fcau)  /* U+7901 CJK UNIFIED IDEOGRAPH-7901 */
#define SJISLIT_TABLE_礇(f) f("\xe2\x44", 0xe244u)  /* U+7907 CJK UNIFIED IDEOGRAPH-7907 */
#define SJISLIT_TABLE_礎(f) f("\x91\x62", 0x9162u)  /* U+790E CJK UNIFIED IDEOGRAPH-790E */
#define SJISLIT_TABLE_礑(f) f("\xe2\x46", 0xe246u)  /* U+7911 CJK UNIFIED IDEOGRAPH-7911 */
#define SJISLIT_TABLE_礒(f) f("\xe2\x45", 0xe245u)  /* U+7912 CJK UNIFIED IDEOGRAPH-7912 */
#define SJISLIT_TABLE_礙(f) f("\xe2\x47", 0xe247u)  /* U+7919 CJK UNIFIED IDEOGRAPH-7919 */
#define SJISLIT_TABLE_礦(f) f("\xe1\xe6", 0xe1e6u)  /* U+7926 CJK UNIFIED IDEOGRAPH-7926 */
#define SJISLIT_TABLE_礪(f) f("\xe1\xe8", 0xe1e8u)  /* U+792A CJK UNIFIED IDEOGRAPH-792A */
#define SJISLIT_TABLE_礫(f) f("\xe2\x49", 0xe249u)  /* U+792B CJK UNIFIED IDEOGRAPH-792B */
#define SJISLIT_TABLE_礬(f) f("\xe2\x48", 0xe248u)  /* U+792C CJK UNIFIED IDEOGRAPH-792C */
#define SJISLIT_TABLE_礰(f) f("\xee\x60", 0xee60u)  /* U+7930 CJK UNIFIED IDEOGRAPH-7930 */
#define SJISLIT_TABLE_示(f) f("\x8e\xa6", 0x8ea6u)  /* U+793A CJK UNIFIED IDEOGRAPH-793A */
#define SJISLIT_TABLE_礼(f) f("\x97\xe7", 0x97e7u)  /* U+793C CJK UNIFIED IDEOGRAPH-793C */
#define SJISLIT_TABLE_社(f) f("\x8e\xd0", 0x8ed0u)  /* U+793E CJK UNIFIED IDEOGRAPH-793E */
#define SJISLIT_TABLE_祀(f) f("\xe2\x4a", 0xe24au)  /* U+7940 CJK UNIFIED IDEOGRAPH-7940 */
#define SJISLIT_TABLE_祁(f) f("\x8c\x56", 0x8c56u)  /* U+7941 CJK UNIFIED IDEOGRAPH-7941 */
#define SJISLIT_TABLE_祇(f) f("\x8b\x5f", 0x8b5fu)  /* U+7947 CJK UNIFIED IDEOGRAPH-7947 */
#define SJISLIT_TABLE_祈(f) f("\x8b\x46", 0x8b46u)  /* U+7948 CJK UNIFIED IDEOGRAPH-7948 */
#define SJISLIT_TABLE_祉(f) f("\x8e\x83", 0x8e83u)  /* U+7949 CJK UNIFIED IDEOGRAPH-7949 */
#define SJISLIT_TABLE_祐(f) f("\x97\x53", 0x9753u)  /* U+7950 CJK UNIFIED IDEOGRAPH-7950 */
#define SJISLIT_TABLE_祓(f) f("\xe2\x50", 0xe250u)  /* U+7953 CJK UNIFIED IDEOGRAPH-7953 */
#define SJISLIT_TABLE_祕(f) f("\xe2\x4f", 0xe24fu)  /* U+7955 CJK UNIFIED IDEOGRAPH-7955 */
#define SJISLIT_TABLE_祖(f) f("\x91\x63", 0x9163u)  /* U+7956 CJK UNIFIED IDEOGRAPH-7956 */
#define SJISLIT_TABLE_祗(f) f("\xe2\x4c", 0xe24cu)  /* U+7957 CJK UNIFIED IDEOGRAPH-7957 */
#define SJISLIT_TABLE_祚(f) f("\xe2\x4e", 0xe24eu)  /* U+795A CJK UNIFIED IDEOGRAPH-795A */
#define SJISLIT_TABLE_祝(f) f("\x8f\x6a", 0x8f6au)  /* U+795D CJK UNIFIED IDEOGRAPH-795D */
#define SJISLIT_TABLE_神(f) f("\x90\x5f", 0x905fu)  /* U+795E CJK UNIFIED IDEOGRAPH-795E */
#define SJISLIT_TABLE_祟(f) f("\xe2\x4d", 0xe24du)  /* U+795F CJK UNIFIED IDEOGRAPH-795F */
#define SJISLIT_TABLE_祠(f) f("\xe2\x4b", 0xe24bu)  /* U+7960 CJK UNIFIED IDEOGRAPH-7960 */
#define SJISLIT_TABLE_祢(f) f("\x94\x49", 0x9449u)  /* U+7962 CJK UNIFIED IDEOGRAPH-7962 */
#define SJISLIT_TABLE_祥(f) f("\x8f\xcb", 0x8fcbu)  /* U+7965 CJK UNIFIED IDEOGRAPH-7965 */
#define SJISLIT_TABLE_票(f) f("\x95\x5b", 0x955bu)  /* U+7968 CJK UNIFIED IDEOGRAPH-7968 */
#define SJISLIT_TABLE_祭(f) f("\x8d\xd5", 0x8dd5u)  /* U+796D CJK UNIFIED IDEOGRAPH-796D */
#define SJISLIT_TABLE_祷(f) f("\x93\x98", 0x9398u)  /* U+7977 CJK UNIFIED IDEOGRAPH-7977 */
#define SJISLIT_TABLE_祺(f) f("\xe2\x51", 0xe251u)  /* U+797A CJK UNIFIED IDEOGRAPH-797A */
#define SJISLIT_TABLE_祿(f) f("\xe2\x52", 0xe252u)  /* U+797F CJK UNIFIED IDEOGRAPH-797F */
#define SJISLIT_TABLE_禀(f) f("\xe2\x68", 0xe268u)  /* U+7980 CJK UNIFIED IDEOGRAPH-7980 */
#define SJISLIT_TABLE_禁(f) f("\x8b\xd6", 0x8bd6u)  /* U+7981 CJK UNIFIED IDEOGRAPH-7981 */
#define SJISLIT_TABLE_禄(f) f("\x98\x5c", 0x985cu)  /* U+7984 CJK UNIFIED IDEOGRAPH-7984 */
#define SJISLIT_TABLE_禅(f) f("\x91\x54", 0x9154u)  /* U+7985 CJK UNIFIED IDEOGRAPH-7985 */
#define SJISLIT_TABLE_禊(f) f("\xe2\x53", 0xe253u)  /* U+798A CJK UNIFIED IDEOGRAPH-798A */
#define SJISLIT_TABLE_禍(f) f("\x89\xd0", 0x89d0u)  /* U+798D CJK UNIFIED IDEOGRAPH-798D */
#define SJISLIT_TABLE_禎(f) f("\x92\xf5", 0x92f5u)  /* U+798E CJK UNIFIED IDEOGRAPH-798E */
#define SJISLIT_TABLE_福(f) f("\x95\x9f", 0x959fu)  /* U+798F CJK UNIFIED IDEOGRAPH-798F */
#define SJISLIT_TABLE_禔(f) f("\xee\x64", 0xee64u)  /* U+7994 CJK UNIFIED IDEOGRAPH-7994 */
#define SJISLIT_TABLE_禛(f) f("\xee\x66", 0xee66u)  /* U+799B CJK UNIFIED IDEOGRAPH-799B */
#define SJISLIT_TABLE_禝(f) f("\xe2\x54", 0xe254u)  /* U+799D CJK UNIFIED IDEOGRAPH-799D */
#define SJISLIT_TABLE_禦(f) f("\x8b\x9a", 0x8b9au)  /* U+79A6 CJK UNIFIED IDEOGRAPH-79A6 */
#define SJISLIT_TABLE_禧(f) f("\xe2\x55", 0xe255u)  /* U+79A7 CJK UNIFIED IDEOGRAPH-79A7 */
#define SJISLIT_TABLE_禪(f) f("\xe2\x57", 0xe257u)  /* U+79AA CJK UNIFIED IDEOGRAPH-79AA */
#define SJISLIT_TABLE_禮(f) f("\xe2\x58", 0xe258u)  /* U+79AE CJK UNIFIED IDEOGRAPH-79AE */
#define SJISLIT_TABLE_禰(f) f("\x94\x48", 0x9448u)  /* U+79B0 CJK UNIFIED IDEOGRAPH-79B0 */
#define SJISLIT_TABLE_禳(f) f("\xe2\x59", 0xe259u)  /* U+79B3 CJK UNIFIED IDEOGRAPH-79B3 */
#define SJISLIT_TABLE_禹(f) f("\xe2\x5a", 0xe25au)  /* U+79B9 CJK UNIFIED IDEOGRAPH-79B9 */
#define SJISLIT_TABLE_禺(f) f("\xe2\x5b", 0xe25bu)  /* U+79BA CJK UNIFIED IDEOGRAPH-79BA */
#define SJISLIT_TABLE_禽(f) f("\x8b\xd7", 0x8bd7u)  /* U+79BD CJK UNIFIED IDEOGRAPH-79BD */
#define SJISLIT_TABLE_禾(f) f("\x89\xd1", 0x89d1u)  /* U+79BE CJK UNIFIED IDEOGRAPH-79BE */
#define SJISLIT_TABLE_禿(f) f("\x93\xc3", 0x93c3u)  /* U+79BF CJK UNIFIED IDEOGRAPH-79BF */
#define SJISLIT_TABLE_秀(f) f("\x8f\x47", 0x8f47u)  /* U+79C0 CJK UNIFIED IDEOGRAPH-79C0 */
#define SJISLIT_TABLE_私(f) f("\x8e\x84", 0x8e84u)  /* U+79C1 CJK UNIFIED IDEOGRAPH-79C1 */
#define SJISLIT_TABLE_秉(f) f("\xe2\x5c", 0xe25cu)  /* U+79C9 CJK UNIFIED IDEOGRAPH-79C9 */
#define SJISLIT_TABLE_秋(f) f("\x8f\x48", 0x8f48u)  /* U+79CB CJK UNIFIED IDEOGRAPH-79CB */
#define SJISLIT_TABLE_科(f) f("\x89\xc8", 0x89c8u)  /* U+79D1 CJK UNIFIED IDEOGRAPH-79D1 */
#define SJISLIT_TABLE_秒(f) f("\x95\x62", 0x9562u)  /* U+79D2 CJK UNIFIED IDEOGRAPH-79D2 */
#define SJISLIT_TABLE_秕(f) f("\xe2\x5d", 0xe25du)  /* U+79D5 CJK UNIFIED IDEOGRAPH-79D5 */
#define SJISLIT_TABLE_秘(f) f("\x94\xe9", 0x94e9u)  /* U+79D8 CJK UNIFIED IDEOGRAPH-79D8 */
#define SJISLIT_TABLE_租(f) f("\x91\x64", 0x9164u)  /* U+79DF CJK UNIFIED IDEOGRAPH-79DF */
#define SJISLIT_TABLE_秡(f) f("\xe2\x60", 0xe260u)  /* U+79E1 CJK UNIFIED IDEOGRAPH-79E1 */
#define SJISLIT_TABLE_秣(f) f("\xe2\x61", 0xe261u)  /* U+79E3 CJK UNIFIED IDEOGRAPH-79E3 */
#define SJISLIT_TABLE_秤(f) f("\x94\x89", 0x9489u)  /* U+79E4 CJK UNIFIED IDEOGRAPH-79E4 */
#define SJISLIT_TABLE_秦(f) f("\x90\x60", 0x9060u)  /* U+79E6 CJK UNIFIED IDEOGRAPH-79E6 */
#define SJISLIT_TABLE_秧(f) f("\xe2\x5e", 0xe25eu)  /* U+79E7 CJK UNIFIED IDEOGRAPH-79E7 */
#define SJISLIT_TABLE_秩(f) f("\x92\x81", 0x9281u)  /* U+79E9 CJK UNIFIED IDEOGRAPH-79E9 */
#define SJISLIT_TABLE_秬(f) f("\xe2\x5f", 0xe25fu)  /* U+79EC CJK UNIFIED IDEOGRAPH-79EC */
#define SJISLIT_TABLE_称(f) f("\x8f\xcc", 0x8fccu)  /* U+79F0 CJK UNIFIED IDEOGRAPH-79F0 */
#define SJISLIT_TABLE_移(f) f("\x88\xda", 0x88dau)  /* U+79FB CJK UNIFIED IDEOGRAPH-79FB */
#define SJISLIT_TABLE_稀(f) f("\x8b\x48", 0x8b48u)  /* U+7A00 CJK UNIFIED IDEOGRAPH-7A00 */
#define SJISLIT_TABLE_稈(f) f("\xe2\x62", 0xe262u)  /* U+7A08 CJK UNIFIED IDEOGRAPH-7A08 */
#define SJISLIT_TABLE_程(f) f("\x92\xf6", 0x92f6u)  /* U+7A0B CJK UNIFIED IDEOGRAPH-7A0B */
#define SJISLIT_TABLE_稍(f) f("\xe2\x63", 0xe263u)  /* U+7A0D CJK UNIFIED IDEOGRAPH-7A0D */
#define SJISLIT_TABLE_税(f) f("\x90\xc5", 0x90c5u)  /* U+7A0E CJK UNIFIED IDEOGRAPH-7A0E */
#define SJISLIT_TABLE_稔(f) f("\x96\xab", 0x96abu)  /* U+7A14 CJK UNIFIED IDEOGRAPH-7A14 */
#define SJISLIT_TABLE_稗(f) f("\x95\x42", 0x9542u)  /* U+7A17 CJK UNIFIED IDEOGRAPH-7A17 */
#define SJISLIT_TABLE_稘(f) f("\xe2\x64", 0xe264u)  /* U+7A18 CJK UNIFIED IDEOGRAPH-7A18 */
#define SJISLIT_TABLE_稙(f) f("\xe2\x65", 0xe265u)  /* U+7A19 CJK UNIFIED IDEOGRAPH-7A19 */
#define SJISLIT_TABLE_稚(f) f("\x92\x74", 0x9274u)  /* U+7A1A CJK UNIFIED IDEOGRAPH-7A1A */
#define SJISLIT_TABLE_稜(f) f("\x97\xc5", 0x97c5u)  /* U+7A1C CJK UNIFIED IDEOGRAPH-7A1C */
#define SJISLIT_TABLE_稟(f) f("\xe2\x67", 0xe267u)  /* U+7A1F CJK UNIFIED IDEOGRAPH-7A1F */
#define SJISLIT_TABLE_稠(f) f("\xe2\x66", 0xe266u)  /* U+7A20 CJK UNIFIED IDEOGRAPH-7A20 */
#define SJISLIT_TABLE_種(f) f("\x8e\xed", 0x8eedu)  /* U+7A2E CJK UNIFIED IDEOGRAPH-7A2E */
#define SJISLIT_TABLE_稱(f) f("\xe2\x69", 0xe269u)  /* U+7A31 CJK UNIFIED IDEOGRAPH-7A31 */
#define SJISLIT_TABLE_稲(f) f("\x88\xee", 0x88eeu)  /* U+7A32 CJK UNIFIED IDEOGRAPH-7A32 */
#define SJISLIT_TABLE_稷(f) f("\xe2\x6c", 0xe26cu)  /* U+7A37 CJK UNIFIED IDEOGRAPH-7A37 */
#define SJISLIT_TABLE_稻(f) f("\xe2\x6a", 0xe26au)  /* U+7A3B CJK UNIFIED IDEOGRAPH-7A3B */
#define SJISLIT_TABLE_稼(f) f("\x89\xd2", 0x89d2u)  /* U+7A3C CJK UNIFIED IDEOGRAPH-7A3C */
#define SJISLIT_TABLE_稽(f) f("\x8c\x6d", 0x8c6du)  /* U+7A3D CJK UNIFIED IDEOGRAPH-7A3D */
#define SJISLIT_TABLE_稾(f) f("\xe2\x6b", 0xe26bu)  /* U+7A3E CJK UNIFIED IDEOGRAPH-7A3E */
#define SJISLIT_TABLE_稿(f) f("\x8d\x65", 0x8d65u)  /* U+7A3F CJK UNIFIED IDEOGRAPH-7A3F */
#define SJISLIT_TABLE_穀(f) f("\x8d\x92", 0x8d92u)  /* U+7A40 CJK UNIFIED IDEOGRAPH-7A40 */
#define SJISLIT_TABLE_穂(f) f("\x95\xe4", 0x95e4u)  /* U+7A42 CJK UNIFIED IDEOGRAPH-7A42 */
#define SJISLIT_TABLE_穃(f) f("\xe2\x6d", 0xe26du)  /* U+7A43 CJK UNIFIED IDEOGRAPH-7A43 */
#define SJISLIT_TABLE_穆(f) f("\x96\x73", 0x9673u)  /* U+7A46 CJK UNIFIED IDEOGRAPH-7A46 */
#define SJISLIT_TABLE_穉(f) f("\xe2\x6f", 0xe26fu)  /* U+7A49 CJK UNIFIED IDEOGRAPH-7A49 */
#define SJISLIT_TABLE_積(f) f("\x90\xcf", 0x90cfu)  /* U+7A4D CJK UNIFIED IDEOGRAPH-7A4D */
#define SJISLIT_TABLE_穎(f) f("\x89\x6e", 0x896eu)  /* U+7A4E CJK UNIFIED IDEOGRAPH-7A4E */
#define SJISLIT_TABLE_穏(f) f("\x89\xb8", 0x89b8u)  /* U+7A4F CJK UNIFIED IDEOGRAPH-7A4F */
#define SJISLIT_TABLE_穐(f) f("\x88\xaa", 0x88aau)  /* U+7A50 CJK UNIFIED IDEOGRAPH-7A50 */
#define SJISLIT_TABLE_穗(f) f("\xe2\x6e", 0xe26eu)  /* U+7A57 CJK UNIFIED IDEOGRAPH-7A57 */
#define SJISLIT_TABLE_穡(f) f("\xe2\x70", 0xe270u)  /* U+7A61 CJK UNIFIED IDEOGRAPH-7A61 */
#define SJISLIT_TABLE_穢(f) f("\xe2\x71", 0xe271u)  /* U+7A62 CJK UNIFIED IDEOGRAPH-7A62 */
#define SJISLIT_TABLE_穣(f) f("\x8f\xf5", 0x8ff5u)  /* U+7A63 CJK UNIFIED IDEOGRAPH-7A63 */
#define SJISLIT_TABLE_穩(f) f("\xe2\x72", 0xe272u)  /* U+7A69 CJK UNIFIED IDEOGRAPH-7A69 */
#define SJISLIT_TABLE_穫(f) f("\x8a\x6e", 0x8a6eu)  /* U+7A6B CJK UNIFIED IDEOGRAPH-7A6B */
#define SJISLIT_TABLE_穰(f) f("\xe2\x74", 0xe274u)  /* U+7A70 CJK UNIFIED IDEOGRAPH-7A70 */
#define SJISLIT_TABLE_穴(f) f("\x8c\x8a", 0x8c8au)  /* U+7A74 CJK UNIFIED IDEOGRAPH-7A74 */
#define SJISLIT_TABLE_究(f) f("\x8b\x86", 0x8b86u)  /* U+7A76 CJK UNIFIED IDEOGRAPH-7A76 */
#define SJISLIT_TABLE_穹(f) f("\xe2\x75", 0xe275u)  /* U+7A79 CJK UNIFIED IDEOGRAPH-7A79 */
#define SJISLIT_TABLE_空(f) f("\x8b\xf3", 0x8bf3u)  /* U+7A7A CJK UNIFIED IDEOGRAPH-7A7A */
#define SJISLIT_TABLE_穽(f) f("\xe2\x76", 0xe276u)  /* U+7A7D CJK UNIFIED IDEOGRAPH-7A7D */
#define SJISLIT_TABLE_穿(f) f("\x90\xfa", 0x90fau)  /* U+7A7F CJK UNIFIED IDEOGRAPH-7A7F */
#define SJISLIT_TABLE_突(f) f("\x93\xcb", 0x93cbu)  /* U+7A81 CJK UNIFIED IDEOGRAPH-7A81 */
#define SJISLIT_TABLE_窃(f) f("\x90\xde", 0x90deu)  /* U+7A83 CJK UNIFIED IDEOGRAPH-7A83 */
#define SJISLIT_TABLE_窄(f) f("\x8d\xf3", 0x8df3u)  /* U+7A84 CJK UNIFIED IDEOGRAPH-7A84 */
#define SJISLIT_TABLE_窈(f) f("\xe2\x77", 0xe277u)  /* U+7A88 CJK UNIFIED IDEOGRAPH-7A88 */
#define SJISLIT_TABLE_窒(f) f("\x92\x82", 0x9282u)  /* U+7A92 CJK UNIFIED IDEOGRAPH-7A92 */
#define SJISLIT_TABLE_窓(f) f("\x91\x8b", 0x918bu)  /* U+7A93 CJK UNIFIED IDEOGRAPH-7A93 */
#define SJISLIT_TABLE_窕(f) f("\xe2\x79", 0xe279u)  /* U+7A95 CJK UNIFIED IDEOGRAPH-7A95 */
#define SJISLIT_TABLE_窖(f) f("\xe2\x7b", 0xe27bu)  /* U+7A96 CJK UNIFIED IDEOGRAPH-7A96 */
#define SJISLIT_TABLE_窗(f) f("\xe2\x78", 0xe278u)  /* U+7A97 CJK UNIFIED IDEOGRAPH-7A97 */
#define SJISLIT_TABLE_窘(f) f("\xe2\x7a", 0xe27au)  /* U+7A98 CJK UNIFIED IDEOGRAPH-7A98 */
#define SJISLIT_TABLE_窟(f) f("\x8c\x41", 0x8c41u)  /* U+7A9F CJK UNIFIED IDEOGRAPH-7A9F */
#define SJISLIT_TABLE_窩(f) f("\xe2\x7c", 0xe27cu)  /* U+7AA9 CJK UNIFIED IDEOGRAPH-7AA9 */
#define SJISLIT_TABLE_窪(f) f("\x8c\x45", 0x8c45u)  /* U+7AAA CJK UNIFIED IDEOGRAPH-7AAA */
#define SJISLIT_TABLE_窮(f) f("\x8b\x87", 0x8b87u)  /* U+7AAE CJK UNIFIED IDEOGRAPH-7AAE */
#define SJISLIT_TABLE_窯(f) f("\x97\x71", 0x9771u)  /* U+7AAF CJK UNIFIED IDEOGRAPH-7AAF */
#define SJISLIT_TABLE_窰(f) f("\xe2\x7e", 0xe27eu)  /* U+7AB0 CJK UNIFIED IDEOGRAPH-7AB0 */
#define SJISLIT_TABLE_窶(f) f("\xe2\x80", 0xe280u)  /* U+7AB6 CJK UNIFIED IDEOGRAPH-7AB6 */
#define SJISLIT_TABLE_窺(f) f("\x89\x4d", 0x894du)  /* U+7ABA CJK UNIFIED IDEOGRAPH-7ABA */
#define SJISLIT_TABLE_窿(f) f("\xe2\x83", 0xe283u)  /* U+7ABF CJK UNIFIED IDEOGRAPH-7ABF */
#define SJISLIT_TABLE_竃(f) f("\x8a\x96", 0x8a96u)  /* U+7AC3 CJK UNIFIED IDEOGRAPH-7AC3 */
#define SJISLIT_TABLE_竄(f) f("\xe2\x82", 0xe282u)  /* U+7AC4 CJK UNIFIED IDEOGRAPH-7AC4 */
#define SJISLIT_TABLE_竅(f) f("\xe2\x81", 0xe281u)  /* U+7AC5 CJK UNIFIED IDEOGRAPH-7AC5 */
#define SJISLIT_TABLE_竇(f) f("\xe2\x85", 0xe285u)  /* U+7AC7 CJK UNIFIED IDEOGRAPH-7AC7 */
#define SJISLIT_TABLE_竈(f) f("\xe2\x7d", 0xe27du)  /* U+7AC8 CJK UNIFIED IDEOGRAPH-7AC8 */
#define SJISLIT_TABLE_竊(f) f("\xe2\x86", 0xe286u)  /* U+7ACA CJK UNIFIED IDEOGRAPH-7ACA */
#define SJISLIT_TABLE_立(f) f("\x97\xa7", 0x97a7u)  /* U+7ACB CJK UNIFIED IDEOGRAPH-7ACB */
#define SJISLIT_TABLE_竍(f) f("\xe2\x87", 0xe287u)  /* U+7ACD CJK UNIFIED IDEOGRAPH-7ACD */
#define SJISLIT_TABLE_竏(f) f("\xe2\x88", 0xe288u)  /* U+7ACF CJK UNIFIED IDEOGRAPH-7ACF */
#define SJISLIT_TABLE_竑(f) f("\xee\x67", 0xee67u)  /* U+7AD1 CJK UNIFIED IDEOGRAPH-7AD1 */
#define SJISLIT_TABLE_竒(f) f("\x9a\xf2", 0x9af2u)  /* U+7AD2 CJK UNIFIED IDEOGRAPH-7AD2 */
#define SJISLIT_TABLE_竓(f) f("\xe2\x8a", 0xe28au)  /* U+7AD3 CJK UNIFIED IDEOGRAPH-7AD3 */
#define SJISLIT_TABLE_竕(f) f("\xe2\x89", 0xe289u)  /* U+7AD5 CJK UNIFIED IDEOGRAPH-7AD5 */
#define SJISLIT_TABLE_站(f) f("\xe2\x8b", 0xe28bu)  /* U+7AD9 CJK UNIFIED IDEOGRAPH-7AD9 */
#define SJISLIT_TABLE_竚(f) f("\xe2\x8c", 0xe28cu)  /* U+7ADA CJK UNIFIED IDEOGRAPH-7ADA */
#define SJISLIT_TABLE_竜(f) f("\x97\xb3", 0x97b3u)  /* U+7ADC CJK UNIFIED IDEOGRAPH-7ADC */
#define SJISLIT_TABLE_竝(f) f("\xe2\x8d", 0xe28du)  /* U+7ADD CJK UNIFIED IDEOGRAPH-7ADD */
#define SJISLIT_TABLE_竟(f) f("\xe8\xed", 0xe8edu)  /* U+7ADF CJK UNIFIED IDEOGRAPH-7ADF */
#define SJISLIT_TABLE_章(f) f("\x8f\xcd", 0x8fcdu)  /* U+7AE0 CJK UNIFIED IDEOGRAPH-7AE0 */
#define SJISLIT_TABLE_竡(f) f("\xe2\x8e", 0xe28eu)  /* U+7AE1 CJK UNIFIED IDEOGRAPH-7AE1 */
#define SJISLIT_TABLE_竢(f) f("\xe2\x8f", 0xe28fu)  /* U+7AE2 CJK UNIFIED IDEOGRAPH-7AE2 */
#define SJISLIT_TABLE_竣(f) f("\x8f\x76", 0x8f76u)  /* U+7AE3 CJK UNIFIED IDEOGRAPH-7AE3 */
#define SJISLIT_TABLE_童(f) f("\x93\xb6", 0x93b6u)  /* U+7AE5 CJK UNIFIED IDEOGRAPH-7AE5 */
#define SJISLIT_TABLE_竦(f) f("\xe2\x90", 0xe290u)  /* U+7AE6 CJK UNIFIED IDEOGRAPH-7AE6 */
#define SJISLIT_TABLE_竧(f) f("\xee\x68", 0xee68u)  /* U+7AE7 CJK UNIFIED IDEOGRAPH-7AE7 */
#define SJISLIT_TABLE_竪(f) f("\x92\x47", 0x9247u)  /* U+7AEA CJK UNIFIED IDEOGRAPH-7AEA */
#define SJISLIT_TABLE_竫(f) f("\xee\x6a", 0xee6au)  /* U+7AEB CJK UNIFIED IDEOGRAPH-7AEB */
#define SJISLIT_TABLE_竭(f) f("\xe2\x91", 0xe291u)  /* U+7AED CJK UNIFIED IDEOGRAPH-7AED */
#define SJISLIT_TABLE_端(f) f("\x92\x5b", 0x925bu)  /* U+7AEF CJK UNIFIED IDEOGRAPH-7AEF */
#define SJISLIT_TABLE_竰(f) f("\xe2\x92", 0xe292u)  /* U+7AF0 CJK UNIFIED IDEOGRAPH-7AF0 */
#define SJISLIT_TABLE_競(f) f("\x8b\xa3", 0x8ba3u)  /* U+7AF6 CJK UNIFIED IDEOGRAPH-7AF6 */
#define SJISLIT_TABLE_竸(f) f("\x99\x5e", 0x995eu)  /* U+7AF8 CJK UNIFIED IDEOGRAPH-7AF8 */
#define SJISLIT_TABLE_竹(f) f("\x92\x7c", 0x927cu)  /* U+7AF9 CJK UNIFIED IDEOGRAPH-7AF9 */
#define SJISLIT_TABLE_竺(f) f("\x8e\xb1", 0x8eb1u)  /* U+7AFA CJK UNIFIED IDEOGRAPH-7AFA */
#define SJISLIT_TABLE_竿(f) f("\x8a\xc6", 0x8ac6u)  /* U+7AFF CJK UNIFIED IDEOGRAPH-7AFF */
#define SJISLIT_TABLE_笂(f) f("\xe2\x93", 0xe293u)  /* U+7B02 CJK UNIFIED IDEOGRAPH-7B02 */
#define SJISLIT_TABLE_笄(f) f("\xe2\xa0", 0xe2a0u)  /* U+7B04 CJK UNIFIED IDEOGRAPH-7B04 */
#define SJISLIT_TABLE_笆(f) f("\xe2\x96", 0xe296u)  /* U+7B06 CJK UNIFIED IDEOGRAPH-7B06 */
#define SJISLIT_TABLE_笈(f) f("\x8b\x88", 0x8b88u)  /* U+7B08 CJK UNIFIED IDEOGRAPH-7B08 */
#define SJISLIT_TABLE_笊(f) f("\xe2\x95", 0xe295u)  /* U+7B0A CJK UNIFIED IDEOGRAPH-7B0A */
#define SJISLIT_TABLE_笋(f) f("\xe2\xa2", 0xe2a2u)  /* U+7B0B CJK UNIFIED IDEOGRAPH-7B0B */
#define SJISLIT_TABLE_笏(f) f("\xe2\x94", 0xe294u)  /* U+7B0F CJK UNIFIED IDEOGRAPH-7B0F */
#define SJISLIT_TABLE_笑(f) f("\x8f\xce", 0x8fceu)  /* U+7B11 CJK UNIFIED IDEOGRAPH-7B11 */
#define SJISLIT_TABLE_笘(f) f("\xe2\x98", 0xe298u)  /* U+7B18 CJK UNIFIED IDEOGRAPH-7B18 */
#define SJISLIT_TABLE_笙(f) f("\xe2\x99", 0xe299u)  /* U+7B19 CJK UNIFIED IDEOGRAPH-7B19 */
#define SJISLIT_TABLE_笛(f) f("\x93\x4a", 0x934au)  /* U+7B1B CJK UNIFIED IDEOGRAPH-7B1B */
#define SJISLIT_TABLE_笞(f) f("\xe2\x9a", 0xe29au)  /* U+7B1E CJK UNIFIED IDEOGRAPH-7B1E */
#define SJISLIT_TABLE_笠(f) f("\x8a\x7d", 0x8a7du)  /* U+7B20 CJK UNIFIED IDEOGRAPH-7B20 */
#define SJISLIT_TABLE_笥(f) f("\x90\x79", 0x9079u)  /* U+7B25 CJK UNIFIED IDEOGRAPH-7B25 */
#define SJISLIT_TABLE_符(f) f("\x95\x84", 0x9584u)  /* U+7B26 CJK UNIFIED IDEOGRAPH-7B26 */
#define SJISLIT_TABLE_笨(f) f("\xe2\x9c", 0xe29cu)  /* U+7B28 CJK UNIFIED IDEOGRAPH-7B28 */
#define SJISLIT_TABLE_第(f) f("\x91\xe6", 0x91e6u)  /* U+7B2C CJK UNIFIED IDEOGRAPH-7B2C */
#define SJISLIT_TABLE_笳(f) f("\xe2\x97", 0xe297u)  /* U+7B33 CJK UNIFIED IDEOGRAPH-7B33 */
#define SJISLIT_TABLE_笵(f) f("\xe2\x9b", 0xe29bu)  /* U+7B35 CJK UNIFIED IDEOGRAPH-7B35 */
#define SJISLIT_TABLE_笶(f) f("\xe2\x9d", 0xe29du)  /* U+7B36 CJK UNIFIED IDEOGRAPH-7B36 */
#define SJISLIT_TABLE_笹(f) f("\x8d\xf9", 0x8df9u)  /* U+7B39 CJK UNIFIED IDEOGRAPH-7B39 */
#define SJISLIT_TABLE_筅(f) f("\xe2\xa4", 0xe2a4u)  /* U+7B45 CJK UNIFIED IDEOGRAPH-7B45 */
#define SJISLIT_TABLE_筆(f) f("\x95\x4d", 0x954du)  /* U+7B46 CJK UNIFIED IDEOGRAPH-7B46 */
#define SJISLIT_TABLE_筈(f) f("\x94\xa4", 0x94a4u)  /* U+7B48 CJK UNIFIED IDEOGRAPH-7B48 */
#define SJISLIT_TABLE_等(f) f("\x93\x99", 0x9399u)  /* U+7B49 CJK UNIFIED IDEOGRAPH-7B49 */
#define SJISLIT_TABLE_筋(f) f("\x8b\xd8", 0x8bd8u)  /* U+7B4B CJK UNIFIED IDEOGRAPH-7B4B */
#define SJISLIT_TABLE_筌(f) f("\xe2\xa3", 0xe2a3u)  /* U+7B4C CJK UNIFIED IDEOGRAPH-7B4C */
#define SJISLIT_TABLE_筍(f) f("\xe2\xa1", 0xe2a1u)  /* U+7B4D CJK UNIFIED IDEOGRAPH-7B4D */
#define SJISLIT_TABLE_筏(f) f("\x94\xb3", 0x94b3u)  /* U+7B4F CJK UNIFIED IDEOGRAPH-7B4F */
#define SJISLIT_TABLE_筐(f) f("\xe2\x9e", 0xe29eu)  /* U+7B50 CJK UNIFIED IDEOGRAPH-7B50 */
#define SJISLIT_TABLE_筑(f) f("\x92\x7d", 0x927du)  /* U+7B51 CJK UNIFIED IDEOGRAPH-7B51 */
#define SJISLIT_TABLE_筒(f) f("\x93\x9b", 0x939bu)  /* U+7B52 CJK UNIFIED IDEOGRAPH-7B52 */
#define SJISLIT_TABLE_答(f) f("\x93\x9a", 0x939au)  /* U+7B54 CJK UNIFIED IDEOGRAPH-7B54 */
#define SJISLIT_TABLE_策(f) f("\x8d\xf4", 0x8df4u)  /* U+7B56 CJK UNIFIED IDEOGRAPH-7B56 */
#define SJISLIT_TABLE_筝(f) f("\xe2\xb6", 0xe2b6u)  /* U+7B5D CJK UNIFIED IDEOGRAPH-7B5D */
#define SJISLIT_TABLE_筥(f) f("\xe2\xa6", 0xe2a6u)  /* U+7B65 CJK UNIFIED IDEOGRAPH-7B65 */
#define SJISLIT_TABLE_筧(f) f("\xe2\xa8", 0xe2a8u)  /* U+7B67 CJK UNIFIED IDEOGRAPH-7B67 */
#define SJISLIT_TABLE_筬(f) f("\xe2\xab", 0xe2abu)  /* U+7B6C CJK UNIFIED IDEOGRAPH-7B6C */
#define SJISLIT_TABLE_筮(f) f("\xe2\xac", 0xe2acu)  /* U+7B6E CJK UNIFIED IDEOGRAPH-7B6E */
#define SJISLIT_TABLE_筰(f) f("\xe2\xa9", 0xe2a9u)  /* U+7B70 CJK UNIFIED IDEOGRAPH-7B70 */
#define SJISLIT_TABLE_筱(f) f("\xe2\xaa", 0xe2aau)  /* U+7B71 CJK UNIFIED IDEOGRAPH-7B71 */
#define SJISLIT_TABLE_筴(f) f("\xe2\xa7", 0xe2a7u)  /* U+7B74 CJK UNIFIED IDEOGRAPH-7B74 */
#define SJISLIT_TABLE_筵(f) f("\xe2\xa5", 0xe2a5u)  /* U+7B75 CJK UNIFIED IDEOGRAPH-7B75 */
#define SJISLIT_TABLE_筺(f) f("\xe2\x9f", 0xe29fu)  /* U+7B7A CJK UNIFIED IDEOGRAPH-7B7A */
#define SJISLIT_TABLE_箆(f) f("\x95\xcd", 0x95cdu)  /* U+7B86 CJK UNIFIED IDEOGRAPH-7B86 */
#define SJISLIT_TABLE_箇(f) f("\x89\xd3", 0x89d3u)  /* U+7B87 CJK UNIFIED IDEOGRAPH-7B87 */
#define SJISLIT_TABLE_箋(f) f("\xe2\xb3", 0xe2b3u)  /* U+7B8B CJK UNIFIED IDEOGRAPH-7B8B */
#define SJISLIT_TABLE_箍(f) f("\xe2\xb0", 0xe2b0u)  /* U+7B8D CJK UNIFIED IDEOGRAPH-7B8D */
#define SJISLIT_TABLE_箏(f) f("\xe2\xb5", 0xe2b5u)  /* U+7B8F CJK UNIFIED IDEOGRAPH-7B8F */
#define SJISLIT_TABLE_箒(f) f("\xe2\xb4", 0xe2b4u)  /* U+7B92 CJK UNIFIED IDEOGRAPH-7B92 */
#define SJISLIT_TABLE_箔(f) f("\x94\x93", 0x9493u)  /* U+7B94 CJK UNIFIED IDEOGRAPH-7B94 */
#define SJISLIT_TABLE_箕(f) f("\x96\xa5", 0x96a5u)  /* U+7B95 CJK UNIFIED IDEOGRAPH-7B95 */
#define SJISLIT_TABLE_算(f) f("\x8e\x5a", 0x8e5au)  /* U+7B97 CJK UNIFIED IDEOGRAPH-7B97 */
#define SJISLIT_TABLE_箘(f) f("\xe2\xae", 0xe2aeu)  /* U+7B98 CJK UNIFIED IDEOGRAPH-7B98 */
#define SJISLIT_TABLE_箙(f) f("\xe2\xb7", 0xe2b7u)  /* U+7B99 CJK UNIFIED IDEOGRAPH-7B99 */
#define SJISLIT_TABLE_箚(f) f("\xe2\xb2", 0xe2b2u)  /* U+7B9A CJK UNIFIED IDEOGRAPH-7B9A */
#define SJISLIT_TABLE_箜(f) f("\xe2\xb1", 0xe2b1u)  /* U+7B9C CJK UNIFIED IDEOGRAPH-7B9C */
#define SJISLIT_TABLE_箝(f) f("\xe2\xad", 0xe2adu)  /* U+7B9D CJK UNIFIED IDEOGRAPH-7B9D */
#define SJISLIT_TABLE_箞(f) f("\xee\x6b", 0xee6bu)  /* U+7B9E CJK UNIFIED IDEOGRAPH-7B9E */
#define SJISLIT_TABLE_箟(f) f("\xe2\xaf", 0xe2afu)  /* U+7B9F CJK UNIFIED IDEOGRAPH-7B9F */
#define SJISLIT_TABLE_管(f) f("\x8a\xc7", 0x8ac7u)  /* U+7BA1 CJK UNIFIED IDEOGRAPH-7BA1 */
#define SJISLIT_TABLE_箪(f) f("\x92\x5c", 0x925cu)  /* U+7BAA CJK UNIFIED IDEOGRAPH-7BAA */
#define SJISLIT_TABLE_箭(f) f("\x90\xfb", 0x90fbu)  /* U+7BAD CJK UNIFIED IDEOGRAPH-7BAD */
#define SJISLIT_TABLE_箱(f) f("\x94\xa0", 0x94a0u)  /* U+7BB1 CJK UNIFIED IDEOGRAPH-7BB1 */
#define SJISLIT_TABLE_箴(f) f("\xe2\xbc", 0xe2bcu)  /* U+7BB4 CJK UNIFIED IDEOGRAPH-7BB4 */
#define SJISLIT_TABLE_箸(f) f("\x94\xa2", 0x94a2u)  /* U+7BB8 CJK UNIFIED IDEOGRAPH-7BB8 */
#define SJISLIT_TABLE_節(f) f("\x90\xdf", 0x90dfu)  /* U+7BC0 CJK UNIFIED IDEOGRAPH-7BC0 */
#define SJISLIT_TABLE_篁(f) f("\xe2\xb9", 0xe2b9u)  /* U+7BC1 CJK UNIFIED IDEOGRAPH-7BC1 */
#define SJISLIT_TABLE_範(f) f("\x94\xcd", 0x94cdu)  /* U+7BC4 CJK UNIFIED IDEOGRAPH-7BC4 */
#define SJISLIT_TABLE_篆(f) f("\xe2\xbd", 0xe2bdu)  /* U+7BC6 CJK UNIFIED IDEOGRAPH-7BC6 */
#define SJISLIT_TABLE_篇(f) f("\x95\xd1", 0x95d1u)  /* U+7BC7 CJK UNIFIED IDEOGRAPH-7BC7 */
#define SJISLIT_TABLE_築(f) f("\x92\x7a", 0x927au)  /* U+7BC9 CJK UNIFIED IDEOGRAPH-7BC9 */
#define SJISLIT_TABLE_篋(f) f("\xe2\xb8", 0xe2b8u)  /* U+7BCB CJK UNIFIED IDEOGRAPH-7BCB */
#define SJISLIT_TABLE_篌(f) f("\xe2\xba", 0xe2bau)  /* U+7BCC CJK UNIFIED IDEOGRAPH-7BCC */
#define SJISLIT_TABLE_篏(f) f("\xe2\xbb", 0xe2bbu)  /* U+7BCF CJK UNIFIED IDEOGRAPH-7BCF */
#define SJISLIT_TABLE_篝(f) f("\xe2\xbe", 0xe2beu)  /* U+7BDD CJK UNIFIED IDEOGRAPH-7BDD */
#define SJISLIT_TABLE_篠(f) f("\x8e\xc2", 0x8ec2u)  /* U+7BE0 CJK UNIFIED IDEOGRAPH-7BE0 */
#define SJISLIT_TABLE_篤(f) f("\x93\xc4", 0x93c4u)  /* U+7BE4 CJK UNIFIED IDEOGRAPH-7BE4 */
#define SJISLIT_TABLE_篥(f) f("\xe2\xc3", 0xe2c3u)  /* U+7BE5 CJK UNIFIED IDEOGRAPH-7BE5 */
#define SJISLIT_TABLE_篦(f) f("\xe2\xc2", 0xe2c2u)  /* U+7BE6 CJK UNIFIED IDEOGRAPH-7BE6 */
#define SJISLIT_TABLE_篩(f) f("\xe2\xbf", 0xe2bfu)  /* U+7BE9 CJK UNIFIED IDEOGRAPH-7BE9 */
#define SJISLIT_TABLE_篭(f) f("\x98\x55", 0x9855u)  /* U+7BED CJK UNIFIED IDEOGRAPH-7BED */
#define SJISLIT_TABLE_篳(f) f("\xe2\xc8", 0xe2c8u)  /* U+7BF3 CJK UNIFIED IDEOGRAPH-7BF3 */
#define SJISLIT_TABLE_篶(f) f("\xe2\xcc", 0xe2ccu)  /* U+7BF6 CJK UNIFIED IDEOGRAPH-7BF6 */
#define SJISLIT_TABLE_篷(f) f("\xe2\xc9", 0xe2c9u)  /* U+7BF7 CJK UNIFIED IDEOGRAPH-7BF7 */
#define SJISLIT_TABLE_簀(f) f("\xe2\xc5", 0xe2c5u)  /* U+7C00 CJK UNIFIED IDEOGRAPH-7C00 */
#define SJISLIT_TABLE_簇(f) f("\xe2\xc6", 0xe2c6u)  /* U+7C07 CJK UNIFIED IDEOGRAPH-7C07 */
#define SJISLIT_TABLE_簍(f) f("\xe2\xcb", 0xe2cbu)  /* U+7C0D CJK UNIFIED IDEOGRAPH-7C0D */
#define SJISLIT_TABLE_簑(f) f("\xe2\xc0", 0xe2c0u)  /* U+7C11 CJK UNIFIED IDEOGRAPH-7C11 */
#define SJISLIT_TABLE_簒(f) f("\x99\xd3", 0x99d3u)  /* U+7C12 CJK UNIFIED IDEOGRAPH-7C12 */
#define SJISLIT_TABLE_簓(f) f("\xe2\xc7", 0xe2c7u)  /* U+7C13 CJK UNIFIED IDEOGRAPH-7C13 */
#define SJISLIT_TABLE_簔(f) f("\xe2\xc1", 0xe2c1u)  /* U+7C14 CJK UNIFIED IDEOGRAPH-7C14 */
#define SJISLIT_TABLE_簗(f) f("\xe2\xca", 0xe2cau)  /* U+7C17 CJK UNIFIED IDEOGRAPH-7C17 */
#define SJISLIT_TABLE_簟(f) f("\xe2\xd0", 0xe2d0u)  /* U+7C1F CJK UNIFIED IDEOGRAPH-7C1F */
#define SJISLIT_TABLE_簡(f) f("\x8a\xc8", 0x8ac8u)  /* U+7C21 CJK UNIFIED IDEOGRAPH-7C21 */
#define SJISLIT_TABLE_簣(f) f("\xe2\xcd", 0xe2cdu)  /* U+7C23 CJK UNIFIED IDEOGRAPH-7C23 */
#define SJISLIT_TABLE_簧(f) f("\xe2\xce", 0xe2ceu)  /* U+7C27 CJK UNIFIED IDEOGRAPH-7C27 */
#define SJISLIT_TABLE_簪(f) f("\xe2\xcf", 0xe2cfu)  /* U+7C2A CJK UNIFIED IDEOGRAPH-7C2A */
#define SJISLIT_TABLE_簫(f) f("\xe2\xd2", 0xe2d2u)  /* U+7C2B CJK UNIFIED IDEOGRAPH-7C2B */
#define SJISLIT_TABLE_簷(f) f("\xe2\xd1", 0xe2d1u)  /* U+7C37 CJK UNIFIED IDEOGRAPH-7C37 */
#define SJISLIT_TABLE_簸(f) f("\x94\xf4", 0x94f4u)  /* U+7C38 CJK UNIFIED IDEOGRAPH-7C38 */
#define SJISLIT_TABLE_簽(f) f("\xe2\xd3", 0xe2d3u)  /* U+7C3D CJK UNIFIED IDEOGRAPH-7C3D */
#define SJISLIT_TABLE_簾(f) f("\x97\xfa", 0x97fau)  /* U+7C3E CJK UNIFIED IDEOGRAPH-7C3E */
#define SJISLIT_TABLE_簿(f) f("\x95\xeb", 0x95ebu)  /* U+7C3F CJK UNIFIED IDEOGRAPH-7C3F */
#define SJISLIT_TABLE_籀(f) f("\xe2\xd8", 0xe2d8u)  /* U+7C40 CJK UNIFIED IDEOGRAPH-7C40 */
#define SJISLIT_TABLE_籃(f) f("\xe2\xd5", 0xe2d5u)  /* U+7C43 CJK UNIFIED IDEOGRAPH-7C43 */
#define SJISLIT_TABLE_籌(f) f("\xe2\xd4", 0xe2d4u)  /* U+7C4C CJK UNIFIED IDEOGRAPH-7C4C */
#define SJISLIT_TABLE_籍(f) f("\x90\xd0", 0x90d0u)  /* U+7C4D CJK UNIFIED IDEOGRAPH-7C4D */
#define SJISLIT_TABLE_籏(f) f("\xe2\xd7", 0xe2d7u)  /* U+7C4F CJK UNIFIED IDEOGRAPH-7C4F */
#define SJISLIT_TABLE_籐(f) f("\xe2\xd9", 0xe2d9u)  /* U+7C50 CJK UNIFIED IDEOGRAPH-7C50 */
#define SJISLIT_TABLE_籔(f) f("\xe2\xd6", 0xe2d6u)  /* U+7C54 CJK UNIFIED IDEOGRAPH-7C54 */
#define SJISLIT_TABLE_籖(f) f("\xe2\xdd", 0xe2ddu)  /* U+7C56 CJK UNIFIED IDEOGRAPH-7C56 */
#define SJISLIT_TABLE_籘(f) f("\xe2\xda", 0xe2dau)  /* U+7C58 CJK UNIFIED IDEOGRAPH-7C58 */
#define SJISLIT_TABLE_籟(f) f("\xe2\xdb", 0xe2dbu)  /* U+7C5F CJK UNIFIED IDEOGRAPH-7C5F */
#define SJISLIT_TABLE_籠(f) f("\xe2\xc4", 0xe2c4u)  /* U+7C60 CJK UNIFIED IDEOGRAPH-7C60 */
#define SJISLIT_TABLE_籤(f) f("\xe2\xdc", 0xe2dcu)  /* U+7C64 CJK UNIFIED IDEOGRAPH-7C64 */
#define SJISLIT_TABLE_籥(f) f("\xe2\xde", 0xe2deu)  /* U+7C65 CJK UNIFIED IDEOGRAPH-7C65 */
#define SJISLIT_TABLE_籬(f) f("\xe2\xdf", 0xe2dfu)  /* U+7C6C CJK UNIFIED IDEOGRAPH-7C6C */
#define SJISLIT_TABLE_米(f) f("\x95\xc4", 0x95c4u)  /* U+7C73 CJK UNIFIED IDEOGRAPH-7C73 */
#define SJISLIT_TABLE_籵(f) f("\xe2\xe0", 0xe2e0u)  /* U+7C75 CJK UNIFIED IDEOGRAPH-7C75 */
#define SJISLIT_TABLE_籾(f) f("\x96\xe0", 0x96e0u)  /* U+7C7E CJK UNIFIED IDEOGRAPH-7C7E */
#define SJISLIT_TABLE_粁(f) f("\x8b\xcc", 0x8bccu)  /* U+7C81 CJK UNIFIED IDEOGRAPH-7C81 */
#define SJISLIT_TABLE_粂(f) f("\x8c\x48", 0x8c48u)  /* U+7C82 CJK UNIFIED IDEOGRAPH-7C82 */
#define SJISLIT_TABLE_粃(f) f("\xe2\xe1", 0xe2e1u)  /* U+7C83 CJK UNIFIED IDEOGRAPH-7C83 */
#define SJISLIT_TABLE_粉(f) f("\x95\xb2", 0x95b2u)  /* U+7C89 CJK UNIFIED IDEOGRAPH-7C89 */
#define SJISLIT_TABLE_粋(f) f("\x90\x88", 0x9088u)  /* U+7C8B CJK UNIFIED IDEOGRAPH-7C8B */
#define SJISLIT_TABLE_粍(f) f("\x96\xae", 0x96aeu)  /* U+7C8D CJK UNIFIED IDEOGRAPH-7C8D */
#define SJISLIT_TABLE_粐(f) f("\xe2\xe2", 0xe2e2u)  /* U+7C90 CJK UNIFIED IDEOGRAPH-7C90 */
#define SJISLIT_TABLE_粒(f) f("\x97\xb1", 0x97b1u)  /* U+7C92 CJK UNIFIED IDEOGRAPH-7C92 */
#define SJISLIT_TABLE_粕(f) f("\x94\x94", 0x9494u)  /* U+7C95 CJK UNIFIED IDEOGRAPH-7C95 */
#define SJISLIT_TABLE_粗(f) f("\x91\x65", 0x9165u)  /* U+7C97 CJK UNIFIED IDEOGRAPH-7C97 */
#define SJISLIT_TABLE_粘(f) f("\x94\x53", 0x9453u)  /* U+7C98 CJK UNIFIED IDEOGRAPH-7C98 */
#define SJISLIT_TABLE_粛(f) f("\x8f\x6c", 0x8f6cu)  /* U+7C9B CJK UNIFIED IDEOGRAPH-7C9B */
#define SJISLIT_TABLE_粟(f) f("\x88\xbe", 0x88beu)  /* U+7C9F CJK UNIFIED IDEOGRAPH-7C9F */
#define SJISLIT_TABLE_粡(f) f("\xe2\xe7", 0xe2e7u)  /* U+7CA1 CJK UNIFIED IDEOGRAPH-7CA1 */
#define SJISLIT_TABLE_粢(f) f("\xe2\xe5", 0xe2e5u)  /* U+7CA2 CJK UNIFIED IDEOGRAPH-7CA2 */
#define SJISLIT_TABLE_粤(f) f("\xe2\xe3", 0xe2e3u)  /* U+7CA4 CJK UNIFIED IDEOGRAPH-7CA4 */
#define SJISLIT_TABLE_粥(f) f("\x8a\x9f", 0x8a9fu)  /* U+7CA5 CJK UNIFIED IDEOGRAPH-7CA5 */
#define SJISLIT_TABLE_粧(f) f("\x8f\xcf", 0x8fcfu)  /* U+7CA7 CJK UNIFIED IDEOGRAPH-7CA7 */
#define SJISLIT_TABLE_粨(f) f("\xe2\xe8", 0xe2e8u)  /* U+7CA8 CJK UNIFIED IDEOGRAPH-7CA8 */
#define SJISLIT_TABLE_粫(f) f("\xe2\xe6", 0xe2e6u)  /* U+7CAB CJK UNIFIED IDEOGRAPH-7CAB */
#define SJISLIT_TABLE_粭(f) f("\xe2\xe4", 0xe2e4u)  /* U+7CAD CJK UNIFIED IDEOGRAPH-7CAD */
#define SJISLIT_TABLE_粮(f) f("\xe2\xec", 0xe2ecu)  /* U+7CAE CJK UNIFIED IDEOGRAPH-7CAE */
#define SJISLIT_TABLE_粱(f) f("\xe2\xeb", 0xe2ebu)  /* U+7CB1 CJK UNIFIED IDEOGRAPH-7CB1 */
#define SJISLIT_TABLE_粲(f) f("\xe2\xea", 0xe2eau)  /* U+7CB2 CJK UNIFIED IDEOGRAPH-7CB2 */
#define SJISLIT_TABLE_粳(f) f("\xe2\xe9", 0xe2e9u)  /* U+7CB3 CJK UNIFIED IDEOGRAPH-7CB3 */
#define SJISLIT_TABLE_粹(f) f("\xe2\xed", 0xe2edu)  /* U+7CB9 CJK UNIFIED IDEOGRAPH-7CB9 */
#define SJISLIT_TABLE_粽(f) f("\xe2\xee", 0xe2eeu)  /* U+7CBD CJK UNIFIED IDEOGRAPH-7CBD */
#define SJISLIT_TABLE_精(f) f("\x90\xb8", 0x90b8u)  /* U+7CBE CJK UNIFIED IDEOGRAPH-7CBE */
#define SJISLIT_TABLE_糀(f) f("\xe2\xef", 0xe2efu)  /* U+7CC0 CJK UNIFIED IDEOGRAPH-7CC0 */
#define SJISLIT_TABLE_糂(f) f("\xe2\xf1", 0xe2f1u)  /* U+7CC2 CJK UNIFIED IDEOGRAPH-7CC2 */
#define SJISLIT_TABLE_糅(f) f("\xe2\xf0", 0xe2f0u)  /* U+7CC5 CJK UNIFIED IDEOGRAPH-7CC5 */
#define SJISLIT_TABLE_糊(f) f("\x8c\xd0", 0x8cd0u)  /* U+7CCA CJK UNIFIED IDEOGRAPH-7CCA */
#define SJISLIT_TABLE_糎(f) f("\x91\x57", 0x9157u)  /* U+7CCE CJK UNIFIED IDEOGRAPH-7CCE */
#define SJISLIT_TABLE_糒(f) f("\xe2\xf3", 0xe2f3u)  /* U+7CD2 CJK UNIFIED IDEOGRAPH-7CD2 */
#define SJISLIT_TABLE_糖(f) f("\x93\x9c", 0x939cu)  /* U+7CD6 CJK UNIFIED IDEOGRAPH-7CD6 */
#define SJISLIT_TABLE_糘(f) f("\xe2\xf2", 0xe2f2u)  /* U+7CD8 CJK UNIFIED IDEOGRAPH-7CD8 */
#define SJISLIT_TABLE_糜(f) f("\xe2\xf4", 0xe2f4u)  /* U+7CDC CJK UNIFIED IDEOGRAPH-7CDC */
#define SJISLIT_TABLE_糞(f) f("\x95\xb3", 0x95b3u)  /* U+7CDE CJK UNIFIED IDEOGRAPH-7CDE */
#define SJISLIT_TABLE_糟(f) f("\x91\x8c", 0x918cu)  /* U+7CDF CJK UNIFIED IDEOGRAPH-7CDF */
#define SJISLIT_TABLE_糠(f) f("\x8d\x66", 0x8d66u)  /* U+7CE0 CJK UNIFIED IDEOGRAPH-7CE0 */
#define SJISLIT_TABLE_糢(f) f("\xe2\xf5", 0xe2f5u)  /* U+7CE2 CJK UNIFIED IDEOGRAPH-7CE2 */
#define SJISLIT_TABLE_糧(f) f("\x97\xc6", 0x97c6u)  /* U+7CE7 CJK UNIFIED IDEOGRAPH-7CE7 */
#define SJISLIT_TABLE_糯(f) f("\xe2\xf7", 0xe2f7u)  /* U+7CEF CJK UNIFIED IDEOGRAPH-7CEF */
#define SJISLIT_TABLE_糲(f) f("\xe2\xf8", 0xe2f8u)  /* U+7CF2 CJK UNIFIED IDEOGRAPH-7CF2 */
#define SJISLIT_TABLE_糴(f) f("\xe2\xf9", 0xe2f9u)  /* U+7CF4 CJK UNIFIED IDEOGRAPH-7CF4 */
#define SJISLIT_TABLE_糶(f) f("\xe2\xfa", 0xe2fau)  /* U+7CF6 CJK UNIFIED IDEOGRAPH-7CF6 */
#define SJISLIT_TABLE_糸(f) f("\x8e\x85", 0x8e85u)  /* U+7CF8 CJK UNIFIED IDEOGRAPH-7CF8 */
#define SJISLIT_TABLE_糺(f) f("\xe2\xfb", 0xe2fbu)  /* U+7CFA CJK UNIFIED IDEOGRAPH-7CFA */
#define SJISLIT_TABLE_系(f) f("\x8c\x6e", 0x8c6eu)  /* U+7CFB CJK UNIFIED IDEOGRAPH-7CFB */
#define SJISLIT_TABLE_糾(f) f("\x8b\x8a", 0x8b8au)  /* U+7CFE CJK UNIFIED IDEOGRAPH-7CFE */
#define SJISLIT_TABLE_紀(f) f("\x8b\x49", 0x8b49u)  /* U+7D00 CJK UNIFIED IDEOGRAPH-7D00 */
#define SJISLIT_TABLE_紂(f) f("\xe3\x40", 0xe340u)  /* U+7D02 CJK UNIFIED IDEOGRAPH-7D02 */
#define SJISLIT_TABLE_約(f) f("\x96\xf1", 0x96f1u)  /* U+7D04 CJK UNIFIED IDEOGRAPH-7D04 */
#define SJISLIT_TABLE_紅(f) f("\x8d\x67", 0x8d67u)  /* U+7D05 CJK UNIFIED IDEOGRAPH-7D05 */
#define SJISLIT_TABLE_紆(f) f("\xe2\xfc", 0xe2fcu)  /* U+7D06 CJK UNIFIED IDEOGRAPH-7D06 */
#define SJISLIT_TABLE_紊(f) f("\xe3\x43", 0xe343u)  /* U+7D0A CJK UNIFIED IDEOGRAPH-7D0A */
#define SJISLIT_TABLE_紋(f) f("\x96\xe4", 0x96e4u)  /* U+7D0B CJK UNIFIED IDEOGRAPH-7D0B */
#define SJISLIT_TABLE_納(f) f("\x94\x5b", 0x945bu)  /* U+7D0D CJK UNIFIED IDEOGRAPH-7D0D */
#define SJISLIT_TABLE_紐(f) f("\x95\x52", 0x9552u)  /* U+7D10 CJK UNIFIED IDEOGRAPH-7D10 */
#define SJISLIT_TABLE_純(f) f("\x8f\x83", 0x8f83u)  /* U+7D14 CJK UNIFIED IDEOGRAPH-7D14 */
#define SJISLIT_TABLE_紕(f) f("\xe3\x42", 0xe342u)  /* U+7D15 CJK UNIFIED IDEOGRAPH-7D15 */
#define SJISLIT_TABLE_紗(f) f("\x8e\xd1", 0x8ed1u)  /* U+7D17 CJK UNIFIED IDEOGRAPH-7D17 */
#define SJISLIT_TABLE_紘(f) f("\x8d\x68", 0x8d68u)  /* U+7D18 CJK UNIFIED IDEOGRAPH-7D18 */
#define SJISLIT_TABLE_紙(f) f("\x8e\x86", 0x8e86u)  /* U+7D19 CJK UNIFIED IDEOGRAPH-7D19 */
#define SJISLIT_TABLE_級(f) f("\x8b\x89", 0x8b89u)  /* U+7D1A CJK UNIFIED IDEOGRAPH-7D1A */
#define SJISLIT_TABLE_紛(f) f("\x95\xb4", 0x95b4u)  /* U+7D1B CJK UNIFIED IDEOGRAPH-7D1B */
#define SJISLIT_TABLE_紜(f) f("\xe3\x41", 0xe341u)  /* U+7D1C CJK UNIFIED IDEOGRAPH-7D1C */
#define SJISLIT_TABLE_素(f) f("\x91\x66", 0x9166u)  /* U+7D20 CJK UNIFIED IDEOGRAPH-7D20 */
#define SJISLIT_TABLE_紡(f) f("\x96\x61", 0x9661u)  /* U+7D21 CJK UNIFIED IDEOGRAPH-7D21 */
#define SJISLIT_TABLE_索(f) f("\x8d\xf5", 0x8df5u)  /* U+7D22 CJK UNIFIED IDEOGRAPH-7D22 */
#define SJISLIT_TABLE_紫(f) f("\x8e\x87", 0x8e87u)  /* U+7D2B CJK UNIFIED IDEOGRAPH-7D2B */
#define SJISLIT_TABLE_紬(f) f("\x92\xdb", 0x92dbu)  /* U+7D2C CJK UNIFIED IDEOGRAPH-7D2C */
#define SJISLIT_TABLE_紮(f) f("\xe3\x46", 0xe346u)  /* U+7D2E CJK UNIFIED IDEOGRAPH-7D2E */
#define SJISLIT_TABLE_累(f) f("\x97\xdd", 0x97ddu)  /* U+7D2F CJK UNIFIED IDEOGRAPH-7D2F */
#define SJISLIT_TABLE_細(f) f("\x8d\xd7", 0x8dd7u)  /* U+7D30 CJK UNIFIED IDEOGRAPH-7D30 */
#define SJISLIT_TABLE_紲(f) f("\xe3\x47", 0xe347u)  /* U+7D32 CJK UNIFIED IDEOGRAPH-7D32 */
#define SJISLIT_TABLE_紳(f) f("\x90\x61", 0x9061u)  /* U+7D33 CJK UNIFIED IDEOGRAPH-7D33 */
#define SJISLIT_TABLE_紵(f) f("\xe3\x49", 0xe349u)  /* U+7D35 CJK UNIFIED IDEOGRAPH-7D35 */
#define SJISLIT_TABLE_紹(f) f("\x8f\xd0", 0x8fd0u)  /* U+7D39 CJK UNIFIED IDEOGRAPH-7D39 */
#define SJISLIT_TABLE_紺(f) f("\x8d\xae", 0x8daeu)  /* U+7D3A CJK UNIFIED IDEOGRAPH-7D3A */
#define SJISLIT_TABLE_紿(f) f("\xe3\x48", 0xe348u)  /* U+7D3F CJK UNIFIED IDEOGRAPH-7D3F */
#define SJISLIT_TABLE_終(f) f("\x8f\x49", 0x8f49u)  /* U+7D42 CJK UNIFIED IDEOGRAPH-7D42 */
#define SJISLIT_TABLE_絃(f) f("\x8c\xbc", 0x8cbcu)  /* U+7D43 CJK UNIFIED IDEOGRAPH-7D43 */
#define SJISLIT_TABLE_組(f) f("\x91\x67", 0x9167u)  /* U+7D44 CJK UNIFIED IDEOGRAPH-7D44 */
#define SJISLIT_TABLE_絅(f) f("\xe3\x44", 0xe344u)  /* U+7D45 CJK UNIFIED IDEOGRAPH-7D45 */
#define SJISLIT_TABLE_絆(f) f("\xe3\x4a", 0xe34au)  /* U+7D46 CJK UNIFIED IDEOGRAPH-7D46 */
#define SJISLIT_TABLE_絈(f) f("\xee\x6d", 0xee6du)  /* U+7D48 CJK UNIFIED IDEOGRAPH-7D48 */
#define SJISLIT_TABLE_絋(f) f("\xe3\x45", 0xe345u)  /* U+7D4B CJK UNIFIED IDEOGRAPH-7D4B */
#define SJISLIT_TABLE_経(f) f("\x8c\x6f", 0x8c6fu)  /* U+7D4C CJK UNIFIED IDEOGRAPH-7D4C */
#define SJISLIT_TABLE_絎(f) f("\xe3\x4d", 0xe34du)  /* U+7D4E CJK UNIFIED IDEOGRAPH-7D4E */
#define SJISLIT_TABLE_絏(f) f("\xe3\x51", 0xe351u)  /* U+7D4F CJK UNIFIED IDEOGRAPH-7D4F */
#define SJISLIT_TABLE_結(f) f("\x8c\x8b", 0x8c8bu)  /* U+7D50 CJK UNIFIED IDEOGRAPH-7D50 */
#define SJISLIT_TABLE_絖(f) f("\xe3\x4c", 0xe34cu)  /* U+7D56 CJK UNIFIED IDEOGRAPH-7D56 */
#define SJISLIT_TABLE_絛(f) f("\xe3\x55", 0xe355u)  /* U+7D5B CJK UNIFIED IDEOGRAPH-7D5B */
#define SJISLIT_TABLE_絜(f) f("\xee\x6e", 0xee6eu)  /* U+7D5C CJK UNIFIED IDEOGRAPH-7D5C */
#define SJISLIT_TABLE_絞(f) f("\x8d\x69", 0x8d69u)  /* U+7D5E CJK UNIFIED IDEOGRAPH-7D5E */
#define SJISLIT_TABLE_絡(f) f("\x97\x8d", 0x978du)  /* U+7D61 CJK UNIFIED IDEOGRAPH-7D61 */
#define SJISLIT_TABLE_絢(f) f("\x88\xba", 0x88bau)  /* U+7D62 CJK UNIFIED IDEOGRAPH-7D62 */
#define SJISLIT_TABLE_絣(f) f("\xe3\x52", 0xe352u)  /* U+7D63 CJK UNIFIED IDEOGRAPH-7D63 */
#define SJISLIT_TABLE_給(f) f("\x8b\x8b", 0x8b8bu)  /* U+7D66 CJK UNIFIED IDEOGRAPH-7D66 */
#define SJISLIT_TABLE_絨(f) f("\xe3\x4f", 0xe34fu)  /* U+7D68 CJK UNIFIED IDEOGRAPH-7D68 */
#define SJISLIT_TABLE_絮(f) f("\xe3\x50", 0xe350u)  /* U+7D6E CJK UNIFIED IDEOGRAPH-7D6E */
#define SJISLIT_TABLE_統(f) f("\x93\x9d", 0x939du)  /* U+7D71 CJK UNIFIED IDEOGRAPH-7D71 */
#define SJISLIT_TABLE_絲(f) f("\xe3\x4e", 0xe34eu)  /* U+7D72 CJK UNIFIED IDEOGRAPH-7D72 */
#define SJISLIT_TABLE_絳(f) f("\xe3\x4b", 0xe34bu)  /* U+7D73 CJK UNIFIED IDEOGRAPH-7D73 */
#define SJISLIT_TABLE_絵(f) f("\x8a\x47", 0x8a47u)  /* U+7D75 CJK UNIFIED IDEOGRAPH-7D75 */
#define SJISLIT_TABLE_絶(f) f("\x90\xe2", 0x90e2u)  /* U+7D76 CJK UNIFIED IDEOGRAPH-7D76 */
#define SJISLIT_TABLE_絹(f) f("\x8c\xa6", 0x8ca6u)  /* U+7D79 CJK UNIFIED IDEOGRAPH-7D79 */
#define SJISLIT_TABLE_絽(f) f("\xe3\x57", 0xe357u)  /* U+7D7D CJK UNIFIED IDEOGRAPH-7D7D */
#define SJISLIT_TABLE_綉(f) f("\xe3\x54", 0xe354u)  /* U+7D89 CJK UNIFIED IDEOGRAPH-7D89 */
#define SJISLIT_TABLE_綏(f) f("\xe3\x56", 0xe356u)  /* U+7D8F CJK UNIFIED IDEOGRAPH-7D8F */
#define SJISLIT_TABLE_經(f) f("\xe3\x53", 0xe353u)  /* U+7D93 CJK UNIFIED IDEOGRAPH-7D93 */
#define SJISLIT_TABLE_継(f) f("\x8c\x70", 0x8c70u)  /* U+7D99 CJK UNIFIED IDEOGRAPH-7D99 */
#define SJISLIT_TABLE_続(f) f("\x91\xb1", 0x91b1u)  /* U+7D9A CJK UNIFIED IDEOGRAPH-7D9A */
#define SJISLIT_TABLE_綛(f) f("\xe3\x58", 0xe358u)  /* U+7D9B CJK UNIFIED IDEOGRAPH-7D9B */
#define SJISLIT_TABLE_綜(f) f("\x91\x8e", 0x918eu)  /* U+7D9C CJK UNIFIED IDEOGRAPH-7D9C */
#define SJISLIT_TABLE_綟(f) f("\xe3\x65", 0xe365u)  /* U+7D9F CJK UNIFIED IDEOGRAPH-7D9F */
#define SJISLIT_TABLE_綠(f) f("\xee\x70", 0xee70u)  /* U+7DA0 CJK UNIFIED IDEOGRAPH-7DA0 */
#define SJISLIT_TABLE_綢(f) f("\xe3\x61", 0xe361u)  /* U+7DA2 CJK UNIFIED IDEOGRAPH-7DA2 */
#define SJISLIT_TABLE_綣(f) f("\xe3\x5b", 0xe35bu)  /* U+7DA3 CJK UNIFIED IDEOGRAPH-7DA3 */
#define SJISLIT_TABLE_綫(f) f("\xe3\x5f", 0xe35fu)  /* U+7DAB CJK UNIFIED IDEOGRAPH-7DAB */
#define SJISLIT_TABLE_綬(f) f("\x8e\xf8", 0x8ef8u)  /* U+7DAC CJK UNIFIED IDEOGRAPH-7DAC */
#define SJISLIT_TABLE_維(f) f("\x88\xdb", 0x88dbu)  /* U+7DAD CJK UNIFIED IDEOGRAPH-7DAD */
#define SJISLIT_TABLE_綮(f) f("\xe3\x5a", 0xe35au)  /* U+7DAE CJK UNIFIED IDEOGRAPH-7DAE */
#define SJISLIT_TABLE_綯(f) f("\xe3\x62", 0xe362u)  /* U+7DAF CJK UNIFIED IDEOGRAPH-7DAF */
#define SJISLIT_TABLE_綰(f) f("\xe3\x66", 0xe366u)  /* U+7DB0 CJK UNIFIED IDEOGRAPH-7DB0 */
#define SJISLIT_TABLE_綱(f) f("\x8d\x6a", 0x8d6au)  /* U+7DB1 CJK UNIFIED IDEOGRAPH-7DB1 */
#define SJISLIT_TABLE_網(f) f("\x96\xd4", 0x96d4u)  /* U+7DB2 CJK UNIFIED IDEOGRAPH-7DB2 */
#define SJISLIT_TABLE_綴(f) f("\x92\xd4", 0x92d4u)  /* U+7DB4 CJK UNIFIED IDEOGRAPH-7DB4 */
#define SJISLIT_TABLE_綵(f) f("\xe3\x5c", 0xe35cu)  /* U+7DB5 CJK UNIFIED IDEOGRAPH-7DB5 */
#define SJISLIT_TABLE_綷(f) f("\xee\x6f", 0xee6fu)  /* U+7DB7 CJK UNIFIED IDEOGRAPH-7DB7 */
#define SJISLIT_TABLE_綸(f) f("\xe3\x64", 0xe364u)  /* U+7DB8 CJK UNIFIED IDEOGRAPH-7DB8 */
#define SJISLIT_TABLE_綺(f) f("\xe3\x59", 0xe359u)  /* U+7DBA CJK UNIFIED IDEOGRAPH-7DBA */
#define SJISLIT_TABLE_綻(f) f("\x92\x5d", 0x925du)  /* U+7DBB CJK UNIFIED IDEOGRAPH-7DBB */
#define SJISLIT_TABLE_綽(f) f("\xe3\x5e", 0xe35eu)  /* U+7DBD CJK UNIFIED IDEOGRAPH-7DBD */
#define SJISLIT_TABLE_綾(f) f("\x88\xbb", 0x88bbu)  /* U+7DBE CJK UNIFIED IDEOGRAPH-7DBE */
#define SJISLIT_TABLE_綿(f) f("\x96\xc8", 0x96c8u)  /* U+7DBF CJK UNIFIED IDEOGRAPH-7DBF */
#define SJISLIT_TABLE_緇(f) f("\xe3\x5d", 0xe35du)  /* U+7DC7 CJK UNIFIED IDEOGRAPH-7DC7 */
#define SJISLIT_TABLE_緊(f) f("\x8b\xd9", 0x8bd9u)  /* U+7DCA CJK UNIFIED IDEOGRAPH-7DCA */
#define SJISLIT_TABLE_緋(f) f("\x94\xea", 0x94eau)  /* U+7DCB CJK UNIFIED IDEOGRAPH-7DCB */
#define SJISLIT_TABLE_総(f) f("\x91\x8d", 0x918du)  /* U+7DCF CJK UNIFIED IDEOGRAPH-7DCF */
#define SJISLIT_TABLE_緑(f) f("\x97\xce", 0x97ceu)  /* U+7DD1 CJK UNIFIED IDEOGRAPH-7DD1 */
#define SJISLIT_TABLE_緒(f) f("\x8f\x8f", 0x8f8fu)  /* U+7DD2 CJK UNIFIED IDEOGRAPH-7DD2 */
#define SJISLIT_TABLE_緕(f) f("\xe3\x8e", 0xe38eu)  /* U+7DD5 CJK UNIFIED IDEOGRAPH-7DD5 */
#define SJISLIT_TABLE_緖(f) f("\xee\x71", 0xee71u)  /* U+7DD6 CJK UNIFIED IDEOGRAPH-7DD6 */
#define SJISLIT_TABLE_緘(f) f("\xe3\x67", 0xe367u)  /* U+7DD8 CJK UNIFIED IDEOGRAPH-7DD8 */
#define SJISLIT_TABLE_線(f) f("\x90\xfc", 0x90fcu)  /* U+7DDA CJK UNIFIED IDEOGRAPH-7DDA */
#define SJISLIT_TABLE_緜(f) f("\xe3\x63", 0xe363u)  /* U+7DDC CJK UNIFIED IDEOGRAPH-7DDC */
#define SJISLIT_TABLE_緝(f) f("\xe3\x68", 0xe368u)  /* U+7DDD CJK UNIFIED IDEOGRAPH-7DDD */
#define SJISLIT_TABLE_緞(f) f("\xe3\x6a", 0xe36au)  /* U+7DDE CJK UNIFIED IDEOGRAPH-7DDE */
#define SJISLIT_TABLE_締(f) f("\x92\xf7", 0x92f7u)  /* U+7DE0 CJK UNIFIED IDEOGRAPH-7DE0 */
#define SJISLIT_TABLE_緡(f) f("\xe3\x6d", 0xe36du)  /* U+7DE1 CJK UNIFIED IDEOGRAPH-7DE1 */
#define SJISLIT_TABLE_緤(f) f("\xe3\x69", 0xe369u)  /* U+7DE4 CJK UNIFIED IDEOGRAPH-7DE4 */
#define SJISLIT_TABLE_編(f) f("\x95\xd2", 0x95d2u)  /* U+7DE8 CJK UNIFIED IDEOGRAPH-7DE8 */
#define SJISLIT_TABLE_緩(f) f("\x8a\xc9", 0x8ac9u)  /* U+7DE9 CJK UNIFIED IDEOGRAPH-7DE9 */
#define SJISLIT_TABLE_緬(f) f("\x96\xc9", 0x96c9u)  /* U+7DEC CJK UNIFIED IDEOGRAPH-7DEC */
#define SJISLIT_TABLE_緯(f) f("\x88\xdc", 0x88dcu)  /* U+7DEF CJK UNIFIED IDEOGRAPH-7DEF */
#define SJISLIT_TABLE_緲(f) f("\xe3\x6c", 0xe36cu)  /* U+7DF2 CJK UNIFIED IDEOGRAPH-7DF2 */
#define SJISLIT_TABLE_練(f) f("\x97\xfb", 0x97fbu)  /* U+7DF4 CJK UNIFIED IDEOGRAPH-7DF4 */
#define SJISLIT_TABLE_緻(f) f("\xe3\x6b", 0xe36bu)  /* U+7DFB CJK UNIFIED IDEOGRAPH-7DFB */
#define SJISLIT_TABLE_縁(f) f("\x89\x8f", 0x898fu)  /* U+7E01 CJK UNIFIED IDEOGRAPH-7E01 */
#define SJISLIT_TABLE_縄(f) f("\x93\xea", 0x93eau)  /* U+7E04 CJK UNIFIED IDEOGRAPH-7E04 */
#define SJISLIT_TABLE_縅(f) f("\xe3\x6e", 0xe36eu)  /* U+7E05 CJK UNIFIED IDEOGRAPH-7E05 */
#define SJISLIT_TABLE_縉(f) f("\xe3\x75", 0xe375u)  /* U+7E09 CJK UNIFIED IDEOGRAPH-7E09 */
#define SJISLIT_TABLE_縊(f) f("\xe3\x6f", 0xe36fu)  /* U+7E0A CJK UNIFIED IDEOGRAPH-7E0A */
#define SJISLIT_TABLE_縋(f) f("\xe3\x76", 0xe376u)  /* U+7E0B CJK UNIFIED IDEOGRAPH-7E0B */
#define SJISLIT_TABLE_縒(f) f("\xe3\x72", 0xe372u)  /* U+7E12 CJK UNIFIED IDEOGRAPH-7E12 */
#define SJISLIT_TABLE_縛(f) f("\x94\x9b", 0x949bu)  /* U+7E1B CJK UNIFIED IDEOGRAPH-7E1B */
#define SJISLIT_TABLE_縞(f) f("\x8e\xc8", 0x8ec8u)  /* U+7E1E CJK UNIFIED IDEOGRAPH-7E1E */
#define SJISLIT_TABLE_縟(f) f("\xe3\x74", 0xe374u)  /* U+7E1F CJK UNIFIED IDEOGRAPH-7E1F */
#define SJISLIT_TABLE_縡(f) f("\xe3\x71", 0xe371u)  /* U+7E21 CJK UNIFIED IDEOGRAPH-7E21 */
#define SJISLIT_TABLE_縢(f) f("\xe3\x77", 0xe377u)  /* U+7E22 CJK UNIFIED IDEOGRAPH-7E22 */
#define SJISLIT_TABLE_縣(f) f("\xe3\x70", 0xe370u)  /* U+7E23 CJK UNIFIED IDEOGRAPH-7E23 */
#define SJISLIT_TABLE_縦(f) f("\x8f\x63", 0x8f63u)  /* U+7E26 CJK UNIFIED IDEOGRAPH-7E26 */
#define SJISLIT_TABLE_縫(f) f("\x96\x44", 0x9644u)  /* U+7E2B CJK UNIFIED IDEOGRAPH-7E2B */
#define SJISLIT_TABLE_縮(f) f("\x8f\x6b", 0x8f6bu)  /* U+7E2E CJK UNIFIED IDEOGRAPH-7E2E */
#define SJISLIT_TABLE_縱(f) f("\xe3\x73", 0xe373u)  /* U+7E31 CJK UNIFIED IDEOGRAPH-7E31 */
#define SJISLIT_TABLE_縲(f) f("\xe3\x80", 0xe380u)  /* U+7E32 CJK UNIFIED IDEOGRAPH-7E32 */
#define SJISLIT_TABLE_縵(f) f("\xe3\x7b", 0xe37bu)  /* U+7E35 CJK UNIFIED IDEOGRAPH-7E35 */
#define SJISLIT_TABLE_縷(f) f("\xe3\x7e", 0xe37eu)  /* U+7E37 CJK UNIFIED IDEOGRAPH-7E37 */
#define SJISLIT_TABLE_縹(f) f("\xe3\x7c", 0xe37cu)  /* U+7E39 CJK UNIFIED IDEOGRAPH-7E39 */
#define SJISLIT_TABLE_縺(f) f("\xe3\x81", 0xe381u)  /* U+7E3A CJK UNIFIED IDEOGRAPH-7E3A */
#define SJISLIT_TABLE_縻(f) f("\xe3\x7a", 0xe37au)  /* U+7E3B CJK UNIFIED IDEOGRAPH-7E3B */
#define SJISLIT_TABLE_總(f) f("\xe3\x60", 0xe360u)  /* U+7E3D CJK UNIFIED IDEOGRAPH-7E3D */
#define SJISLIT_TABLE_績(f) f("\x90\xd1", 0x90d1u)  /* U+7E3E CJK UNIFIED IDEOGRAPH-7E3E */
#define SJISLIT_TABLE_繁(f) f("\x94\xc9", 0x94c9u)  /* U+7E41 CJK UNIFIED IDEOGRAPH-7E41 */
#define SJISLIT_TABLE_繃(f) f("\xe3\x7d", 0xe37du)  /* U+7E43 CJK UNIFIED IDEOGRAPH-7E43 */
#define SJISLIT_TABLE_繆(f) f("\xe3\x78", 0xe378u)  /* U+7E46 CJK UNIFIED IDEOGRAPH-7E46 */
#define SJISLIT_TABLE_繊(f) f("\x91\x40", 0x9140u)  /* U+7E4A CJK UNIFIED IDEOGRAPH-7E4A */
#define SJISLIT_TABLE_繋(f) f("\x8c\x71", 0x8c71u)  /* U+7E4B CJK UNIFIED IDEOGRAPH-7E4B */
#define SJISLIT_TABLE_繍(f) f("\x8f\x4a", 0x8f4au)  /* U+7E4D CJK UNIFIED IDEOGRAPH-7E4D */
#define SJISLIT_TABLE_繒(f) f("\xee\x72", 0xee72u)  /* U+7E52 CJK UNIFIED IDEOGRAPH-7E52 */
#define SJISLIT_TABLE_織(f) f("\x90\x44", 0x9044u)  /* U+7E54 CJK UNIFIED IDEOGRAPH-7E54 */
#define SJISLIT_TABLE_繕(f) f("\x91\x55", 0x9155u)  /* U+7E55 CJK UNIFIED IDEOGRAPH-7E55 */
#define SJISLIT_TABLE_繖(f) f("\xe3\x84", 0xe384u)  /* U+7E56 CJK UNIFIED IDEOGRAPH-7E56 */
#define SJISLIT_TABLE_繙(f) f("\xe3\x86", 0xe386u)  /* U+7E59 CJK UNIFIED IDEOGRAPH-7E59 */
#define SJISLIT_TABLE_繚(f) f("\xe3\x87", 0xe387u)  /* U+7E5A CJK UNIFIED IDEOGRAPH-7E5A */
#define SJISLIT_TABLE_繝(f) f("\xe3\x83", 0xe383u)  /* U+7E5D CJK UNIFIED IDEOGRAPH-7E5D */
#define SJISLIT_TABLE_繞(f) f("\xe3\x85", 0xe385u)  /* U+7E5E CJK UNIFIED IDEOGRAPH-7E5E */
#define SJISLIT_TABLE_繦(f) f("\xe3\x79", 0xe379u)  /* U+7E66 CJK UNIFIED IDEOGRAPH-7E66 */
#define SJISLIT_TABLE_繧(f) f("\xe3\x82", 0xe382u)  /* U+7E67 CJK UNIFIED IDEOGRAPH-7E67 */
#define SJISLIT_TABLE_繩(f) f("\xe3\x8a", 0xe38au)  /* U+7E69 CJK UNIFIED IDEOGRAPH-7E69 */
#define SJISLIT_TABLE_繪(f) f("\xe3\x89", 0xe389u)  /* U+7E6A CJK UNIFIED IDEOGRAPH-7E6A */
#define SJISLIT_TABLE_繭(f) f("\x96\x9a", 0x969au)  /* U+7E6D CJK UNIFIED IDEOGRAPH-7E6D */
#define SJISLIT_TABLE_繰(f) f("\x8c\x4a", 0x8c4au)  /* U+7E70 CJK UNIFIED IDEOGRAPH-7E70 */
#define SJISLIT_TABLE_繹(f) f("\xe3\x88", 0xe388u)  /* U+7E79 CJK UNIFIED IDEOGRAPH-7E79 */
#define SJISLIT_TABLE_繻(f) f("\xe3\x8c", 0xe38cu)  /* U+7E7B CJK UNIFIED IDEOGRAPH-7E7B */
#define SJISLIT_TABLE_繼(f) f("\xe3\x8b", 0xe38bu)  /* U+7E7C CJK UNIFIED IDEOGRAPH-7E7C */
#define SJISLIT_TABLE_繽(f) f("\xe3\x8f", 0xe38fu)  /* U+7E7D CJK UNIFIED IDEOGRAPH-7E7D */
#define SJISLIT_TABLE_繿(f) f("\xe3\x91", 0xe391u)  /* U+7E7F CJK UNIFIED IDEOGRAPH-7E7F */
#define SJISLIT_TABLE_纂(f) f("\x8e\x5b", 0x8e5bu)  /* U+7E82 CJK UNIFIED IDEOGRAPH-7E82 */
#define SJISLIT_TABLE_纃(f) f("\xe3\x8d", 0xe38du)  /* U+7E83 CJK UNIFIED IDEOGRAPH-7E83 */
#define SJISLIT_TABLE_纈(f) f("\xe3\x92", 0xe392u)  /* U+7E88 CJK UNIFIED IDEOGRAPH-7E88 */
#define SJISLIT_TABLE_纉(f) f("\xe3\x93", 0xe393u)  /* U+7E89 CJK UNIFIED IDEOGRAPH-7E89 */
#define SJISLIT_TABLE_纊(f) f("\xed\x40", 0xed40u)  /* U+7E8A CJK UNIFIED IDEOGRAPH-7E8A */
#define SJISLIT_TABLE_續(f) f("\xe3\x94", 0xe394u)  /* U+7E8C CJK UNIFIED IDEOGRAPH-7E8C */
#define SJISLIT_TABLE_纎(f) f("\xe3\x9a", 0xe39au)  /* U+7E8E CJK UNIFIED IDEOGRAPH-7E8E */
#define SJISLIT_TABLE_纏(f) f("\x93\x5a", 0x935au)  /* U+7E8F CJK UNIFIED IDEOGRAPH-7E8F */
#define SJISLIT_TABLE_纐(f) f("\xe3\x96", 0xe396u)  /* U+7E90 CJK UNIFIED IDEOGRAPH-7E90 */
#define SJISLIT_TABLE_纒(f) f("\xe3\x95", 0xe395u)  /* U+7E92 CJK UNIFIED IDEOGRAPH-7E92 */
#define SJISLIT_TABLE_纓(f) f("\xe3\x97", 0xe397u)  /* U+7E93 CJK UNIFIED IDEOGRAPH-7E93 */
#define SJISLIT_TABLE_纔(f) f("\xe3\x98", 0xe398u)  /* U+7E94 CJK UNIFIED IDEOGRAPH-7E94 */
#define SJISLIT_TABLE_纖(f) f("\xe3\x99", 0xe399u)  /* U+7E96 CJK UNIFIED IDEOGRAPH-7E96 */
#define SJISLIT_TABLE_纛(f) f("\xe3\x9b", 0xe39bu)  /* U+7E9B CJK UNIFIED IDEOGRAPH-7E9B */
#define SJISLIT_TABLE_纜(f) f("\xe3\x9c", 0xe39cu)  /* U+7E9C CJK UNIFIED IDEOGRAPH-7E9C */
#define SJISLIT_TABLE_缶(f) f("\x8a\xca", 0x8acau)  /* U+7F36 CJK UNIFIED IDEOGRAPH-7F36 */
#define SJISLIT_TABLE_缸(f) f("\xe3\x9d", 0xe39du)  /* U+7F38 CJK UNIFIED IDEOGRAPH-7F38 */
#define SJISLIT_TABLE_缺(f) f("\xe3\x9e", 0xe39eu)  /* U+7F3A CJK UNIFIED IDEOGRAPH-7F3A */
#define SJISLIT_TABLE_罅(f) f("\xe3\x9f", 0xe39fu)  /* U+7F45 CJK UNIFIED IDEOGRAPH-7F45 */
#define SJISLIT_TABLE_罇(f) f("\xee\x73", 0xee73u)  /* U+7F47 CJK UNIFIED IDEOGRAPH-7F47 */
#define SJISLIT_TABLE_罌(f) f("\xe3\xa0", 0xe3a0u)  /* U+7F4C CJK UNIFIED IDEOGRAPH-7F4C */
#define SJISLIT_TABLE_罍(f) f("\xe3\xa1", 0xe3a1u)  /* U+7F4D CJK UNIFIED IDEOGRAPH-7F4D */
#define SJISLIT_TABLE_罎(f) f("\xe3\xa2", 0xe3a2u)  /* U+7F4E CJK UNIFIED IDEOGRAPH-7F4E */
#define SJISLIT_TABLE_罐(f) f("\xe3\xa3", 0xe3a3u)  /* U+7F50 CJK UNIFIED IDEOGRAPH-7F50 */
#define SJISLIT_TABLE_网(f) f("\xe3\xa4", 0xe3a4u)  /* U+7F51 CJK UNIFIED IDEOGRAPH-7F51 */
#define SJISLIT_TABLE_罔(f) f("\xe3\xa6", 0xe3a6u)  /* U+7F54 CJK UNIFIED IDEOGRAPH-7F54 */
#define SJISLIT_TABLE_罕(f) f("\xe3\xa5", 0xe3a5u)  /* U+7F55 CJK UNIFIED IDEOGRAPH-7F55 */
#define SJISLIT_TABLE_罘(f) f("\xe3\xa7", 0xe3a7u)  /* U+7F58 CJK UNIFIED IDEOGRAPH-7F58 */
#define SJISLIT_TABLE_罟(f) f("\xe3\xa8", 0xe3a8u)  /* U+7F5F CJK UNIFIED IDEOGRAPH-7F5F */
#define SJISLIT_TABLE_罠(f) f("\xe3\xa9", 0xe3a9u)  /* U+7F60 CJK UNIFIED IDEOGRAPH-7F60 */
#define SJISLIT_TABLE_罧(f) f("\xe3\xac", 0xe3acu)  /* U+7F67 CJK UNIFIED IDEOGRAPH-7F67 */
#define SJISLIT_TABLE_罨(f) f("\xe3\xaa", 0xe3aau)  /* U+7F68 CJK UNIFIED IDEOGRAPH-7F68 */
#define SJISLIT_TABLE_罩(f) f("\xe3\xab", 0xe3abu)  /* U+7F69 CJK UNIFIED IDEOGRAPH-7F69 */
#define SJISLIT_TABLE_罪(f) f("\x8d\xdf", 0x8ddfu)  /* U+7F6A CJK UNIFIED IDEOGRAPH-7F6A */
#define SJISLIT_TABLE_罫(f) f("\x8c\x72", 0x8c72u)  /* U+7F6B CJK UNIFIED IDEOGRAPH-7F6B */
#define SJISLIT_TABLE_置(f) f("\x92\x75", 0x9275u)  /* U+7F6E CJK UNIFIED IDEOGRAPH-7F6E */
#define SJISLIT_TABLE_罰(f) f("\x94\xb1", 0x94b1u)  /* U+7F70 CJK UNIFIED IDEOGRAPH-7F70 */
#define SJISLIT_TABLE_署(f) f("\x8f\x90", 0x8f90u)  /* U+7F72 CJK UNIFIED IDEOGRAPH-7F72 */
#define SJISLIT_TABLE_罵(f) f("\x94\x6c", 0x946cu)  /* U+7F75 CJK UNIFIED IDEOGRAPH-7F75 */
#define SJISLIT_TABLE_罷(f) f("\x94\xeb", 0x94ebu)  /* U+7F77 CJK UNIFIED IDEOGRAPH-7F77 */
#define SJISLIT_TABLE_罸(f) f("\xe3\xad", 0xe3adu)  /* U+7F78 CJK UNIFIED IDEOGRAPH-7F78 */
#define SJISLIT_TABLE_罹(f) f("\x9c\xeb", 0x9cebu)  /* U+7F79 CJK UNIFIED IDEOGRAPH-7F79 */
#define SJISLIT_TABLE_羂(f) f("\xe3\xae", 0xe3aeu)  /* U+7F82 CJK UNIFIED IDEOGRAPH-7F82 */
#define SJISLIT_TABLE_羃(f) f("\xe3\xb0", 0xe3b0u)  /* U+7F83 CJK UNIFIED IDEOGRAPH-7F83 */
#define SJISLIT_TABLE_羅(f) f("\x97\x85", 0x9785u)  /* U+7F85 CJK UNIFIED IDEOGRAPH-7F85 */
#define SJISLIT_TABLE_羆(f) f("\xe3\xaf", 0xe3afu)  /* U+7F86 CJK UNIFIED IDEOGRAPH-7F86 */
#define SJISLIT_TABLE_羇(f) f("\xe3\xb2", 0xe3b2u)  /* U+7F87 CJK UNIFIED IDEOGRAPH-7F87 */
#define SJISLIT_TABLE_羈(f) f("\xe3\xb1", 0xe3b1u)  /* U+7F88 CJK UNIFIED IDEOGRAPH-7F88 */
#define SJISLIT_TABLE_羊(f) f("\x97\x72", 0x9772u)  /* U+7F8A CJK UNIFIED IDEOGRAPH-7F8A */
#define SJISLIT_TABLE_羌(f) f("\xe3\xb3", 0xe3b3u)  /* U+7F8C CJK UNIFIED IDEOGRAPH-7F8C */
#define SJISLIT_TABLE_美(f) f("\x94\xfc", 0x94fcu)  /* U+7F8E CJK UNIFIED IDEOGRAPH-7F8E */
#define SJISLIT_TABLE_羔(f) f("\xe3\xb4", 0xe3b4u)  /* U+7F94 CJK UNIFIED IDEOGRAPH-7F94 */
#define SJISLIT_TABLE_羚(f) f("\xe3\xb7", 0xe3b7u)  /* U+7F9A CJK UNIFIED IDEOGRAPH-7F9A */
#define SJISLIT_TABLE_羝(f) f("\xe3\xb6", 0xe3b6u)  /* U+7F9D CJK UNIFIED IDEOGRAPH-7F9D */
#define SJISLIT_TABLE_羞(f) f("\xe3\xb5", 0xe3b5u)  /* U+7F9E CJK UNIFIED IDEOGRAPH-7F9E */
#define SJISLIT_TABLE_羡(f) f("\xee\x74", 0xee74u)  /* U+7FA1 CJK UNIFIED IDEOGRAPH-7FA1 */
#define SJISLIT_TABLE_羣(f) f("\xe3\xb8", 0xe3b8u)  /* U+7FA3 CJK UNIFIED IDEOGRAPH-7FA3 */
#define SJISLIT_TABLE_群(f) f("\x8c\x51", 0x8c51u)  /* U+7FA4 CJK UNIFIED IDEOGRAPH-7FA4 */
#define SJISLIT_TABLE_羨(f) f("\x91\x41", 0x9141u)  /* U+7FA8 CJK UNIFIED IDEOGRAPH-7FA8 */
#define SJISLIT_TABLE_義(f) f("\x8b\x60", 0x8b60u)  /* U+7FA9 CJK UNIFIED IDEOGRAPH-7FA9 */
#define SJISLIT_TABLE_羮(f) f("\xe3\xbc", 0xe3bcu)  /* U+7FAE CJK UNIFIED IDEOGRAPH-7FAE */
#define SJISLIT_TABLE_羯(f) f("\xe3\xb9", 0xe3b9u)  /* U+7FAF CJK UNIFIED IDEOGRAPH-7FAF */
#define SJISLIT_TABLE_羲(f) f("\xe3\xba", 0xe3bau)  /* U+7FB2 CJK UNIFIED IDEOGRAPH-7FB2 */
#define SJISLIT_TABLE_羶(f) f("\xe3\xbd", 0xe3bdu)  /* U+7FB6 CJK UNIFIED IDEOGRAPH-7FB6 */
#define SJISLIT_TABLE_羸(f) f("\xe3\xbe", 0xe3beu)  /* U+7FB8 CJK UNIFIED IDEOGRAPH-7FB8 */
#define SJISLIT_TABLE_羹(f) f("\xe3\xbb", 0xe3bbu)  /* U+7FB9 CJK UNIFIED IDEOGRAPH-7FB9 */
#define SJISLIT_TABLE_羽(f) f("\x89\x48", 0x8948u)  /* U+7FBD CJK UNIFIED IDEOGRAPH-7FBD */
#define SJISLIT_TABLE_翁(f) f("\x89\xa5", 0x89a5u)  /* U+7FC1 CJK UNIFIED IDEOGRAPH-7FC1 */
#define SJISLIT_TABLE_翅(f) f("\xe3\xc0", 0xe3c0u)  /* U+7FC5 CJK UNIFIED IDEOGRAPH-7FC5 */
#define SJISLIT_TABLE_翆(f) f("\xe3\xc1", 0xe3c1u)  /* U+7FC6 CJK UNIFIED IDEOGRAPH-7FC6 */
#define SJISLIT_TABLE_翊(f) f("\xe3\xc2", 0xe3c2u)  /* U+7FCA CJK UNIFIED IDEOGRAPH-7FCA */
#define SJISLIT_TABLE_翌(f) f("\x97\x82", 0x9782u)  /* U+7FCC CJK UNIFIED IDEOGRAPH-7FCC */
#define SJISLIT_TABLE_習(f) f("\x8f\x4b", 0x8f4bu)  /* U+7FD2 CJK UNIFIED IDEOGRAPH-7FD2 */
#define SJISLIT_TABLE_翔(f) f("\xe3\xc4", 0xe3c4u)  /* U+7FD4 CJK UNIFIED IDEOGRAPH-7FD4 */
#define SJISLIT_TABLE_翕(f) f("\xe3\xc3", 0xe3c3u)  /* U+7FD5 CJK UNIFIED IDEOGRAPH-7FD5 */
#define SJISLIT_TABLE_翠(f) f("\x90\x89", 0x9089u)  /* U+7FE0 CJK UNIFIED IDEOGRAPH-7FE0 */
#define SJISLIT_TABLE_翡(f) f("\xe3\xc5", 0xe3c5u)  /* U+7FE1 CJK UNIFIED IDEOGRAPH-7FE1 */
#define SJISLIT_TABLE_翦(f) f("\xe3\xc6", 0xe3c6u)  /* U+7FE6 CJK UNIFIED IDEOGRAPH-7FE6 */
#define SJISLIT_TABLE_翩(f) f("\xe3\xc7", 0xe3c7u)  /* U+7FE9 CJK UNIFIED IDEOGRAPH-7FE9 */
#define SJISLIT_TABLE_翫(f) f("\x8a\xe3", 0x8ae3u)  /* U+7FEB CJK UNIFIED IDEOGRAPH-7FEB */
#define SJISLIT_TABLE_翰(f) f("\x8a\xcb", 0x8acbu)  /* U+7FF0 CJK UNIFIED IDEOGRAPH-7FF0 */
#define SJISLIT_TABLE_翳(f) f("\xe3\xc8", 0xe3c8u)  /* U+7FF3 CJK UNIFIED IDEOGRAPH-7FF3 */
#define SJISLIT_TABLE_翹(f) f("\xe3\xc9", 0xe3c9u)  /* U+7FF9 CJK UNIFIED IDEOGRAPH-7FF9 */
#define SJISLIT_TABLE_翻(f) f("\x96\x7c", 0x967cu)  /* U+7FFB CJK UNIFIED IDEOGRAPH-7FFB */
#define SJISLIT_TABLE_翼(f) f("\x97\x83", 0x9783u)  /* U+7FFC CJK UNIFIED IDEOGRAPH-7FFC */
#define SJISLIT_TABLE_耀(f) f("\x97\x73", 0x9773u)  /* U+8000 CJK UNIFIED IDEOGRAPH-8000 */
#define SJISLIT_TABLE_老(f) f("\x98\x56", 0x9856u)  /* U+8001 CJK UNIFIED IDEOGRAPH-8001 */
#define SJISLIT_TABLE_考(f) f("\x8d\x6c", 0x8d6cu)  /* U+8003 CJK UNIFIED IDEOGRAPH-8003 */
#define SJISLIT_TABLE_耄(f) f("\xe3\xcc", 0xe3ccu)  /* U+8004 CJK UNIFIED IDEOGRAPH-8004 */
#define SJISLIT_TABLE_者(f) f("\x8e\xd2", 0x8ed2u)  /* U+8005 CJK UNIFIED IDEOGRAPH-8005 */
#define SJISLIT_TABLE_耆(f) f("\xe3\xcb", 0xe3cbu)  /* U+8006 CJK UNIFIED IDEOGRAPH-8006 */
#define SJISLIT_TABLE_耋(f) f("\xe3\xcd", 0xe3cdu)  /* U+800B CJK UNIFIED IDEOGRAPH-800B */
#define SJISLIT_TABLE_而(f) f("\x8e\xa7", 0x8ea7u)  /* U+800C CJK UNIFIED IDEOGRAPH-800C */
#define SJISLIT_TABLE_耐(f) f("\x91\xcf", 0x91cfu)  /* U+8010 CJK UNIFIED IDEOGRAPH-8010 */
#define SJISLIT_TABLE_耒(f) f("\xe3\xce", 0xe3ceu)  /* U+8012 CJK UNIFIED IDEOGRAPH-8012 */
#define SJISLIT_TABLE_耕(f) f("\x8d\x6b", 0x8d6bu)  /* U+8015 CJK UNIFIED IDEOGRAPH-8015 */
#define SJISLIT_TABLE_耗(f) f("\x96\xd5", 0x96d5u)  /* U+8017 CJK UNIFIED IDEOGRAPH-8017 */
#define SJISLIT_TABLE_耘(f) f("\xe3\xcf", 0xe3cfu)  /* U+8018 CJK UNIFIED IDEOGRAPH-8018 */
#define SJISLIT_TABLE_耙(f) f("\xe3\xd0", 0xe3d0u)  /* U+8019 CJK UNIFIED IDEOGRAPH-8019 */
#define SJISLIT_TABLE_耜(f) f("\xe3\xd1", 0xe3d1u)  /* U+801C CJK UNIFIED IDEOGRAPH-801C */
#define SJISLIT_TABLE_耡(f) f("\xe3\xd2", 0xe3d2u)  /* U+8021 CJK UNIFIED IDEOGRAPH-8021 */
#define SJISLIT_TABLE_耨(f) f("\xe3\xd3", 0xe3d3u)  /* U+8028 CJK UNIFIED IDEOGRAPH-8028 */
#define SJISLIT_TABLE_耳(f) f("\x8e\xa8", 0x8ea8u)  /* U+8033 CJK UNIFIED IDEOGRAPH-8033 */
#define SJISLIT_TABLE_耶(f) f("\x96\xeb", 0x96ebu)  /* U+8036 CJK UNIFIED IDEOGRAPH-8036 */
#define SJISLIT_TABLE_耻(f) f("\xe3\xd5", 0xe3d5u)  /* U+803B CJK UNIFIED IDEOGRAPH-803B */
#define SJISLIT_TABLE_耽(f) f("\x92\x5e", 0x925eu)  /* U+803D CJK UNIFIED IDEOGRAPH-803D */
#define SJISLIT_TABLE_耿(f) f("\xe3\xd4", 0xe3d4u)  /* U+803F CJK UNIFIED IDEOGRAPH-803F */
#define SJISLIT_TABLE_聆(f) f("\xe3\xd7", 0xe3d7u)  /* U+8046 CJK UNIFIED IDEOGRAPH-8046 */
#define SJISLIT_TABLE_聊(f) f("\xe3\xd6", 0xe3d6u)  /* U+804A CJK UNIFIED IDEOGRAPH-804A */
#define SJISLIT_TABLE_聒(f) f("\xe3\xd8", 0xe3d8u)  /* U+8052 CJK UNIFIED IDEOGRAPH-8052 */
#define SJISLIT_TABLE_聖(f) f("\x90\xb9", 0x90b9u)  /* U+8056 CJK UNIFIED IDEOGRAPH-8056 */
#define SJISLIT_TABLE_聘(f) f("\xe3\xd9", 0xe3d9u)  /* U+8058 CJK UNIFIED IDEOGRAPH-8058 */
#define SJISLIT_TABLE_聚(f) f("\xe3\xda", 0xe3dau)  /* U+805A CJK UNIFIED IDEOGRAPH-805A */
#define SJISLIT_TABLE_聞(f) f("\x95\xb7", 0x95b7u)  /* U+805E CJK UNIFIED IDEOGRAPH-805E */
#define SJISLIT_TABLE_聟(f) f("\xe3\xdb", 0xe3dbu)  /* U+805F CJK UNIFIED IDEOGRAPH-805F */
#define SJISLIT_TABLE_聡(f) f("\x91\x8f", 0x918fu)  /* U+8061 CJK UNIFIED IDEOGRAPH-8061 */
#define SJISLIT_TABLE_聢(f) f("\xe3\xdc", 0xe3dcu)  /* U+8062 CJK UNIFIED IDEOGRAPH-8062 */
#define SJISLIT_TABLE_聨(f) f("\xe3\xdd", 0xe3ddu)  /* U+8068 CJK UNIFIED IDEOGRAPH-8068 */
#define SJISLIT_TABLE_聯(f) f("\x97\xfc", 0x97fcu)  /* U+806F CJK UNIFIED IDEOGRAPH-806F */
#define SJISLIT_TABLE_聰(f) f("\xe3\xe0", 0xe3e0u)  /* U+8070 CJK UNIFIED IDEOGRAPH-8070 */
#define SJISLIT_TABLE_聲(f) f("\xe3\xdf", 0xe3dfu)  /* U+8072 CJK UNIFIED IDEOGRAPH-8072 */
#define SJISLIT_TABLE_聳(f) f("\xe3\xde", 0xe3deu)  /* U+8073 CJK UNIFIED IDEOGRAPH-8073 */
#define SJISLIT_TABLE_聴(f) f("\x92\xae", 0x92aeu)  /* U+8074 CJK UNIFIED IDEOGRAPH-8074 */
#define SJISLIT_TABLE_聶(f) f("\xe3\xe1", 0xe3e1u)  /* U+8076 CJK UNIFIED IDEOGRAPH-8076 */
#define SJISLIT_TABLE_職(f) f("\x90\x45", 0x9045u)  /* U+8077 CJK UNIFIED IDEOGRAPH-8077 */
#define SJISLIT_TABLE_聹(f) f("\xe3\xe2", 0xe3e2u)  /* U+8079 CJK UNIFIED IDEOGRAPH-8079 */
#define SJISLIT_TABLE_聽(f) f("\xe3\xe3", 0xe3e3u)  /* U+807D CJK UNIFIED IDEOGRAPH-807D */
#define SJISLIT_TABLE_聾(f) f("\x98\x57", 0x9857u)  /* U+807E CJK UNIFIED IDEOGRAPH-807E */
#define SJISLIT_TABLE_聿(f) f("\xe3\xe4", 0xe3e4u)  /* U+807F CJK UNIFIED IDEOGRAPH-807F */
#define SJISLIT_TABLE_肄(f) f("\xe3\xe5", 0xe3e5u)  /* U+8084 CJK UNIFIED IDEOGRAPH-8084 */
#define SJISLIT_TABLE_肅(f) f("\xe3\xe7", 0xe3e7u)  /* U+8085 CJK UNIFIED IDEOGRAPH-8085 */
#define SJISLIT_TABLE_肆(f) f("\xe3\xe6", 0xe3e6u)  /* U+8086 CJK UNIFIED IDEOGRAPH-8086 */
#define SJISLIT_TABLE_肇(f) f("\x94\xa3", 0x94a3u)  /* U+8087 CJK UNIFIED IDEOGRAPH-8087 */
#define SJISLIT_TABLE_肉(f) f("\x93\xf7", 0x93f7u)  /* U+8089 CJK UNIFIED IDEOGRAPH-8089 */
#define SJISLIT_TABLE_肋(f) f("\x98\x5d", 0x985du)  /* U+808B CJK UNIFIED IDEOGRAPH-808B */
#define SJISLIT_TABLE_肌(f) f("\x94\xa7", 0x94a7u)  /* U+808C CJK UNIFIED IDEOGRAPH-808C */
#define SJISLIT_TABLE_肓(f) f("\xe3\xe9", 0xe3e9u)  /* U+8093 CJK UNIFIED IDEOGRAPH-8093 */
#define SJISLIT_TABLE_肖(f) f("\x8f\xd1", 0x8fd1u)  /* U+8096 CJK UNIFIED IDEOGRAPH-8096 */
#define SJISLIT_TABLE_肘(f) f("\x95\x49", 0x9549u)  /* U+8098 CJK UNIFIED IDEOGRAPH-8098 */
#define SJISLIT_TABLE_肚(f) f("\xe3\xea", 0xe3eau)  /* U+809A CJK UNIFIED IDEOGRAPH-809A */
#define SJISLIT_TABLE_肛(f) f("\xe3\xe8", 0xe3e8u)  /* U+809B CJK UNIFIED IDEOGRAPH-809B */
#define SJISLIT_TABLE_肝(f) f("\x8a\xcc", 0x8accu)  /* U+809D CJK UNIFIED IDEOGRAPH-809D */
#define SJISLIT_TABLE_股(f) f("\x8c\xd2", 0x8cd2u)  /* U+80A1 CJK UNIFIED IDEOGRAPH-80A1 */
#define SJISLIT_TABLE_肢(f) f("\x8e\x88", 0x8e88u)  /* U+80A2 CJK UNIFIED IDEOGRAPH-80A2 */
#define SJISLIT_TABLE_肥(f) f("\x94\xec", 0x94ecu)  /* U+80A5 CJK UNIFIED IDEOGRAPH-80A5 */
#define SJISLIT_TABLE_肩(f) f("\x8c\xa8", 0x8ca8u)  /* U+80A9 CJK UNIFIED IDEOGRAPH-80A9 */
#define SJISLIT_TABLE_肪(f) f("\x96\x62", 0x9662u)  /* U+80AA CJK UNIFIED IDEOGRAPH-80AA */
#define SJISLIT_TABLE_肬(f) f("\xe3\xed", 0xe3edu)  /* U+80AC CJK UNIFIED IDEOGRAPH-80AC */
#define SJISLIT_TABLE_肭(f) f("\xe3\xeb", 0xe3ebu)  /* U+80AD CJK UNIFIED IDEOGRAPH-80AD */
#define SJISLIT_TABLE_肯(f) f("\x8d\x6d", 0x8d6du)  /* U+80AF CJK UNIFIED IDEOGRAPH-80AF */
#define SJISLIT_TABLE_肱(f) f("\x8d\x6e", 0x8d6eu)  /* U+80B1 CJK UNIFIED IDEOGRAPH-80B1 */
#define SJISLIT_TABLE_育(f) f("\x88\xe7", 0x88e7u)  /* U+80B2 CJK UNIFIED IDEOGRAPH-80B2 */
#define SJISLIT_TABLE_肴(f) f("\x8d\xe6", 0x8de6u)  /* U+80B4 CJK UNIFIED IDEOGRAPH-80B4 */
#define SJISLIT_TABLE_肺(f) f("\x94\x78", 0x9478u)  /* U+80BA CJK UNIFIED IDEOGRAPH-80BA */
#define SJISLIT_TABLE_胃(f) f("\x88\xdd", 0x88ddu)  /* U+80C3 CJK UNIFIED IDEOGRAPH-80C3 */
#define SJISLIT_TABLE_胄(f) f("\xe3\xf2", 0xe3f2u)  /* U+80C4 CJK UNIFIED IDEOGRAPH-80C4 */
#define SJISLIT_TABLE_胆(f) f("\x92\x5f", 0x925fu)  /* U+80C6 CJK UNIFIED IDEOGRAPH-80C6 */
#define SJISLIT_TABLE_背(f) f("\x94\x77", 0x9477u)  /* U+80CC CJK UNIFIED IDEOGRAPH-80CC */
#define SJISLIT_TABLE_胎(f) f("\x91\xd9", 0x91d9u)  /* U+80CE CJK UNIFIED IDEOGRAPH-80CE */
#define SJISLIT_TABLE_胖(f) f("\xe3\xf4", 0xe3f4u)  /* U+80D6 CJK UNIFIED IDEOGRAPH-80D6 */
#define SJISLIT_TABLE_胙(f) f("\xe3\xf0", 0xe3f0u)  /* U+80D9 CJK UNIFIED IDEOGRAPH-80D9 */
#define SJISLIT_TABLE_胚(f) f("\xe3\xf3", 0xe3f3u)  /* U+80DA CJK UNIFIED IDEOGRAPH-80DA */
#define SJISLIT_TABLE_胛(f) f("\xe3\xee", 0xe3eeu)  /* U+80DB CJK UNIFIED IDEOGRAPH-80DB */
#define SJISLIT_TABLE_胝(f) f("\xe3\xf1", 0xe3f1u)  /* U+80DD CJK UNIFIED IDEOGRAPH-80DD */
#define SJISLIT_TABLE_胞(f) f("\x96\x45", 0x9645u)  /* U+80DE CJK UNIFIED IDEOGRAPH-80DE */
#define SJISLIT_TABLE_胡(f) f("\x8c\xd3", 0x8cd3u)  /* U+80E1 CJK UNIFIED IDEOGRAPH-80E1 */
#define SJISLIT_TABLE_胤(f) f("\x88\xfb", 0x88fbu)  /* U+80E4 CJK UNIFIED IDEOGRAPH-80E4 */
#define SJISLIT_TABLE_胥(f) f("\xe3\xef", 0xe3efu)  /* U+80E5 CJK UNIFIED IDEOGRAPH-80E5 */
#define SJISLIT_TABLE_胯(f) f("\xe3\xf6", 0xe3f6u)  /* U+80EF CJK UNIFIED IDEOGRAPH-80EF */
#define SJISLIT_TABLE_胱(f) f("\xe3\xf7", 0xe3f7u)  /* U+80F1 CJK UNIFIED IDEOGRAPH-80F1 */
#define SJISLIT_TABLE_胴(f) f("\x93\xb7", 0x93b7u)  /* U+80F4 CJK UNIFIED IDEOGRAPH-80F4 */
#define SJISLIT_TABLE_胸(f) f("\x8b\xb9", 0x8bb9u)  /* U+80F8 CJK UNIFIED IDEOGRAPH-80F8 */
#define SJISLIT_TABLE_胼(f) f("\xe4\x45", 0xe445u)  /* U+80FC CJK UNIFIED IDEOGRAPH-80FC */
#define SJISLIT_TABLE_能(f) f("\x94\x5c", 0x945cu)  /* U+80FD CJK UNIFIED IDEOGRAPH-80FD */
#define SJISLIT_TABLE_脂(f) f("\x8e\x89", 0x8e89u)  /* U+8102 CJK UNIFIED IDEOGRAPH-8102 */
#define SJISLIT_TABLE_脅(f) f("\x8b\xba", 0x8bbau)  /* U+8105 CJK UNIFIED IDEOGRAPH-8105 */
#define SJISLIT_TABLE_脆(f) f("\x90\xc6", 0x90c6u)  /* U+8106 CJK UNIFIED IDEOGRAPH-8106 */
#define SJISLIT_TABLE_脇(f) f("\x98\x65", 0x9865u)  /* U+8107 CJK UNIFIED IDEOGRAPH-8107 */
#define SJISLIT_TABLE_脈(f) f("\x96\xac", 0x96acu)  /* U+8108 CJK UNIFIED IDEOGRAPH-8108 */
#define SJISLIT_TABLE_脉(f) f("\xe3\xf5", 0xe3f5u)  /* U+8109 CJK UNIFIED IDEOGRAPH-8109 */
#define SJISLIT_TABLE_脊(f) f("\x90\xd2", 0x90d2u)  /* U+810A CJK UNIFIED IDEOGRAPH-810A */
#define SJISLIT_TABLE_脚(f) f("\x8b\x72", 0x8b72u)  /* U+811A CJK UNIFIED IDEOGRAPH-811A */
#define SJISLIT_TABLE_脛(f) f("\xe3\xf8", 0xe3f8u)  /* U+811B CJK UNIFIED IDEOGRAPH-811B */
#define SJISLIT_TABLE_脣(f) f("\xe3\xfa", 0xe3fau)  /* U+8123 CJK UNIFIED IDEOGRAPH-8123 */
#define SJISLIT_TABLE_脩(f) f("\xe3\xf9", 0xe3f9u)  /* U+8129 CJK UNIFIED IDEOGRAPH-8129 */
#define SJISLIT_TABLE_脯(f) f("\xe3\xfb", 0xe3fbu)  /* U+812F CJK UNIFIED IDEOGRAPH-812F */
#define SJISLIT_TABLE_脱(f) f("\x92\x45", 0x9245u)  /* U+8131 CJK UNIFIED IDEOGRAPH-8131 */
#define SJISLIT_TABLE_脳(f) f("\x94\x5d", 0x945du)  /* U+8133 CJK UNIFIED IDEOGRAPH-8133 */
#define SJISLIT_TABLE_脹(f) f("\x92\xaf", 0x92afu)  /* U+8139 CJK UNIFIED IDEOGRAPH-8139 */
#define SJISLIT_TABLE_脾(f) f("\xe4\x42", 0xe442u)  /* U+813E CJK UNIFIED IDEOGRAPH-813E */
#define SJISLIT_TABLE_腆(f) f("\xe4\x41", 0xe441u)  /* U+8146 CJK UNIFIED IDEOGRAPH-8146 */
#define SJISLIT_TABLE_腋(f) f("\xe3\xfc", 0xe3fcu)  /* U+814B CJK UNIFIED IDEOGRAPH-814B */
#define SJISLIT_TABLE_腎(f) f("\x90\x74", 0x9074u)  /* U+814E CJK UNIFIED IDEOGRAPH-814E */
#define SJISLIT_TABLE_腐(f) f("\x95\x85", 0x9585u)  /* U+8150 CJK UNIFIED IDEOGRAPH-8150 */
#define SJISLIT_TABLE_腑(f) f("\xe4\x44", 0xe444u)  /* U+8151 CJK UNIFIED IDEOGRAPH-8151 */
#define SJISLIT_TABLE_腓(f) f("\xe4\x43", 0xe443u)  /* U+8153 CJK UNIFIED IDEOGRAPH-8153 */
#define SJISLIT_TABLE_腔(f) f("\x8d\x6f", 0x8d6fu)  /* U+8154 CJK UNIFIED IDEOGRAPH-8154 */
#define SJISLIT_TABLE_腕(f) f("\x98\x72", 0x9872u)  /* U+8155 CJK UNIFIED IDEOGRAPH-8155 */
#define SJISLIT_TABLE_腟(f) f("\xe4\x54", 0xe454u)  /* U+815F CJK UNIFIED IDEOGRAPH-815F */
#define SJISLIT_TABLE_腥(f) f("\xe4\x48", 0xe448u)  /* U+8165 CJK UNIFIED IDEOGRAPH-8165 */
#define SJISLIT_TABLE_腦(f) f("\xe4\x49", 0xe449u)  /* U+8166 CJK UNIFIED IDEOGRAPH-8166 */
#define SJISLIT_TABLE_腫(f) f("\x8e\xee", 0x8eeeu)  /* U+816B CJK UNIFIED IDEOGRAPH-816B */
#define SJISLIT_TABLE_腮(f) f("\xe4\x47", 0xe447u)  /* U+816E CJK UNIFIED IDEOGRAPH-816E */
#define SJISLIT_TABLE_腰(f) f("\x8d\x98", 0x8d98u)  /* U+8170 CJK UNIFIED IDEOGRAPH-8170 */
#define SJISLIT_TABLE_腱(f) f("\xe4\x46", 0xe446u)  /* U+8171 CJK UNIFIED IDEOGRAPH-8171 */
#define SJISLIT_TABLE_腴(f) f("\xe4\x4a", 0xe44au)  /* U+8174 CJK UNIFIED IDEOGRAPH-8174 */
#define SJISLIT_TABLE_腸(f) f("\x92\xb0", 0x92b0u)  /* U+8178 CJK UNIFIED IDEOGRAPH-8178 */
#define SJISLIT_TABLE_腹(f) f("\x95\xa0", 0x95a0u)  /* U+8179 CJK UNIFIED IDEOGRAPH-8179 */
#define SJISLIT_TABLE_腺(f) f("\x91\x42", 0x9142u)  /* U+817A CJK UNIFIED IDEOGRAPH-817A */
#define SJISLIT_TABLE_腿(f) f("\x91\xda", 0x91dau)  /* U+817F CJK UNIFIED IDEOGRAPH-817F */
#define SJISLIT_TABLE_膀(f) f("\xe4\x4e", 0xe44eu)  /* U+8180 CJK UNIFIED IDEOGRAPH-8180 */
#define SJISLIT_TABLE_膂(f) f("\xe4\x4f", 0xe44fu)  /* U+8182 CJK UNIFIED IDEOGRAPH-8182 */
#define SJISLIT_TABLE_膃(f) f("\xe4\x4b", 0xe44bu)  /* U+8183 CJK UNIFIED IDEOGRAPH-8183 */
#define SJISLIT_TABLE_膈(f) f("\xe4\x4c", 0xe44cu)  /* U+8188 CJK UNIFIED IDEOGRAPH-8188 */
#define SJISLIT_TABLE_膊(f) f("\xe4\x4d", 0xe44du)  /* U+818A CJK UNIFIED IDEOGRAPH-818A */
#define SJISLIT_TABLE_膏(f) f("\x8d\x70", 0x8d70u)  /* U+818F CJK UNIFIED IDEOGRAPH-818F */
#define SJISLIT_TABLE_膓(f) f("\xe4\x55", 0xe455u)  /* U+8193 CJK UNIFIED IDEOGRAPH-8193 */
#define SJISLIT_TABLE_膕(f) f("\xe4\x51", 0xe451u)  /* U+8195 CJK UNIFIED IDEOGRAPH-8195 */
#define SJISLIT_TABLE_膚(f) f("\x95\x86", 0x9586u)  /* U+819A CJK UNIFIED IDEOGRAPH-819A */
#define SJISLIT_TABLE_膜(f) f("\x96\x8c", 0x968cu)  /* U+819C CJK UNIFIED IDEOGRAPH-819C */
#define SJISLIT_TABLE_膝(f) f("\x95\x47", 0x9547u)  /* U+819D CJK UNIFIED IDEOGRAPH-819D */
#define SJISLIT_TABLE_膠(f) f("\xe4\x50", 0xe450u)  /* U+81A0 CJK UNIFIED IDEOGRAPH-81A0 */
#define SJISLIT_TABLE_膣(f) f("\xe4\x53", 0xe453u)  /* U+81A3 CJK UNIFIED IDEOGRAPH-81A3 */
#define SJISLIT_TABLE_膤(f) f("\xe4\x52", 0xe452u)  /* U+81A4 CJK UNIFIED IDEOGRAPH-81A4 */
#define SJISLIT_TABLE_膨(f) f("\x96\x63", 0x9663u)  /* U+81A8 CJK UNIFIED IDEOGRAPH-81A8 */
#define SJISLIT_TABLE_膩(f) f("\xe4\x56", 0xe456u)  /* U+81A9 CJK UNIFIED IDEOGRAPH-81A9 */
#define SJISLIT_TABLE_膰(f) f("\xe4\x57", 0xe457u)  /* U+81B0 CJK UNIFIED IDEOGRAPH-81B0 */
#define SJISLIT_TABLE_膳(f) f("\x91\x56", 0x9156u)  /* U+81B3 CJK UNIFIED IDEOGRAPH-81B3 */
#define SJISLIT_TABLE_膵(f) f("\xe4\x58", 0xe458u)  /* U+81B5 CJK UNIFIED IDEOGRAPH-81B5 */
#define SJISLIT_TABLE_膸(f) f("\xe4\x5a", 0xe45au)  /* U+81B8 CJK UNIFIED IDEOGRAPH-81B8 */
#define SJISLIT_TABLE_膺(f) f("\xe4\x5e", 0xe45eu)  /* U+81BA CJK UNIFIED IDEOGRAPH-81BA */
#define SJISLIT_TABLE_膽(f) f("\xe4\x5b", 0xe45bu)  /* U+81BD CJK UNIFIED IDEOGRAPH-81BD */
#define SJISLIT_TABLE_膾(f) f("\xe4\x59", 0xe459u)  /* U+81BE CJK UNIFIED IDEOGRAPH-81BE */
#define SJISLIT_TABLE_膿(f) f("\x94\x5e", 0x945eu)  /* U+81BF CJK UNIFIED IDEOGRAPH-81BF */
#define SJISLIT_TABLE_臀(f) f("\xe4\x5c", 0xe45cu)  /* U+81C0 CJK UNIFIED IDEOGRAPH-81C0 */
#define SJISLIT_TABLE_臂(f) f("\xe4\x5d", 0xe45du)  /* U+81C2 CJK UNIFIED IDEOGRAPH-81C2 */
#define SJISLIT_TABLE_臆(f) f("\x89\xb0", 0x89b0u)  /* U+81C6 CJK UNIFIED IDEOGRAPH-81C6 */
#define SJISLIT_TABLE_臈(f) f("\xe4\x64", 0xe464u)  /* U+81C8 CJK UNIFIED IDEOGRAPH-81C8 */
#define SJISLIT_TABLE_臉(f) f("\xe4\x5f", 0xe45fu)  /* U+81C9 CJK UNIFIED IDEOGRAPH-81C9 */
#define SJISLIT_TABLE_臍(f) f("\xe4\x60", 0xe460u)  /* U+81CD CJK UNIFIED IDEOGRAPH-81CD */
#define SJISLIT_TABLE_臑(f) f("\xe4\x61", 0xe461u)  /* U+81D1 CJK UNIFIED IDEOGRAPH-81D1 */
#define SJISLIT_TABLE_臓(f) f("\x91\x9f", 0x919fu)  /* U+81D3 CJK UNIFIED IDEOGRAPH-81D3 */
#define SJISLIT_TABLE_臘(f) f("\xe4\x63", 0xe463u)  /* U+81D8 CJK UNIFIED IDEOGRAPH-81D8 */
#define SJISLIT_TABLE_臙(f) f("\xe4\x62", 0xe462u)  /* U+81D9 CJK UNIFIED IDEOGRAPH-81D9 */
#define SJISLIT_TABLE_臚(f) f("\xe4\x65", 0xe465u)  /* U+81DA CJK UNIFIED IDEOGRAPH-81DA */
#define SJISLIT_TABLE_臟(f) f("\xe4\x66", 0xe466u)  /* U+81DF CJK UNIFIED IDEOGRAPH-81DF */
#define SJISLIT_TABLE_臠(f) f("\xe4\x67", 0xe467u)  /* U+81E0 CJK UNIFIED IDEOGRAPH-81E0 */
#define SJISLIT_TABLE_臣(f) f("\x90\x62", 0x9062u)  /* U+81E3 CJK UNIFIED IDEOGRAPH-81E3 */
#define SJISLIT_TABLE_臥(f) f("\x89\xe7", 0x89e7u)  /* U+81E5 CJK UNIFIED IDEOGRAPH-81E5 */
#define SJISLIT_TABLE_臧(f) f("\xe4\x68", 0xe468u)  /* U+81E7 CJK UNIFIED IDEOGRAPH-81E7 */
#define SJISLIT_TABLE_臨(f) f("\x97\xd5", 0x97d5u)  /* U+81E8 CJK UNIFIED IDEOGRAPH-81E8 */
#define SJISLIT_TABLE_自(f) f("\x8e\xa9", 0x8ea9u)  /* U+81EA CJK UNIFIED IDEOGRAPH-81EA */
#define SJISLIT_TABLE_臭(f) f("\x8f\x4c", 0x8f4cu)  /* U+81ED CJK UNIFIED IDEOGRAPH-81ED */
#define SJISLIT_TABLE_至(f) f("\x8e\x8a", 0x8e8au)  /* U+81F3 CJK UNIFIED IDEOGRAPH-81F3 */
#define SJISLIT_TABLE_致(f) f("\x92\x76", 0x9276u)  /* U+81F4 CJK UNIFIED IDEOGRAPH-81F4 */
#define SJISLIT_TABLE_臺(f) f("\xe4\x69", 0xe469u)  /* U+81FA CJK UNIFIED IDEOGRAPH-81FA */
#define SJISLIT_TABLE_臻(f) f("\xe4\x6a", 0xe46au)  /* U+81FB CJK UNIFIED IDEOGRAPH-81FB */
#define SJISLIT_TABLE_臼(f) f("\x89\x50", 0x8950u)  /* U+81FC CJK UNIFIED IDEOGRAPH-81FC */
#define SJISLIT_TABLE_臾(f) f("\xe4\x6b", 0xe46bu)  /* U+81FE CJK UNIFIED IDEOGRAPH-81FE */
#define SJISLIT_TABLE_舁(f) f("\xe4\x6c", 0xe46cu)  /* U+8201 CJK UNIFIED IDEOGRAPH-8201 */
#define SJISLIT_TABLE_舂(f) f("\xe4\x6d", 0xe46du)  /* U+8202 CJK UNIFIED IDEOGRAPH-8202 */
#define SJISLIT_TABLE_舅(f) f("\xe4\x6e", 0xe46eu)  /* U+8205 CJK UNIFIED IDEOGRAPH-8205 */
#define SJISLIT_TABLE_與(f) f("\xe4\x6f", 0xe46fu)  /* U+8207 CJK UNIFIED IDEOGRAPH-8207 */
#define SJISLIT_TABLE_興(f) f("\x8b\xbb", 0x8bbbu)  /* U+8208 CJK UNIFIED IDEOGRAPH-8208 */
#define SJISLIT_TABLE_舉(f) f("\x9d\xa8", 0x9da8u)  /* U+8209 CJK UNIFIED IDEOGRAPH-8209 */
#define SJISLIT_TABLE_舊(f) f("\xe4\x70", 0xe470u)  /* U+820A CJK UNIFIED IDEOGRAPH-820A */
#define SJISLIT_TABLE_舌(f) f("\x90\xe3", 0x90e3u)  /* U+820C CJK UNIFIED IDEOGRAPH-820C */
#define SJISLIT_TABLE_舍(f) f("\xe4\x71", 0xe471u)  /* U+820D CJK UNIFIED IDEOGRAPH-820D */
#define SJISLIT_TABLE_舎(f) f("\x8e\xc9", 0x8ec9u)  /* U+820E CJK UNIFIED IDEOGRAPH-820E */
#define SJISLIT_TABLE_舐(f) f("\xe4\x72", 0xe472u)  /* U+8210 CJK UNIFIED IDEOGRAPH-8210 */
#define SJISLIT_TABLE_舒(f) f("\x98\xae", 0x98aeu)  /* U+8212 CJK UNIFIED IDEOGRAPH-8212 */
#define SJISLIT_TABLE_舖(f) f("\xe4\x73", 0xe473u)  /* U+8216 CJK UNIFIED IDEOGRAPH-8216 */
#define SJISLIT_TABLE_舗(f) f("\x95\xdc", 0x95dcu)  /* U+8217 CJK UNIFIED IDEOGRAPH-8217 */
#define SJISLIT_TABLE_舘(f) f("\x8a\xda", 0x8adau)  /* U+8218 CJK UNIFIED IDEOGRAPH-8218 */
#define SJISLIT_TABLE_舛(f) f("\x91\x43", 0x9143u)  /* U+821B CJK UNIFIED IDEOGRAPH-821B */
#define SJISLIT_TABLE_舜(f) f("\x8f\x77", 0x8f77u)  /* U+821C CJK UNIFIED IDEOGRAPH-821C */
#define SJISLIT_TABLE_舞(f) f("\x95\x91", 0x9591u)  /* U+821E CJK UNIFIED IDEOGRAPH-821E */
#define SJISLIT_TABLE_舟(f) f("\x8f\x4d", 0x8f4du)  /* U+821F CJK UNIFIED IDEOGRAPH-821F */
#define SJISLIT_TABLE_舩(f) f("\xe4\x74", 0xe474u)  /* U+8229 CJK UNIFIED IDEOGRAPH-8229 */
#define SJISLIT_TABLE_航(f) f("\x8d\x71", 0x8d71u)  /* U+822A CJK UNIFIED IDEOGRAPH-822A */
#define SJISLIT_TABLE_舫(f) f("\xe4\x75", 0xe475u)  /* U+822B CJK UNIFIED IDEOGRAPH-822B */
#define SJISLIT_TABLE_般(f) f("\x94\xca", 0x94cau)  /* U+822C CJK UNIFIED IDEOGRAPH-822C */
#define SJISLIT_TABLE_舮(f) f("\xe4\x84", 0xe484u)  /* U+822E CJK UNIFIED IDEOGRAPH-822E */
#define SJISLIT_TABLE_舳(f) f("\xe4\x77", 0xe477u)  /* U+8233 CJK UNIFIED IDEOGRAPH-8233 */
#define SJISLIT_TABLE_舵(f) f("\x91\xc7", 0x91c7u)  /* U+8235 CJK UNIFIED IDEOGRAPH-8235 */
#define SJISLIT_TABLE_舶(f) f("\x94\x95", 0x9495u)  /* U+8236 CJK UNIFIED IDEOGRAPH-8236 */
#define SJISLIT_TABLE_舷(f) f("\x8c\xbd", 0x8cbdu)  /* U+8237 CJK UNIFIED IDEOGRAPH-8237 */
#define SJISLIT_TABLE_舸(f) f("\xe4\x76", 0xe476u)  /* U+8238 CJK UNIFIED IDEOGRAPH-8238 */
#define SJISLIT_TABLE_船(f) f("\x91\x44", 0x9144u)  /* U+8239 CJK UNIFIED IDEOGRAPH-8239 */
#define SJISLIT_TABLE_艀(f) f("\xe4\x78", 0xe478u)  /* U+8240 CJK UNIFIED IDEOGRAPH-8240 */
#define SJISLIT_TABLE_艇(f) f("\x92\xf8", 0x92f8u)  /* U+8247 CJK UNIFIED IDEOGRAPH-8247 */
#define SJISLIT_TABLE_艘(f) f("\xe4\x7a", 0xe47au)  /* U+8258 CJK UNIFIED IDEOGRAPH-8258 */
#define SJISLIT_TABLE_艙(f) f("\xe4\x79", 0xe479u)  /* U+8259 CJK UNIFIED IDEOGRAPH-8259 */
#define SJISLIT_TABLE_艚(f) f("\xe4\x7c", 0xe47cu)  /* U+825A CJK UNIFIED IDEOGRAPH-825A */
#define SJISLIT_TABLE_艝(f) f("\xe4\x7b", 0xe47bu)  /* U+825D CJK UNIFIED IDEOGRAPH-825D */
#define SJISLIT_TABLE_艟(f) f("\xe4\x7d", 0xe47du)  /* U+825F CJK UNIFIED IDEOGRAPH-825F */
#define SJISLIT_TABLE_艢(f) f("\xe4\x80", 0xe480u)  /* U+8262 CJK UNIFIED IDEOGRAPH-8262 */
#define SJISLIT_TABLE_艤(f) f("\xe4\x7e", 0xe47eu)  /* U+8264 CJK UNIFIED IDEOGRAPH-8264 */
#define SJISLIT_TABLE_艦(f) f("\x8a\xcd", 0x8acdu)  /* U+8266 CJK UNIFIED IDEOGRAPH-8266 */
#define SJISLIT_TABLE_艨(f) f("\xe4\x81", 0xe481u)  /* U+8268 CJK UNIFIED IDEOGRAPH-8268 */
#define SJISLIT_TABLE_艪(f) f("\xe4\x82", 0xe482u)  /* U+826A CJK UNIFIED IDEOGRAPH-826A */
#define SJISLIT_TABLE_艫(f) f("\xe4\x83", 0xe483u)  /* U+826B CJK UNIFIED IDEOGRAPH-826B */
#define SJISLIT_TABLE_艮(f) f("\x8d\xaf", 0x8dafu)  /* U+826E CJK UNIFIED IDEOGRAPH-826E */
#define SJISLIT_TABLE_良(f) f("\x97\xc7", 0x97c7u)  /* U+826F CJK UNIFIED IDEOGRAPH-826F */
#define SJISLIT_TABLE_艱(f) f("\xe4\x85", 0xe485u)  /* U+8271 CJK UNIFIED IDEOGRAPH-8271 */
#define SJISLIT_TABLE_色(f) f("\x90\x46", 0x9046u)  /* U+8272 CJK UNIFIED IDEOGRAPH-8272 */
#define SJISLIT_TABLE_艶(f) f("\x89\x90", 0x8990u)  /* U+8276 CJK UNIFIED IDEOGRAPH-8276 */
#define SJISLIT_TABLE_艷(f) f("\xe4\x86", 0xe486u)  /* U+8277 CJK UNIFIED IDEOGRAPH-8277 */
#define SJISLIT_TABLE_艸(f) f("\xe4\x87", 0xe487u)  /* U+8278 CJK UNIFIED IDEOGRAPH-8278 */
#define SJISLIT_TABLE_艾(f) f("\xe4\x88", 0xe488u)  /* U+827E CJK UNIFIED IDEOGRAPH-827E */
#define SJISLIT_TABLE_芋(f) f("\x88\xf0", 0x88f0u)  /* U+828B CJK UNIFIED IDEOGRAPH-828B */
#define SJISLIT_TABLE_芍(f) f("\xe4\x89", 0xe489u)  /* U+828D CJK UNIFIED IDEOGRAPH-828D */
#define SJISLIT_TABLE_芒(f) f("\xe4\x8a", 0xe48au)  /* U+8292 CJK UNIFIED IDEOGRAPH-8292 */
#define SJISLIT_TABLE_芙(f) f("\x95\x87", 0x9587u)  /* U+8299 CJK UNIFIED IDEOGRAPH-8299 */
#define SJISLIT_TABLE_芝(f) f("\x8e\xc5", 0x8ec5u)  /* U+829D CJK UNIFIED IDEOGRAPH-829D */
#define SJISLIT_TABLE_芟(f) f("\xe4\x8c", 0xe48cu)  /* U+829F CJK UNIFIED IDEOGRAPH-829F */
#define SJISLIT_TABLE_芥(f) f("\x8a\x48", 0x8a48u)  /* U+82A5 CJK UNIFIED IDEOGRAPH-82A5 */
#define SJISLIT_TABLE_芦(f) f("\x88\xb0", 0x88b0u)  /* U+82A6 CJK UNIFIED IDEOGRAPH-82A6 */
#define SJISLIT_TABLE_芫(f) f("\xe4\x8b", 0xe48bu)  /* U+82AB CJK UNIFIED IDEOGRAPH-82AB */
#define SJISLIT_TABLE_芬(f) f("\xe4\x8e", 0xe48eu)  /* U+82AC CJK UNIFIED IDEOGRAPH-82AC */
#define SJISLIT_TABLE_芭(f) f("\x94\x6d", 0x946du)  /* U+82AD CJK UNIFIED IDEOGRAPH-82AD */
#define SJISLIT_TABLE_芯(f) f("\x90\x63", 0x9063u)  /* U+82AF CJK UNIFIED IDEOGRAPH-82AF */
#define SJISLIT_TABLE_花(f) f("\x89\xd4", 0x89d4u)  /* U+82B1 CJK UNIFIED IDEOGRAPH-82B1 */
#define SJISLIT_TABLE_芳(f) f("\x96\x46", 0x9646u)  /* U+82B3 CJK UNIFIED IDEOGRAPH-82B3 */
#define SJISLIT_TABLE_芸(f) f("\x8c\x7c", 0x8c7cu)  /* U+82B8 CJK UNIFIED IDEOGRAPH-82B8 */
#define SJISLIT_TABLE_芹(f) f("\x8b\xda", 0x8bdau)  /* U+82B9 CJK UNIFIED IDEOGRAPH-82B9 */
#define SJISLIT_TABLE_芻(f) f("\xe4\x8d", 0xe48du)  /* U+82BB CJK UNIFIED IDEOGRAPH-82BB */
#define SJISLIT_TABLE_芽(f) f("\x89\xe8", 0x89e8u)  /* U+82BD CJK UNIFIED IDEOGRAPH-82BD */
#define SJISLIT_TABLE_苅(f) f("\x8a\xa1", 0x8aa1u)  /* U+82C5 CJK UNIFIED IDEOGRAPH-82C5 */
#define SJISLIT_TABLE_苑(f) f("\x89\x91", 0x8991u)  /* U+82D1 CJK UNIFIED IDEOGRAPH-82D1 */
#define SJISLIT_TABLE_苒(f) f("\xe4\x92", 0xe492u)  /* U+82D2 CJK UNIFIED IDEOGRAPH-82D2 */
#define SJISLIT_TABLE_苓(f) f("\x97\xe8", 0x97e8u)  /* U+82D3 CJK UNIFIED IDEOGRAPH-82D3 */
#define SJISLIT_TABLE_苔(f) f("\x91\xdb", 0x91dbu)  /* U+82D4 CJK UNIFIED IDEOGRAPH-82D4 */
#define SJISLIT_TABLE_苗(f) f("\x95\x63", 0x9563u)  /* U+82D7 CJK UNIFIED IDEOGRAPH-82D7 */
#define SJISLIT_TABLE_苙(f) f("\xe4\x9e", 0xe49eu)  /* U+82D9 CJK UNIFIED IDEOGRAPH-82D9 */
#define SJISLIT_TABLE_苛(f) f("\x89\xd5", 0x89d5u)  /* U+82DB CJK UNIFIED IDEOGRAPH-82DB */
#define SJISLIT_TABLE_苜(f) f("\xe4\x9c", 0xe49cu)  /* U+82DC CJK UNIFIED IDEOGRAPH-82DC */
#define SJISLIT_TABLE_苞(f) f("\xe4\x9a", 0xe49au)  /* U+82DE CJK UNIFIED IDEOGRAPH-82DE */
#define SJISLIT_TABLE_苟(f) f("\xe4\x91", 0xe491u)  /* U+82DF CJK UNIFIED IDEOGRAPH-82DF */
#define SJISLIT_TABLE_苡(f) f("\xe4\x8f", 0xe48fu)  /* U+82E1 CJK UNIFIED IDEOGRAPH-82E1 */
#define SJISLIT_TABLE_苣(f) f("\xe4\x90", 0xe490u)  /* U+82E3 CJK UNIFIED IDEOGRAPH-82E3 */
#define SJISLIT_TABLE_若(f) f("\x8e\xe1", 0x8ee1u)  /* U+82E5 CJK UNIFIED IDEOGRAPH-82E5 */
#define SJISLIT_TABLE_苦(f) f("\x8b\xea", 0x8beau)  /* U+82E6 CJK UNIFIED IDEOGRAPH-82E6 */
#define SJISLIT_TABLE_苧(f) f("\x92\x97", 0x9297u)  /* U+82E7 CJK UNIFIED IDEOGRAPH-82E7 */
#define SJISLIT_TABLE_苫(f) f("\x93\xcf", 0x93cfu)  /* U+82EB CJK UNIFIED IDEOGRAPH-82EB */
#define SJISLIT_TABLE_英(f) f("\x89\x70", 0x8970u)  /* U+82F1 CJK UNIFIED IDEOGRAPH-82F1 */
#define SJISLIT_TABLE_苳(f) f("\xe4\x94", 0xe494u)  /* U+82F3 CJK UNIFIED IDEOGRAPH-82F3 */
#define SJISLIT_TABLE_苴(f) f("\xe4\x93", 0xe493u)  /* U+82F4 CJK UNIFIED IDEOGRAPH-82F4 */
#define SJISLIT_TABLE_苹(f) f("\xe4\x99", 0xe499u)  /* U+82F9 CJK UNIFIED IDEOGRAPH-82F9 */
#define SJISLIT_TABLE_苺(f) f("\xe4\x95", 0xe495u)  /* U+82FA CJK UNIFIED IDEOGRAPH-82FA */
#define SJISLIT_TABLE_苻(f) f("\xe4\x98", 0xe498u)  /* U+82FB CJK UNIFIED IDEOGRAPH-82FB */
#define SJISLIT_TABLE_茁(f) f("\xee\x76", 0xee76u)  /* U+8301 CJK UNIFIED IDEOGRAPH-8301 */
#define SJISLIT_TABLE_茂(f) f("\x96\xce", 0x96ceu)  /* U+8302 CJK UNIFIED IDEOGRAPH-8302 */
#define SJISLIT_TABLE_范(f) f("\xe4\x97", 0xe497u)  /* U+8303 CJK UNIFIED IDEOGRAPH-8303 */
#define SJISLIT_TABLE_茄(f) f("\x89\xd6", 0x89d6u)  /* U+8304 CJK UNIFIED IDEOGRAPH-8304 */
#define SJISLIT_TABLE_茅(f) f("\x8a\x9d", 0x8a9du)  /* U+8305 CJK UNIFIED IDEOGRAPH-8305 */
#define SJISLIT_TABLE_茆(f) f("\xe4\x9b", 0xe49bu)  /* U+8306 CJK UNIFIED IDEOGRAPH-8306 */
#define SJISLIT_TABLE_茉(f) f("\xe4\x9d", 0xe49du)  /* U+8309 CJK UNIFIED IDEOGRAPH-8309 */
#define SJISLIT_TABLE_茎(f) f("\x8c\x73", 0x8c73u)  /* U+830E CJK UNIFIED IDEOGRAPH-830E */
#define SJISLIT_TABLE_茖(f) f("\xe4\xa1", 0xe4a1u)  /* U+8316 CJK UNIFIED IDEOGRAPH-8316 */
#define SJISLIT_TABLE_茗(f) f("\xe4\xaa", 0xe4aau)  /* U+8317 CJK UNIFIED IDEOGRAPH-8317 */
#define SJISLIT_TABLE_茘(f) f("\xe4\xab", 0xe4abu)  /* U+8318 CJK UNIFIED IDEOGRAPH-8318 */
#define SJISLIT_TABLE_茜(f) f("\x88\xa9", 0x88a9u)  /* U+831C CJK UNIFIED IDEOGRAPH-831C */
#define SJISLIT_TABLE_茣(f) f("\xe4\xb2", 0xe4b2u)  /* U+8323 CJK UNIFIED IDEOGRAPH-8323 */
#define SJISLIT_TABLE_茨(f) f("\x88\xef", 0x88efu)  /* U+8328 CJK UNIFIED IDEOGRAPH-8328 */
#define SJISLIT_TABLE_茫(f) f("\xe4\xa9", 0xe4a9u)  /* U+832B CJK UNIFIED IDEOGRAPH-832B */
#define SJISLIT_TABLE_茯(f) f("\xe4\xa8", 0xe4a8u)  /* U+832F CJK UNIFIED IDEOGRAPH-832F */
#define SJISLIT_TABLE_茱(f) f("\xe4\xa3", 0xe4a3u)  /* U+8331 CJK UNIFIED IDEOGRAPH-8331 */
#define SJISLIT_TABLE_茲(f) f("\xe4\xa2", 0xe4a2u)  /* U+8332 CJK UNIFIED IDEOGRAPH-8332 */
#define SJISLIT_TABLE_茴(f) f("\xe4\xa0", 0xe4a0u)  /* U+8334 CJK UNIFIED IDEOGRAPH-8334 */
#define SJISLIT_TABLE_茵(f) f("\xe4\x9f", 0xe49fu)  /* U+8335 CJK UNIFIED IDEOGRAPH-8335 */
#define SJISLIT_TABLE_茶(f) f("\x92\x83", 0x9283u)  /* U+8336 CJK UNIFIED IDEOGRAPH-8336 */
#define SJISLIT_TABLE_茸(f) f("\x91\xf9", 0x91f9u)  /* U+8338 CJK UNIFIED IDEOGRAPH-8338 */
#define SJISLIT_TABLE_茹(f) f("\xe4\xa5", 0xe4a5u)  /* U+8339 CJK UNIFIED IDEOGRAPH-8339 */
#define SJISLIT_TABLE_荀(f) f("\xe4\xa4", 0xe4a4u)  /* U+8340 CJK UNIFIED IDEOGRAPH-8340 */
#define SJISLIT_TABLE_荅(f) f("\xe4\xa7", 0xe4a7u)  /* U+8345 CJK UNIFIED IDEOGRAPH-8345 */
#define SJISLIT_TABLE_草(f) f("\x91\x90", 0x9190u)  /* U+8349 CJK UNIFIED IDEOGRAPH-8349 */
#define SJISLIT_TABLE_荊(f) f("\x8c\x74", 0x8c74u)  /* U+834A CJK UNIFIED IDEOGRAPH-834A */
#define SJISLIT_TABLE_荏(f) f("\x89\x60", 0x8960u)  /* U+834F CJK UNIFIED IDEOGRAPH-834F */
#define SJISLIT_TABLE_荐(f) f("\xe4\xa6", 0xe4a6u)  /* U+8350 CJK UNIFIED IDEOGRAPH-8350 */
#define SJISLIT_TABLE_荒(f) f("\x8d\x72", 0x8d72u)  /* U+8352 CJK UNIFIED IDEOGRAPH-8352 */
#define SJISLIT_TABLE_荘(f) f("\x91\x91", 0x9191u)  /* U+8358 CJK UNIFIED IDEOGRAPH-8358 */
#define SJISLIT_TABLE_荢(f) f("\xee\x77", 0xee77u)  /* U+8362 CJK UNIFIED IDEOGRAPH-8362 */
#define SJISLIT_TABLE_荳(f) f("\xe4\xb8", 0xe4b8u)  /* U+8373 CJK UNIFIED IDEOGRAPH-8373 */
#define SJISLIT_TABLE_荵(f) f("\xe4\xb9", 0xe4b9u)  /* U+8375 CJK UNIFIED IDEOGRAPH-8375 */
#define SJISLIT_TABLE_荷(f) f("\x89\xd7", 0x89d7u)  /* U+8377 CJK UNIFIED IDEOGRAPH-8377 */
#define SJISLIT_TABLE_荻(f) f("\x89\xac", 0x89acu)  /* U+837B CJK UNIFIED IDEOGRAPH-837B */
#define SJISLIT_TABLE_荼(f) f("\xe4\xb6", 0xe4b6u)  /* U+837C CJK UNIFIED IDEOGRAPH-837C */
#define SJISLIT_TABLE_荿(f) f("\xee\x78", 0xee78u)  /* U+837F CJK UNIFIED IDEOGRAPH-837F */
#define SJISLIT_TABLE_莅(f) f("\xe4\xac", 0xe4acu)  /* U+8385 CJK UNIFIED IDEOGRAPH-8385 */
#define SJISLIT_TABLE_莇(f) f("\xe4\xb4", 0xe4b4u)  /* U+8387 CJK UNIFIED IDEOGRAPH-8387 */
#define SJISLIT_TABLE_莉(f) f("\xe4\xbb", 0xe4bbu)  /* U+8389 CJK UNIFIED IDEOGRAPH-8389 */
#define SJISLIT_TABLE_莊(f) f("\xe4\xb5", 0xe4b5u)  /* U+838A CJK UNIFIED IDEOGRAPH-838A */
#define SJISLIT_TABLE_莎(f) f("\xe4\xb3", 0xe4b3u)  /* U+838E CJK UNIFIED IDEOGRAPH-838E */
#define SJISLIT_TABLE_莓(f) f("\xe4\x96", 0xe496u)  /* U+8393 CJK UNIFIED IDEOGRAPH-8393 */
#define SJISLIT_TABLE_莖(f) f("\xe4\xb1", 0xe4b1u)  /* U+8396 CJK UNIFIED IDEOGRAPH-8396 */
#define SJISLIT_TABLE_莚(f) f("\xe4\xad", 0xe4adu)  /* U+839A CJK UNIFIED IDEOGRAPH-839A */
#define SJISLIT_TABLE_莞(f) f("\x8a\xce", 0x8aceu)  /* U+839E CJK UNIFIED IDEOGRAPH-839E */
#define SJISLIT_TABLE_莟(f) f("\xe4\xaf", 0xe4afu)  /* U+839F CJK UNIFIED IDEOGRAPH-839F */
#define SJISLIT_TABLE_莠(f) f("\xe4\xba", 0xe4bau)  /* U+83A0 CJK UNIFIED IDEOGRAPH-83A0 */
#define SJISLIT_TABLE_莢(f) f("\xe4\xb0", 0xe4b0u)  /* U+83A2 CJK UNIFIED IDEOGRAPH-83A2 */
#define SJISLIT_TABLE_莨(f) f("\xe4\xbc", 0xe4bcu)  /* U+83A8 CJK UNIFIED IDEOGRAPH-83A8 */
#define SJISLIT_TABLE_莪(f) f("\xe4\xae", 0xe4aeu)  /* U+83AA CJK UNIFIED IDEOGRAPH-83AA */
#define SJISLIT_TABLE_莫(f) f("\x94\x9c", 0x949cu)  /* U+83AB CJK UNIFIED IDEOGRAPH-83AB */
#define SJISLIT_TABLE_莱(f) f("\x97\x89", 0x9789u)  /* U+83B1 CJK UNIFIED IDEOGRAPH-83B1 */
#define SJISLIT_TABLE_莵(f) f("\xe4\xb7", 0xe4b7u)  /* U+83B5 CJK UNIFIED IDEOGRAPH-83B5 */
#define SJISLIT_TABLE_莽(f) f("\xe4\xcd", 0xe4cdu)  /* U+83BD CJK UNIFIED IDEOGRAPH-83BD */
#define SJISLIT_TABLE_菁(f) f("\xe4\xc5", 0xe4c5u)  /* U+83C1 CJK UNIFIED IDEOGRAPH-83C1 */
#define SJISLIT_TABLE_菅(f) f("\x90\x9b", 0x909bu)  /* U+83C5 CJK UNIFIED IDEOGRAPH-83C5 */
#define SJISLIT_TABLE_菇(f) f("\xee\x79", 0xee79u)  /* U+83C7 CJK UNIFIED IDEOGRAPH-83C7 */
#define SJISLIT_TABLE_菊(f) f("\x8b\x65", 0x8b65u)  /* U+83CA CJK UNIFIED IDEOGRAPH-83CA */
#define SJISLIT_TABLE_菌(f) f("\x8b\xdb", 0x8bdbu)  /* U+83CC CJK UNIFIED IDEOGRAPH-83CC */
#define SJISLIT_TABLE_菎(f) f("\xe4\xc0", 0xe4c0u)  /* U+83CE CJK UNIFIED IDEOGRAPH-83CE */
#define SJISLIT_TABLE_菓(f) f("\x89\xd9", 0x89d9u)  /* U+83D3 CJK UNIFIED IDEOGRAPH-83D3 */
#define SJISLIT_TABLE_菖(f) f("\x8f\xd2", 0x8fd2u)  /* U+83D6 CJK UNIFIED IDEOGRAPH-83D6 */
#define SJISLIT_TABLE_菘(f) f("\xe4\xc3", 0xe4c3u)  /* U+83D8 CJK UNIFIED IDEOGRAPH-83D8 */
#define SJISLIT_TABLE_菜(f) f("\x8d\xd8", 0x8dd8u)  /* U+83DC CJK UNIFIED IDEOGRAPH-83DC */
#define SJISLIT_TABLE_菟(f) f("\x93\x70", 0x9370u)  /* U+83DF CJK UNIFIED IDEOGRAPH-83DF */
#define SJISLIT_TABLE_菠(f) f("\xe4\xc8", 0xe4c8u)  /* U+83E0 CJK UNIFIED IDEOGRAPH-83E0 */
#define SJISLIT_TABLE_菩(f) f("\x95\xec", 0x95ecu)  /* U+83E9 CJK UNIFIED IDEOGRAPH-83E9 */
#define SJISLIT_TABLE_菫(f) f("\xe4\xbf", 0xe4bfu)  /* U+83EB CJK UNIFIED IDEOGRAPH-83EB */
#define SJISLIT_TABLE_華(f) f("\x89\xd8", 0x89d8u)  /* U+83EF CJK UNIFIED IDEOGRAPH-83EF */
#define SJISLIT_TABLE_菰(f) f("\x8c\xd4", 0x8cd4u)  /* U+83F0 CJK UNIFIED IDEOGRAPH-83F0 */
#define SJISLIT_TABLE_菱(f) f("\x95\x48", 0x9548u)  /* U+83F1 CJK UNIFIED IDEOGRAPH-83F1 */
#define SJISLIT_TABLE_菲(f) f("\xe4\xc9", 0xe4c9u)  /* U+83F2 CJK UNIFIED IDEOGRAPH-83F2 */
#define SJISLIT_TABLE_菴(f) f("\xe4\xbd", 0xe4bdu)  /* U+83F4 CJK UNIFIED IDEOGRAPH-83F4 */
#define SJISLIT_TABLE_菶(f) f("\xee\x7a", 0xee7au)  /* U+83F6 CJK UNIFIED IDEOGRAPH-83F6 */
#define SJISLIT_TABLE_菷(f) f("\xe4\xc6", 0xe4c6u)  /* U+83F7 CJK UNIFIED IDEOGRAPH-83F7 */
#define SJISLIT_TABLE_菻(f) f("\xe4\xd0", 0xe4d0u)  /* U+83FB CJK UNIFIED IDEOGRAPH-83FB */
#define SJISLIT_TABLE_菽(f) f("\xe4\xc1", 0xe4c1u)  /* U+83FD CJK UNIFIED IDEOGRAPH-83FD */
#define SJISLIT_TABLE_萃(f) f("\xe4\xc2", 0xe4c2u)  /* U+8403 CJK UNIFIED IDEOGRAPH-8403 */
#define SJISLIT_TABLE_萄(f) f("\x93\xb8", 0x93b8u)  /* U+8404 CJK UNIFIED IDEOGRAPH-8404 */
#define SJISLIT_TABLE_萇(f) f("\xe4\xc7", 0xe4c7u)  /* U+8407 CJK UNIFIED IDEOGRAPH-8407 */
#define SJISLIT_TABLE_萋(f) f("\xe4\xc4", 0xe4c4u)  /* U+840B CJK UNIFIED IDEOGRAPH-840B */
#define SJISLIT_TABLE_萌(f) f("\x96\x47", 0x9647u)  /* U+840C CJK UNIFIED IDEOGRAPH-840C */
#define SJISLIT_TABLE_萍(f) f("\xe4\xca", 0xe4cau)  /* U+840D CJK UNIFIED IDEOGRAPH-840D */
#define SJISLIT_TABLE_萎(f) f("\x88\xde", 0x88deu)  /* U+840E CJK UNIFIED IDEOGRAPH-840E */
#define SJISLIT_TABLE_萓(f) f("\xe4\xbe", 0xe4beu)  /* U+8413 CJK UNIFIED IDEOGRAPH-8413 */
#define SJISLIT_TABLE_萠(f) f("\xe4\xcc", 0xe4ccu)  /* U+8420 CJK UNIFIED IDEOGRAPH-8420 */
#define SJISLIT_TABLE_萢(f) f("\xe4\xcb", 0xe4cbu)  /* U+8422 CJK UNIFIED IDEOGRAPH-8422 */
#define SJISLIT_TABLE_萩(f) f("\x94\x8b", 0x948bu)  /* U+8429 CJK UNIFIED IDEOGRAPH-8429 */
#define SJISLIT_TABLE_萪(f) f("\xe4\xd2", 0xe4d2u)  /* U+842A CJK UNIFIED IDEOGRAPH-842A */
#define SJISLIT_TABLE_萬(f) f("\xe4\xdd", 0xe4ddu)  /* U+842C CJK UNIFIED IDEOGRAPH-842C */
#define SJISLIT_TABLE_萱(f) f("\x8a\x9e", 0x8a9eu)  /* U+8431 CJK UNIFIED IDEOGRAPH-8431 */
#define SJISLIT_TABLE_萵(f) f("\xe4\xe0", 0xe4e0u)  /* U+8435 CJK UNIFIED IDEOGRAPH-8435 */
#define SJISLIT_TABLE_萸(f) f("\xe4\xce", 0xe4ceu)  /* U+8438 CJK UNIFIED IDEOGRAPH-8438 */
#define SJISLIT_TABLE_萼(f) f("\xe4\xd3", 0xe4d3u)  /* U+843C CJK UNIFIED IDEOGRAPH-843C */
#define SJISLIT_TABLE_落(f) f("\x97\x8e", 0x978eu)  /* U+843D CJK UNIFIED IDEOGRAPH-843D */
#define SJISLIT_TABLE_葆(f) f("\xe4\xdc", 0xe4dcu)  /* U+8446 CJK UNIFIED IDEOGRAPH-8446 */
#define SJISLIT_TABLE_葈(f) f("\xee\x7b", 0xee7bu)  /* U+8448 CJK UNIFIED IDEOGRAPH-8448 */
#define SJISLIT_TABLE_葉(f) f("\x97\x74", 0x9774u)  /* U+8449 CJK UNIFIED IDEOGRAPH-8449 */
#define SJISLIT_TABLE_葎(f) f("\x97\xa8", 0x97a8u)  /* U+844E CJK UNIFIED IDEOGRAPH-844E */
#define SJISLIT_TABLE_著(f) f("\x92\x98", 0x9298u)  /* U+8457 CJK UNIFIED IDEOGRAPH-8457 */
#define SJISLIT_TABLE_葛(f) f("\x8a\x8b", 0x8a8bu)  /* U+845B CJK UNIFIED IDEOGRAPH-845B */
#define SJISLIT_TABLE_葡(f) f("\x95\x92", 0x9592u)  /* U+8461 CJK UNIFIED IDEOGRAPH-8461 */
#define SJISLIT_TABLE_葢(f) f("\xe4\xe2", 0xe4e2u)  /* U+8462 CJK UNIFIED IDEOGRAPH-8462 */
#define SJISLIT_TABLE_董(f) f("\x93\x9f", 0x939fu)  /* U+8463 CJK UNIFIED IDEOGRAPH-8463 */
#define SJISLIT_TABLE_葦(f) f("\x88\xaf", 0x88afu)  /* U+8466 CJK UNIFIED IDEOGRAPH-8466 */
#define SJISLIT_TABLE_葩(f) f("\xe4\xdb", 0xe4dbu)  /* U+8469 CJK UNIFIED IDEOGRAPH-8469 */
#define SJISLIT_TABLE_葫(f) f("\xe4\xd7", 0xe4d7u)  /* U+846B CJK UNIFIED IDEOGRAPH-846B */
#define SJISLIT_TABLE_葬(f) f("\x91\x92", 0x9192u)  /* U+846C CJK UNIFIED IDEOGRAPH-846C */
#define SJISLIT_TABLE_葭(f) f("\xe4\xd1", 0xe4d1u)  /* U+846D CJK UNIFIED IDEOGRAPH-846D */
#define SJISLIT_TABLE_葮(f) f("\xe4\xd9", 0xe4d9u)  /* U+846E CJK UNIFIED IDEOGRAPH-846E */
#define SJISLIT_TABLE_葯(f) f("\xe4\xde", 0xe4deu)  /* U+846F CJK UNIFIED IDEOGRAPH-846F */
#define SJISLIT_TABLE_葱(f) f("\x94\x4b", 0x944bu)  /* U+8471 CJK UNIFIED IDEOGRAPH-8471 */
#define SJISLIT_TABLE_葵(f) f("\x88\xa8", 0x88a8u)  /* U+8475 CJK UNIFIED IDEOGRAPH-8475 */
#define SJISLIT_TABLE_葷(f) f("\xe4\xd6", 0xe4d6u)  /* U+8477 CJK UNIFIED IDEOGRAPH-8477 */
#define SJISLIT_TABLE_葹(f) f("\xe4\xdf", 0xe4dfu)  /* U+8479 CJK UNIFIED IDEOGRAPH-8479 */
#define SJISLIT_TABLE_葺(f) f("\x95\x98", 0x9598u)  /* U+847A CJK UNIFIED IDEOGRAPH-847A */
#define SJISLIT_TABLE_蒂(f) f("\xe4\xda", 0xe4dau)  /* U+8482 CJK UNIFIED IDEOGRAPH-8482 */
#define SJISLIT_TABLE_蒄(f) f("\xe4\xd5", 0xe4d5u)  /* U+8484 CJK UNIFIED IDEOGRAPH-8484 */
#define SJISLIT_TABLE_蒋(f) f("\x8f\xd3", 0x8fd3u)  /* U+848B CJK UNIFIED IDEOGRAPH-848B */
#define SJISLIT_TABLE_蒐(f) f("\x8f\x4e", 0x8f4eu)  /* U+8490 CJK UNIFIED IDEOGRAPH-8490 */
#define SJISLIT_TABLE_蒔(f) f("\x8e\xaa", 0x8eaau)  /* U+8494 CJK UNIFIED IDEOGRAPH-8494 */
#define SJISLIT_TABLE_蒙(f) f("\x96\xd6", 0x96d6u)  /* U+8499 CJK UNIFIED IDEOGRAPH-8499 */
#define SJISLIT_TABLE_蒜(f) f("\x95\x66", 0x9566u)  /* U+849C CJK UNIFIED IDEOGRAPH-849C */
#define SJISLIT_TABLE_蒟(f) f("\xe4\xe5", 0xe4e5u)  /* U+849F CJK UNIFIED IDEOGRAPH-849F */
#define SJISLIT_TABLE_蒡(f) f("\xe4\xee", 0xe4eeu)  /* U+84A1 CJK UNIFIED IDEOGRAPH-84A1 */
#define SJISLIT_TABLE_蒭(f) f("\xe4\xd8", 0xe4d8u)  /* U+84AD CJK UNIFIED IDEOGRAPH-84AD */
#define SJISLIT_TABLE_蒲(f) f("\x8a\x97", 0x8a97u)  /* U+84B2 CJK UNIFIED IDEOGRAPH-84B2 */
#define SJISLIT_TABLE_蒴(f) f("\xee\x7c", 0xee7cu)  /* U+84B4 CJK UNIFIED IDEOGRAPH-84B4 */
#define SJISLIT_TABLE_蒸(f) f("\x8f\xf6", 0x8ff6u)  /* U+84B8 CJK UNIFIED IDEOGRAPH-84B8 */
#define SJISLIT_TABLE_蒹(f) f("\xe4\xe3", 0xe4e3u)  /* U+84B9 CJK UNIFIED IDEOGRAPH-84B9 */
#define SJISLIT_TABLE_蒻(f) f("\xe4\xe8", 0xe4e8u)  /* U+84BB CJK UNIFIED IDEOGRAPH-84BB */
#define SJISLIT_TABLE_蒼(f) f("\x91\x93", 0x9193u)  /* U+84BC CJK UNIFIED IDEOGRAPH-84BC */
#define SJISLIT_TABLE_蒿(f) f("\xe4\xe4", 0xe4e4u)  /* U+84BF CJK UNIFIED IDEOGRAPH-84BF */
#define SJISLIT_TABLE_蓁(f) f("\xe4\xeb", 0xe4ebu)  /* U+84C1 CJK UNIFIED IDEOGRAPH-84C1 */
#define SJISLIT_TABLE_蓄(f) f("\x92\x7e", 0x927eu)  /* U+84C4 CJK UNIFIED IDEOGRAPH-84C4 */
#define SJISLIT_TABLE_蓆(f) f("\xe4\xec", 0xe4ecu)  /* U+84C6 CJK UNIFIED IDEOGRAPH-84C6 */
#define SJISLIT_TABLE_蓉(f) f("\x97\x75", 0x9775u)  /* U+84C9 CJK UNIFIED IDEOGRAPH-84C9 */
#define SJISLIT_TABLE_蓊(f) f("\xe4\xe1", 0xe4e1u)  /* U+84CA CJK UNIFIED IDEOGRAPH-84CA */
#define SJISLIT_TABLE_蓋(f) f("\x8a\x57", 0x8a57u)  /* U+84CB CJK UNIFIED IDEOGRAPH-84CB */
#define SJISLIT_TABLE_蓍(f) f("\xe4\xe7", 0xe4e7u)  /* U+84CD CJK UNIFIED IDEOGRAPH-84CD */
#define SJISLIT_TABLE_蓐(f) f("\xe4\xea", 0xe4eau)  /* U+84D0 CJK UNIFIED IDEOGRAPH-84D0 */
#define SJISLIT_TABLE_蓑(f) f("\x96\xaa", 0x96aau)  /* U+84D1 CJK UNIFIED IDEOGRAPH-84D1 */
#define SJISLIT_TABLE_蓖(f) f("\xe4\xed", 0xe4edu)  /* U+84D6 CJK UNIFIED IDEOGRAPH-84D6 */
#define SJISLIT_TABLE_蓙(f) f("\xe4\xe6", 0xe4e6u)  /* U+84D9 CJK UNIFIED IDEOGRAPH-84D9 */
#define SJISLIT_TABLE_蓚(f) f("\xe4\xe9", 0xe4e9u)  /* U+84DA CJK UNIFIED IDEOGRAPH-84DA */
#define SJISLIT_TABLE_蓜(f) f("\xed\x44", 0xed44u)  /* U+84DC CJK UNIFIED IDEOGRAPH-84DC */
#define SJISLIT_TABLE_蓬(f) f("\x96\x48", 0x9648u)  /* U+84EC CJK UNIFIED IDEOGRAPH-84EC */
#define SJISLIT_TABLE_蓮(f) f("\x98\x40", 0x9840u)  /* U+84EE CJK UNIFIED IDEOGRAPH-84EE */
#define SJISLIT_TABLE_蓴(f) f("\xe4\xf1", 0xe4f1u)  /* U+84F4 CJK UNIFIED IDEOGRAPH-84F4 */
#define SJISLIT_TABLE_蓼(f) f("\xe4\xf8", 0xe4f8u)  /* U+84FC CJK UNIFIED IDEOGRAPH-84FC */
#define SJISLIT_TABLE_蓿(f) f("\xe4\xf0", 0xe4f0u)  /* U+84FF CJK UNIFIED IDEOGRAPH-84FF */
#define SJISLIT_TABLE_蔀(f) f("\x8e\xc1", 0x8ec1u)  /* U+8500 CJK UNIFIED IDEOGRAPH-8500 */
#define SJISLIT_TABLE_蔆(f) f("\xe4\xcf", 0xe4cfu)  /* U+8506 CJK UNIFIED IDEOGRAPH-8506 */
#define SJISLIT_TABLE_蔑(f) f("\x95\xcc", 0x95ccu)  /* U+8511 CJK UNIFIED IDEOGRAPH-8511 */
#define SJISLIT_TABLE_蔓(f) f("\x96\xa0", 0x96a0u)  /* U+8513 CJK UNIFIED IDEOGRAPH-8513 */
#define SJISLIT_TABLE_蔔(f) f("\xe4\xf7", 0xe4f7u)  /* U+8514 CJK UNIFIED IDEOGRAPH-8514 */
#define SJISLIT_TABLE_蔕(f) f("\xe4\xf6", 0xe4f6u)  /* U+8515 CJK UNIFIED IDEOGRAPH-8515 */
#define SJISLIT_TABLE_蔗(f) f("\xe4\xf2", 0xe4f2u)  /* U+8517 CJK UNIFIED IDEOGRAPH-8517 */
#define SJISLIT_TABLE_蔘(f) f("\xe4\xf3", 0xe4f3u)  /* U+8518 CJK UNIFIED IDEOGRAPH-8518 */
#define SJISLIT_TABLE_蔚(f) f("\x89\x55", 0x8955u)  /* U+851A CJK UNIFIED IDEOGRAPH-851A */
#define SJISLIT_TABLE_蔟(f) f("\xe4\xf5", 0xe4f5u)  /* U+851F CJK UNIFIED IDEOGRAPH-851F */
#define SJISLIT_TABLE_蔡(f) f("\xe4\xef", 0xe4efu)  /* U+8521 CJK UNIFIED IDEOGRAPH-8521 */
#define SJISLIT_TABLE_蔦(f) f("\x92\xd3", 0x92d3u)  /* U+8526 CJK UNIFIED IDEOGRAPH-8526 */
#define SJISLIT_TABLE_蔬(f) f("\xe4\xf4", 0xe4f4u)  /* U+852C CJK UNIFIED IDEOGRAPH-852C */
#define SJISLIT_TABLE_蔭(f) f("\x88\xfc", 0x88fcu)  /* U+852D CJK UNIFIED IDEOGRAPH-852D */
#define SJISLIT_TABLE_蔵(f) f("\x91\xa0", 0x91a0u)  /* U+8535 CJK UNIFIED IDEOGRAPH-8535 */
#define SJISLIT_TABLE_蔽(f) f("\x95\xc1", 0x95c1u)  /* U+853D CJK UNIFIED IDEOGRAPH-853D */
#define SJISLIT_TABLE_蕀(f) f("\xe4\xf9", 0xe4f9u)  /* U+8540 CJK UNIFIED IDEOGRAPH-8540 */
#define SJISLIT_TABLE_蕁(f) f("\xe5\x40", 0xe540u)  /* U+8541 CJK UNIFIED IDEOGRAPH-8541 */
#define SJISLIT_TABLE_蕃(f) f("\x94\xd7", 0x94d7u)  /* U+8543 CJK UNIFIED IDEOGRAPH-8543 */
#define SJISLIT_TABLE_蕈(f) f("\xe4\xfc", 0xe4fcu)  /* U+8548 CJK UNIFIED IDEOGRAPH-8548 */
#define SJISLIT_TABLE_蕉(f) f("\x8f\xd4", 0x8fd4u)  /* U+8549 CJK UNIFIED IDEOGRAPH-8549 */
#define SJISLIT_TABLE_蕊(f) f("\x8e\xc7", 0x8ec7u)  /* U+854A CJK UNIFIED IDEOGRAPH-854A */
#define SJISLIT_TABLE_蕋(f) f("\xe5\x42", 0xe542u)  /* U+854B CJK UNIFIED IDEOGRAPH-854B */
#define SJISLIT_TABLE_蕎(f) f("\x8b\xbc", 0x8bbcu)  /* U+854E CJK UNIFIED IDEOGRAPH-854E */
#define SJISLIT_TABLE_蕓(f) f("\xee\x7d", 0xee7du)  /* U+8553 CJK UNIFIED IDEOGRAPH-8553 */
#define SJISLIT_TABLE_蕕(f) f("\xe5\x43", 0xe543u)  /* U+8555 CJK UNIFIED IDEOGRAPH-8555 */
#define SJISLIT_TABLE_蕗(f) f("\x95\x99", 0x9599u)  /* U+8557 CJK UNIFIED IDEOGRAPH-8557 */
#define SJISLIT_TABLE_蕘(f) f("\xe4\xfb", 0xe4fbu)  /* U+8558 CJK UNIFIED IDEOGRAPH-8558 */
#define SJISLIT_TABLE_蕙(f) f("\xee\x7e", 0xee7eu)  /* U+8559 CJK UNIFIED IDEOGRAPH-8559 */
#define SJISLIT_TABLE_蕚(f) f("\xe4\xd4", 0xe4d4u)  /* U+855A CJK UNIFIED IDEOGRAPH-855A */
#define SJISLIT_TABLE_蕣(f) f("\xe4\xfa", 0xe4fau)  /* U+8563 CJK UNIFIED IDEOGRAPH-8563 */
#define SJISLIT_TABLE_蕨(f) f("\x98\x6e", 0x986eu)  /* U+8568 CJK UNIFIED IDEOGRAPH-8568 */
#define SJISLIT_TABLE_蕩(f) f("\x93\xa0", 0x93a0u)  /* U+8569 CJK UNIFIED IDEOGRAPH-8569 */
#define SJISLIT_TABLE_蕪(f) f("\x95\x93", 0x9593u)  /* U+856A CJK UNIFIED IDEOGRAPH-856A */
#define SJISLIT_TABLE_蕫(f) f("\xee\x80", 0xee80u)  /* U+856B CJK UNIFIED IDEOGRAPH-856B */
#define SJISLIT_TABLE_蕭(f) f("\xe5\x4a", 0xe54au)  /* U+856D CJK UNIFIED IDEOGRAPH-856D */
#define SJISLIT_TABLE_蕷(f) f("\xe5\x50", 0xe550u)  /* U+8577 CJK UNIFIED IDEOGRAPH-8577 */
#define SJISLIT_TABLE_蕾(f) f("\xe5\x51", 0xe551u)  /* U+857E CJK UNIFIED IDEOGRAPH-857E */
#define SJISLIT_TABLE_薀(f) f("\xe5\x44", 0xe544u)  /* U+8580 CJK UNIFIED IDEOGRAPH-8580 */
#define SJISLIT_TABLE_薄(f) f("\x94\x96", 0x9496u)  /* U+8584 CJK UNIFIED IDEOGRAPH-8584 */
#define SJISLIT_TABLE_薇(f) f("\xe5\x4e", 0xe54eu)  /* U+8587 CJK UNIFIED IDEOGRAPH-8587 */
#define SJISLIT_TABLE_薈(f) f("\xe5\x46", 0xe546u)  /* U+8588 CJK UNIFIED IDEOGRAPH-8588 */
#define SJISLIT_TABLE_薊(f) f("\xe5\x48", 0xe548u)  /* U+858A CJK UNIFIED IDEOGRAPH-858A */
#define SJISLIT_TABLE_薐(f) f("\xe5\x52", 0xe552u)  /* U+8590 CJK UNIFIED IDEOGRAPH-8590 */
#define SJISLIT_TABLE_薑(f) f("\xe5\x47", 0xe547u)  /* U+8591 CJK UNIFIED IDEOGRAPH-8591 */
#define SJISLIT_TABLE_薔(f) f("\xe5\x4b", 0xe54bu)  /* U+8594 CJK UNIFIED IDEOGRAPH-8594 */
#define SJISLIT_TABLE_薗(f) f("\x89\x92", 0x8992u)  /* U+8597 CJK UNIFIED IDEOGRAPH-8597 */
#define SJISLIT_TABLE_薙(f) f("\x93\xe3", 0x93e3u)  /* U+8599 CJK UNIFIED IDEOGRAPH-8599 */
#define SJISLIT_TABLE_薛(f) f("\xe5\x4c", 0xe54cu)  /* U+859B CJK UNIFIED IDEOGRAPH-859B */
#define SJISLIT_TABLE_薜(f) f("\xe5\x4f", 0xe54fu)  /* U+859C CJK UNIFIED IDEOGRAPH-859C */
#define SJISLIT_TABLE_薤(f) f("\xe5\x45", 0xe545u)  /* U+85A4 CJK UNIFIED IDEOGRAPH-85A4 */
#define SJISLIT_TABLE_薦(f) f("\x91\x45", 0x9145u)  /* U+85A6 CJK UNIFIED IDEOGRAPH-85A6 */
#define SJISLIT_TABLE_薨(f) f("\xe5\x49", 0xe549u)  /* U+85A8 CJK UNIFIED IDEOGRAPH-85A8 */
#define SJISLIT_TABLE_薩(f) f("\x8e\x46", 0x8e46u)  /* U+85A9 CJK UNIFIED IDEOGRAPH-85A9 */
#define SJISLIT_TABLE_薪(f) f("\x90\x64", 0x9064u)  /* U+85AA CJK UNIFIED IDEOGRAPH-85AA */
#define SJISLIT_TABLE_薫(f) f("\x8c\x4f", 0x8c4fu)  /* U+85AB CJK UNIFIED IDEOGRAPH-85AB */
#define SJISLIT_TABLE_薬(f) f("\x96\xf2", 0x96f2u)  /* U+85AC CJK UNIFIED IDEOGRAPH-85AC */
#define SJISLIT_TABLE_薮(f) f("\x96\xf7", 0x96f7u)  /* U+85AE CJK UNIFIED IDEOGRAPH-85AE */
#define SJISLIT_TABLE_薯(f) f("\x8f\x92", 0x8f92u)  /* U+85AF CJK UNIFIED IDEOGRAPH-85AF */
#define SJISLIT_TABLE_薰(f) f("\xee\x82", 0xee82u)  /* U+85B0 CJK UNIFIED IDEOGRAPH-85B0 */
#define SJISLIT_TABLE_薹(f) f("\xe5\x56", 0xe556u)  /* U+85B9 CJK UNIFIED IDEOGRAPH-85B9 */
#define SJISLIT_TABLE_薺(f) f("\xe5\x54", 0xe554u)  /* U+85BA CJK UNIFIED IDEOGRAPH-85BA */
#define SJISLIT_TABLE_藁(f) f("\x98\x6d", 0x986du)  /* U+85C1 CJK UNIFIED IDEOGRAPH-85C1 */
#define SJISLIT_TABLE_藉(f) f("\xe5\x53", 0xe553u)  /* U+85C9 CJK UNIFIED IDEOGRAPH-85C9 */
#define SJISLIT_TABLE_藍(f) f("\x97\x95", 0x9795u)  /* U+85CD CJK UNIFIED IDEOGRAPH-85CD */
#define SJISLIT_TABLE_藏(f) f("\xe5\x55", 0xe555u)  /* U+85CF CJK UNIFIED IDEOGRAPH-85CF */
#define SJISLIT_TABLE_藐(f) f("\xe5\x57", 0xe557u)  /* U+85D0 CJK UNIFIED IDEOGRAPH-85D0 */
#define SJISLIT_TABLE_藕(f) f("\xe5\x58", 0xe558u)  /* U+85D5 CJK UNIFIED IDEOGRAPH-85D5 */
#define SJISLIT_TABLE_藜(f) f("\xe5\x5b", 0xe55bu)  /* U+85DC CJK UNIFIED IDEOGRAPH-85DC */
#define SJISLIT_TABLE_藝(f) f("\xe5\x59", 0xe559u)  /* U+85DD CJK UNIFIED IDEOGRAPH-85DD */
#define SJISLIT_TABLE_藤(f) f("\x93\xa1", 0x93a1u)  /* U+85E4 CJK UNIFIED IDEOGRAPH-85E4 */
#define SJISLIT_TABLE_藥(f) f("\xe5\x5a", 0xe55au)  /* U+85E5 CJK UNIFIED IDEOGRAPH-85E5 */
#define SJISLIT_TABLE_藩(f) f("\x94\xcb", 0x94cbu)  /* U+85E9 CJK UNIFIED IDEOGRAPH-85E9 */
#define SJISLIT_TABLE_藪(f) f("\xe5\x4d", 0xe54du)  /* U+85EA CJK UNIFIED IDEOGRAPH-85EA */
#define SJISLIT_TABLE_藷(f) f("\x8f\x93", 0x8f93u)  /* U+85F7 CJK UNIFIED IDEOGRAPH-85F7 */
#define SJISLIT_TABLE_藹(f) f("\xe5\x5c", 0xe55cu)  /* U+85F9 CJK UNIFIED IDEOGRAPH-85F9 */
#define SJISLIT_TABLE_藺(f) f("\xe5\x61", 0xe561u)  /* U+85FA CJK UNIFIED IDEOGRAPH-85FA */
#define SJISLIT_TABLE_藻(f) f("\x91\x94", 0x9194u)  /* U+85FB CJK UNIFIED IDEOGRAPH-85FB */
#define SJISLIT_TABLE_藾(f) f("\xe5\x60", 0xe560u)  /* U+85FE CJK UNIFIED IDEOGRAPH-85FE */
#define SJISLIT_TABLE_蘂(f) f("\xe5\x41", 0xe541u)  /* U+8602 CJK UNIFIED IDEOGRAPH-8602 */
#define SJISLIT_TABLE_蘆(f) f("\xe5\x62", 0xe562u)  /* U+8606 CJK UNIFIED IDEOGRAPH-8606 */
#define SJISLIT_TABLE_蘇(f) f("\x91\x68", 0x9168u)  /* U+8607 CJK UNIFIED IDEOGRAPH-8607 */
#define SJISLIT_TABLE_蘊(f) f("\xe5\x5d", 0xe55du)  /* U+860A CJK UNIFIED IDEOGRAPH-860A */
#define SJISLIT_TABLE_蘋(f) f("\xe5\x5f", 0xe55fu)  /* U+860B CJK UNIFIED IDEOGRAPH-860B */
#define SJISLIT_TABLE_蘓(f) f("\xe5\x5e", 0xe55eu)  /* U+8613 CJK UNIFIED IDEOGRAPH-8613 */
#define SJISLIT_TABLE_蘖(f) f("\x9f\x50", 0x9f50u)  /* U+8616 CJK UNIFIED IDEOGRAPH-8616 */
#define SJISLIT_TABLE_蘗(f) f("\x9f\x41", 0x9f41u)  /* U+8617 CJK UNIFIED IDEOGRAPH-8617 */
#define SJISLIT_TABLE_蘚(f) f("\xe5\x64", 0xe564u)  /* U+861A CJK UNIFIED IDEOGRAPH-861A */
#define SJISLIT_TABLE_蘢(f) f("\xe5\x63", 0xe563u)  /* U+8622 CJK UNIFIED IDEOGRAPH-8622 */
#define SJISLIT_TABLE_蘭(f) f("\x97\x96", 0x9796u)  /* U+862D CJK UNIFIED IDEOGRAPH-862D */
#define SJISLIT_TABLE_蘯(f) f("\xe1\xba", 0xe1bau)  /* U+862F CJK UNIFIED IDEOGRAPH-862F */
#define SJISLIT_TABLE_蘰(f) f("\xe5\x65", 0xe565u)  /* U+8630 CJK UNIFIED IDEOGRAPH-8630 */
#define SJISLIT_TABLE_蘿(f) f("\xe5\x66", 0xe566u)  /* U+863F CJK UNIFIED IDEOGRAPH-863F */
#define SJISLIT_TABLE_虍(f) f("\xe5\x67", 0xe567u)  /* U+864D CJK UNIFIED IDEOGRAPH-864D */
#define SJISLIT_TABLE_虎(f) f("\x8c\xd5", 0x8cd5u)  /* U+864E CJK UNIFIED IDEOGRAPH-864E */
#define SJISLIT_TABLE_虐(f) f("\x8b\x73", 0x8b73u)  /* U+8650 CJK UNIFIED IDEOGRAPH-8650 */
#define SJISLIT_TABLE_虔(f) f("\xe5\x69", 0xe569u)  /* U+8654 CJK UNIFIED IDEOGRAPH-8654 */
#define SJISLIT_TABLE_處(f) f("\x99\x7c", 0x997cu)  /* U+8655 CJK UNIFIED IDEOGRAPH-8655 */
#define SJISLIT_TABLE_虚(f) f("\x8b\x95", 0x8b95u)  /* U+865A CJK UNIFIED IDEOGRAPH-865A */
#define SJISLIT_TABLE_虜(f) f("\x97\xb8", 0x97b8u)  /* U+865C CJK UNIFIED IDEOGRAPH-865C */
#define SJISLIT_TABLE_虞(f) f("\x8b\xf1", 0x8bf1u)  /* U+865E CJK UNIFIED IDEOGRAPH-865E */
#define SJISLIT_TABLE_號(f) f("\xe5\x6a", 0xe56au)  /* U+865F CJK UNIFIED IDEOGRAPH-865F */
#define SJISLIT_TABLE_虧(f) f("\xe5\x6b", 0xe56bu)  /* U+8667 CJK UNIFIED IDEOGRAPH-8667 */
#define SJISLIT_TABLE_虫(f) f("\x92\x8e", 0x928eu)  /* U+866B CJK UNIFIED IDEOGRAPH-866B */
#define SJISLIT_TABLE_虱(f) f("\xe5\x6c", 0xe56cu)  /* U+8671 CJK UNIFIED IDEOGRAPH-8671 */
#define SJISLIT_TABLE_虹(f) f("\x93\xf8", 0x93f8u)  /* U+8679 CJK UNIFIED IDEOGRAPH-8679 */
#define SJISLIT_TABLE_虻(f) f("\x88\xb8", 0x88b8u)  /* U+867B CJK UNIFIED IDEOGRAPH-867B */
#define SJISLIT_TABLE_蚊(f) f("\x89\xe1", 0x89e1u)  /* U+868A CJK UNIFIED IDEOGRAPH-868A */
#define SJISLIT_TABLE_蚋(f) f("\xe5\x71", 0xe571u)  /* U+868B CJK UNIFIED IDEOGRAPH-868B */
#define SJISLIT_TABLE_蚌(f) f("\xe5\x72", 0xe572u)  /* U+868C CJK UNIFIED IDEOGRAPH-868C */
#define SJISLIT_TABLE_蚓(f) f("\xe5\x6d", 0xe56du)  /* U+8693 CJK UNIFIED IDEOGRAPH-8693 */
#define SJISLIT_TABLE_蚕(f) f("\x8e\x5c", 0x8e5cu)  /* U+8695 CJK UNIFIED IDEOGRAPH-8695 */
#define SJISLIT_TABLE_蚣(f) f("\xe5\x6e", 0xe56eu)  /* U+86A3 CJK UNIFIED IDEOGRAPH-86A3 */
#define SJISLIT_TABLE_蚤(f) f("\x94\x61", 0x9461u)  /* U+86A4 CJK UNIFIED IDEOGRAPH-86A4 */
#define SJISLIT_TABLE_蚩(f) f("\xe5\x6f", 0xe56fu)  /* U+86A9 CJK UNIFIED IDEOGRAPH-86A9 */
#define SJISLIT_TABLE_蚪(f) f("\xe5\x70", 0xe570u)  /* U+86AA CJK UNIFIED IDEOGRAPH-86AA */
#define SJISLIT_TABLE_蚫(f) f("\xe5\x7a", 0xe57au)  /* U+86AB CJK UNIFIED IDEOGRAPH-86AB */
#define SJISLIT_TABLE_蚯(f) f("\xe5\x74", 0xe574u)  /* U+86AF CJK UNIFIED IDEOGRAPH-86AF */
#define SJISLIT_TABLE_蚰(f) f("\xe5\x77", 0xe577u)  /* U+86B0 CJK UNIFIED IDEOGRAPH-86B0 */
#define SJISLIT_TABLE_蚶(f) f("\xe5\x73", 0xe573u)  /* U+86B6 CJK UNIFIED IDEOGRAPH-86B6 */
#define SJISLIT_TABLE_蛄(f) f("\xe5\x75", 0xe575u)  /* U+86C4 CJK UNIFIED IDEOGRAPH-86C4 */
#define SJISLIT_TABLE_蛆(f) f("\xe5\x76", 0xe576u)  /* U+86C6 CJK UNIFIED IDEOGRAPH-86C6 */
#define SJISLIT_TABLE_蛇(f) f("\x8e\xd6", 0x8ed6u)  /* U+86C7 CJK UNIFIED IDEOGRAPH-86C7 */
#define SJISLIT_TABLE_蛉(f) f("\xe5\x78", 0xe578u)  /* U+86C9 CJK UNIFIED IDEOGRAPH-86C9 */
#define SJISLIT_TABLE_蛋(f) f("\x92\x60", 0x9260u)  /* U+86CB CJK UNIFIED IDEOGRAPH-86CB */
#define SJISLIT_TABLE_蛍(f) f("\x8c\x75", 0x8c75u)  /* U+86CD CJK UNIFIED IDEOGRAPH-86CD */
#define SJISLIT_TABLE_蛎(f) f("\x8a\x61", 0x8a61u)  /* U+86CE CJK UNIFIED IDEOGRAPH-86CE */
#define SJISLIT_TABLE_蛔(f) f("\xe5\x7b", 0xe57bu)  /* U+86D4 CJK UNIFIED IDEOGRAPH-86D4 */
#define SJISLIT_TABLE_蛙(f) f("\x8a\x5e", 0x8a5eu)  /* U+86D9 CJK UNIFIED IDEOGRAPH-86D9 */
#define SJISLIT_TABLE_蛛(f) f("\xe5\x81", 0xe581u)  /* U+86DB CJK UNIFIED IDEOGRAPH-86DB */
#define SJISLIT_TABLE_蛞(f) f("\xe5\x7c", 0xe57cu)  /* U+86DE CJK UNIFIED IDEOGRAPH-86DE */
#define SJISLIT_TABLE_蛟(f) f("\xe5\x80", 0xe580u)  /* U+86DF CJK UNIFIED IDEOGRAPH-86DF */
#define SJISLIT_TABLE_蛤(f) f("\x94\xb8", 0x94b8u)  /* U+86E4 CJK UNIFIED IDEOGRAPH-86E4 */
#define SJISLIT_TABLE_蛩(f) f("\xe5\x7d", 0xe57du)  /* U+86E9 CJK UNIFIED IDEOGRAPH-86E9 */
#define SJISLIT_TABLE_蛬(f) f("\xe5\x7e", 0xe57eu)  /* U+86EC CJK UNIFIED IDEOGRAPH-86EC */
#define SJISLIT_TABLE_蛭(f) f("\x95\x67", 0x9567u)  /* U+86ED CJK UNIFIED IDEOGRAPH-86ED */
#define SJISLIT_TABLE_蛮(f) f("\x94\xd8", 0x94d8u)  /* U+86EE CJK UNIFIED IDEOGRAPH-86EE */
#define SJISLIT_TABLE_蛯(f) f("\xe5\x82", 0xe582u)  /* U+86EF CJK UNIFIED IDEOGRAPH-86EF */
#define SJISLIT_TABLE_蛸(f) f("\x91\xfb", 0x91fbu)  /* U+86F8 CJK UNIFIED IDEOGRAPH-86F8 */
#define SJISLIT_TABLE_蛹(f) f("\xe5\x8c", 0xe58cu)  /* U+86F9 CJK UNIFIED IDEOGRAPH-86F9 */
#define SJISLIT_TABLE_蛻(f) f("\xe5\x88", 0xe588u)  /* U+86FB CJK UNIFIED IDEOGRAPH-86FB */
#define SJISLIT_TABLE_蛾(f) f("\x89\xe9", 0x89e9u)  /* U+86FE CJK UNIFIED IDEOGRAPH-86FE */
#define SJISLIT_TABLE_蜀(f) f("\xe5\x86", 0xe586u)  /* U+8700 CJK UNIFIED IDEOGRAPH-8700 */
#define SJISLIT_TABLE_蜂(f) f("\x96\x49", 0x9649u)  /* U+8702 CJK UNIFIED IDEOGRAPH-8702 */
#define SJISLIT_TABLE_蜃(f) f("\xe5\x87", 0xe587u)  /* U+8703 CJK UNIFIED IDEOGRAPH-8703 */
#define SJISLIT_TABLE_蜆(f) f("\xe5\x84", 0xe584u)  /* U+8706 CJK UNIFIED IDEOGRAPH-8706 */
#define SJISLIT_TABLE_蜈(f) f("\xe5\x85", 0xe585u)  /* U+8708 CJK UNIFIED IDEOGRAPH-8708 */
#define SJISLIT_TABLE_蜉(f) f("\xe5\x8a", 0xe58au)  /* U+8709 CJK UNIFIED IDEOGRAPH-8709 */
#define SJISLIT_TABLE_蜊(f) f("\xe5\x8d", 0xe58du)  /* U+870A CJK UNIFIED IDEOGRAPH-870A */
#define SJISLIT_TABLE_蜍(f) f("\xe5\x8b", 0xe58bu)  /* U+870D CJK UNIFIED IDEOGRAPH-870D */
#define SJISLIT_TABLE_蜑(f) f("\xe5\x89", 0xe589u)  /* U+8711 CJK UNIFIED IDEOGRAPH-8711 */
#define SJISLIT_TABLE_蜒(f) f("\xe5\x83", 0xe583u)  /* U+8712 CJK UNIFIED IDEOGRAPH-8712 */
#define SJISLIT_TABLE_蜘(f) f("\x92\x77", 0x9277u)  /* U+8718 CJK UNIFIED IDEOGRAPH-8718 */
#define SJISLIT_TABLE_蜚(f) f("\xe5\x94", 0xe594u)  /* U+871A CJK UNIFIED IDEOGRAPH-871A */
#define SJISLIT_TABLE_蜜(f) f("\x96\xa8", 0x96a8u)  /* U+871C CJK UNIFIED IDEOGRAPH-871C */
#define SJISLIT_TABLE_蜥(f) f("\xe5\x92", 0xe592u)  /* U+8725 CJK UNIFIED IDEOGRAPH-8725 */
#define SJISLIT_TABLE_蜩(f) f("\xe5\x93", 0xe593u)  /* U+8729 CJK UNIFIED IDEOGRAPH-8729 */
#define SJISLIT_TABLE_蜴(f) f("\xe5\x8e", 0xe58eu)  /* U+8734 CJK UNIFIED IDEOGRAPH-8734 */
#define SJISLIT_TABLE_蜷(f) f("\xe5\x90", 0xe590u)  /* U+8737 CJK UNIFIED IDEOGRAPH-8737 */
#define SJISLIT_TABLE_蜻(f) f("\xe5\x91", 0xe591u)  /* U+873B CJK UNIFIED IDEOGRAPH-873B */
#define SJISLIT_TABLE_蜿(f) f("\xe5\x8f", 0xe58fu)  /* U+873F CJK UNIFIED IDEOGRAPH-873F */
#define SJISLIT_TABLE_蝉(f) f("\x90\xe4", 0x90e4u)  /* U+8749 CJK UNIFIED IDEOGRAPH-8749 */
#define SJISLIT_TABLE_蝋(f) f("\x98\x58", 0x9858u)  /* U+874B CJK UNIFIED IDEOGRAPH-874B */
#define SJISLIT_TABLE_蝌(f) f("\xe5\x98", 0xe598u)  /* U+874C CJK UNIFIED IDEOGRAPH-874C */
#define SJISLIT_TABLE_蝎(f) f("\xe5\x99", 0xe599u)  /* U+874E CJK UNIFIED IDEOGRAPH-874E */
#define SJISLIT_TABLE_蝓(f) f("\xe5\x9f", 0xe59fu)  /* U+8753 CJK UNIFIED IDEOGRAPH-8753 */
#define SJISLIT_TABLE_蝕(f) f("\x90\x49", 0x9049u)  /* U+8755 CJK UNIFIED IDEOGRAPH-8755 */
#define SJISLIT_TABLE_蝗(f) f("\xe5\x9b", 0xe59bu)  /* U+8757 CJK UNIFIED IDEOGRAPH-8757 */
#define SJISLIT_TABLE_蝙(f) f("\xe5\x9e", 0xe59eu)  /* U+8759 CJK UNIFIED IDEOGRAPH-8759 */
#define SJISLIT_TABLE_蝟(f) f("\xe5\x96", 0xe596u)  /* U+875F CJK UNIFIED IDEOGRAPH-875F */
#define SJISLIT_TABLE_蝠(f) f("\xe5\x95", 0xe595u)  /* U+8760 CJK UNIFIED IDEOGRAPH-8760 */
#define SJISLIT_TABLE_蝣(f) f("\xe5\xa0", 0xe5a0u)  /* U+8763 CJK UNIFIED IDEOGRAPH-8763 */
#define SJISLIT_TABLE_蝦(f) f("\x89\xda", 0x89dau)  /* U+8766 CJK UNIFIED IDEOGRAPH-8766 */
#define SJISLIT_TABLE_蝨(f) f("\xe5\x9c", 0xe59cu)  /* U+8768 CJK UNIFIED IDEOGRAPH-8768 */
#define SJISLIT_TABLE_蝪(f) f("\xe5\xa1", 0xe5a1u)  /* U+876A CJK UNIFIED IDEOGRAPH-876A */
#define SJISLIT_TABLE_蝮(f) f("\xe5\x9d", 0xe59du)  /* U+876E CJK UNIFIED IDEOGRAPH-876E */
#define SJISLIT_TABLE_蝴(f) f("\xe5\x9a", 0xe59au)  /* U+8774 CJK UNIFIED IDEOGRAPH-8774 */
#define SJISLIT_TABLE_蝶(f) f("\x92\xb1", 0x92b1u)  /* U+8776 CJK UNIFIED IDEOGRAPH-8776 */
#define SJISLIT_TABLE_蝸(f) f("\xe5\x97", 0xe597u)  /* U+8778 CJK UNIFIED IDEOGRAPH-8778 */
#define SJISLIT_TABLE_蝿(f) f("\x94\x88", 0x9488u)  /* U+877F CJK UNIFIED IDEOGRAPH-877F */
#define SJISLIT_TABLE_螂(f) f("\xe5\xa5", 0xe5a5u)  /* U+8782 CJK UNIFIED IDEOGRAPH-8782 */
#define SJISLIT_TABLE_融(f) f("\x97\x5a", 0x975au)  /* U+878D CJK UNIFIED IDEOGRAPH-878D */
#define SJISLIT_TABLE_螟(f) f("\xe5\xa4", 0xe5a4u)  /* U+879F CJK UNIFIED IDEOGRAPH-879F */
#define SJISLIT_TABLE_螢(f) f("\xe5\xa3", 0xe5a3u)  /* U+87A2 CJK UNIFIED IDEOGRAPH-87A2 */
#define SJISLIT_TABLE_螫(f) f("\xe5\xac", 0xe5acu)  /* U+87AB CJK UNIFIED IDEOGRAPH-87AB */
#define SJISLIT_TABLE_螯(f) f("\xe5\xa6", 0xe5a6u)  /* U+87AF CJK UNIFIED IDEOGRAPH-87AF */
#define SJISLIT_TABLE_螳(f) f("\xe5\xae", 0xe5aeu)  /* U+87B3 CJK UNIFIED IDEOGRAPH-87B3 */
#define SJISLIT_TABLE_螺(f) f("\x97\x86", 0x9786u)  /* U+87BA CJK UNIFIED IDEOGRAPH-87BA */
#define SJISLIT_TABLE_螻(f) f("\xe5\xb1", 0xe5b1u)  /* U+87BB CJK UNIFIED IDEOGRAPH-87BB */
#define SJISLIT_TABLE_螽(f) f("\xe5\xa8", 0xe5a8u)  /* U+87BD CJK UNIFIED IDEOGRAPH-87BD */
#define SJISLIT_TABLE_蟀(f) f("\xe5\xa9", 0xe5a9u)  /* U+87C0 CJK UNIFIED IDEOGRAPH-87C0 */
#define SJISLIT_TABLE_蟄(f) f("\xe5\xad", 0xe5adu)  /* U+87C4 CJK UNIFIED IDEOGRAPH-87C4 */
#define SJISLIT_TABLE_蟆(f) f("\xe5\xb0", 0xe5b0u)  /* U+87C6 CJK UNIFIED IDEOGRAPH-87C6 */
#define SJISLIT_TABLE_蟇(f) f("\xe5\xaf", 0xe5afu)  /* U+87C7 CJK UNIFIED IDEOGRAPH-87C7 */
#define SJISLIT_TABLE_蟋(f) f("\xe5\xa7", 0xe5a7u)  /* U+87CB CJK UNIFIED IDEOGRAPH-87CB */
#define SJISLIT_TABLE_蟐(f) f("\xe5\xaa", 0xe5aau)  /* U+87D0 CJK UNIFIED IDEOGRAPH-87D0 */
#define SJISLIT_TABLE_蟒(f) f("\xe5\xbb", 0xe5bbu)  /* U+87D2 CJK UNIFIED IDEOGRAPH-87D2 */
#define SJISLIT_TABLE_蟠(f) f("\xe5\xb4", 0xe5b4u)  /* U+87E0 CJK UNIFIED IDEOGRAPH-87E0 */
#define SJISLIT_TABLE_蟯(f) f("\xe5\xb2", 0xe5b2u)  /* U+87EF CJK UNIFIED IDEOGRAPH-87EF */
#define SJISLIT_TABLE_蟲(f) f("\xe5\xb3", 0xe5b3u)  /* U+87F2 CJK UNIFIED IDEOGRAPH-87F2 */
#define SJISLIT_TABLE_蟶(f) f("\xe5\xb8", 0xe5b8u)  /* U+87F6 CJK UNIFIED IDEOGRAPH-87F6 */
#define SJISLIT_TABLE_蟷(f) f("\xe5\xb9", 0xe5b9u)  /* U+87F7 CJK UNIFIED IDEOGRAPH-87F7 */
#define SJISLIT_TABLE_蟹(f) f("\x8a\x49", 0x8a49u)  /* U+87F9 CJK UNIFIED IDEOGRAPH-87F9 */
#define SJISLIT_TABLE_蟻(f) f("\x8b\x61", 0x8b61u)  /* U+87FB CJK UNIFIED IDEOGRAPH-87FB */
#define SJISLIT_TABLE_蟾(f) f("\xe5\xb7", 0xe5b7u)  /* U+87FE CJK UNIFIED IDEOGRAPH-87FE */
#define SJISLIT_TABLE_蠅(f) f("\xe5\xa2", 0xe5a2u)  /* U+8805 CJK UNIFIED IDEOGRAPH-8805 */
#define SJISLIT_TABLE_蠇(f) f("\xee\x85", 0xee85u)  /* U+8807 CJK UNIFIED IDEOGRAPH-8807 */
#define SJISLIT_TABLE_蠍(f) f("\xe5\xb6", 0xe5b6u)  /* U+880D CJK UNIFIED IDEOGRAPH-880D */
#define SJISLIT_TABLE_蠎(f) f("\xe5\xba", 0xe5bau)  /* U+880E CJK UNIFIED IDEOGRAPH-880E */
#define SJISLIT_TABLE_蠏(f) f("\xe5\xb5", 0xe5b5u)  /* U+880F CJK UNIFIED IDEOGRAPH-880F */
#define SJISLIT_TABLE_蠑(f) f("\xe5\xbc", 0xe5bcu)  /* U+8811 CJK UNIFIED IDEOGRAPH-8811 */
#define SJISLIT_TABLE_蠕(f) f("\xe5\xbe", 0xe5beu)  /* U+8815 CJK UNIFIED IDEOGRAPH-8815 */
#define SJISLIT_TABLE_蠖(f) f("\xe5\xbd", 0xe5bdu)  /* U+8816 CJK UNIFIED IDEOGRAPH-8816 */
#define SJISLIT_TABLE_蠡(f) f("\xe5\xc0", 0xe5c0u)  /* U+8821 CJK UNIFIED IDEOGRAPH-8821 */
#define SJISLIT_TABLE_蠢(f) f("\xe5\xbf", 0xe5bfu)  /* U+8822 CJK UNIFIED IDEOGRAPH-8822 */
#define SJISLIT_TABLE_蠣(f) f("\xe5\x79", 0xe579u)  /* U+8823 CJK UNIFIED IDEOGRAPH-8823 */
#define SJISLIT_TABLE_蠧(f) f("\xe5\xc4", 0xe5c4u)  /* U+8827 CJK UNIFIED IDEOGRAPH-8827 */
#define SJISLIT_TABLE_蠱(f) f("\xe5\xc1", 0xe5c1u)  /* U+8831 CJK UNIFIED IDEOGRAPH-8831 */
#define SJISLIT_TABLE_蠶(f) f("\xe5\xc2", 0xe5c2u)  /* U+8836 CJK UNIFIED IDEOGRAPH-8836 */
#define SJISLIT_TABLE_蠹(f) f("\xe5\xc3", 0xe5c3u)  /* U+8839 CJK UNIFIED IDEOGRAPH-8839 */
#define SJISLIT_TABLE_蠻(f) f("\xe5\xc5", 0xe5c5u)  /* U+883B CJK UNIFIED IDEOGRAPH-883B */
#define SJISLIT_TABLE_血(f) f("\x8c\x8c", 0x8c8cu)  /* U+8840 CJK UNIFIED IDEOGRAPH-8840 */
#define SJISLIT_TABLE_衂(f) f("\xe5\xc7", 0xe5c7u)  /* U+8842 CJK UNIFIED IDEOGRAPH-8842 */
#define SJISLIT_TABLE_衄(f) f("\xe5\xc6", 0xe5c6u)  /* U+8844 CJK UNIFIED IDEOGRAPH-8844 */
#define SJISLIT_TABLE_衆(f) f("\x8f\x4f", 0x8f4fu)  /* U+8846 CJK UNIFIED IDEOGRAPH-8846 */
#define SJISLIT_TABLE_行(f) f("\x8d\x73", 0x8d73u)  /* U+884C CJK UNIFIED IDEOGRAPH-884C */
#define SJISLIT_TABLE_衍(f) f("\x9f\xa5", 0x9fa5u)  /* U+884D CJK UNIFIED IDEOGRAPH-884D */
#define SJISLIT_TABLE_衒(f) f("\xe5\xc8", 0xe5c8u)  /* U+8852 CJK UNIFIED IDEOGRAPH-8852 */
#define SJISLIT_TABLE_術(f) f("\x8f\x70", 0x8f70u)  /* U+8853 CJK UNIFIED IDEOGRAPH-8853 */
#define SJISLIT_TABLE_街(f) f("\x8a\x58", 0x8a58u)  /* U+8857 CJK UNIFIED IDEOGRAPH-8857 */
#define SJISLIT_TABLE_衙(f) f("\xe5\xc9", 0xe5c9u)  /* U+8859 CJK UNIFIED IDEOGRAPH-8859 */
#define SJISLIT_TABLE_衛(f) f("\x89\x71", 0x8971u)  /* U+885B CJK UNIFIED IDEOGRAPH-885B */
#define SJISLIT_TABLE_衝(f) f("\x8f\xd5", 0x8fd5u)  /* U+885D CJK UNIFIED IDEOGRAPH-885D */
#define SJISLIT_TABLE_衞(f) f("\xe5\xca", 0xe5cau)  /* U+885E CJK UNIFIED IDEOGRAPH-885E */
#define SJISLIT_TABLE_衡(f) f("\x8d\x74", 0x8d74u)  /* U+8861 CJK UNIFIED IDEOGRAPH-8861 */
#define SJISLIT_TABLE_衢(f) f("\xe5\xcb", 0xe5cbu)  /* U+8862 CJK UNIFIED IDEOGRAPH-8862 */
#define SJISLIT_TABLE_衣(f) f("\x88\xdf", 0x88dfu)  /* U+8863 CJK UNIFIED IDEOGRAPH-8863 */
#define SJISLIT_TABLE_表(f) f("\x95\x5c", 0x955cu)  /* U+8868 CJK UNIFIED IDEOGRAPH-8868 */
#define SJISLIT_TABLE_衫(f) f("\xe5\xcc", 0xe5ccu)  /* U+886B CJK UNIFIED IDEOGRAPH-886B */
#define SJISLIT_TABLE_衰(f) f("\x90\x8a", 0x908au)  /* U+8870 CJK UNIFIED IDEOGRAPH-8870 */
#define SJISLIT_TABLE_衲(f) f("\xe5\xd3", 0xe5d3u)  /* U+8872 CJK UNIFIED IDEOGRAPH-8872 */
#define SJISLIT_TABLE_衵(f) f("\xe5\xd0", 0xe5d0u)  /* U+8875 CJK UNIFIED IDEOGRAPH-8875 */
#define SJISLIT_TABLE_衷(f) f("\x92\x8f", 0x928fu)  /* U+8877 CJK UNIFIED IDEOGRAPH-8877 */
#define SJISLIT_TABLE_衽(f) f("\xe5\xd1", 0xe5d1u)  /* U+887D CJK UNIFIED IDEOGRAPH-887D */
#define SJISLIT_TABLE_衾(f) f("\xe5\xce", 0xe5ceu)  /* U+887E CJK UNIFIED IDEOGRAPH-887E */
#define SJISLIT_TABLE_衿(f) f("\x8b\xdc", 0x8bdcu)  /* U+887F CJK UNIFIED IDEOGRAPH-887F */
#define SJISLIT_TABLE_袁(f) f("\xe5\xcd", 0xe5cdu)  /* U+8881 CJK UNIFIED IDEOGRAPH-8881 */
#define SJISLIT_TABLE_袂(f) f("\xe5\xd4", 0xe5d4u)  /* U+8882 CJK UNIFIED IDEOGRAPH-8882 */
#define SJISLIT_TABLE_袈(f) f("\x8c\x55", 0x8c55u)  /* U+8888 CJK UNIFIED IDEOGRAPH-8888 */
#define SJISLIT_TABLE_袋(f) f("\x91\xdc", 0x91dcu)  /* U+888B CJK UNIFIED IDEOGRAPH-888B */
#define SJISLIT_TABLE_袍(f) f("\xe5\xda", 0xe5dau)  /* U+888D CJK UNIFIED IDEOGRAPH-888D */
#define SJISLIT_TABLE_袒(f) f("\xe5\xd6", 0xe5d6u)  /* U+8892 CJK UNIFIED IDEOGRAPH-8892 */
#define SJISLIT_TABLE_袖(f) f("\x91\xb3", 0x91b3u)  /* U+8896 CJK UNIFIED IDEOGRAPH-8896 */
#define SJISLIT_TABLE_袗(f) f("\xe5\xd5", 0xe5d5u)  /* U+8897 CJK UNIFIED IDEOGRAPH-8897 */
#define SJISLIT_TABLE_袙(f) f("\xe5\xd8", 0xe5d8u)  /* U+8899 CJK UNIFIED IDEOGRAPH-8899 */
#define SJISLIT_TABLE_袞(f) f("\xe5\xcf", 0xe5cfu)  /* U+889E CJK UNIFIED IDEOGRAPH-889E */
#define SJISLIT_TABLE_袢(f) f("\xe5\xd9", 0xe5d9u)  /* U+88A2 CJK UNIFIED IDEOGRAPH-88A2 */
#define SJISLIT_TABLE_袤(f) f("\xe5\xdb", 0xe5dbu)  /* U+88A4 CJK UNIFIED IDEOGRAPH-88A4 */
#define SJISLIT_TABLE_被(f) f("\x94\xed", 0x94edu)  /* U+88AB CJK UNIFIED IDEOGRAPH-88AB */
#define SJISLIT_TABLE_袮(f) f("\xe5\xd7", 0xe5d7u)  /* U+88AE CJK UNIFIED IDEOGRAPH-88AE */
#define SJISLIT_TABLE_袰(f) f("\xe5\xdc", 0xe5dcu)  /* U+88B0 CJK UNIFIED IDEOGRAPH-88B0 */
#define SJISLIT_TABLE_袱(f) f("\xe5\xde", 0xe5deu)  /* U+88B1 CJK UNIFIED IDEOGRAPH-88B1 */
#define SJISLIT_TABLE_袴(f) f("\x8c\xd1", 0x8cd1u)  /* U+88B4 CJK UNIFIED IDEOGRAPH-88B4 */
#define SJISLIT_TABLE_袵(f) f("\xe5\xd2", 0xe5d2u)  /* U+88B5 CJK UNIFIED IDEOGRAPH-88B5 */
#define SJISLIT_TABLE_袷(f) f("\x88\xbf", 0x88bfu)  /* U+88B7 CJK UNIFIED IDEOGRAPH-88B7 */
#define SJISLIT_TABLE_袿(f) f("\xe5\xdd", 0xe5ddu)  /* U+88BF CJK UNIFIED IDEOGRAPH-88BF */
#define SJISLIT_TABLE_裁(f) f("\x8d\xd9", 0x8dd9u)  /* U+88C1 CJK UNIFIED IDEOGRAPH-88C1 */
#define SJISLIT_TABLE_裂(f) f("\x97\xf4", 0x97f4u)  /* U+88C2 CJK UNIFIED IDEOGRAPH-88C2 */
#define SJISLIT_TABLE_裃(f) f("\xe5\xdf", 0xe5dfu)  /* U+88C3 CJK UNIFIED IDEOGRAPH-88C3 */
#define SJISLIT_TABLE_裄(f) f("\xe5\xe0", 0xe5e0u)  /* U+88C4 CJK UNIFIED IDEOGRAPH-88C4 */
#define SJISLIT_TABLE_装(f) f("\x91\x95", 0x9195u)  /* U+88C5 CJK UNIFIED IDEOGRAPH-88C5 */
#define SJISLIT_TABLE_裏(f) f("\x97\xa0", 0x97a0u)  /* U+88CF CJK UNIFIED IDEOGRAPH-88CF */
#define SJISLIT_TABLE_裔(f) f("\xe5\xe1", 0xe5e1u)  /* U+88D4 CJK UNIFIED IDEOGRAPH-88D4 */
#define SJISLIT_TABLE_裕(f) f("\x97\x54", 0x9754u)  /* U+88D5 CJK UNIFIED IDEOGRAPH-88D5 */
#define SJISLIT_TABLE_裘(f) f("\xe5\xe2", 0xe5e2u)  /* U+88D8 CJK UNIFIED IDEOGRAPH-88D8 */
#define SJISLIT_TABLE_裙(f) f("\xe5\xe3", 0xe5e3u)  /* U+88D9 CJK UNIFIED IDEOGRAPH-88D9 */
#define SJISLIT_TABLE_補(f) f("\x95\xe2", 0x95e2u)  /* U+88DC CJK UNIFIED IDEOGRAPH-88DC */
#define SJISLIT_TABLE_裝(f) f("\xe5\xe4", 0xe5e4u)  /* U+88DD CJK UNIFIED IDEOGRAPH-88DD */
#define SJISLIT_TABLE_裟(f) f("\x8d\xbe", 0x8dbeu)  /* U+88DF CJK UNIFIED IDEOGRAPH-88DF */
#define SJISLIT_TABLE_裡(f) f("\x97\xa1", 0x97a1u)  /* U+88E1 CJK UNIFIED IDEOGRAPH-88E1 */
#define SJISLIT_TABLE_裨(f) f("\xe5\xe9", 0xe5e9u)  /* U+88E8 CJK UNIFIED IDEOGRAPH-88E8 */
#define SJISLIT_TABLE_裲(f) f("\xe5\xea", 0xe5eau)  /* U+88F2 CJK UNIFIED IDEOGRAPH-88F2 */
#define SJISLIT_TABLE_裳(f) f("\x8f\xd6", 0x8fd6u)  /* U+88F3 CJK UNIFIED IDEOGRAPH-88F3 */
#define SJISLIT_TABLE_裴(f) f("\xe5\xe8", 0xe5e8u)  /* U+88F4 CJK UNIFIED IDEOGRAPH-88F4 */
#define SJISLIT_TABLE_裵(f) f("\xee\x86", 0xee86u)  /* U+88F5 CJK UNIFIED IDEOGRAPH-88F5 */
#define SJISLIT_TABLE_裸(f) f("\x97\x87", 0x9787u)  /* U+88F8 CJK UNIFIED IDEOGRAPH-88F8 */
#define SJISLIT_TABLE_裹(f) f("\xe5\xe5", 0xe5e5u)  /* U+88F9 CJK UNIFIED IDEOGRAPH-88F9 */
#define SJISLIT_TABLE_裼(f) f("\xe5\xe7", 0xe5e7u)  /* U+88FC CJK UNIFIED IDEOGRAPH-88FC */
#define SJISLIT_TABLE_製(f) f("\x90\xbb", 0x90bbu)  /* U+88FD CJK UNIFIED IDEOGRAPH-88FD */
#define SJISLIT_TABLE_裾(f) f("\x90\x9e", 0x909eu)  /* U+88FE CJK UNIFIED IDEOGRAPH-88FE */
#define SJISLIT_TABLE_褂(f) f("\xe5\xe6", 0xe5e6u)  /* U+8902 CJK UNIFIED IDEOGRAPH-8902 */
#define SJISLIT_TABLE_褄(f) f("\xe5\xeb", 0xe5ebu)  /* U+8904 CJK UNIFIED IDEOGRAPH-8904 */
#define SJISLIT_TABLE_複(f) f("\x95\xa1", 0x95a1u)  /* U+8907 CJK UNIFIED IDEOGRAPH-8907 */
#define SJISLIT_TABLE_褊(f) f("\xe5\xed", 0xe5edu)  /* U+890A CJK UNIFIED IDEOGRAPH-890A */
#define SJISLIT_TABLE_褌(f) f("\xe5\xec", 0xe5ecu)  /* U+890C CJK UNIFIED IDEOGRAPH-890C */
#define SJISLIT_TABLE_褐(f) f("\x8a\x8c", 0x8a8cu)  /* U+8910 CJK UNIFIED IDEOGRAPH-8910 */
#define SJISLIT_TABLE_褒(f) f("\x96\x4a", 0x964au)  /* U+8912 CJK UNIFIED IDEOGRAPH-8912 */
#define SJISLIT_TABLE_褓(f) f("\xe5\xee", 0xe5eeu)  /* U+8913 CJK UNIFIED IDEOGRAPH-8913 */
#define SJISLIT_TABLE_褜(f) f("\xed\x41", 0xed41u)  /* U+891C CJK UNIFIED IDEOGRAPH-891C */
#define SJISLIT_TABLE_褝(f) f("\xe5\xfa", 0xe5fau)  /* U+891D CJK UNIFIED IDEOGRAPH-891D */
#define SJISLIT_TABLE_褞(f) f("\xe5\xf0", 0xe5f0u)  /* U+891E CJK UNIFIED IDEOGRAPH-891E */
#define SJISLIT_TABLE_褥(f) f("\xe5\xf1", 0xe5f1u)  /* U+8925 CJK UNIFIED IDEOGRAPH-8925 */
#define SJISLIT_TABLE_褪(f) f("\xe5\xf2", 0xe5f2u)  /* U+892A CJK UNIFIED IDEOGRAPH-892A */
#define SJISLIT_TABLE_褫(f) f("\xe5\xf3", 0xe5f3u)  /* U+892B CJK UNIFIED IDEOGRAPH-892B */
#define SJISLIT_TABLE_褶(f) f("\xe5\xf7", 0xe5f7u)  /* U+8936 CJK UNIFIED IDEOGRAPH-8936 */
#define SJISLIT_TABLE_褸(f) f("\xe5\xf8", 0xe5f8u)  /* U+8938 CJK UNIFIED IDEOGRAPH-8938 */
#define SJISLIT_TABLE_褻(f) f("\xe5\xf6", 0xe5f6u)  /* U+893B CJK UNIFIED IDEOGRAPH-893B */
#define SJISLIT_TABLE_襁(f) f("\xe5\xf4", 0xe5f4u)  /* U+8941 CJK UNIFIED IDEOGRAPH-8941 */
#define SJISLIT_TABLE_襃(f) f("\xe5\xef", 0xe5efu)  /* U+8943 CJK UNIFIED IDEOGRAPH-8943 */
#define SJISLIT_TABLE_襄(f) f("\xe5\xf5", 0xe5f5u)  /* U+8944 CJK UNIFIED IDEOGRAPH-8944 */
#define SJISLIT_TABLE_襌(f) f("\xe5\xf9", 0xe5f9u)  /* U+894C CJK UNIFIED IDEOGRAPH-894C */
#define SJISLIT_TABLE_襍(f) f("\xe8\xb5", 0xe8b5u)  /* U+894D CJK UNIFIED IDEOGRAPH-894D */
#define SJISLIT_TABLE_襖(f) f("\x89\xa6", 0x89a6u)  /* U+8956 CJK UNIFIED IDEOGRAPH-8956 */
#define SJISLIT_TABLE_襞(f) f("\xe5\xfc", 0xe5fcu)  /* U+895E CJK UNIFIED IDEOGRAPH-895E */
#define SJISLIT_TABLE_襟(f) f("\x8b\xdd", 0x8bddu)  /* U+895F CJK UNIFIED IDEOGRAPH-895F */
#define SJISLIT_TABLE_襠(f) f("\xe5\xfb", 0xe5fbu)  /* U+8960 CJK UNIFIED IDEOGRAPH-8960 */
#define SJISLIT_TABLE_襤(f) f("\xe6\x41", 0xe641u)  /* U+8964 CJK UNIFIED IDEOGRAPH-8964 */
#define SJISLIT_TABLE_襦(f) f("\xe6\x40", 0xe640u)  /* U+8966 CJK UNIFIED IDEOGRAPH-8966 */
#define SJISLIT_TABLE_襪(f) f("\xe6\x43", 0xe643u)  /* U+896A CJK UNIFIED IDEOGRAPH-896A */
#define SJISLIT_TABLE_襭(f) f("\xe6\x42", 0xe642u)  /* U+896D CJK UNIFIED IDEOGRAPH-896D */
#define SJISLIT_TABLE_襯(f) f("\xe6\x44", 0xe644u)  /* U+896F CJK UNIFIED IDEOGRAPH-896F */
#define SJISLIT_TABLE_襲(f) f("\x8f\x50", 0x8f50u)  /* U+8972 CJK UNIFIED IDEOGRAPH-8972 */
#define SJISLIT_TABLE_襴(f) f("\xe6\x45", 0xe645u)  /* U+8974 CJK UNIFIED IDEOGRAPH-8974 */
#define SJISLIT_TABLE_襷(f) f("\xe6\x46", 0xe646u)  /* U+8977 CJK UNIFIED IDEOGRAPH-8977 */
#define SJISLIT_TABLE_襾(f) f("\xe6\x47", 0xe647u)  /* U+897E CJK UNIFIED IDEOGRAPH-897E */
#define SJISLIT_TABLE_西(f) f("\x90\xbc", 0x90bcu)  /* U+897F CJK UNIFIED IDEOGRAPH-897F */
#define SJISLIT_TABLE_要(f) f("\x97\x76", 0x9776u)  /* U+8981 CJK UNIFIED IDEOGRAPH-8981 */
#define SJISLIT_TABLE_覃(f) f("\xe6\x48", 0xe648u)  /* U+8983 CJK UNIFIED IDEOGRAPH-8983 */
#define SJISLIT_TABLE_覆(f) f("\x95\xa2", 0x95a2u)  /* U+8986 CJK UNIFIED IDEOGRAPH-8986 */
#define SJISLIT_TABLE_覇(f) f("\x94\x65", 0x9465u)  /* U+8987 CJK UNIFIED IDEOGRAPH-8987 */
#define SJISLIT_TABLE_覈(f) f("\xe6\x49", 0xe649u)  /* U+8988 CJK UNIFIED IDEOGRAPH-8988 */
#define SJISLIT_TABLE_覊(f) f("\xe6\x4a", 0xe64au)  /* U+898A CJK UNIFIED IDEOGRAPH-898A */
#define SJISLIT_TABLE_見(f) f("\x8c\xa9", 0x8ca9u)  /* U+898B CJK UNIFIED IDEOGRAPH-898B */
#define SJISLIT_TABLE_規(f) f("\x8b\x4b", 0x8b4bu)  /* U+898F CJK UNIFIED IDEOGRAPH-898F */
#define SJISLIT_TABLE_覓(f) f("\xe6\x4b", 0xe64bu)  /* U+8993 CJK UNIFIED IDEOGRAPH-8993 */
#define SJISLIT_TABLE_視(f) f("\x8e\x8b", 0x8e8bu)  /* U+8996 CJK UNIFIED IDEOGRAPH-8996 */
#define SJISLIT_TABLE_覗(f) f("\x94\x60", 0x9460u)  /* U+8997 CJK UNIFIED IDEOGRAPH-8997 */
#define SJISLIT_TABLE_覘(f) f("\xe6\x4c", 0xe64cu)  /* U+8998 CJK UNIFIED IDEOGRAPH-8998 */
#define SJISLIT_TABLE_覚(f) f("\x8a\x6f", 0x8a6fu)  /* U+899A CJK UNIFIED IDEOGRAPH-899A */
#define SJISLIT_TABLE_覡(f) f("\xe6\x4d", 0xe64du)  /* U+89A1 CJK UNIFIED IDEOGRAPH-89A1 */
#define SJISLIT_TABLE_覦(f) f("\xe6\x4f", 0xe64fu)  /* U+89A6 CJK UNIFIED IDEOGRAPH-89A6 */
#define SJISLIT_TABLE_覧(f) f("\x97\x97", 0x9797u)  /* U+89A7 CJK UNIFIED IDEOGRAPH-89A7 */
#define SJISLIT_TABLE_覩(f) f("\xe6\x4e", 0xe64eu)  /* U+89A9 CJK UNIFIED IDEOGRAPH-89A9 */
#define SJISLIT_TABLE_親(f) f("\x90\x65", 0x9065u)  /* U+89AA CJK UNIFIED IDEOGRAPH-89AA */
#define SJISLIT_TABLE_覬(f) f("\xe6\x50", 0xe650u)  /* U+89AC CJK UNIFIED IDEOGRAPH-89AC */
#define SJISLIT_TABLE_覯(f) f("\xe6\x51", 0xe651u)  /* U+89AF CJK UNIFIED IDEOGRAPH-89AF */
#define SJISLIT_TABLE_覲(f) f("\xe6\x52", 0xe652u)  /* U+89B2 CJK UNIFIED IDEOGRAPH-89B2 */
#define SJISLIT_TABLE_観(f) f("\x8a\xcf", 0x8acfu)  /* U+89B3 CJK UNIFIED IDEOGRAPH-89B3 */
#define SJISLIT_TABLE_覺(f) f("\xe6\x53", 0xe653u)  /* U+89BA CJK UNIFIED IDEOGRAPH-89BA */
#define SJISLIT_TABLE_覽(f) f("\xe6\x54", 0xe654u)  /* U+89BD CJK UNIFIED IDEOGRAPH-89BD */
#define SJISLIT_TABLE_覿(f) f("\xe6\x55", 0xe655u)  /* U+89BF CJK UNIFIED IDEOGRAPH-89BF */
#define SJISLIT_TABLE_觀(f) f("\xe6\x56", 0xe656u)  /* U+89C0 CJK UNIFIED IDEOGRAPH-89C0 */
#define SJISLIT_TABLE_角(f) f("\x8a\x70", 0x8a70u)  /* U+89D2 CJK UNIFIED IDEOGRAPH-89D2 */
#define SJISLIT_TABLE_觚(f) f("\xe6\x57", 0xe657u)  /* U+89DA CJK UNIFIED IDEOGRAPH-89DA */
#define SJISLIT_TABLE_觜(f) f("\xe6\x58", 0xe658u)  /* U+89DC CJK UNIFIED IDEOGRAPH-89DC */
#define SJISLIT_TABLE_觝(f) f("\xe6\x59", 0xe659u)  /* U+89DD CJK UNIFIED IDEOGRAPH-89DD */
#define SJISLIT_TABLE_解(f) f("\x89\xf0", 0x89f0u)  /* U+89E3 CJK UNIFIED IDEOGRAPH-89E3 */
#define SJISLIT_TABLE_触(f) f("\x90\x47", 0x9047u)  /* U+89E6 CJK UNIFIED IDEOGRAPH-89E6 */
#define SJISLIT_TABLE_觧(f) f("\xe6\x5a", 0xe65au)  /* U+89E7 CJK UNIFIED IDEOGRAPH-89E7 */
#define SJISLIT_TABLE_觴(f) f("\xe6\x5b", 0xe65bu)  /* U+89F4 CJK UNIFIED IDEOGRAPH-89F4 */
#define SJISLIT_TABLE_觸(f) f("\xe6\x5c", 0xe65cu)  /* U+89F8 CJK UNIFIED IDEOGRAPH-89F8 */
#define SJISLIT_TABLE_言(f) f("\x8c\xbe", 0x8cbeu)  /* U+8A00 CJK UNIFIED IDEOGRAPH-8A00 */
#define SJISLIT_TABLE_訂(f) f("\x92\xf9", 0x92f9u)  /* U+8A02 CJK UNIFIED IDEOGRAPH-8A02 */
#define SJISLIT_TABLE_訃(f) f("\xe6\x5d", 0xe65du)  /* U+8A03 CJK UNIFIED IDEOGRAPH-8A03 */
#define SJISLIT_TABLE_計(f) f("\x8c\x76", 0x8c76u)  /* U+8A08 CJK UNIFIED IDEOGRAPH-8A08 */
#define SJISLIT_TABLE_訊(f) f("\x90\x75", 0x9075u)  /* U+8A0A CJK UNIFIED IDEOGRAPH-8A0A */
#define SJISLIT_TABLE_訌(f) f("\xe6\x60", 0xe660u)  /* U+8A0C CJK UNIFIED IDEOGRAPH-8A0C */
#define SJISLIT_TABLE_討(f) f("\x93\xa2", 0x93a2u)  /* U+8A0E CJK UNIFIED IDEOGRAPH-8A0E */
#define SJISLIT_TABLE_訐(f) f("\xe6\x5f", 0xe65fu)  /* U+8A10 CJK UNIFIED IDEOGRAPH-8A10 */
#define SJISLIT_TABLE_訒(f) f("\xee\x87", 0xee87u)  /* U+8A12 CJK UNIFIED IDEOGRAPH-8A12 */
#define SJISLIT_TABLE_訓(f) f("\x8c\x50", 0x8c50u)  /* U+8A13 CJK UNIFIED IDEOGRAPH-8A13 */
#define SJISLIT_TABLE_訖(f) f("\xe6\x5e", 0xe65eu)  /* U+8A16 CJK UNIFIED IDEOGRAPH-8A16 */
#define SJISLIT_TABLE_託(f) f("\x91\xf5", 0x91f5u)  /* U+8A17 CJK UNIFIED IDEOGRAPH-8A17 */
#define SJISLIT_TABLE_記(f) f("\x8b\x4c", 0x8b4cu)  /* U+8A18 CJK UNIFIED IDEOGRAPH-8A18 */
#define SJISLIT_TABLE_訛(f) f("\xe6\x61", 0xe661u)  /* U+8A1B CJK UNIFIED IDEOGRAPH-8A1B */
#define SJISLIT_TABLE_訝(f) f("\xe6\x62", 0xe662u)  /* U+8A1D CJK UNIFIED IDEOGRAPH-8A1D */
#define SJISLIT_TABLE_訟(f) f("\x8f\xd7", 0x8fd7u)  /* U+8A1F CJK UNIFIED IDEOGRAPH-8A1F */
#define SJISLIT_TABLE_訣(f) f("\x8c\x8d", 0x8c8du)  /* U+8A23 CJK UNIFIED IDEOGRAPH-8A23 */
#define SJISLIT_TABLE_訥(f) f("\xe6\x63", 0xe663u)  /* U+8A25 CJK UNIFIED IDEOGRAPH-8A25 */
#define SJISLIT_TABLE_訪(f) f("\x96\x4b", 0x964bu)  /* U+8A2A CJK UNIFIED IDEOGRAPH-8A2A */
#define SJISLIT_TABLE_設(f) f("\x90\xdd", 0x90ddu)  /* U+8A2D CJK UNIFIED IDEOGRAPH-8A2D */
#define SJISLIT_TABLE_許(f) f("\x8b\x96", 0x8b96u)  /* U+8A31 CJK UNIFIED IDEOGRAPH-8A31 */
#define SJISLIT_TABLE_訳(f) f("\x96\xf3", 0x96f3u)  /* U+8A33 CJK UNIFIED IDEOGRAPH-8A33 */
#define SJISLIT_TABLE_訴(f) f("\x91\x69", 0x9169u)  /* U+8A34 CJK UNIFIED IDEOGRAPH-8A34 */
#define SJISLIT_TABLE_訶(f) f("\xe6\x64", 0xe664u)  /* U+8A36 CJK UNIFIED IDEOGRAPH-8A36 */
#define SJISLIT_TABLE_訷(f) f("\xee\x88", 0xee88u)  /* U+8A37 CJK UNIFIED IDEOGRAPH-8A37 */
#define SJISLIT_TABLE_診(f) f("\x90\x66", 0x9066u)  /* U+8A3A CJK UNIFIED IDEOGRAPH-8A3A */
#define SJISLIT_TABLE_註(f) f("\x92\x90", 0x9290u)  /* U+8A3B CJK UNIFIED IDEOGRAPH-8A3B */
#define SJISLIT_TABLE_証(f) f("\x8f\xd8", 0x8fd8u)  /* U+8A3C CJK UNIFIED IDEOGRAPH-8A3C */
#define SJISLIT_TABLE_詁(f) f("\xe6\x65", 0xe665u)  /* U+8A41 CJK UNIFIED IDEOGRAPH-8A41 */
#define SJISLIT_TABLE_詆(f) f("\xe6\x68", 0xe668u)  /* U+8A46 CJK UNIFIED IDEOGRAPH-8A46 */
#define SJISLIT_TABLE_詈(f) f("\xe6\x69", 0xe669u)  /* U+8A48 CJK UNIFIED IDEOGRAPH-8A48 */
#define SJISLIT_TABLE_詐(f) f("\x8d\xbc", 0x8dbcu)  /* U+8A50 CJK UNIFIED IDEOGRAPH-8A50 */
#define SJISLIT_TABLE_詑(f) f("\x91\xc0", 0x91c0u)  /* U+8A51 CJK UNIFIED IDEOGRAPH-8A51 */
#define SJISLIT_TABLE_詒(f) f("\xe6\x67", 0xe667u)  /* U+8A52 CJK UNIFIED IDEOGRAPH-8A52 */
#define SJISLIT_TABLE_詔(f) f("\x8f\xd9", 0x8fd9u)  /* U+8A54 CJK UNIFIED IDEOGRAPH-8A54 */
#define SJISLIT_TABLE_評(f) f("\x95\x5d", 0x955du)  /* U+8A55 CJK UNIFIED IDEOGRAPH-8A55 */
#define SJISLIT_TABLE_詛(f) f("\xe6\x66", 0xe666u)  /* U+8A5B CJK UNIFIED IDEOGRAPH-8A5B */
#define SJISLIT_TABLE_詞(f) f("\x8e\x8c", 0x8e8cu)  /* U+8A5E CJK UNIFIED IDEOGRAPH-8A5E */
#define SJISLIT_TABLE_詠(f) f("\x89\x72", 0x8972u)  /* U+8A60 CJK UNIFIED IDEOGRAPH-8A60 */
#define SJISLIT_TABLE_詢(f) f("\xe6\x6d", 0xe66du)  /* U+8A62 CJK UNIFIED IDEOGRAPH-8A62 */
#define SJISLIT_TABLE_詣(f) f("\x8c\x77", 0x8c77u)  /* U+8A63 CJK UNIFIED IDEOGRAPH-8A63 */
#define SJISLIT_TABLE_試(f) f("\x8e\x8e", 0x8e8eu)  /* U+8A66 CJK UNIFIED IDEOGRAPH-8A66 */
#define SJISLIT_TABLE_詩(f) f("\x8e\x8d", 0x8e8du)  /* U+8A69 CJK UNIFIED IDEOGRAPH-8A69 */
#define SJISLIT_TABLE_詫(f) f("\x98\x6c", 0x986cu)  /* U+8A6B CJK UNIFIED IDEOGRAPH-8A6B */
#define SJISLIT_TABLE_詬(f) f("\xe6\x6c", 0xe66cu)  /* U+8A6C CJK UNIFIED IDEOGRAPH-8A6C */
#define SJISLIT_TABLE_詭(f) f("\xe6\x6b", 0xe66bu)  /* U+8A6D CJK UNIFIED IDEOGRAPH-8A6D */
#define SJISLIT_TABLE_詮(f) f("\x91\x46", 0x9146u)  /* U+8A6E CJK UNIFIED IDEOGRAPH-8A6E */
#define SJISLIT_TABLE_詰(f) f("\x8b\x6c", 0x8b6cu)  /* U+8A70 CJK UNIFIED IDEOGRAPH-8A70 */
#define SJISLIT_TABLE_話(f) f("\x98\x62", 0x9862u)  /* U+8A71 CJK UNIFIED IDEOGRAPH-8A71 */
#define SJISLIT_TABLE_該(f) f("\x8a\x59", 0x8a59u)  /* U+8A72 CJK UNIFIED IDEOGRAPH-8A72 */
#define SJISLIT_TABLE_詳(f) f("\x8f\xda", 0x8fdau)  /* U+8A73 CJK UNIFIED IDEOGRAPH-8A73 */
#define SJISLIT_TABLE_詹(f) f("\xee\x89", 0xee89u)  /* U+8A79 CJK UNIFIED IDEOGRAPH-8A79 */
#define SJISLIT_TABLE_詼(f) f("\xe6\x6a", 0xe66au)  /* U+8A7C CJK UNIFIED IDEOGRAPH-8A7C */
#define SJISLIT_TABLE_誂(f) f("\xe6\x6f", 0xe66fu)  /* U+8A82 CJK UNIFIED IDEOGRAPH-8A82 */
#define SJISLIT_TABLE_誄(f) f("\xe6\x70", 0xe670u)  /* U+8A84 CJK UNIFIED IDEOGRAPH-8A84 */
#define SJISLIT_TABLE_誅(f) f("\xe6\x6e", 0xe66eu)  /* U+8A85 CJK UNIFIED IDEOGRAPH-8A85 */
#define SJISLIT_TABLE_誇(f) f("\x8c\xd6", 0x8cd6u)  /* U+8A87 CJK UNIFIED IDEOGRAPH-8A87 */
#define SJISLIT_TABLE_誉(f) f("\x97\x5f", 0x975fu)  /* U+8A89 CJK UNIFIED IDEOGRAPH-8A89 */
#define SJISLIT_TABLE_誌(f) f("\x8e\x8f", 0x8e8fu)  /* U+8A8C CJK UNIFIED IDEOGRAPH-8A8C */
#define SJISLIT_TABLE_認(f) f("\x94\x46", 0x9446u)  /* U+8A8D CJK UNIFIED IDEOGRAPH-8A8D */
#define SJISLIT_TABLE_誑(f) f("\xe6\x73", 0xe673u)  /* U+8A91 CJK UNIFIED IDEOGRAPH-8A91 */
#define SJISLIT_TABLE_誓(f) f("\x90\xbe", 0x90beu)  /* U+8A93 CJK UNIFIED IDEOGRAPH-8A93 */
#define SJISLIT_TABLE_誕(f) f("\x92\x61", 0x9261u)  /* U+8A95 CJK UNIFIED IDEOGRAPH-8A95 */
#define SJISLIT_TABLE_誘(f) f("\x97\x55", 0x9755u)  /* U+8A98 CJK UNIFIED IDEOGRAPH-8A98 */
#define SJISLIT_TABLE_誚(f) f("\xe6\x76", 0xe676u)  /* U+8A9A CJK UNIFIED IDEOGRAPH-8A9A */
#define SJISLIT_TABLE_語(f) f("\x8c\xea", 0x8ceau)  /* U+8A9E CJK UNIFIED IDEOGRAPH-8A9E */
#define SJISLIT_TABLE_誠(f) f("\x90\xbd", 0x90bdu)  /* U+8AA0 CJK UNIFIED IDEOGRAPH-8AA0 */
#define SJISLIT_TABLE_誡(f) f("\xe6\x72", 0xe672u)  /* U+8AA1 CJK UNIFIED IDEOGRAPH-8AA1 */
#define SJISLIT_TABLE_誣(f) f("\xe6\x77", 0xe677u)  /* U+8AA3 CJK UNIFIED IDEOGRAPH-8AA3 */
#define SJISLIT_TABLE_誤(f) f("\x8c\xeb", 0x8cebu)  /* U+8AA4 CJK UNIFIED IDEOGRAPH-8AA4 */
#define SJISLIT_TABLE_誥(f) f("\xe6\x74", 0xe674u)  /* U+8AA5 CJK UNIFIED IDEOGRAPH-8AA5 */
#define SJISLIT_TABLE_誦(f) f("\xe6\x75", 0xe675u)  /* U+8AA6 CJK UNIFIED IDEOGRAPH-8AA6 */
#define SJISLIT_TABLE_誧(f) f("\xee\x8a", 0xee8au)  /* U+8AA7 CJK UNIFIED IDEOGRAPH-8AA7 */
#define SJISLIT_TABLE_誨(f) f("\xe6\x71", 0xe671u)  /* U+8AA8 CJK UNIFIED IDEOGRAPH-8AA8 */
#define SJISLIT_TABLE_説(f) f("\x90\xe0", 0x90e0u)  /* U+8AAC CJK UNIFIED IDEOGRAPH-8AAC */
#define SJISLIT_TABLE_読(f) f("\x93\xc7", 0x93c7u)  /* U+8AAD CJK UNIFIED IDEOGRAPH-8AAD */
#define SJISLIT_TABLE_誰(f) f("\x92\x4e", 0x924eu)  /* U+8AB0 CJK UNIFIED IDEOGRAPH-8AB0 */
#define SJISLIT_TABLE_課(f) f("\x89\xdb", 0x89dbu)  /* U+8AB2 CJK UNIFIED IDEOGRAPH-8AB2 */
#define SJISLIT_TABLE_誹(f) f("\x94\xee", 0x94eeu)  /* U+8AB9 CJK UNIFIED IDEOGRAPH-8AB9 */
#define SJISLIT_TABLE_誼(f) f("\x8b\x62", 0x8b62u)  /* U+8ABC CJK UNIFIED IDEOGRAPH-8ABC */
#define SJISLIT_TABLE_誾(f) f("\xee\x8b", 0xee8bu)  /* U+8ABE CJK UNIFIED IDEOGRAPH-8ABE */
#define SJISLIT_TABLE_調(f) f("\x92\xb2", 0x92b2u)  /* U+8ABF CJK UNIFIED IDEOGRAPH-8ABF */
#define SJISLIT_TABLE_諂(f) f("\xe6\x7a", 0xe67au)  /* U+8AC2 CJK UNIFIED IDEOGRAPH-8AC2 */
#define SJISLIT_TABLE_諄(f) f("\xe6\x78", 0xe678u)  /* U+8AC4 CJK UNIFIED IDEOGRAPH-8AC4 */
#define SJISLIT_TABLE_談(f) f("\x92\x6b", 0x926bu)  /* U+8AC7 CJK UNIFIED IDEOGRAPH-8AC7 */
#define SJISLIT_TABLE_請(f) f("\x90\xbf", 0x90bfu)  /* U+8ACB CJK UNIFIED IDEOGRAPH-8ACB */
#define SJISLIT_TABLE_諌(f) f("\x8a\xd0", 0x8ad0u)  /* U+8ACC CJK UNIFIED IDEOGRAPH-8ACC */
#define SJISLIT_TABLE_諍(f) f("\xe6\x79", 0xe679u)  /* U+8ACD CJK UNIFIED IDEOGRAPH-8ACD */
#define SJISLIT_TABLE_諏(f) f("\x90\x7a", 0x907au)  /* U+8ACF CJK UNIFIED IDEOGRAPH-8ACF */
#define SJISLIT_TABLE_諒(f) f("\x97\xc8", 0x97c8u)  /* U+8AD2 CJK UNIFIED IDEOGRAPH-8AD2 */
#define SJISLIT_TABLE_論(f) f("\x98\x5f", 0x985fu)  /* U+8AD6 CJK UNIFIED IDEOGRAPH-8AD6 */
#define SJISLIT_TABLE_諚(f) f("\xe6\x7b", 0xe67bu)  /* U+8ADA CJK UNIFIED IDEOGRAPH-8ADA */
#define SJISLIT_TABLE_諛(f) f("\xe6\x87", 0xe687u)  /* U+8ADB CJK UNIFIED IDEOGRAPH-8ADB */
#define SJISLIT_TABLE_諜(f) f("\x92\xb3", 0x92b3u)  /* U+8ADC CJK UNIFIED IDEOGRAPH-8ADC */
#define SJISLIT_TABLE_諞(f) f("\xe6\x86", 0xe686u)  /* U+8ADE CJK UNIFIED IDEOGRAPH-8ADE */
#define SJISLIT_TABLE_諟(f) f("\xee\x8c", 0xee8cu)  /* U+8ADF CJK UNIFIED IDEOGRAPH-8ADF */
#define SJISLIT_TABLE_諠(f) f("\xe6\x83", 0xe683u)  /* U+8AE0 CJK UNIFIED IDEOGRAPH-8AE0 */
#define SJISLIT_TABLE_諡(f) f("\xe6\x8b", 0xe68bu)  /* U+8AE1 CJK UNIFIED IDEOGRAPH-8AE1 */
#define SJISLIT_TABLE_諢(f) f("\xe6\x84", 0xe684u)  /* U+8AE2 CJK UNIFIED IDEOGRAPH-8AE2 */
#define SJISLIT_TABLE_諤(f) f("\xe6\x80", 0xe680u)  /* U+8AE4 CJK UNIFIED IDEOGRAPH-8AE4 */
#define SJISLIT_TABLE_諦(f) f("\x92\xfa", 0x92fau)  /* U+8AE6 CJK UNIFIED IDEOGRAPH-8AE6 */
#define SJISLIT_TABLE_諧(f) f("\xe6\x7e", 0xe67eu)  /* U+8AE7 CJK UNIFIED IDEOGRAPH-8AE7 */
#define SJISLIT_TABLE_諫(f) f("\xe6\x7c", 0xe67cu)  /* U+8AEB CJK UNIFIED IDEOGRAPH-8AEB */
#define SJISLIT_TABLE_諭(f) f("\x97\x40", 0x9740u)  /* U+8AED CJK UNIFIED IDEOGRAPH-8AED */
#define SJISLIT_TABLE_諮(f) f("\x8e\x90", 0x8e90u)  /* U+8AEE CJK UNIFIED IDEOGRAPH-8AEE */
#define SJISLIT_TABLE_諱(f) f("\xe6\x81", 0xe681u)  /* U+8AF1 CJK UNIFIED IDEOGRAPH-8AF1 */
#define SJISLIT_TABLE_諳(f) f("\xe6\x7d", 0xe67du)  /* U+8AF3 CJK UNIFIED IDEOGRAPH-8AF3 */
#define SJISLIT_TABLE_諶(f) f("\xee\x8e", 0xee8eu)  /* U+8AF6 CJK UNIFIED IDEOGRAPH-8AF6 */
#define SJISLIT_TABLE_諷(f) f("\xe6\x85", 0xe685u)  /* U+8AF7 CJK UNIFIED IDEOGRAPH-8AF7 */
#define SJISLIT_TABLE_諸(f) f("\x8f\x94", 0x8f94u)  /* U+8AF8 CJK UNIFIED IDEOGRAPH-8AF8 */
#define SJISLIT_TABLE_諺(f) f("\x8c\xbf", 0x8cbfu)  /* U+8AFA CJK UNIFIED IDEOGRAPH-8AFA */
#define SJISLIT_TABLE_諾(f) f("\x91\xf8", 0x91f8u)  /* U+8AFE CJK UNIFIED IDEOGRAPH-8AFE */
#define SJISLIT_TABLE_謀(f) f("\x96\x64", 0x9664u)  /* U+8B00 CJK UNIFIED IDEOGRAPH-8B00 */
#define SJISLIT_TABLE_謁(f) f("\x89\x79", 0x8979u)  /* U+8B01 CJK UNIFIED IDEOGRAPH-8B01 */
#define SJISLIT_TABLE_謂(f) f("\x88\xe0", 0x88e0u)  /* U+8B02 CJK UNIFIED IDEOGRAPH-8B02 */
#define SJISLIT_TABLE_謄(f) f("\x93\xa3", 0x93a3u)  /* U+8B04 CJK UNIFIED IDEOGRAPH-8B04 */
#define SJISLIT_TABLE_謇(f) f("\xe6\x89", 0xe689u)  /* U+8B07 CJK UNIFIED IDEOGRAPH-8B07 */
#define SJISLIT_TABLE_謌(f) f("\xe6\x88", 0xe688u)  /* U+8B0C CJK UNIFIED IDEOGRAPH-8B0C */
#define SJISLIT_TABLE_謎(f) f("\x93\xe4", 0x93e4u)  /* U+8B0E CJK UNIFIED IDEOGRAPH-8B0E */
#define SJISLIT_TABLE_謐(f) f("\xe6\x8d", 0xe68du)  /* U+8B10 CJK UNIFIED IDEOGRAPH-8B10 */
#define SJISLIT_TABLE_謔(f) f("\xe6\x82", 0xe682u)  /* U+8B14 CJK UNIFIED IDEOGRAPH-8B14 */
#define SJISLIT_TABLE_謖(f) f("\xe6\x8c", 0xe68cu)  /* U+8B16 CJK UNIFIED IDEOGRAPH-8B16 */
#define SJISLIT_TABLE_謗(f) f("\xe6\x8e", 0xe68eu)  /* U+8B17 CJK UNIFIED IDEOGRAPH-8B17 */
#define SJISLIT_TABLE_謙(f) f("\x8c\xaa", 0x8caau)  /* U+8B19 CJK UNIFIED IDEOGRAPH-8B19 */
#define SJISLIT_TABLE_謚(f) f("\xe6\x8a", 0xe68au)  /* U+8B1A CJK UNIFIED IDEOGRAPH-8B1A */
#define SJISLIT_TABLE_講(f) f("\x8d\x75", 0x8d75u)  /* U+8B1B CJK UNIFIED IDEOGRAPH-8B1B */
#define SJISLIT_TABLE_謝(f) f("\x8e\xd3", 0x8ed3u)  /* U+8B1D CJK UNIFIED IDEOGRAPH-8B1D */
#define SJISLIT_TABLE_謠(f) f("\xe6\x8f", 0xe68fu)  /* U+8B20 CJK UNIFIED IDEOGRAPH-8B20 */
#define SJISLIT_TABLE_謡(f) f("\x97\x77", 0x9777u)  /* U+8B21 CJK UNIFIED IDEOGRAPH-8B21 */
#define SJISLIT_TABLE_謦(f) f("\xe6\x92", 0xe692u)  /* U+8B26 CJK UNIFIED IDEOGRAPH-8B26 */
#define SJISLIT_TABLE_謨(f) f("\xe6\x95", 0xe695u)  /* U+8B28 CJK UNIFIED IDEOGRAPH-8B28 */
#define SJISLIT_TABLE_謫(f) f("\xe6\x93", 0xe693u)  /* U+8B2B CJK UNIFIED IDEOGRAPH-8B2B */
#define SJISLIT_TABLE_謬(f) f("\x95\x54", 0x9554u)  /* U+8B2C CJK UNIFIED IDEOGRAPH-8B2C */
#define SJISLIT_TABLE_謳(f) f("\xe6\x90", 0xe690u)  /* U+8B33 CJK UNIFIED IDEOGRAPH-8B33 */
#define SJISLIT_TABLE_謹(f) f("\x8b\xde", 0x8bdeu)  /* U+8B39 CJK UNIFIED IDEOGRAPH-8B39 */
#define SJISLIT_TABLE_謾(f) f("\xe6\x94", 0xe694u)  /* U+8B3E CJK UNIFIED IDEOGRAPH-8B3E */
#define SJISLIT_TABLE_譁(f) f("\xe6\x96", 0xe696u)  /* U+8B41 CJK UNIFIED IDEOGRAPH-8B41 */
#define SJISLIT_TABLE_證(f) f("\xe6\x9a", 0xe69au)  /* U+8B49 CJK UNIFIED IDEOGRAPH-8B49 */
#define SJISLIT_TABLE_譌(f) f("\xe6\x97", 0xe697u)  /* U+8B4C CJK UNIFIED IDEOGRAPH-8B4C */
#define SJISLIT_TABLE_譎(f) f("\xe6\x99", 0xe699u)  /* U+8B4E CJK UNIFIED IDEOGRAPH-8B4E */
#define SJISLIT_TABLE_譏(f) f("\xe6\x98", 0xe698u)  /* U+8B4F CJK UNIFIED IDEOGRAPH-8B4F */
#define SJISLIT_TABLE_譓(f) f("\xee\x8f", 0xee8fu)  /* U+8B53 CJK UNIFIED IDEOGRAPH-8B53 */
#define SJISLIT_TABLE_譖(f) f("\xe6\x9b", 0xe69bu)  /* U+8B56 CJK UNIFIED IDEOGRAPH-8B56 */
#define SJISLIT_TABLE_識(f) f("\x8e\xaf", 0x8eafu)  /* U+8B58 CJK UNIFIED IDEOGRAPH-8B58 */
#define SJISLIT_TABLE_譚(f) f("\xe6\x9d", 0xe69du)  /* U+8B5A CJK UNIFIED IDEOGRAPH-8B5A */
#define SJISLIT_TABLE_譛(f) f("\xe6\x9c", 0xe69cu)  /* U+8B5B CJK UNIFIED IDEOGRAPH-8B5B */
#define SJISLIT_TABLE_譜(f) f("\x95\x88", 0x9588u)  /* U+8B5C CJK UNIFIED IDEOGRAPH-8B5C */
#define SJISLIT_TABLE_譟(f) f("\xe6\x9f", 0xe69fu)  /* U+8B5F CJK UNIFIED IDEOGRAPH-8B5F */
#define SJISLIT_TABLE_警(f) f("\x8c\x78", 0x8c78u)  /* U+8B66 CJK UNIFIED IDEOGRAPH-8B66 */
#define SJISLIT_TABLE_譫(f) f("\xe6\x9e", 0xe69eu)  /* U+8B6B CJK UNIFIED IDEOGRAPH-8B6B */
#define SJISLIT_TABLE_譬(f) f("\xe6\xa0", 0xe6a0u)  /* U+8B6C CJK UNIFIED IDEOGRAPH-8B6C */
#define SJISLIT_TABLE_譯(f) f("\xe6\xa1", 0xe6a1u)  /* U+8B6F CJK UNIFIED IDEOGRAPH-8B6F */
#define SJISLIT_TABLE_議(f) f("\x8b\x63", 0x8b63u)  /* U+8B70 CJK UNIFIED IDEOGRAPH-8B70 */
#define SJISLIT_TABLE_譱(f) f("\xe3\xbf", 0xe3bfu)  /* U+8B71 CJK UNIFIED IDEOGRAPH-8B71 */
#define SJISLIT_TABLE_譲(f) f("\x8f\xf7", 0x8ff7u)  /* U+8B72 CJK UNIFIED IDEOGRAPH-8B72 */
#define SJISLIT_TABLE_譴(f) f("\xe6\xa2", 0xe6a2u)  /* U+8B74 CJK UNIFIED IDEOGRAPH-8B74 */
#define SJISLIT_TABLE_護(f) f("\x8c\xec", 0x8cecu)  /* U+8B77 CJK UNIFIED IDEOGRAPH-8B77 */
#define SJISLIT_TABLE_譽(f) f("\xe6\xa3", 0xe6a3u)  /* U+8B7D CJK UNIFIED IDEOGRAPH-8B7D */
#define SJISLIT_TABLE_譿(f) f("\xee\x90", 0xee90u)  /* U+8B7F CJK UNIFIED IDEOGRAPH-8B7F */
#define SJISLIT_TABLE_讀(f) f("\xe6\xa4", 0xe6a4u)  /* U+8B80 CJK UNIFIED IDEOGRAPH-8B80 */
#define SJISLIT_TABLE_讃(f) f("\x8e\x5d", 0x8e5du)  /* U+8B83 CJK UNIFIED IDEOGRAPH-8B83 */
#define SJISLIT_TABLE_變(f) f("\x9d\xcc", 0x9dccu)  /* U+8B8A CJK UNIFIED IDEOGRAPH-8B8A */
#define SJISLIT_TABLE_讌(f) f("\xe6\xa5", 0xe6a5u)  /* U+8B8C CJK UNIFIED IDEOGRAPH-8B8C */
#define SJISLIT_TABLE_讎(f) f("\xe6\xa6", 0xe6a6u)  /* U+8B8E CJK UNIFIED IDEOGRAPH-8B8E */
#define SJISLIT_TABLE_讐(f) f("\x8f\x51", 0x8f51u)  /* U+8B90 CJK UNIFIED IDEOGRAPH-8B90 */
#define SJISLIT_TABLE_讒(f) f("\xe6\xa7", 0xe6a7u)  /* U+8B92 CJK UNIFIED IDEOGRAPH-8B92 */
#define SJISLIT_TABLE_讓(f) f("\xe6\xa8", 0xe6a8u)  /* U+8B93 CJK UNIFIED IDEOGRAPH-8B93 */
#define SJISLIT_TABLE_讖(f) f("\xe6\xa9", 0xe6a9u)  /* U+8B96 CJK UNIFIED IDEOGRAPH-8B96 */
#define SJISLIT_TABLE_讙(f) f("\xe6\xaa", 0xe6aau)  /* U+8B99 CJK UNIFIED IDEOGRAPH-8B99 */
#define SJISLIT_TABLE_讚(f) f("\xe6\xab", 0xe6abu)  /* U+8B9A CJK UNIFIED IDEOGRAPH-8B9A */
#define SJISLIT_TABLE_谷(f) f("\x92\x4a", 0x924au)  /* U+8C37 CJK UNIFIED IDEOGRAPH-8C37 */
#define SJISLIT_TABLE_谺(f) f("\xe6\xac", 0xe6acu)  /* U+8C3A CJK UNIFIED IDEOGRAPH-8C3A */
#define SJISLIT_TABLE_谿(f) f("\xe6\xae", 0xe6aeu)  /* U+8C3F CJK UNIFIED IDEOGRAPH-8C3F */
#define SJISLIT_TABLE_豁(f) f("\xe6\xad", 0xe6adu)  /* U+8C41 CJK UNIFIED IDEOGRAPH-8C41 */
#define SJISLIT_TABLE_豆(f) f("\x93\xa4", 0x93a4u)  /* U+8C46 CJK UNIFIED IDEOGRAPH-8C46 */
#define SJISLIT_TABLE_豈(f) f("\xe6\xaf", 0xe6afu)  /* U+8C48 CJK UNIFIED IDEOGRAPH-8C48 */
#define SJISLIT_TABLE_豊(f) f("\x96\x4c", 0x964cu)  /* U+8C4A CJK UNIFIED IDEOGRAPH-8C4A */
#define SJISLIT_TABLE_豌(f) f("\xe6\xb0", 0xe6b0u)  /* U+8C4C CJK UNIFIED IDEOGRAPH-8C4C */
#define SJISLIT_TABLE_豎(f) f("\xe6\xb1", 0xe6b1u)  /* U+8C4E CJK UNIFIED IDEOGRAPH-8C4E */
#define SJISLIT_TABLE_豐(f) f("\xe6\xb2", 0xe6b2u)  /* U+8C50 CJK UNIFIED IDEOGRAPH-8C50 */
#define SJISLIT_TABLE_豕(f) f("\xe6\xb3", 0xe6b3u)  /* U+8C55 CJK UNIFIED IDEOGRAPH-8C55 */
#define SJISLIT_TABLE_豚(f) f("\x93\xd8", 0x93d8u)  /* U+8C5A CJK UNIFIED IDEOGRAPH-8C5A */
#define SJISLIT_TABLE_象(f) f("\x8f\xdb", 0x8fdbu)  /* U+8C61 CJK UNIFIED IDEOGRAPH-8C61 */
#define SJISLIT_TABLE_豢(f) f("\xe6\xb4", 0xe6b4u)  /* U+8C62 CJK UNIFIED IDEOGRAPH-8C62 */
#define SJISLIT_TABLE_豪(f) f("\x8d\x8b", 0x8d8bu)  /* U+8C6A CJK UNIFIED IDEOGRAPH-8C6A */
#define SJISLIT_TABLE_豫(f) f("\x98\xac", 0x98acu)  /* U+8C6B CJK UNIFIED IDEOGRAPH-8C6B */
#define SJISLIT_TABLE_豬(f) f("\xe6\xb5", 0xe6b5u)  /* U+8C6C CJK UNIFIED IDEOGRAPH-8C6C */
#define SJISLIT_TABLE_豸(f) f("\xe6\xb6", 0xe6b6u)  /* U+8C78 CJK UNIFIED IDEOGRAPH-8C78 */
#define SJISLIT_TABLE_豹(f) f("\x95\x5e", 0x955eu)  /* U+8C79 CJK UNIFIED IDEOGRAPH-8C79 */
#define SJISLIT_TABLE_豺(f) f("\xe6\xb7", 0xe6b7u)  /* U+8C7A CJK UNIFIED IDEOGRAPH-8C7A */
#define SJISLIT_TABLE_豼(f) f("\xe6\xbf", 0xe6bfu)  /* U+8C7C CJK UNIFIED IDEOGRAPH-8C7C */
#define SJISLIT_TABLE_貂(f) f("\xe6\xb8", 0xe6b8u)  /* U+8C82 CJK UNIFIED IDEOGRAPH-8C82 */
#define SJISLIT_TABLE_貅(f) f("\xe6\xba", 0xe6bau)  /* U+8C85 CJK UNIFIED IDEOGRAPH-8C85 */
#define SJISLIT_TABLE_貉(f) f("\xe6\xb9", 0xe6b9u)  /* U+8C89 CJK UNIFIED IDEOGRAPH-8C89 */
#define SJISLIT_TABLE_貊(f) f("\xe6\xbb", 0xe6bbu)  /* U+8C8A CJK UNIFIED IDEOGRAPH-8C8A */
#define SJISLIT_TABLE_貌(f) f("\x96\x65", 0x9665u)  /* U+8C8C CJK UNIFIED IDEOGRAPH-8C8C */
#define SJISLIT_TABLE_貍(f) f("\xe6\xbc", 0xe6bcu)  /* U+8C8D CJK UNIFIED IDEOGRAPH-8C8D */
#define SJISLIT_TABLE_貎(f) f("\xe6\xbd", 0xe6bdu)  /* U+8C8E CJK UNIFIED IDEOGRAPH-8C8E */
#define SJISLIT_TABLE_貔(f) f("\xe6\xbe", 0xe6beu)  /* U+8C94 CJK UNIFIED IDEOGRAPH-8C94 */
#define SJISLIT_TABLE_貘(f) f("\xe6\xc0", 0xe6c0u)  /* U+8C98 CJK UNIFIED IDEOGRAPH-8C98 */
#define SJISLIT_TABLE_貝(f) f("\x8a\x4c", 0x8a4cu)  /* U+8C9D CJK UNIFIED IDEOGRAPH-8C9D */
#define SJISLIT_TABLE_貞(f) f("\x92\xe5", 0x92e5u)  /* U+8C9E CJK UNIFIED IDEOGRAPH-8C9E */
#define SJISLIT_TABLE_負(f) f("\x95\x89", 0x9589u)  /* U+8CA0 CJK UNIFIED IDEOGRAPH-8CA0 */
#define SJISLIT_TABLE_財(f) f("\x8d\xe0", 0x8de0u)  /* U+8CA1 CJK UNIFIED IDEOGRAPH-8CA1 */
#define SJISLIT_TABLE_貢(f) f("\x8d\x76", 0x8d76u)  /* U+8CA2 CJK UNIFIED IDEOGRAPH-8CA2 */
#define SJISLIT_TABLE_貧(f) f("\x95\x6e", 0x956eu)  /* U+8CA7 CJK UNIFIED IDEOGRAPH-8CA7 */
#define SJISLIT_TABLE_貨(f) f("\x89\xdd", 0x89ddu)  /* U+8CA8 CJK UNIFIED IDEOGRAPH-8CA8 */
#define SJISLIT_TABLE_販(f) f("\x94\xcc", 0x94ccu)  /* U+8CA9 CJK UNIFIED IDEOGRAPH-8CA9 */
#define SJISLIT_TABLE_貪(f) f("\xe6\xc3", 0xe6c3u)  /* U+8CAA CJK UNIFIED IDEOGRAPH-8CAA */
#define SJISLIT_TABLE_貫(f) f("\x8a\xd1", 0x8ad1u)  /* U+8CAB CJK UNIFIED IDEOGRAPH-8CAB */
#define SJISLIT_TABLE_責(f) f("\x90\xd3", 0x90d3u)  /* U+8CAC CJK UNIFIED IDEOGRAPH-8CAC */
#define SJISLIT_TABLE_貭(f) f("\xe6\xc2", 0xe6c2u)  /* U+8CAD CJK UNIFIED IDEOGRAPH-8CAD */
#define SJISLIT_TABLE_貮(f) f("\xe6\xc7", 0xe6c7u)  /* U+8CAE CJK UNIFIED IDEOGRAPH-8CAE */
#define SJISLIT_TABLE_貯(f) f("\x92\x99", 0x9299u)  /* U+8CAF CJK UNIFIED IDEOGRAPH-8CAF */
#define SJISLIT_TABLE_貰(f) f("\x96\xe1", 0x96e1u)  /* U+8CB0 CJK UNIFIED IDEOGRAPH-8CB0 */
#define SJISLIT_TABLE_貲(f) f("\xe6\xc5", 0xe6c5u)  /* U+8CB2 CJK UNIFIED IDEOGRAPH-8CB2 */
#define SJISLIT_TABLE_貳(f) f("\xe6\xc6", 0xe6c6u)  /* U+8CB3 CJK UNIFIED IDEOGRAPH-8CB3 */
#define SJISLIT_TABLE_貴(f) f("\x8b\x4d", 0x8b4du)  /* U+8CB4 CJK UNIFIED IDEOGRAPH-8CB4 */
#define SJISLIT_TABLE_貶(f) f("\xe6\xc8", 0xe6c8u)  /* U+8CB6 CJK UNIFIED IDEOGRAPH-8CB6 */
#define SJISLIT_TABLE_買(f) f("\x94\x83", 0x9483u)  /* U+8CB7 CJK UNIFIED IDEOGRAPH-8CB7 */
#define SJISLIT_TABLE_貸(f) f("\x91\xdd", 0x91ddu)  /* U+8CB8 CJK UNIFIED IDEOGRAPH-8CB8 */
#define SJISLIT_TABLE_費(f) f("\x94\xef", 0x94efu)  /* U+8CBB CJK UNIFIED IDEOGRAPH-8CBB */
#define SJISLIT_TABLE_貼(f) f("\x93\x5c", 0x935cu)  /* U+8CBC CJK UNIFIED IDEOGRAPH-8CBC */
#define SJISLIT_TABLE_貽(f) f("\xe6\xc4", 0xe6c4u)  /* U+8CBD CJK UNIFIED IDEOGRAPH-8CBD */
#define SJISLIT_TABLE_貿(f) f("\x96\x66", 0x9666u)  /* U+8CBF CJK UNIFIED IDEOGRAPH-8CBF */
#define SJISLIT_TABLE_賀(f) f("\x89\xea", 0x89eau)  /* U+8CC0 CJK UNIFIED IDEOGRAPH-8CC0 */
#define SJISLIT_TABLE_賁(f) f("\xe6\xca", 0xe6cau)  /* U+8CC1 CJK UNIFIED IDEOGRAPH-8CC1 */
#define SJISLIT_TABLE_賂(f) f("\x98\x47", 0x9847u)  /* U+8CC2 CJK UNIFIED IDEOGRAPH-8CC2 */
#define SJISLIT_TABLE_賃(f) f("\x92\xc0", 0x92c0u)  /* U+8CC3 CJK UNIFIED IDEOGRAPH-8CC3 */
#define SJISLIT_TABLE_賄(f) f("\x98\x64", 0x9864u)  /* U+8CC4 CJK UNIFIED IDEOGRAPH-8CC4 */
#define SJISLIT_TABLE_資(f) f("\x8e\x91", 0x8e91u)  /* U+8CC7 CJK UNIFIED IDEOGRAPH-8CC7 */
#define SJISLIT_TABLE_賈(f) f("\xe6\xc9", 0xe6c9u)  /* U+8CC8 CJK UNIFIED IDEOGRAPH-8CC8 */
#define SJISLIT_TABLE_賊(f) f("\x91\xaf", 0x91afu)  /* U+8CCA CJK UNIFIED IDEOGRAPH-8CCA */
#define SJISLIT_TABLE_賍(f) f("\xe6\xda", 0xe6dau)  /* U+8CCD CJK UNIFIED IDEOGRAPH-8CCD */
#define SJISLIT_TABLE_賎(f) f("\x91\x47", 0x9147u)  /* U+8CCE CJK UNIFIED IDEOGRAPH-8CCE */
#define SJISLIT_TABLE_賑(f) f("\x93\xf6", 0x93f6u)  /* U+8CD1 CJK UNIFIED IDEOGRAPH-8CD1 */
#define SJISLIT_TABLE_賓(f) f("\x95\x6f", 0x956fu)  /* U+8CD3 CJK UNIFIED IDEOGRAPH-8CD3 */
#define SJISLIT_TABLE_賚(f) f("\xe6\xcd", 0xe6cdu)  /* U+8CDA CJK UNIFIED IDEOGRAPH-8CDA */
#define SJISLIT_TABLE_賛(f) f("\x8e\x5e", 0x8e5eu)  /* U+8CDB CJK UNIFIED IDEOGRAPH-8CDB */
#define SJISLIT_TABLE_賜(f) f("\x8e\x92", 0x8e92u)  /* U+8CDC CJK UNIFIED IDEOGRAPH-8CDC */
#define SJISLIT_TABLE_賞(f) f("\x8f\xdc", 0x8fdcu)  /* U+8CDE CJK UNIFIED IDEOGRAPH-8CDE */
#define SJISLIT_TABLE_賠(f) f("\x94\x85", 0x9485u)  /* U+8CE0 CJK UNIFIED IDEOGRAPH-8CE0 */
#define SJISLIT_TABLE_賢(f) f("\x8c\xab", 0x8cabu)  /* U+8CE2 CJK UNIFIED IDEOGRAPH-8CE2 */
#define SJISLIT_TABLE_賣(f) f("\xe6\xcc", 0xe6ccu)  /* U+8CE3 CJK UNIFIED IDEOGRAPH-8CE3 */
#define SJISLIT_TABLE_賤(f) f("\xe6\xcb", 0xe6cbu)  /* U+8CE4 CJK UNIFIED IDEOGRAPH-8CE4 */
#define SJISLIT_TABLE_賦(f) f("\x95\x8a", 0x958au)  /* U+8CE6 CJK UNIFIED IDEOGRAPH-8CE6 */
#define SJISLIT_TABLE_質(f) f("\x8e\xbf", 0x8ebfu)  /* U+8CEA CJK UNIFIED IDEOGRAPH-8CEA */
#define SJISLIT_TABLE_賭(f) f("\x93\x71", 0x9371u)  /* U+8CED CJK UNIFIED IDEOGRAPH-8CED */
#define SJISLIT_TABLE_賰(f) f("\xee\x91", 0xee91u)  /* U+8CF0 CJK UNIFIED IDEOGRAPH-8CF0 */
#define SJISLIT_TABLE_賴(f) f("\xee\x92", 0xee92u)  /* U+8CF4 CJK UNIFIED IDEOGRAPH-8CF4 */
#define SJISLIT_TABLE_賺(f) f("\xe6\xcf", 0xe6cfu)  /* U+8CFA CJK UNIFIED IDEOGRAPH-8CFA */
#define SJISLIT_TABLE_賻(f) f("\xe6\xd0", 0xe6d0u)  /* U+8CFB CJK UNIFIED IDEOGRAPH-8CFB */
#define SJISLIT_TABLE_購(f) f("\x8d\x77", 0x8d77u)  /* U+8CFC CJK UNIFIED IDEOGRAPH-8CFC */
#define SJISLIT_TABLE_賽(f) f("\xe6\xce", 0xe6ceu)  /* U+8CFD CJK UNIFIED IDEOGRAPH-8CFD */
#define SJISLIT_TABLE_贄(f) f("\xe6\xd1", 0xe6d1u)  /* U+8D04 CJK UNIFIED IDEOGRAPH-8D04 */
#define SJISLIT_TABLE_贅(f) f("\xe6\xd2", 0xe6d2u)  /* U+8D05 CJK UNIFIED IDEOGRAPH-8D05 */
#define SJISLIT_TABLE_贇(f) f("\xe6\xd4", 0xe6d4u)  /* U+8D07 CJK UNIFIED IDEOGRAPH-8D07 */
#define SJISLIT_TABLE_贈(f) f("\x91\xa1", 0x91a1u)  /* U+8D08 CJK UNIFIED IDEOGRAPH-8D08 */
#define SJISLIT_TABLE_贊(f) f("\xe6\xd3", 0xe6d3u)  /* U+8D0A CJK UNIFIED IDEOGRAPH-8D0A */
#define SJISLIT_TABLE_贋(f) f("\x8a\xe4", 0x8ae4u)  /* U+8D0B CJK UNIFIED IDEOGRAPH-8D0B */
#define SJISLIT_TABLE_贍(f) f("\xe6\xd6", 0xe6d6u)  /* U+8D0D CJK UNIFIED IDEOGRAPH-8D0D */
#define SJISLIT_TABLE_贏(f) f("\xe6\xd5", 0xe6d5u)  /* U+8D0F CJK UNIFIED IDEOGRAPH-8D0F */
#define SJISLIT_TABLE_贐(f) f("\xe6\xd7", 0xe6d7u)  /* U+8D10 CJK UNIFIED IDEOGRAPH-8D10 */
#define SJISLIT_TABLE_贒(f) f("\xee\x93", 0xee93u)  /* U+8D12 CJK UNIFIED IDEOGRAPH-8D12 */
#define SJISLIT_TABLE_贓(f) f("\xe6\xd9", 0xe6d9u)  /* U+8D13 CJK UNIFIED IDEOGRAPH-8D13 */
#define SJISLIT_TABLE_贔(f) f("\xe6\xdb", 0xe6dbu)  /* U+8D14 CJK UNIFIED IDEOGRAPH-8D14 */
#define SJISLIT_TABLE_贖(f) f("\xe6\xdc", 0xe6dcu)  /* U+8D16 CJK UNIFIED IDEOGRAPH-8D16 */
#define SJISLIT_TABLE_赤(f) f("\x90\xd4", 0x90d4u)  /* U+8D64 CJK UNIFIED IDEOGRAPH-8D64 */
#define SJISLIT_TABLE_赦(f) f("\x8e\xcd", 0x8ecdu)  /* U+8D66 CJK UNIFIED IDEOGRAPH-8D66 */
#define SJISLIT_TABLE_赧(f) f("\xe6\xdd", 0xe6ddu)  /* U+8D67 CJK UNIFIED IDEOGRAPH-8D67 */
#define SJISLIT_TABLE_赫(f) f("\x8a\x71", 0x8a71u)  /* U+8D6B CJK UNIFIED IDEOGRAPH-8D6B */
#define SJISLIT_TABLE_赭(f) f("\xe6\xde", 0xe6deu)  /* U+8D6D CJK UNIFIED IDEOGRAPH-8D6D */
#define SJISLIT_TABLE_走(f) f("\x91\x96", 0x9196u)  /* U+8D70 CJK UNIFIED IDEOGRAPH-8D70 */
#define SJISLIT_TABLE_赱(f) f("\xe6\xdf", 0xe6dfu)  /* U+8D71 CJK UNIFIED IDEOGRAPH-8D71 */
#define SJISLIT_TABLE_赳(f) f("\xe6\xe0", 0xe6e0u)  /* U+8D73 CJK UNIFIED IDEOGRAPH-8D73 */
#define SJISLIT_TABLE_赴(f) f("\x95\x8b", 0x958bu)  /* U+8D74 CJK UNIFIED IDEOGRAPH-8D74 */
#define SJISLIT_TABLE_赶(f) f("\xee\x94", 0xee94u)  /* U+8D76 CJK UNIFIED IDEOGRAPH-8D76 */
#define SJISLIT_TABLE_起(f) f("\x8b\x4e", 0x8b4eu)  /* U+8D77 CJK UNIFIED IDEOGRAPH-8D77 */
#define SJISLIT_TABLE_趁(f) f("\xe6\xe1", 0xe6e1u)  /* U+8D81 CJK UNIFIED IDEOGRAPH-8D81 */
#define SJISLIT_TABLE_超(f) f("\x92\xb4", 0x92b4u)  /* U+8D85 CJK UNIFIED IDEOGRAPH-8D85 */
#define SJISLIT_TABLE_越(f) f("\x89\x7a", 0x897au)  /* U+8D8A CJK UNIFIED IDEOGRAPH-8D8A */
#define SJISLIT_TABLE_趙(f) f("\xe6\xe2", 0xe6e2u)  /* U+8D99 CJK UNIFIED IDEOGRAPH-8D99 */
#define SJISLIT_TABLE_趣(f) f("\x8e\xef", 0x8eefu)  /* U+8DA3 CJK UNIFIED IDEOGRAPH-8DA3 */
#define SJISLIT_TABLE_趨(f) f("\x90\x96", 0x9096u)  /* U+8DA8 CJK UNIFIED IDEOGRAPH-8DA8 */
#define SJISLIT_TABLE_足(f) f("\x91\xab", 0x91abu)  /* U+8DB3 CJK UNIFIED IDEOGRAPH-8DB3 */
#define SJISLIT_TABLE_趺(f) f("\xe6\xe5", 0xe6e5u)  /* U+8DBA CJK UNIFIED IDEOGRAPH-8DBA */
#define SJISLIT_TABLE_趾(f) f("\xe6\xe4", 0xe6e4u)  /* U+8DBE CJK UNIFIED IDEOGRAPH-8DBE */
#define SJISLIT_TABLE_跂(f) f("\xe6\xe3", 0xe6e3u)  /* U+8DC2 CJK UNIFIED IDEOGRAPH-8DC2 */
#define SJISLIT_TABLE_跋(f) f("\xe6\xeb", 0xe6ebu)  /* U+8DCB CJK UNIFIED IDEOGRAPH-8DCB */
#define SJISLIT_TABLE_跌(f) f("\xe6\xe9", 0xe6e9u)  /* U+8DCC CJK UNIFIED IDEOGRAPH-8DCC */
#define SJISLIT_TABLE_跏(f) f("\xe6\xe6", 0xe6e6u)  /* U+8DCF CJK UNIFIED IDEOGRAPH-8DCF */
#define SJISLIT_TABLE_跖(f) f("\xe6\xe8", 0xe6e8u)  /* U+8DD6 CJK UNIFIED IDEOGRAPH-8DD6 */
#define SJISLIT_TABLE_跚(f) f("\xe6\xe7", 0xe6e7u)  /* U+8DDA CJK UNIFIED IDEOGRAPH-8DDA */
#define SJISLIT_TABLE_跛(f) f("\xe6\xea", 0xe6eau)  /* U+8DDB CJK UNIFIED IDEOGRAPH-8DDB */
#define SJISLIT_TABLE_距(f) f("\x8b\x97", 0x8b97u)  /* U+8DDD CJK UNIFIED IDEOGRAPH-8DDD */
#define SJISLIT_TABLE_跟(f) f("\xe6\xee", 0xe6eeu)  /* U+8DDF CJK UNIFIED IDEOGRAPH-8DDF */
#define SJISLIT_TABLE_跡(f) f("\x90\xd5", 0x90d5u)  /* U+8DE1 CJK UNIFIED IDEOGRAPH-8DE1 */
#define SJISLIT_TABLE_跣(f) f("\xe6\xef", 0xe6efu)  /* U+8DE3 CJK UNIFIED IDEOGRAPH-8DE3 */
#define SJISLIT_TABLE_跨(f) f("\x8c\xd7", 0x8cd7u)  /* U+8DE8 CJK UNIFIED IDEOGRAPH-8DE8 */
#define SJISLIT_TABLE_跪(f) f("\xe6\xec", 0xe6ecu)  /* U+8DEA CJK UNIFIED IDEOGRAPH-8DEA */
#define SJISLIT_TABLE_跫(f) f("\xe6\xed", 0xe6edu)  /* U+8DEB CJK UNIFIED IDEOGRAPH-8DEB */
#define SJISLIT_TABLE_路(f) f("\x98\x48", 0x9848u)  /* U+8DEF CJK UNIFIED IDEOGRAPH-8DEF */
#define SJISLIT_TABLE_跳(f) f("\x92\xb5", 0x92b5u)  /* U+8DF3 CJK UNIFIED IDEOGRAPH-8DF3 */
#define SJISLIT_TABLE_践(f) f("\x91\x48", 0x9148u)  /* U+8DF5 CJK UNIFIED IDEOGRAPH-8DF5 */
#define SJISLIT_TABLE_跼(f) f("\xe6\xf0", 0xe6f0u)  /* U+8DFC CJK UNIFIED IDEOGRAPH-8DFC */
#define SJISLIT_TABLE_跿(f) f("\xe6\xf3", 0xe6f3u)  /* U+8DFF CJK UNIFIED IDEOGRAPH-8DFF */
#define SJISLIT_TABLE_踈(f) f("\xe6\xf1", 0xe6f1u)  /* U+8E08 CJK UNIFIED IDEOGRAPH-8E08 */
#define SJISLIT_TABLE_踉(f) f("\xe6\xf2", 0xe6f2u)  /* U+8E09 CJK UNIFIED IDEOGRAPH-8E09 */
#define SJISLIT_TABLE_踊(f) f("\x97\x78", 0x9778u)  /* U+8E0A CJK UNIFIED IDEOGRAPH-8E0A */
#define SJISLIT_TABLE_踏(f) f("\x93\xa5", 0x93a5u)  /* U+8E0F CJK UNIFIED IDEOGRAPH-8E0F */
#define SJISLIT_TABLE_踐(f) f("\xe6\xf6", 0xe6f6u)  /* U+8E10 CJK UNIFIED IDEOGRAPH-8E10 */
#define SJISLIT_TABLE_踝(f) f("\xe6\xf4", 0xe6f4u)  /* U+8E1D CJK UNIFIED IDEOGRAPH-8E1D */
#define SJISLIT_TABLE_踞(f) f("\xe6\xf5", 0xe6f5u)  /* U+8E1E CJK UNIFIED IDEOGRAPH-8E1E */
#define SJISLIT_TABLE_踟(f) f("\xe6\xf7", 0xe6f7u)  /* U+8E1F CJK UNIFIED IDEOGRAPH-8E1F */
#define SJISLIT_TABLE_踪(f) f("\xe7\x48", 0xe748u)  /* U+8E2A CJK UNIFIED IDEOGRAPH-8E2A */
#define SJISLIT_TABLE_踰(f) f("\xe6\xfa", 0xe6fau)  /* U+8E30 CJK UNIFIED IDEOGRAPH-8E30 */
#define SJISLIT_TABLE_踴(f) f("\xe6\xfb", 0xe6fbu)  /* U+8E34 CJK UNIFIED IDEOGRAPH-8E34 */
#define SJISLIT_TABLE_踵(f) f("\xe6\xf9", 0xe6f9u)  /* U+8E35 CJK UNIFIED IDEOGRAPH-8E35 */
#define SJISLIT_TABLE_蹂(f) f("\xe6\xf8", 0xe6f8u)  /* U+8E42 CJK UNIFIED IDEOGRAPH-8E42 */
#define SJISLIT_TABLE_蹄(f) f("\x92\xfb", 0x92fbu)  /* U+8E44 CJK UNIFIED IDEOGRAPH-8E44 */
#define SJISLIT_TABLE_蹇(f) f("\xe7\x40", 0xe740u)  /* U+8E47 CJK UNIFIED IDEOGRAPH-8E47 */
#define SJISLIT_TABLE_蹈(f) f("\xe7\x44", 0xe744u)  /* U+8E48 CJK UNIFIED IDEOGRAPH-8E48 */
#define SJISLIT_TABLE_蹉(f) f("\xe7\x41", 0xe741u)  /* U+8E49 CJK UNIFIED IDEOGRAPH-8E49 */
#define SJISLIT_TABLE_蹊(f) f("\xe6\xfc", 0xe6fcu)  /* U+8E4A CJK UNIFIED IDEOGRAPH-8E4A */
#define SJISLIT_TABLE_蹌(f) f("\xe7\x42", 0xe742u)  /* U+8E4C CJK UNIFIED IDEOGRAPH-8E4C */
#define SJISLIT_TABLE_蹐(f) f("\xe7\x43", 0xe743u)  /* U+8E50 CJK UNIFIED IDEOGRAPH-8E50 */
#define SJISLIT_TABLE_蹕(f) f("\xe7\x4a", 0xe74au)  /* U+8E55 CJK UNIFIED IDEOGRAPH-8E55 */
#define SJISLIT_TABLE_蹙(f) f("\xe7\x45", 0xe745u)  /* U+8E59 CJK UNIFIED IDEOGRAPH-8E59 */
#define SJISLIT_TABLE_蹟(f) f("\x90\xd6", 0x90d6u)  /* U+8E5F CJK UNIFIED IDEOGRAPH-8E5F */
#define SJISLIT_TABLE_蹠(f) f("\xe7\x47", 0xe747u)  /* U+8E60 CJK UNIFIED IDEOGRAPH-8E60 */
#define SJISLIT_TABLE_蹣(f) f("\xe7\x49", 0xe749u)  /* U+8E63 CJK UNIFIED IDEOGRAPH-8E63 */
#define SJISLIT_TABLE_蹤(f) f("\xe7\x46", 0xe746u)  /* U+8E64 CJK UNIFIED IDEOGRAPH-8E64 */
#define SJISLIT_TABLE_蹲(f) f("\xe7\x4c", 0xe74cu)  /* U+8E72 CJK UNIFIED IDEOGRAPH-8E72 */
#define SJISLIT_TABLE_蹴(f) f("\x8f\x52", 0x8f52u)  /* U+8E74 CJK UNIFIED IDEOGRAPH-8E74 */
#define SJISLIT_TABLE_蹶(f) f("\xe7\x4b", 0xe74bu)  /* U+8E76 CJK UNIFIED IDEOGRAPH-8E76 */
#define SJISLIT_TABLE_蹼(f) f("\xe7\x4d", 0xe74du)  /* U+8E7C CJK UNIFIED IDEOGRAPH-8E7C */
#define SJISLIT_TABLE_躁(f) f("\xe7\x4e", 0xe74eu)  /* U+8E81 CJK UNIFIED IDEOGRAPH-8E81 */
#define SJISLIT_TABLE_躄(f) f("\xe7\x51", 0xe751u)  /* U+8E84 CJK UNIFIED IDEOGRAPH-8E84 */
#define SJISLIT_TABLE_躅(f) f("\xe7\x50", 0xe750u)  /* U+8E85 CJK UNIFIED IDEOGRAPH-8E85 */
#define SJISLIT_TABLE_躇(f) f("\xe7\x4f", 0xe74fu)  /* U+8E87 CJK UNIFIED IDEOGRAPH-8E87 */
#define SJISLIT_TABLE_躊(f) f("\xe7\x53", 0xe753u)  /* U+8E8A CJK UNIFIED IDEOGRAPH-8E8A */
#define SJISLIT_TABLE_躋(f) f("\xe7\x52", 0xe752u)  /* U+8E8B CJK UNIFIED IDEOGRAPH-8E8B */
#define SJISLIT_TABLE_躍(f) f("\x96\xf4", 0x96f4u)  /* U+8E8D CJK UNIFIED IDEOGRAPH-8E8D */
#define SJISLIT_TABLE_躑(f) f("\xe7\x55", 0xe755u)  /* U+8E91 CJK UNIFIED IDEOGRAPH-8E91 */
#define SJISLIT_TABLE_躓(f) f("\xe7\x54", 0xe754u)  /* U+8E93 CJK UNIFIED IDEOGRAPH-8E93 */
#define SJISLIT_TABLE_躔(f) f("\xe7\x56", 0xe756u)  /* U+8E94 CJK UNIFIED IDEOGRAPH-8E94 */
#define SJISLIT_TABLE_躙(f) f("\xe7\x57", 0xe757u)  /* U+8E99 CJK UNIFIED IDEOGRAPH-8E99 */
#define SJISLIT_TABLE_躡(f) f("\xe7\x59", 0xe759u)  /* U+8EA1 CJK UNIFIED IDEOGRAPH-8EA1 */
#define SJISLIT_TABLE_躪(f) f("\xe7\x58", 0xe758u)  /* U+8EAA CJK UNIFIED IDEOGRAPH-8EAA */
#define SJISLIT_TABLE_身(f) f("\x90\x67", 0x9067u)  /* U+8EAB CJK UNIFIED IDEOGRAPH-8EAB */
#define SJISLIT_TABLE_躬(f) f("\xe7\x5a", 0xe75au)  /* U+8EAC CJK UNIFIED IDEOGRAPH-8EAC */
#define SJISLIT_TABLE_躯(f) f("\x8b\xeb", 0x8bebu)  /* U+8EAF CJK UNIFIED IDEOGRAPH-8EAF */
#define SJISLIT_TABLE_躰(f) f("\xe7\x5b", 0xe75bu)  /* U+8EB0 CJK UNIFIED IDEOGRAPH-8EB0 */
#define SJISLIT_TABLE_躱(f) f("\xe7\x5d", 0xe75du)  /* U+8EB1 CJK UNIFIED IDEOGRAPH-8EB1 */
#define SJISLIT_TABLE_躾(f) f("\xe7\x5e", 0xe75eu)  /* U+8EBE CJK UNIFIED IDEOGRAPH-8EBE */
#define SJISLIT_TABLE_軅(f) f("\xe7\x5f", 0xe75fu)  /* U+8EC5 CJK UNIFIED IDEOGRAPH-8EC5 */
#define SJISLIT_TABLE_軆(f) f("\xe7\x5c", 0xe75cu)  /* U+8EC6 CJK UNIFIED IDEOGRAPH-8EC6 */
#define SJISLIT_TABLE_軈(f) f("\xe7\x60", 0xe760u)  /* U+8EC8 CJK UNIFIED IDEOGRAPH-8EC8 */
#define SJISLIT_TABLE_車(f) f("\x8e\xd4", 0x8ed4u)  /* U+8ECA CJK UNIFIED IDEOGRAPH-8ECA */
#define SJISLIT_TABLE_軋(f) f("\xe7\x61", 0xe761u)  /* U+8ECB CJK UNIFIED IDEOGRAPH-8ECB */
#define SJISLIT_TABLE_軌(f) f("\x8b\x4f", 0x8b4fu)  /* U+8ECC CJK UNIFIED IDEOGRAPH-8ECC */
#define SJISLIT_TABLE_軍(f) f("\x8c\x52", 0x8c52u)  /* U+8ECD CJK UNIFIED IDEOGRAPH-8ECD */
#define SJISLIT_TABLE_軏(f) f("\xee\x96", 0xee96u)  /* U+8ECF CJK UNIFIED IDEOGRAPH-8ECF */
#define SJISLIT_TABLE_軒(f) f("\x8c\xac", 0x8cacu)  /* U+8ED2 CJK UNIFIED IDEOGRAPH-8ED2 */
#define SJISLIT_TABLE_軛(f) f("\xe7\x62", 0xe762u)  /* U+8EDB CJK UNIFIED IDEOGRAPH-8EDB */
#define SJISLIT_TABLE_軟(f) f("\x93\xee", 0x93eeu)  /* U+8EDF CJK UNIFIED IDEOGRAPH-8EDF */
#define SJISLIT_TABLE_転(f) f("\x93\x5d", 0x935du)  /* U+8EE2 CJK UNIFIED IDEOGRAPH-8EE2 */
#define SJISLIT_TABLE_軣(f) f("\xe7\x63", 0xe763u)  /* U+8EE3 CJK UNIFIED IDEOGRAPH-8EE3 */
#define SJISLIT_TABLE_軫(f) f("\xe7\x66", 0xe766u)  /* U+8EEB CJK UNIFIED IDEOGRAPH-8EEB */
#define SJISLIT_TABLE_軸(f) f("\x8e\xb2", 0x8eb2u)  /* U+8EF8 CJK UNIFIED IDEOGRAPH-8EF8 */
#define SJISLIT_TABLE_軻(f) f("\xe7\x65", 0xe765u)  /* U+8EFB CJK UNIFIED IDEOGRAPH-8EFB */
#define SJISLIT_TABLE_軼(f) f("\xe7\x64", 0xe764u)  /* U+8EFC CJK UNIFIED IDEOGRAPH-8EFC */
#define SJISLIT_TABLE_軽(f) f("\x8c\x79", 0x8c79u)  /* U+8EFD CJK UNIFIED IDEOGRAPH-8EFD */
#define SJISLIT_TABLE_軾(f) f("\xe7\x67", 0xe767u)  /* U+8EFE CJK UNIFIED IDEOGRAPH-8EFE */
#define SJISLIT_TABLE_較(f) f("\x8a\x72", 0x8a72u)  /* U+8F03 CJK UNIFIED IDEOGRAPH-8F03 */
#define SJISLIT_TABLE_輅(f) f("\xe7\x69", 0xe769u)  /* U+8F05 CJK UNIFIED IDEOGRAPH-8F05 */
#define SJISLIT_TABLE_載(f) f("\x8d\xda", 0x8ddau)  /* U+8F09 CJK UNIFIED IDEOGRAPH-8F09 */
#define SJISLIT_TABLE_輊(f) f("\xe7\x68", 0xe768u)  /* U+8F0A CJK UNIFIED IDEOGRAPH-8F0A */
#define SJISLIT_TABLE_輌(f) f("\xe7\x71", 0xe771u)  /* U+8F0C CJK UNIFIED IDEOGRAPH-8F0C */
#define SJISLIT_TABLE_輒(f) f("\xe7\x6b", 0xe76bu)  /* U+8F12 CJK UNIFIED IDEOGRAPH-8F12 */
#define SJISLIT_TABLE_輓(f) f("\xe7\x6d", 0xe76du)  /* U+8F13 CJK UNIFIED IDEOGRAPH-8F13 */
#define SJISLIT_TABLE_輔(f) f("\x95\xe3", 0x95e3u)  /* U+8F14 CJK UNIFIED IDEOGRAPH-8F14 */
#define SJISLIT_TABLE_輕(f) f("\xe7\x6a", 0xe76au)  /* U+8F15 CJK UNIFIED IDEOGRAPH-8F15 */
#define SJISLIT_TABLE_輙(f) f("\xe7\x6c", 0xe76cu)  /* U+8F19 CJK UNIFIED IDEOGRAPH-8F19 */
#define SJISLIT_TABLE_輛(f) f("\xe7\x70", 0xe770u)  /* U+8F1B CJK UNIFIED IDEOGRAPH-8F1B */
#define SJISLIT_TABLE_輜(f) f("\xe7\x6e", 0xe76eu)  /* U+8F1C CJK UNIFIED IDEOGRAPH-8F1C */
#define SJISLIT_TABLE_輝(f) f("\x8b\x50", 0x8b50u)  /* U+8F1D CJK UNIFIED IDEOGRAPH-8F1D */
#define SJISLIT_TABLE_輟(f) f("\xe7\x6f", 0xe76fu)  /* U+8F1F CJK UNIFIED IDEOGRAPH-8F1F */
#define SJISLIT_TABLE_輦(f) f("\xe7\x72", 0xe772u)  /* U+8F26 CJK UNIFIED IDEOGRAPH-8F26 */
#define SJISLIT_TABLE_輩(f) f("\x94\x79", 0x9479u)  /* U+8F29 CJK UNIFIED IDEOGRAPH-8F29 */
#define SJISLIT_TABLE_輪(f) f("\x97\xd6", 0x97d6u)  /* U+8F2A CJK UNIFIED IDEOGRAPH-8F2A */
#define SJISLIT_TABLE_輯(f) f("\x8f\x53", 0x8f53u)  /* U+8F2F CJK UNIFIED IDEOGRAPH-8F2F */
#define SJISLIT_TABLE_輳(f) f("\xe7\x73", 0xe773u)  /* U+8F33 CJK UNIFIED IDEOGRAPH-8F33 */
#define SJISLIT_TABLE_輸(f) f("\x97\x41", 0x9741u)  /* U+8F38 CJK UNIFIED IDEOGRAPH-8F38 */
#define SJISLIT_TABLE_輹(f) f("\xe7\x75", 0xe775u)  /* U+8F39 CJK UNIFIED IDEOGRAPH-8F39 */
#define SJISLIT_TABLE_輻(f) f("\xe7\x74", 0xe774u)  /* U+8F3B CJK UNIFIED IDEOGRAPH-8F3B */
#define SJISLIT_TABLE_輾(f) f("\xe7\x78", 0xe778u)  /* U+8F3E CJK UNIFIED IDEOGRAPH-8F3E */
#define SJISLIT_TABLE_輿(f) f("\x97\x60", 0x9760u)  /* U+8F3F CJK UNIFIED IDEOGRAPH-8F3F */
#define SJISLIT_TABLE_轂(f) f("\xe7\x77", 0xe777u)  /* U+8F42 CJK UNIFIED IDEOGRAPH-8F42 */
#define SJISLIT_TABLE_轄(f) f("\x8a\x8d", 0x8a8du)  /* U+8F44 CJK UNIFIED IDEOGRAPH-8F44 */
#define SJISLIT_TABLE_轅(f) f("\xe7\x76", 0xe776u)  /* U+8F45 CJK UNIFIED IDEOGRAPH-8F45 */
#define SJISLIT_TABLE_轆(f) f("\xe7\x7b", 0xe77bu)  /* U+8F46 CJK UNIFIED IDEOGRAPH-8F46 */
#define SJISLIT_TABLE_轉(f) f("\xe7\x7a", 0xe77au)  /* U+8F49 CJK UNIFIED IDEOGRAPH-8F49 */
#define SJISLIT_TABLE_轌(f) f("\xe7\x79", 0xe779u)  /* U+8F4C CJK UNIFIED IDEOGRAPH-8F4C */
#define SJISLIT_TABLE_轍(f) f("\x93\x51", 0x9351u)  /* U+8F4D CJK UNIFIED IDEOGRAPH-8F4D */
#define SJISLIT_TABLE_轎(f) f("\xe7\x7c", 0xe77cu)  /* U+8F4E CJK UNIFIED IDEOGRAPH-8F4E */
#define SJISLIT_TABLE_轗(f) f("\xe7\x7d", 0xe77du)  /* U+8F57 CJK UNIFIED IDEOGRAPH-8F57 */
#define SJISLIT_TABLE_轜(f) f("\xe7\x7e", 0xe77eu)  /* U+8F5C CJK UNIFIED IDEOGRAPH-8F5C */
#define SJISLIT_TABLE_轟(f) f("\x8d\x8c", 0x8d8cu)  /* U+8F5F CJK UNIFIED IDEOGRAPH-8F5F */
#define SJISLIT_TABLE_轡(f) f("\x8c\x44", 0x8c44u)  /* U+8F61 CJK UNIFIED IDEOGRAPH-8F61 */
#define SJISLIT_TABLE_轢(f) f("\xe7\x80", 0xe780u)  /* U+8F62 CJK UNIFIED IDEOGRAPH-8F62 */
#define SJISLIT_TABLE_轣(f) f("\xe7\x81", 0xe781u)  /* U+8F63 CJK UNIFIED IDEOGRAPH-8F63 */
#define SJISLIT_TABLE_轤(f) f("\xe7\x82", 0xe782u)  /* U+8F64 CJK UNIFIED IDEOGRAPH-8F64 */
#define SJISLIT_TABLE_辛(f) f("\x90\x68", 0x9068u)  /* U+8F9B CJK UNIFIED IDEOGRAPH-8F9B */
#define SJISLIT_TABLE_辜(f) f("\xe7\x83", 0xe783u)  /* U+8F9C CJK UNIFIED IDEOGRAPH-8F9C */
#define SJISLIT_TABLE_辞(f) f("\x8e\xab", 0x8eabu)  /* U+8F9E CJK UNIFIED IDEOGRAPH-8F9E */
#define SJISLIT_TABLE_辟(f) f("\xe7\x84", 0xe784u)  /* U+8F9F CJK UNIFIED IDEOGRAPH-8F9F */
#define SJISLIT_TABLE_辣(f) f("\xe7\x85", 0xe785u)  /* U+8FA3 CJK UNIFIED IDEOGRAPH-8FA3 */
#define SJISLIT_TABLE_辧(f) f("\x99\x9f", 0x999fu)  /* U+8FA7 CJK UNIFIED IDEOGRAPH-8FA7 */
#define SJISLIT_TABLE_辨(f) f("\x99\x9e", 0x999eu)  /* U+8FA8 CJK UNIFIED IDEOGRAPH-8FA8 */
#define SJISLIT_TABLE_辭(f) f("\xe7\x86", 0xe786u)  /* U+8FAD CJK UNIFIED IDEOGRAPH-8FAD */
#define SJISLIT_TABLE_辮(f) f("\xe3\x90", 0xe390u)  /* U+8FAE CJK UNIFIED IDEOGRAPH-8FAE */
#define SJISLIT_TABLE_辯(f) f("\xe7\x87", 0xe787u)  /* U+8FAF CJK UNIFIED IDEOGRAPH-8FAF */
#define SJISLIT_TABLE_辰(f) f("\x92\x43", 0x9243u)  /* U+8FB0 CJK UNIFIED IDEOGRAPH-8FB0 */
#define SJISLIT_TABLE_辱(f) f("\x90\x4a", 0x904au)  /* U+8FB1 CJK UNIFIED IDEOGRAPH-8FB1 */
#define SJISLIT_TABLE_農(f) f("\x94\x5f", 0x945fu)  /* U+8FB2 CJK UNIFIED IDEOGRAPH-8FB2 */
#define SJISLIT_TABLE_辷(f) f("\xe7\x88", 0xe788u)  /* U+8FB7 CJK UNIFIED IDEOGRAPH-8FB7 */
#define SJISLIT_TABLE_辺(f) f("\x95\xd3", 0x95d3u)  /* U+8FBA CJK UNIFIED IDEOGRAPH-8FBA */
#define SJISLIT_TABLE_辻(f) f("\x92\xd2", 0x92d2u)  /* U+8FBB CJK UNIFIED IDEOGRAPH-8FBB */
#define SJISLIT_TABLE_込(f) f("\x8d\x9e", 0x8d9eu)  /* U+8FBC CJK UNIFIED IDEOGRAPH-8FBC */
#define SJISLIT_TABLE_辿(f) f("\x92\x48", 0x9248u)  /* U+8FBF CJK UNIFIED IDEOGRAPH-8FBF */
#define SJISLIT_TABLE_迂(f) f("\x89\x49", 0x8949u)  /* U+8FC2 CJK UNIFIED IDEOGRAPH-8FC2 */
#define SJISLIT_TABLE_迄(f) f("\x96\x98", 0x9698u)  /* U+8FC4 CJK UNIFIED IDEOGRAPH-8FC4 */
#define SJISLIT_TABLE_迅(f) f("\x90\x76", 0x9076u)  /* U+8FC5 CJK UNIFIED IDEOGRAPH-8FC5 */
#define SJISLIT_TABLE_迎(f) f("\x8c\x7d", 0x8c7du)  /* U+8FCE CJK UNIFIED IDEOGRAPH-8FCE */
#define SJISLIT_TABLE_近(f) f("\x8b\xdf", 0x8bdfu)  /* U+8FD1 CJK UNIFIED IDEOGRAPH-8FD1 */
#define SJISLIT_TABLE_返(f) f("\x95\xd4", 0x95d4u)  /* U+8FD4 CJK UNIFIED IDEOGRAPH-8FD4 */
#define SJISLIT_TABLE_迚(f) f("\xe7\x89", 0xe789u)  /* U+8FDA CJK UNIFIED IDEOGRAPH-8FDA */
#define SJISLIT_TABLE_迢(f) f("\xe7\x8b", 0xe78bu)  /* U+8FE2 CJK UNIFIED IDEOGRAPH-8FE2 */
#define SJISLIT_TABLE_迥(f) f("\xe7\x8a", 0xe78au)  /* U+8FE5 CJK UNIFIED IDEOGRAPH-8FE5 */
#define SJISLIT_TABLE_迦(f) f("\x89\xde", 0x89deu)  /* U+8FE6 CJK UNIFIED IDEOGRAPH-8FE6 */
#define SJISLIT_TABLE_迩(f) f("\x93\xf4", 0x93f4u)  /* U+8FE9 CJK UNIFIED IDEOGRAPH-8FE9 */
#define SJISLIT_TABLE_迪(f) f("\xe7\x8c", 0xe78cu)  /* U+8FEA CJK UNIFIED IDEOGRAPH-8FEA */
#define SJISLIT_TABLE_迫(f) f("\x94\x97", 0x9497u)  /* U+8FEB CJK UNIFIED IDEOGRAPH-8FEB */
#define SJISLIT_TABLE_迭(f) f("\x93\x52", 0x9352u)  /* U+8FED CJK UNIFIED IDEOGRAPH-8FED */
#define SJISLIT_TABLE_迯(f) f("\xe7\x8d", 0xe78du)  /* U+8FEF CJK UNIFIED IDEOGRAPH-8FEF */
#define SJISLIT_TABLE_述(f) f("\x8f\x71", 0x8f71u)  /* U+8FF0 CJK UNIFIED IDEOGRAPH-8FF0 */
#define SJISLIT_TABLE_迴(f) f("\xe7\x8f", 0xe78fu)  /* U+8FF4 CJK UNIFIED IDEOGRAPH-8FF4 */
#define SJISLIT_TABLE_迷(f) f("\x96\xc0", 0x96c0u)  /* U+8FF7 CJK UNIFIED IDEOGRAPH-8FF7 */
#define SJISLIT_TABLE_迸(f) f("\xe7\x9e", 0xe79eu)  /* U+8FF8 CJK UNIFIED IDEOGRAPH-8FF8 */
#define SJISLIT_TABLE_迹(f) f("\xe7\x91", 0xe791u)  /* U+8FF9 CJK UNIFIED IDEOGRAPH-8FF9 */
#define SJISLIT_TABLE_迺(f) f("\xe7\x92", 0xe792u)  /* U+8FFA CJK UNIFIED IDEOGRAPH-8FFA */
#define SJISLIT_TABLE_追(f) f("\x92\xc7", 0x92c7u)  /* U+8FFD CJK UNIFIED IDEOGRAPH-8FFD */
#define SJISLIT_TABLE_退(f) f("\x91\xde", 0x91deu)  /* U+9000 CJK UNIFIED IDEOGRAPH-9000 */
#define SJISLIT_TABLE_送(f) f("\x91\x97", 0x9197u)  /* U+9001 CJK UNIFIED IDEOGRAPH-9001 */
#define SJISLIT_TABLE_逃(f) f("\x93\xa6", 0x93a6u)  /* U+9003 CJK UNIFIED IDEOGRAPH-9003 */
#define SJISLIT_TABLE_逅(f) f("\xe7\x90", 0xe790u)  /* U+9005 CJK UNIFIED IDEOGRAPH-9005 */
#define SJISLIT_TABLE_逆(f) f("\x8b\x74", 0x8b74u)  /* U+9006 CJK UNIFIED IDEOGRAPH-9006 */
#define SJISLIT_TABLE_逋(f) f("\xe7\x99", 0xe799u)  /* U+900B CJK UNIFIED IDEOGRAPH-900B */
#define SJISLIT_TABLE_逍(f) f("\xe7\x96", 0xe796u)  /* U+900D CJK UNIFIED IDEOGRAPH-900D */
#define SJISLIT_TABLE_逎(f) f("\xe7\xa3", 0xe7a3u)  /* U+900E CJK UNIFIED IDEOGRAPH-900E */
#define SJISLIT_TABLE_透(f) f("\x93\xa7", 0x93a7u)  /* U+900F CJK UNIFIED IDEOGRAPH-900F */
#define SJISLIT_TABLE_逐(f) f("\x92\x80", 0x9280u)  /* U+9010 CJK UNIFIED IDEOGRAPH-9010 */
#define SJISLIT_TABLE_逑(f) f("\xe7\x93", 0xe793u)  /* U+9011 CJK UNIFIED IDEOGRAPH-9011 */
#define SJISLIT_TABLE_逓(f) f("\x92\xfc", 0x92fcu)  /* U+9013 CJK UNIFIED IDEOGRAPH-9013 */
#define SJISLIT_TABLE_途(f) f("\x93\x72", 0x9372u)  /* U+9014 CJK UNIFIED IDEOGRAPH-9014 */
#define SJISLIT_TABLE_逕(f) f("\xe7\x94", 0xe794u)  /* U+9015 CJK UNIFIED IDEOGRAPH-9015 */
#define SJISLIT_TABLE_逖(f) f("\xe7\x98", 0xe798u)  /* U+9016 CJK UNIFIED IDEOGRAPH-9016 */
#define SJISLIT_TABLE_逗(f) f("\x90\x80", 0x9080u)  /* U+9017 CJK UNIFIED IDEOGRAPH-9017 */
#define SJISLIT_TABLE_這(f) f("\x94\x87", 0x9487u)  /* U+9019 CJK UNIFIED IDEOGRAPH-9019 */
#define SJISLIT_TABLE_通(f) f("\x92\xca", 0x92cau)  /* U+901A CJK UNIFIED IDEOGRAPH-901A */
#define SJISLIT_TABLE_逝(f) f("\x90\xc0", 0x90c0u)  /* U+901D CJK UNIFIED IDEOGRAPH-901D */
#define SJISLIT_TABLE_逞(f) f("\xe7\x97", 0xe797u)  /* U+901E CJK UNIFIED IDEOGRAPH-901E */
#define SJISLIT_TABLE_速(f) f("\x91\xac", 0x91acu)  /* U+901F CJK UNIFIED IDEOGRAPH-901F */
#define SJISLIT_TABLE_造(f) f("\x91\xa2", 0x91a2u)  /* U+9020 CJK UNIFIED IDEOGRAPH-9020 */
#define SJISLIT_TABLE_逡(f) f("\xe7\x95", 0xe795u)  /* U+9021 CJK UNIFIED IDEOGRAPH-9021 */
#define SJISLIT_TABLE_逢(f) f("\x88\xa7", 0x88a7u)  /* U+9022 CJK UNIFIED IDEOGRAPH-9022 */
#define SJISLIT_TABLE_連(f) f("\x98\x41", 0x9841u)  /* U+9023 CJK UNIFIED IDEOGRAPH-9023 */
#define SJISLIT_TABLE_逧(f) f("\xe7\x9a", 0xe79au)  /* U+9027 CJK UNIFIED IDEOGRAPH-9027 */
#define SJISLIT_TABLE_逮(f) f("\x91\xdf", 0x91dfu)  /* U+902E CJK UNIFIED IDEOGRAPH-902E */
#define SJISLIT_TABLE_週(f) f("\x8f\x54", 0x8f54u)  /* U+9031 CJK UNIFIED IDEOGRAPH-9031 */
#define SJISLIT_TABLE_進(f) f("\x90\x69", 0x9069u)  /* U+9032 CJK UNIFIED IDEOGRAPH-9032 */
#define SJISLIT_TABLE_逵(f) f("\xe7\x9c", 0xe79cu)  /* U+9035 CJK UNIFIED IDEOGRAPH-9035 */
#define SJISLIT_TABLE_逶(f) f("\xe7\x9b", 0xe79bu)  /* U+9036 CJK UNIFIED IDEOGRAPH-9036 */
#define SJISLIT_TABLE_逸(f) f("\x88\xed", 0x88edu)  /* U+9038 CJK UNIFIED IDEOGRAPH-9038 */
#define SJISLIT_TABLE_逹(f) f("\xe7\x9d", 0xe79du)  /* U+9039 CJK UNIFIED IDEOGRAPH-9039 */
#define SJISLIT_TABLE_逼(f) f("\x95\x4e", 0x954eu)  /* U+903C CJK UNIFIED IDEOGRAPH-903C */
#define SJISLIT_TABLE_逾(f) f("\xe7\xa5", 0xe7a5u)  /* U+903E CJK UNIFIED IDEOGRAPH-903E */
#define SJISLIT_TABLE_遁(f) f("\x93\xd9", 0x93d9u)  /* U+9041 CJK UNIFIED IDEOGRAPH-9041 */
#define SJISLIT_TABLE_遂(f) f("\x90\x8b", 0x908bu)  /* U+9042 CJK UNIFIED IDEOGRAPH-9042 */
#define SJISLIT_TABLE_遅(f) f("\x92\x78", 0x9278u)  /* U+9045 CJK UNIFIED IDEOGRAPH-9045 */
#define SJISLIT_TABLE_遇(f) f("\x8b\xf6", 0x8bf6u)  /* U+9047 CJK UNIFIED IDEOGRAPH-9047 */
#define SJISLIT_TABLE_遉(f) f("\xe7\xa4", 0xe7a4u)  /* U+9049 CJK UNIFIED IDEOGRAPH-9049 */
#define SJISLIT_TABLE_遊(f) f("\x97\x56", 0x9756u)  /* U+904A CJK UNIFIED IDEOGRAPH-904A */
#define SJISLIT_TABLE_運(f) f("\x89\x5e", 0x895eu)  /* U+904B CJK UNIFIED IDEOGRAPH-904B */
#define SJISLIT_TABLE_遍(f) f("\x95\xd5", 0x95d5u)  /* U+904D CJK UNIFIED IDEOGRAPH-904D */
#define SJISLIT_TABLE_過(f) f("\x89\xdf", 0x89dfu)  /* U+904E CJK UNIFIED IDEOGRAPH-904E */
#define SJISLIT_TABLE_遏(f) f("\xe7\x9f", 0xe79fu)  /* U+904F CJK UNIFIED IDEOGRAPH-904F */
#define SJISLIT_TABLE_遐(f) f("\xe7\xa0", 0xe7a0u)  /* U+9050 CJK UNIFIED IDEOGRAPH-9050 */
#define SJISLIT_TABLE_遑(f) f("\xe7\xa1", 0xe7a1u)  /* U+9051 CJK UNIFIED IDEOGRAPH-9051 */
#define SJISLIT_TABLE_遒(f) f("\xe7\xa2", 0xe7a2u)  /* U+9052 CJK UNIFIED IDEOGRAPH-9052 */
#define SJISLIT_TABLE_道(f) f("\x93\xb9", 0x93b9u)  /* U+9053 CJK UNIFIED IDEOGRAPH-9053 */
#define SJISLIT_TABLE_達(f) f("\x92\x42", 0x9242u)  /* U+9054 CJK UNIFIED IDEOGRAPH-9054 */
#define SJISLIT_TABLE_違(f) f("\x88\xe1", 0x88e1u)  /* U+9055 CJK UNIFIED IDEOGRAPH-9055 */
#define SJISLIT_TABLE_遖(f) f("\xe7\xa6", 0xe7a6u)  /* U+9056 CJK UNIFIED IDEOGRAPH-9056 */
#define SJISLIT_TABLE_遘(f) f("\xe7\xa7", 0xe7a7u)  /* U+9058 CJK UNIFIED IDEOGRAPH-9058 */
#define SJISLIT_TABLE_遙(f) f("\xea\xa1", 0xeaa1u)  /* U+9059 CJK UNIFIED IDEOGRAPH-9059 */
#define SJISLIT_TABLE_遜(f) f("\x91\xbb", 0x91bbu)  /* U+905C CJK UNIFIED IDEOGRAPH-905C */
#define SJISLIT_TABLE_遞(f) f("\xe7\xa8", 0xe7a8u)  /* U+905E CJK UNIFIED IDEOGRAPH-905E */
#define SJISLIT_TABLE_遠(f) f("\x89\x93", 0x8993u)  /* U+9060 CJK UNIFIED IDEOGRAPH-9060 */
#define SJISLIT_TABLE_遡(f) f("\x91\x6b", 0x916bu)  /* U+9061 CJK UNIFIED IDEOGRAPH-9061 */
#define SJISLIT_TABLE_遣(f) f("\x8c\xad", 0x8cadu)  /* U+9063 CJK UNIFIED IDEOGRAPH-9063 */
#define SJISLIT_TABLE_遥(f) f("\x97\x79", 0x9779u)  /* U+9065 CJK UNIFIED IDEOGRAPH-9065 */
#define SJISLIT_TABLE_遧(f) f("\xee\x99", 0xee99u)  /* U+9067 CJK UNIFIED IDEOGRAPH-9067 */
#define SJISLIT_TABLE_遨(f) f("\xe7\xa9", 0xe7a9u)  /* U+9068 CJK UNIFIED IDEOGRAPH-9068 */
#define SJISLIT_TABLE_適(f) f("\x93\x4b", 0x934bu)  /* U+9069 CJK UNIFIED IDEOGRAPH-9069 */
#define SJISLIT_TABLE_遭(f) f("\x91\x98", 0x9198u)  /* U+906D CJK UNIFIED IDEOGRAPH-906D */
#define SJISLIT_TABLE_遮(f) f("\x8e\xd5", 0x8ed5u)  /* U+906E CJK UNIFIED IDEOGRAPH-906E */
#define SJISLIT_TABLE_遯(f) f("\xe7\xaa", 0xe7aau)  /* U+906F CJK UNIFIED IDEOGRAPH-906F */
#define SJISLIT_TABLE_遲(f) f("\xe7\xad", 0xe7adu)  /* U+9072 CJK UNIFIED IDEOGRAPH-9072 */
#define SJISLIT_TABLE_遵(f) f("\x8f\x85", 0x8f85u)  /* U+9075 CJK UNIFIED IDEOGRAPH-9075 */
#define SJISLIT_TABLE_遶(f) f("\xe7\xab", 0xe7abu)  /* U+9076 CJK UNIFIED IDEOGRAPH-9076 */
#define SJISLIT_TABLE_遷(f) f("\x91\x4a", 0x914au)  /* U+9077 CJK UNIFIED IDEOGRAPH-9077 */
#define SJISLIT_TABLE_選(f) f("\x91\x49", 0x9149u)  /* U+9078 CJK UNIFIED IDEOGRAPH-9078 */
#define SJISLIT_TABLE_遺(f) f("\x88\xe2", 0x88e2u)  /* U+907A CJK UNIFIED IDEOGRAPH-907A */
#define SJISLIT_TABLE_遼(f) f("\x97\xc9", 0x97c9u)  /* U+907C CJK UNIFIED IDEOGRAPH-907C */
#define SJISLIT_TABLE_遽(f) f("\xe7\xaf", 0xe7afu)  /* U+907D CJK UNIFIED IDEOGRAPH-907D */
#define SJISLIT_TABLE_避(f) f("\x94\xf0", 0x94f0u)  /* U+907F CJK UNIFIED IDEOGRAPH-907F */
#define SJISLIT_TABLE_邀(f) f("\xe7\xb1", 0xe7b1u)  /* U+9080 CJK UNIFIED IDEOGRAPH-9080 */
#define SJISLIT_TABLE_邁(f) f("\xe7\xb0", 0xe7b0u)  /* U+9081 CJK UNIFIED IDEOGRAPH-9081 */
#define SJISLIT_TABLE_邂(f) f("\xe7\xae", 0xe7aeu)  /* U+9082 CJK UNIFIED IDEOGRAPH-9082 */
#define SJISLIT_TABLE_邃(f) f("\xe2\x84", 0xe284u)  /* U+9083 CJK UNIFIED IDEOGRAPH-9083 */
#define SJISLIT_TABLE_還(f) f("\x8a\xd2", 0x8ad2u)  /* U+9084 CJK UNIFIED IDEOGRAPH-9084 */
#define SJISLIT_TABLE_邇(f) f("\xe7\x8e", 0xe78eu)  /* U+9087 CJK UNIFIED IDEOGRAPH-9087 */
#define SJISLIT_TABLE_邉(f) f("\xe7\xb3", 0xe7b3u)  /* U+9089 CJK UNIFIED IDEOGRAPH-9089 */
#define SJISLIT_TABLE_邊(f) f("\xe7\xb2", 0xe7b2u)  /* U+908A CJK UNIFIED IDEOGRAPH-908A */
#define SJISLIT_TABLE_邏(f) f("\xe7\xb4", 0xe7b4u)  /* U+908F CJK UNIFIED IDEOGRAPH-908F */
#define SJISLIT_TABLE_邑(f) f("\x97\x57", 0x9757u)  /* U+9091 CJK UNIFIED IDEOGRAPH-9091 */
#define SJISLIT_TABLE_那(f) f("\x93\xdf", 0x93dfu)  /* U+90A3 CJK UNIFIED IDEOGRAPH-90A3 */
#define SJISLIT_TABLE_邦(f) f("\x96\x4d", 0x964du)  /* U+90A6 CJK UNIFIED IDEOGRAPH-90A6 */
#define SJISLIT_TABLE_邨(f) f("\xe7\xb5", 0xe7b5u)  /* U+90A8 CJK UNIFIED IDEOGRAPH-90A8 */
#define SJISLIT_TABLE_邪(f) f("\x8e\xd7", 0x8ed7u)  /* U+90AA CJK UNIFIED IDEOGRAPH-90AA */
#define SJISLIT_TABLE_邯(f) f("\xe7\xb6", 0xe7b6u)  /* U+90AF CJK UNIFIED IDEOGRAPH-90AF */
#define SJISLIT_TABLE_邱(f) f("\xe7\xb7", 0xe7b7u)  /* U+90B1 CJK UNIFIED IDEOGRAPH-90B1 */
#define SJISLIT_TABLE_邵(f) f("\xe7\xb8", 0xe7b8u)  /* U+90B5 CJK UNIFIED IDEOGRAPH-90B5 */
#define SJISLIT_TABLE_邸(f) f("\x93\x40", 0x9340u)  /* U+90B8 CJK UNIFIED IDEOGRAPH-90B8 */
#define SJISLIT_TABLE_郁(f) f("\x88\xe8", 0x88e8u)  /* U+90C1 CJK UNIFIED IDEOGRAPH-90C1 */
#define SJISLIT_TABLE_郊(f) f("\x8d\x78", 0x8d78u)  /* U+90CA CJK UNIFIED IDEOGRAPH-90CA */
#define SJISLIT_TABLE_郎(f) f("\x98\x59", 0x9859u)  /* U+90CE CJK UNIFIED IDEOGRAPH-90CE */
#define SJISLIT_TABLE_郛(f) f("\xe7\xbc", 0xe7bcu)  /* U+90DB CJK UNIFIED IDEOGRAPH-90DB */
#define SJISLIT_TABLE_郞(f) f("\xee\x9a", 0xee9au)  /* U+90DE CJK UNIFIED IDEOGRAPH-90DE */
#define SJISLIT_TABLE_郡(f) f("\x8c\x53", 0x8c53u)  /* U+90E1 CJK UNIFIED IDEOGRAPH-90E1 */
#define SJISLIT_TABLE_郢(f) f("\xe7\xb9", 0xe7b9u)  /* U+90E2 CJK UNIFIED IDEOGRAPH-90E2 */
#define SJISLIT_TABLE_郤(f) f("\xe7\xba", 0xe7bau)  /* U+90E4 CJK UNIFIED IDEOGRAPH-90E4 */
#define SJISLIT_TABLE_部(f) f("\x95\x94", 0x9594u)  /* U+90E8 CJK UNIFIED IDEOGRAPH-90E8 */
#define SJISLIT_TABLE_郭(f) f("\x8a\x73", 0x8a73u)  /* U+90ED CJK UNIFIED IDEOGRAPH-90ED */
#define SJISLIT_TABLE_郵(f) f("\x97\x58", 0x9758u)  /* U+90F5 CJK UNIFIED IDEOGRAPH-90F5 */
#define SJISLIT_TABLE_郷(f) f("\x8b\xbd", 0x8bbdu)  /* U+90F7 CJK UNIFIED IDEOGRAPH-90F7 */
#define SJISLIT_TABLE_都(f) f("\x93\x73", 0x9373u)  /* U+90FD CJK UNIFIED IDEOGRAPH-90FD */
#define SJISLIT_TABLE_鄂(f) f("\xe7\xbd", 0xe7bdu)  /* U+9102 CJK UNIFIED IDEOGRAPH-9102 */
#define SJISLIT_TABLE_鄒(f) f("\xe7\xbe", 0xe7beu)  /* U+9112 CJK UNIFIED IDEOGRAPH-9112 */
#define SJISLIT_TABLE_鄕(f) f("\xee\x9c", 0xee9cu)  /* U+9115 CJK UNIFIED IDEOGRAPH-9115 */
#define SJISLIT_TABLE_鄙(f) f("\xe7\xbf", 0xe7bfu)  /* U+9119 CJK UNIFIED IDEOGRAPH-9119 */
#define SJISLIT_TABLE_鄧(f) f("\xee\x9d", 0xee9du)  /* U+9127 CJK UNIFIED IDEOGRAPH-9127 */
#define SJISLIT_TABLE_鄭(f) f("\x93\x41", 0x9341u)  /* U+912D CJK UNIFIED IDEOGRAPH-912D */
#define SJISLIT_TABLE_鄰(f) f("\xe7\xc1", 0xe7c1u)  /* U+9130 CJK UNIFIED IDEOGRAPH-9130 */
#define SJISLIT_TABLE_鄲(f) f("\xe7\xc0", 0xe7c0u)  /* U+9132 CJK UNIFIED IDEOGRAPH-9132 */
#define SJISLIT_TABLE_酉(f) f("\x93\xd1", 0x93d1u)  /* U+9149 CJK UNIFIED IDEOGRAPH-9149 */
#define SJISLIT_TABLE_酊(f) f("\xe7\xc2", 0xe7c2u)  /* U+914A CJK UNIFIED IDEOGRAPH-914A */
#define SJISLIT_TABLE_酋(f) f("\x8f\x55", 0x8f55u)  /* U+914B CJK UNIFIED IDEOGRAPH-914B */
#define SJISLIT_TABLE_酌(f) f("\x8e\xde", 0x8edeu)  /* U+914C CJK UNIFIED IDEOGRAPH-914C */
#define SJISLIT_TABLE_配(f) f("\x94\x7a", 0x947au)  /* U+914D CJK UNIFIED IDEOGRAPH-914D */
#define SJISLIT_TABLE_酎(f) f("\x92\x91", 0x9291u)  /* U+914E CJK UNIFIED IDEOGRAPH-914E */
#define SJISLIT_TABLE_酒(f) f("\x8e\xf0", 0x8ef0u)  /* U+9152 CJK UNIFIED IDEOGRAPH-9152 */
#define SJISLIT_TABLE_酔(f) f("\x90\x8c", 0x908cu)  /* U+9154 CJK UNIFIED IDEOGRAPH-9154 */
#define SJISLIT_TABLE_酖(f) f("\xe7\xc3", 0xe7c3u)  /* U+9156 CJK UNIFIED IDEOGRAPH-9156 */
#define SJISLIT_TABLE_酘(f) f("\xe7\xc4", 0xe7c4u)  /* U+9158 CJK UNIFIED IDEOGRAPH-9158 */
#define SJISLIT_TABLE_酢(f) f("\x90\x7c", 0x907cu)  /* U+9162 CJK UNIFIED IDEOGRAPH-9162 */
#define SJISLIT_TABLE_酣(f) f("\xe7\xc5", 0xe7c5u)  /* U+9163 CJK UNIFIED IDEOGRAPH-9163 */
#define SJISLIT_TABLE_酥(f) f("\xe7\xc6", 0xe7c6u)  /* U+9165 CJK UNIFIED IDEOGRAPH-9165 */
#define SJISLIT_TABLE_酩(f) f("\xe7\xc7", 0xe7c7u)  /* U+9169 CJK UNIFIED IDEOGRAPH-9169 */
#define SJISLIT_TABLE_酪(f) f("\x97\x8f", 0x978fu)  /* U+916A CJK UNIFIED IDEOGRAPH-916A */
#define SJISLIT_TABLE_酬(f) f("\x8f\x56", 0x8f56u)  /* U+916C CJK UNIFIED IDEOGRAPH-916C */
#define SJISLIT_TABLE_酲(f) f("\xe7\xc9", 0xe7c9u)  /* U+9172 CJK UNIFIED IDEOGRAPH-9172 */
#define SJISLIT_TABLE_酳(f) f("\xe7\xc8", 0xe7c8u)  /* U+9173 CJK UNIFIED IDEOGRAPH-9173 */
#define SJISLIT_TABLE_酵(f) f("\x8d\x79", 0x8d79u)  /* U+9175 CJK UNIFIED IDEOGRAPH-9175 */
#define SJISLIT_TABLE_酷(f) f("\x8d\x93", 0x8d93u)  /* U+9177 CJK UNIFIED IDEOGRAPH-9177 */
#define SJISLIT_TABLE_酸(f) f("\x8e\x5f", 0x8e5fu)  /* U+9178 CJK UNIFIED IDEOGRAPH-9178 */
#define SJISLIT_TABLE_醂(f) f("\xe7\xcc", 0xe7ccu)  /* U+9182 CJK UNIFIED IDEOGRAPH-9182 */
#define SJISLIT_TABLE_醇(f) f("\x8f\x86", 0x8f86u)  /* U+9187 CJK UNIFIED IDEOGRAPH-9187 */
#define SJISLIT_TABLE_醉(f) f("\xe7\xcb", 0xe7cbu)  /* U+9189 CJK UNIFIED IDEOGRAPH-9189 */
#define SJISLIT_TABLE_醋(f) f("\xe7\xca", 0xe7cau)  /* U+918B CJK UNIFIED IDEOGRAPH-918B */
#define SJISLIT_TABLE_醍(f) f("\x91\xe7", 0x91e7u)  /* U+918D CJK UNIFIED IDEOGRAPH-918D */
#define SJISLIT_TABLE_醐(f) f("\x8c\xed", 0x8cedu)  /* U+9190 CJK UNIFIED IDEOGRAPH-9190 */
#define SJISLIT_TABLE_醒(f) f("\x90\xc1", 0x90c1u)  /* U+9192 CJK UNIFIED IDEOGRAPH-9192 */
#define SJISLIT_TABLE_醗(f) f("\x94\xae", 0x94aeu)  /* U+9197 CJK UNIFIED IDEOGRAPH-9197 */
#define SJISLIT_TABLE_醜(f) f("\x8f\x58", 0x8f58u)  /* U+919C CJK UNIFIED IDEOGRAPH-919C */
#define SJISLIT_TABLE_醢(f) f("\xe7\xcd", 0xe7cdu)  /* U+91A2 CJK UNIFIED IDEOGRAPH-91A2 */
#define SJISLIT_TABLE_醤(f) f("\x8f\xdd", 0x8fddu)  /* U+91A4 CJK UNIFIED IDEOGRAPH-91A4 */
#define SJISLIT_TABLE_醪(f) f("\xe7\xd0", 0xe7d0u)  /* U+91AA CJK UNIFIED IDEOGRAPH-91AA */
#define SJISLIT_TABLE_醫(f) f("\xe7\xce", 0xe7ceu)  /* U+91AB CJK UNIFIED IDEOGRAPH-91AB */
#define SJISLIT_TABLE_醯(f) f("\xe7\xcf", 0xe7cfu)  /* U+91AF CJK UNIFIED IDEOGRAPH-91AF */
#define SJISLIT_TABLE_醴(f) f("\xe7\xd2", 0xe7d2u)  /* U+91B4 CJK UNIFIED IDEOGRAPH-91B4 */
#define SJISLIT_TABLE_醵(f) f("\xe7\xd1", 0xe7d1u)  /* U+91B5 CJK UNIFIED IDEOGRAPH-91B5 */
#define SJISLIT_TABLE_醸(f) f("\x8f\xf8", 0x8ff8u)  /* U+91B8 CJK UNIFIED IDEOGRAPH-91B8 */
#define SJISLIT_TABLE_醺(f) f("\xe7\xd3", 0xe7d3u)  /* U+91BA CJK UNIFIED IDEOGRAPH-91BA */
#define SJISLIT_TABLE_釀(f) f("\xe7\xd4", 0xe7d4u)  /* U+91C0 CJK UNIFIED IDEOGRAPH-91C0 */
#define SJISLIT_TABLE_釁(f) f("\xe7\xd5", 0xe7d5u)  /* U+91C1 CJK UNIFIED IDEOGRAPH-91C1 */
#define SJISLIT_TABLE_釆(f) f("\x94\xce", 0x94ceu)  /* U+91C6 CJK UNIFIED IDEOGRAPH-91C6 */
#define SJISLIT_TABLE_采(f) f("\x8d\xd1", 0x8dd1u)  /* U+91C7 CJK UNIFIED IDEOGRAPH-91C7 */
#define SJISLIT_TABLE_釈(f) f("\x8e\xdf", 0x8edfu)  /* U+91C8 CJK UNIFIED IDEOGRAPH-91C8 */
#define SJISLIT_TABLE_釉(f) f("\xe7\xd6", 0xe7d6u)  /* U+91C9 CJK UNIFIED IDEOGRAPH-91C9 */
#define SJISLIT_TABLE_釋(f) f("\xe7\xd7", 0xe7d7u)  /* U+91CB CJK UNIFIED IDEOGRAPH-91CB */
#define SJISLIT_TABLE_里(f) f("\x97\xa2", 0x97a2u)  /* U+91CC CJK UNIFIED IDEOGRAPH-91CC */
#define SJISLIT_TABLE_重(f) f("\x8f\x64", 0x8f64u)  /* U+91CD CJK UNIFIED IDEOGRAPH-91CD */
#define SJISLIT_TABLE_野(f) f("\x96\xec", 0x96ecu)  /* U+91CE CJK UNIFIED IDEOGRAPH-91CE */
#define SJISLIT_TABLE_量(f) f("\x97\xca", 0x97cau)  /* U+91CF CJK UNIFIED IDEOGRAPH-91CF */
#define SJISLIT_TABLE_釐(f) f("\xe7\xd8", 0xe7d8u)  /* U+91D0 CJK UNIFIED IDEOGRAPH-91D0 */
#define SJISLIT_TABLE_金(f) f("\x8b\xe0", 0x8be0u)  /* U+91D1 CJK UNIFIED IDEOGRAPH-91D1 */
#define SJISLIT_TABLE_釖(f) f("\xe7\xd9", 0xe7d9u)  /* U+91D6 CJK UNIFIED IDEOGRAPH-91D6 */
#define SJISLIT_TABLE_釗(f) f("\xee\x9f", 0xee9fu)  /* U+91D7 CJK UNIFIED IDEOGRAPH-91D7 */
#define SJISLIT_TABLE_釘(f) f("\x93\x42", 0x9342u)  /* U+91D8 CJK UNIFIED IDEOGRAPH-91D8 */
#define SJISLIT_TABLE_釚(f) f("\xee\x9e", 0xee9eu)  /* U+91DA CJK UNIFIED IDEOGRAPH-91DA */
#define SJISLIT_TABLE_釛(f) f("\xe7\xdc", 0xe7dcu)  /* U+91DB CJK UNIFIED IDEOGRAPH-91DB */
#define SJISLIT_TABLE_釜(f) f("\x8a\x98", 0x8a98u)  /* U+91DC CJK UNIFIED IDEOGRAPH-91DC */
#define SJISLIT_TABLE_針(f) f("\x90\x6a", 0x906au)  /* U+91DD CJK UNIFIED IDEOGRAPH-91DD */
#define SJISLIT_TABLE_釞(f) f("\xee\xa0", 0xeea0u)  /* U+91DE CJK UNIFIED IDEOGRAPH-91DE */
#define SJISLIT_TABLE_釟(f) f("\xe7\xda", 0xe7dau)  /* U+91DF CJK UNIFIED IDEOGRAPH-91DF */
#define SJISLIT_TABLE_釡(f) f("\xe7\xdb", 0xe7dbu)  /* U+91E1 CJK UNIFIED IDEOGRAPH-91E1 */
#define SJISLIT_TABLE_釣(f) f("\x92\xde", 0x92deu)  /* U+91E3 CJK UNIFIED IDEOGRAPH-91E3 */
#define SJISLIT_TABLE_釤(f) f("\xee\xa3", 0xeea3u)  /* U+91E4 CJK UNIFIED IDEOGRAPH-91E4 */
#define SJISLIT_TABLE_釥(f) f("\xee\xa4", 0xeea4u)  /* U+91E5 CJK UNIFIED IDEOGRAPH-91E5 */
#define SJISLIT_TABLE_釦(f) f("\x96\x74", 0x9674u)  /* U+91E6 CJK UNIFIED IDEOGRAPH-91E6 */
#define SJISLIT_TABLE_釧(f) f("\x8b\xfa", 0x8bfau)  /* U+91E7 CJK UNIFIED IDEOGRAPH-91E7 */
#define SJISLIT_TABLE_釭(f) f("\xee\xa1", 0xeea1u)  /* U+91ED CJK UNIFIED IDEOGRAPH-91ED */
#define SJISLIT_TABLE_釮(f) f("\xee\xa2", 0xeea2u)  /* U+91EE CJK UNIFIED IDEOGRAPH-91EE */
#define SJISLIT_TABLE_釵(f) f("\xe7\xde", 0xe7deu)  /* U+91F5 CJK UNIFIED IDEOGRAPH-91F5 */
#define SJISLIT_TABLE_釶(f) f("\xe7\xdf", 0xe7dfu)  /* U+91F6 CJK UNIFIED IDEOGRAPH-91F6 */
#define SJISLIT_TABLE_釼(f) f("\xe7\xdd", 0xe7ddu)  /* U+91FC CJK UNIFIED IDEOGRAPH-91FC */
#define SJISLIT_TABLE_釿(f) f("\xe7\xe1", 0xe7e1u)  /* U+91FF CJK UNIFIED IDEOGRAPH-91FF */
#define SJISLIT_TABLE_鈆(f) f("\xee\xa5", 0xeea5u)  /* U+9206 CJK UNIFIED IDEOGRAPH-9206 */
#define SJISLIT_TABLE_鈊(f) f("\xee\xa7", 0xeea7u)  /* U+920A CJK UNIFIED IDEOGRAPH-920A */
#define SJISLIT_TABLE_鈍(f) f("\x93\xdd", 0x93ddu)  /* U+920D CJK UNIFIED IDEOGRAPH-920D */
#define SJISLIT_TABLE_鈎(f) f("\x8a\x62", 0x8a62u)  /* U+920E CJK UNIFIED IDEOGRAPH-920E */
#define SJISLIT_TABLE_鈐(f) f("\xee\xa6", 0xeea6u)  /* U+9210 CJK UNIFIED IDEOGRAPH-9210 */
#define SJISLIT_TABLE_鈑(f) f("\xe7\xe5", 0xe7e5u)  /* U+9211 CJK UNIFIED IDEOGRAPH-9211 */
#define SJISLIT_TABLE_鈔(f) f("\xe7\xe2", 0xe7e2u)  /* U+9214 CJK UNIFIED IDEOGRAPH-9214 */
#define SJISLIT_TABLE_鈕(f) f("\xe7\xe4", 0xe7e4u)  /* U+9215 CJK UNIFIED IDEOGRAPH-9215 */
#define SJISLIT_TABLE_鈞(f) f("\xe7\xe0", 0xe7e0u)  /* U+921E CJK UNIFIED IDEOGRAPH-921E */
#define SJISLIT_TABLE_鈩(f) f("\xe8\x6e", 0xe86eu)  /* U+9229 CJK UNIFIED IDEOGRAPH-9229 */
#define SJISLIT_TABLE_鈬(f) f("\xe7\xe3", 0xe7e3u)  /* U+922C CJK UNIFIED IDEOGRAPH-922C */
#define SJISLIT_TABLE_鈴(f) f("\x97\xe9", 0x97e9u)  /* U+9234 CJK UNIFIED IDEOGRAPH-9234 */
#define SJISLIT_TABLE_鈷(f) f("\x8c\xd8", 0x8cd8u)  /* U+9237 CJK UNIFIED IDEOGRAPH-9237 */
#define SJISLIT_TABLE_鈹(f) f("\xee\xae", 0xeeaeu)  /* U+9239 CJK UNIFIED IDEOGRAPH-9239 */
#define SJISLIT_TABLE_鈺(f) f("\xee\xa8", 0xeea8u)  /* U+923A CJK UNIFIED IDEOGRAPH-923A */
#define SJISLIT_TABLE_鈼(f) f("\xee\xaa", 0xeeaau)  /* U+923C CJK UNIFIED IDEOGRAPH-923C */
#define SJISLIT_TABLE_鈿(f) f("\xe7\xed", 0xe7edu)  /* U+923F CJK UNIFIED IDEOGRAPH-923F */
#define SJISLIT_TABLE_鉀(f) f("\xee\xa9", 0xeea9u)  /* U+9240 CJK UNIFIED IDEOGRAPH-9240 */
#define SJISLIT_TABLE_鉄(f) f("\x93\x53", 0x9353u)  /* U+9244 CJK UNIFIED IDEOGRAPH-9244 */
#define SJISLIT_TABLE_鉅(f) f("\xe7\xe8", 0xe7e8u)  /* U+9245 CJK UNIFIED IDEOGRAPH-9245 */
#define SJISLIT_TABLE_鉈(f) f("\xe7\xeb", 0xe7ebu)  /* U+9248 CJK UNIFIED IDEOGRAPH-9248 */
#define SJISLIT_TABLE_鉉(f) f("\xe7\xe9", 0xe7e9u)  /* U+9249 CJK UNIFIED IDEOGRAPH-9249 */
#define SJISLIT_TABLE_鉋(f) f("\xe7\xee", 0xe7eeu)  /* U+924B CJK UNIFIED IDEOGRAPH-924B */
#define SJISLIT_TABLE_鉎(f) f("\xee\xab", 0xeeabu)  /* U+924E CJK UNIFIED IDEOGRAPH-924E */
#define SJISLIT_TABLE_鉐(f) f("\xe7\xef", 0xe7efu)  /* U+9250 CJK UNIFIED IDEOGRAPH-9250 */
#define SJISLIT_TABLE_鉑(f) f("\xee\xad", 0xeeadu)  /* U+9251 CJK UNIFIED IDEOGRAPH-9251 */
#define SJISLIT_TABLE_鉗(f) f("\xe7\xe7", 0xe7e7u)  /* U+9257 CJK UNIFIED IDEOGRAPH-9257 */
#define SJISLIT_TABLE_鉙(f) f("\xee\xac", 0xeeacu)  /* U+9259 CJK UNIFIED IDEOGRAPH-9259 */
#define SJISLIT_TABLE_鉚(f) f("\xe7\xf4", 0xe7f4u)  /* U+925A CJK UNIFIED IDEOGRAPH-925A */
#define SJISLIT_TABLE_鉛(f) f("\x89\x94", 0x8994u)  /* U+925B CJK UNIFIED IDEOGRAPH-925B */
#define SJISLIT_TABLE_鉞(f) f("\xe7\xe6", 0xe7e6u)  /* U+925E CJK UNIFIED IDEOGRAPH-925E */
#define SJISLIT_TABLE_鉢(f) f("\x94\xab", 0x94abu)  /* U+9262 CJK UNIFIED IDEOGRAPH-9262 */
#define SJISLIT_TABLE_鉤(f) f("\xe7\xea", 0xe7eau)  /* U+9264 CJK UNIFIED IDEOGRAPH-9264 */
#define SJISLIT_TABLE_鉦(f) f("\x8f\xde", 0x8fdeu)  /* U+9266 CJK UNIFIED IDEOGRAPH-9266 */
#define SJISLIT_TABLE_鉧(f) f("\xee\xaf", 0xeeafu)  /* U+9267 CJK UNIFIED IDEOGRAPH-9267 */
#define SJISLIT_TABLE_鉱(f) f("\x8d\x7a", 0x8d7au)  /* U+9271 CJK UNIFIED IDEOGRAPH-9271 */
#define SJISLIT_TABLE_鉷(f) f("\xee\xb1", 0xeeb1u)  /* U+9277 CJK UNIFIED IDEOGRAPH-9277 */
#define SJISLIT_TABLE_鉸(f) f("\xee\xb2", 0xeeb2u)  /* U+9278 CJK UNIFIED IDEOGRAPH-9278 */
#define SJISLIT_TABLE_鉾(f) f("\x96\x67", 0x9667u)  /* U+927E CJK UNIFIED IDEOGRAPH-927E */
#define SJISLIT_TABLE_銀(f) f("\x8b\xe2", 0x8be2u)  /* U+9280 CJK UNIFIED IDEOGRAPH-9280 */
#define SJISLIT_TABLE_銃(f) f("\x8f\x65", 0x8f65u)  /* U+9283 CJK UNIFIED IDEOGRAPH-9283 */
#define SJISLIT_TABLE_銅(f) f("\x93\xba", 0x93bau)  /* U+9285 CJK UNIFIED IDEOGRAPH-9285 */
#define SJISLIT_TABLE_銈(f) f("\xed\x43", 0xed43u)  /* U+9288 CJK UNIFIED IDEOGRAPH-9288 */
#define SJISLIT_TABLE_銑(f) f("\x91\x4c", 0x914cu)  /* U+9291 CJK UNIFIED IDEOGRAPH-9291 */
#define SJISLIT_TABLE_銓(f) f("\xe7\xf2", 0xe7f2u)  /* U+9293 CJK UNIFIED IDEOGRAPH-9293 */
#define SJISLIT_TABLE_銕(f) f("\xe7\xec", 0xe7ecu)  /* U+9295 CJK UNIFIED IDEOGRAPH-9295 */
#define SJISLIT_TABLE_銖(f) f("\xe7\xf1", 0xe7f1u)  /* U+9296 CJK UNIFIED IDEOGRAPH-9296 */
#define SJISLIT_TABLE_銘(f) f("\x96\xc1", 0x96c1u)  /* U+9298 CJK UNIFIED IDEOGRAPH-9298 */
#define SJISLIT_TABLE_銚(f) f("\x92\xb6", 0x92b6u)  /* U+929A CJK UNIFIED IDEOGRAPH-929A */
#define SJISLIT_TABLE_銛(f) f("\xe7\xf3", 0xe7f3u)  /* U+929B CJK UNIFIED IDEOGRAPH-929B */
#define SJISLIT_TABLE_銜(f) f("\xe7\xf0", 0xe7f0u)  /* U+929C CJK UNIFIED IDEOGRAPH-929C */
#define SJISLIT_TABLE_銧(f) f("\xee\xb0", 0xeeb0u)  /* U+92A7 CJK UNIFIED IDEOGRAPH-92A7 */
#define SJISLIT_TABLE_銭(f) f("\x91\x4b", 0x914bu)  /* U+92AD CJK UNIFIED IDEOGRAPH-92AD */
#define SJISLIT_TABLE_銷(f) f("\xe7\xf7", 0xe7f7u)  /* U+92B7 CJK UNIFIED IDEOGRAPH-92B7 */
#define SJISLIT_TABLE_銹(f) f("\xe7\xf6", 0xe7f6u)  /* U+92B9 CJK UNIFIED IDEOGRAPH-92B9 */
#define SJISLIT_TABLE_鋏(f) f("\xe7\xf5", 0xe7f5u)  /* U+92CF CJK UNIFIED IDEOGRAPH-92CF */
#define SJISLIT_TABLE_鋐(f) f("\xee\xb6", 0xeeb6u)  /* U+92D0 CJK UNIFIED IDEOGRAPH-92D0 */
#define SJISLIT_TABLE_鋒(f) f("\x96\x4e", 0x964eu)  /* U+92D2 CJK UNIFIED IDEOGRAPH-92D2 */
#define SJISLIT_TABLE_鋓(f) f("\xee\xba", 0xeebau)  /* U+92D3 CJK UNIFIED IDEOGRAPH-92D3 */
#define SJISLIT_TABLE_鋕(f) f("\xee\xb8", 0xeeb8u)  /* U+92D5 CJK UNIFIED IDEOGRAPH-92D5 */
#define SJISLIT_TABLE_鋗(f) f("\xee\xb4", 0xeeb4u)  /* U+92D7 CJK UNIFIED IDEOGRAPH-92D7 */
#define SJISLIT_TABLE_鋙(f) f("\xee\xb5", 0xeeb5u)  /* U+92D9 CJK UNIFIED IDEOGRAPH-92D9 */
#define SJISLIT_TABLE_鋠(f) f("\xee\xb9", 0xeeb9u)  /* U+92E0 CJK UNIFIED IDEOGRAPH-92E0 */
#define SJISLIT_TABLE_鋤(f) f("\x8f\x9b", 0x8f9bu)  /* U+92E4 CJK UNIFIED IDEOGRAPH-92E4 */
#define SJISLIT_TABLE_鋧(f) f("\xee\xb3", 0xeeb3u)  /* U+92E7 CJK UNIFIED IDEOGRAPH-92E7 */
#define SJISLIT_TABLE_鋩(f) f("\xe7\xf8", 0xe7f8u)  /* U+92E9 CJK UNIFIED IDEOGRAPH-92E9 */
#define SJISLIT_TABLE_鋪(f) f("\x95\xdd", 0x95ddu)  /* U+92EA CJK UNIFIED IDEOGRAPH-92EA */
#define SJISLIT_TABLE_鋭(f) f("\x89\x73", 0x8973u)  /* U+92ED CJK UNIFIED IDEOGRAPH-92ED */
#define SJISLIT_TABLE_鋲(f) f("\x95\x65", 0x9565u)  /* U+92F2 CJK UNIFIED IDEOGRAPH-92F2 */
#define SJISLIT_TABLE_鋳(f) f("\x92\x92", 0x9292u)  /* U+92F3 CJK UNIFIED IDEOGRAPH-92F3 */
#define SJISLIT_TABLE_鋸(f) f("\x8b\x98", 0x8b98u)  /* U+92F8 CJK UNIFIED IDEOGRAPH-92F8 */
#define SJISLIT_TABLE_鋹(f) f("\xed\x49", 0xed49u)  /* U+92F9 CJK UNIFIED IDEOGRAPH-92F9 */
#define SJISLIT_TABLE_鋺(f) f("\xe7\xfa", 0xe7fau)  /* U+92FA CJK UNIFIED IDEOGRAPH-92FA */
#define SJISLIT_TABLE_鋻(f) f("\xee\xbd", 0xeebdu)  /* U+92FB CJK UNIFIED IDEOGRAPH-92FB */
#define SJISLIT_TABLE_鋼(f) f("\x8d\x7c", 0x8d7cu)  /* U+92FC CJK UNIFIED IDEOGRAPH-92FC */
#define SJISLIT_TABLE_鋿(f) f("\xee\xc0", 0xeec0u)  /* U+92FF CJK UNIFIED IDEOGRAPH-92FF */
#define SJISLIT_TABLE_錂(f) f("\xee\xc2", 0xeec2u)  /* U+9302 CJK UNIFIED IDEOGRAPH-9302 */
#define SJISLIT_TABLE_錆(f) f("\x8e\x4b", 0x8e4bu)  /* U+9306 CJK UNIFIED IDEOGRAPH-9306 */
#define SJISLIT_TABLE_錏(f) f("\xe7\xf9", 0xe7f9u)  /* U+930F CJK UNIFIED IDEOGRAPH-930F */
#define SJISLIT_TABLE_錐(f) f("\x90\x8d", 0x908du)  /* U+9310 CJK UNIFIED IDEOGRAPH-9310 */
#define SJISLIT_TABLE_錘(f) f("\x90\x8e", 0x908eu)  /* U+9318 CJK UNIFIED IDEOGRAPH-9318 */
#define SJISLIT_TABLE_錙(f) f("\xe8\x40", 0xe840u)  /* U+9319 CJK UNIFIED IDEOGRAPH-9319 */
#define SJISLIT_TABLE_錚(f) f("\xe8\x42", 0xe842u)  /* U+931A CJK UNIFIED IDEOGRAPH-931A */
#define SJISLIT_TABLE_錝(f) f("\xee\xc1", 0xeec1u)  /* U+931D CJK UNIFIED IDEOGRAPH-931D */
#define SJISLIT_TABLE_錞(f) f("\xee\xbf", 0xeebfu)  /* U+931E CJK UNIFIED IDEOGRAPH-931E */
#define SJISLIT_TABLE_錠(f) f("\x8f\xf9", 0x8ff9u)  /* U+9320 CJK UNIFIED IDEOGRAPH-9320 */
#define SJISLIT_TABLE_錡(f) f("\xee\xbc", 0xeebcu)  /* U+9321 CJK UNIFIED IDEOGRAPH-9321 */
#define SJISLIT_TABLE_錢(f) f("\xe8\x41", 0xe841u)  /* U+9322 CJK UNIFIED IDEOGRAPH-9322 */
#define SJISLIT_TABLE_錣(f) f("\xe8\x43", 0xe843u)  /* U+9323 CJK UNIFIED IDEOGRAPH-9323 */
#define SJISLIT_TABLE_錥(f) f("\xee\xbb", 0xeebbu)  /* U+9325 CJK UNIFIED IDEOGRAPH-9325 */
#define SJISLIT_TABLE_錦(f) f("\x8b\xd1", 0x8bd1u)  /* U+9326 CJK UNIFIED IDEOGRAPH-9326 */
#define SJISLIT_TABLE_錨(f) f("\x95\x64", 0x9564u)  /* U+9328 CJK UNIFIED IDEOGRAPH-9328 */
#define SJISLIT_TABLE_錫(f) f("\x8e\xe0", 0x8ee0u)  /* U+932B CJK UNIFIED IDEOGRAPH-932B */
#define SJISLIT_TABLE_錬(f) f("\x98\x42", 0x9842u)  /* U+932C CJK UNIFIED IDEOGRAPH-932C */
#define SJISLIT_TABLE_錮(f) f("\xe7\xfc", 0xe7fcu)  /* U+932E CJK UNIFIED IDEOGRAPH-932E */
#define SJISLIT_TABLE_錯(f) f("\x8d\xf6", 0x8df6u)  /* U+932F CJK UNIFIED IDEOGRAPH-932F */
#define SJISLIT_TABLE_録(f) f("\x98\x5e", 0x985eu)  /* U+9332 CJK UNIFIED IDEOGRAPH-9332 */
#define SJISLIT_TABLE_錵(f) f("\xe8\x45", 0xe845u)  /* U+9335 CJK UNIFIED IDEOGRAPH-9335 */
#define SJISLIT_TABLE_錺(f) f("\xe8\x44", 0xe844u)  /* U+933A CJK UNIFIED IDEOGRAPH-933A */
#define SJISLIT_TABLE_錻(f) f("\xe8\x46", 0xe846u)  /* U+933B CJK UNIFIED IDEOGRAPH-933B */
#define SJISLIT_TABLE_鍄(f) f("\xe7\xfb", 0xe7fbu)  /* U+9344 CJK UNIFIED IDEOGRAPH-9344 */
#define SJISLIT_TABLE_鍈(f) f("\xed\x42", 0xed42u)  /* U+9348 CJK UNIFIED IDEOGRAPH-9348 */
#define SJISLIT_TABLE_鍋(f) f("\x93\xe7", 0x93e7u)  /* U+934B CJK UNIFIED IDEOGRAPH-934B */
#define SJISLIT_TABLE_鍍(f) f("\x93\x74", 0x9374u)  /* U+934D CJK UNIFIED IDEOGRAPH-934D */
#define SJISLIT_TABLE_鍔(f) f("\x92\xd5", 0x92d5u)  /* U+9354 CJK UNIFIED IDEOGRAPH-9354 */
#define SJISLIT_TABLE_鍖(f) f("\xe8\x4b", 0xe84bu)  /* U+9356 CJK UNIFIED IDEOGRAPH-9356 */
#define SJISLIT_TABLE_鍗(f) f("\xee\xc4", 0xeec4u)  /* U+9357 CJK UNIFIED IDEOGRAPH-9357 */
#define SJISLIT_TABLE_鍛(f) f("\x92\x62", 0x9262u)  /* U+935B CJK UNIFIED IDEOGRAPH-935B */
#define SJISLIT_TABLE_鍜(f) f("\xe8\x47", 0xe847u)  /* U+935C CJK UNIFIED IDEOGRAPH-935C */
#define SJISLIT_TABLE_鍠(f) f("\xe8\x48", 0xe848u)  /* U+9360 CJK UNIFIED IDEOGRAPH-9360 */
#define SJISLIT_TABLE_鍬(f) f("\x8c\x4c", 0x8c4cu)  /* U+936C CJK UNIFIED IDEOGRAPH-936C */
#define SJISLIT_TABLE_鍮(f) f("\xe8\x4a", 0xe84au)  /* U+936E CJK UNIFIED IDEOGRAPH-936E */
#define SJISLIT_TABLE_鍰(f) f("\xee\xc3", 0xeec3u)  /* U+9370 CJK UNIFIED IDEOGRAPH-9370 */
#define SJISLIT_TABLE_鍵(f) f("\x8c\xae", 0x8caeu)  /* U+9375 CJK UNIFIED IDEOGRAPH-9375 */
#define SJISLIT_TABLE_鍼(f) f("\xe8\x49", 0xe849u)  /* U+937C CJK UNIFIED IDEOGRAPH-937C */
#define SJISLIT_TABLE_鍾(f) f("\x8f\xdf", 0x8fdfu)  /* U+937E CJK UNIFIED IDEOGRAPH-937E */
#define SJISLIT_TABLE_鎌(f) f("\x8a\x99", 0x8a99u)  /* U+938C CJK UNIFIED IDEOGRAPH-938C */
#define SJISLIT_TABLE_鎔(f) f("\xe8\x4f", 0xe84fu)  /* U+9394 CJK UNIFIED IDEOGRAPH-9394 */
#define SJISLIT_TABLE_鎖(f) f("\x8d\xbd", 0x8dbdu)  /* U+9396 CJK UNIFIED IDEOGRAPH-9396 */
#define SJISLIT_TABLE_鎗(f) f("\x91\x99", 0x9199u)  /* U+9397 CJK UNIFIED IDEOGRAPH-9397 */
#define SJISLIT_TABLE_鎚(f) f("\x92\xc8", 0x92c8u)  /* U+939A CJK UNIFIED IDEOGRAPH-939A */
#define SJISLIT_TABLE_鎤(f) f("\xee\xc5", 0xeec5u)  /* U+93A4 CJK UNIFIED IDEOGRAPH-93A4 */
#define SJISLIT_TABLE_鎧(f) f("\x8a\x5a", 0x8a5au)  /* U+93A7 CJK UNIFIED IDEOGRAPH-93A7 */
#define SJISLIT_TABLE_鎬(f) f("\xe8\x4d", 0xe84du)  /* U+93AC CJK UNIFIED IDEOGRAPH-93AC */
#define SJISLIT_TABLE_鎭(f) f("\xe8\x4e", 0xe84eu)  /* U+93AD CJK UNIFIED IDEOGRAPH-93AD */
#define SJISLIT_TABLE_鎮(f) f("\x92\xc1", 0x92c1u)  /* U+93AE CJK UNIFIED IDEOGRAPH-93AE */
#define SJISLIT_TABLE_鎰(f) f("\xe8\x4c", 0xe84cu)  /* U+93B0 CJK UNIFIED IDEOGRAPH-93B0 */
#define SJISLIT_TABLE_鎹(f) f("\xe8\x50", 0xe850u)  /* U+93B9 CJK UNIFIED IDEOGRAPH-93B9 */
#define SJISLIT_TABLE_鏃(f) f("\xe8\x56", 0xe856u)  /* U+93C3 CJK UNIFIED IDEOGRAPH-93C3 */
#define SJISLIT_TABLE_鏆(f) f("\xee\xc6", 0xeec6u)  /* U+93C6 CJK UNIFIED IDEOGRAPH-93C6 */
#define SJISLIT_TABLE_鏈(f) f("\xe8\x59", 0xe859u)  /* U+93C8 CJK UNIFIED IDEOGRAPH-93C8 */
#define SJISLIT_TABLE_鏐(f) f("\xe8\x58", 0xe858u)  /* U+93D0 CJK UNIFIED IDEOGRAPH-93D0 */
#define SJISLIT_TABLE_鏑(f) f("\x93\x4c", 0x934cu)  /* U+93D1 CJK UNIFIED IDEOGRAPH-93D1 */
#define SJISLIT_TABLE_鏖(f) f("\xe8\x51", 0xe851u)  /* U+93D6 CJK UNIFIED IDEOGRAPH-93D6 */
#define SJISLIT_TABLE_鏗(f) f("\xe8\x52", 0xe852u)  /* U+93D7 CJK UNIFIED IDEOGRAPH-93D7 */
#define SJISLIT_TABLE_鏘(f) f("\xe8\x55", 0xe855u)  /* U+93D8 CJK UNIFIED IDEOGRAPH-93D8 */
#define SJISLIT_TABLE_鏝(f) f("\xe8\x57", 0xe857u)  /* U+93DD CJK UNIFIED IDEOGRAPH-93DD */
#define SJISLIT_TABLE_鏞(f) f("\xee\xc7", 0xeec7u)  /* U+93DE CJK UNIFIED IDEOGRAPH-93DE */
#define SJISLIT_TABLE_鏡(f) f("\x8b\xbe", 0x8bbeu)  /* U+93E1 CJK UNIFIED IDEOGRAPH-93E1 */
#define SJISLIT_TABLE_鏤(f) f("\xe8\x5a", 0xe85au)  /* U+93E4 CJK UNIFIED IDEOGRAPH-93E4 */
#define SJISLIT_TABLE_鏥(f) f("\xe8\x54", 0xe854u)  /* U+93E5 CJK UNIFIED IDEOGRAPH-93E5 */
#define SJISLIT_TABLE_鏨(f) f("\xe8\x53", 0xe853u)  /* U+93E8 CJK UNIFIED IDEOGRAPH-93E8 */
#define SJISLIT_TABLE_鏸(f) f("\xee\xc8", 0xeec8u)  /* U+93F8 CJK UNIFIED IDEOGRAPH-93F8 */
#define SJISLIT_TABLE_鐃(f) f("\xe8\x5e", 0xe85eu)  /* U+9403 CJK UNIFIED IDEOGRAPH-9403 */
#define SJISLIT_TABLE_鐇(f) f("\xe8\x5f", 0xe85fu)  /* U+9407 CJK UNIFIED IDEOGRAPH-9407 */
#define SJISLIT_TABLE_鐐(f) f("\xe8\x60", 0xe860u)  /* U+9410 CJK UNIFIED IDEOGRAPH-9410 */
#define SJISLIT_TABLE_鐓(f) f("\xe8\x5d", 0xe85du)  /* U+9413 CJK UNIFIED IDEOGRAPH-9413 */
#define SJISLIT_TABLE_鐔(f) f("\xe8\x5c", 0xe85cu)  /* U+9414 CJK UNIFIED IDEOGRAPH-9414 */
#define SJISLIT_TABLE_鐘(f) f("\x8f\xe0", 0x8fe0u)  /* U+9418 CJK UNIFIED IDEOGRAPH-9418 */
#define SJISLIT_TABLE_鐙(f) f("\x93\xa8", 0x93a8u)  /* U+9419 CJK UNIFIED IDEOGRAPH-9419 */
#define SJISLIT_TABLE_鐚(f) f("\xe8\x5b", 0xe85bu)  /* U+941A CJK UNIFIED IDEOGRAPH-941A */
#define SJISLIT_TABLE_鐡(f) f("\xe8\x64", 0xe864u)  /* U+9421 CJK UNIFIED IDEOGRAPH-9421 */
#define SJISLIT_TABLE_鐫(f) f("\xe8\x62", 0xe862u)  /* U+942B CJK UNIFIED IDEOGRAPH-942B */
#define SJISLIT_TABLE_鐱(f) f("\xee\xc9", 0xeec9u)  /* U+9431 CJK UNIFIED IDEOGRAPH-9431 */
#define SJISLIT_TABLE_鐵(f) f("\xe8\x63", 0xe863u)  /* U+9435 CJK UNIFIED IDEOGRAPH-9435 */
#define SJISLIT_TABLE_鐶(f) f("\xe8\x61", 0xe861u)  /* U+9436 CJK UNIFIED IDEOGRAPH-9436 */
#define SJISLIT_TABLE_鐸(f) f("\x91\xf6", 0x91f6u)  /* U+9438 CJK UNIFIED IDEOGRAPH-9438 */
#define SJISLIT_TABLE_鐺(f) f("\xe8\x65", 0xe865u)  /* U+943A CJK UNIFIED IDEOGRAPH-943A */
#define SJISLIT_TABLE_鑁(f) f("\xe8\x66", 0xe866u)  /* U+9441 CJK UNIFIED IDEOGRAPH-9441 */
#define SJISLIT_TABLE_鑄(f) f("\xe8\x68", 0xe868u)  /* U+9444 CJK UNIFIED IDEOGRAPH-9444 */
#define SJISLIT_TABLE_鑅(f) f("\xee\xca", 0xeecau)  /* U+9445 CJK UNIFIED IDEOGRAPH-9445 */
#define SJISLIT_TABLE_鑈(f) f("\xee\xcb", 0xeecbu)  /* U+9448 CJK UNIFIED IDEOGRAPH-9448 */
#define SJISLIT_TABLE_鑑(f) f("\x8a\xd3", 0x8ad3u)  /* U+9451 CJK UNIFIED IDEOGRAPH-9451 */
#define SJISLIT_TABLE_鑒(f) f("\xe8\x67", 0xe867u)  /* U+9452 CJK UNIFIED IDEOGRAPH-9452 */
#define SJISLIT_TABLE_鑓(f) f("\x96\xf8", 0x96f8u)  /* U+9453 CJK UNIFIED IDEOGRAPH-9453 */
#define SJISLIT_TABLE_鑚(f) f("\xe8\x73", 0xe873u)  /* U+945A CJK UNIFIED IDEOGRAPH-945A */
#define SJISLIT_TABLE_鑛(f) f("\xe8\x69", 0xe869u)  /* U+945B CJK UNIFIED IDEOGRAPH-945B */
#define SJISLIT_TABLE_鑞(f) f("\xe8\x6c", 0xe86cu)  /* U+945E CJK UNIFIED IDEOGRAPH-945E */
#define SJISLIT_TABLE_鑠(f) f("\xe8\x6a", 0xe86au)  /* U+9460 CJK UNIFIED IDEOGRAPH-9460 */
#define SJISLIT_TABLE_鑢(f) f("\xe8\x6b", 0xe86bu)  /* U+9462 CJK UNIFIED IDEOGRAPH-9462 */
#define SJISLIT_TABLE_鑪(f) f("\xe8\x6d", 0xe86du)  /* U+946A CJK UNIFIED IDEOGRAPH-946A */
#define SJISLIT_TABLE_鑰(f) f("\xe8\x6f", 0xe86fu)  /* U+9470 CJK UNIFIED IDEOGRAPH-9470 */
#define SJISLIT_TABLE_鑵(f) f("\xe8\x70", 0xe870u)  /* U+9475 CJK UNIFIED IDEOGRAPH-9475 */
#define SJISLIT_TABLE_鑷(f) f("\xe8\x71", 0xe871u)  /* U+9477 CJK UNIFIED IDEOGRAPH-9477 */
#define SJISLIT_TABLE_鑼(f) f("\xe8\x74", 0xe874u)  /* U+947C CJK UNIFIED IDEOGRAPH-947C */
#define SJISLIT_TABLE_鑽(f) f("\xe8\x72", 0xe872u)  /* U+947D CJK UNIFIED IDEOGRAPH-947D */
#define SJISLIT_TABLE_鑾(f) f("\xe8\x75", 0xe875u)  /* U+947E CJK UNIFIED IDEOGRAPH-947E */
#define SJISLIT_TABLE_鑿(f) f("\xe8\x77", 0xe877u)  /* U+947F CJK UNIFIED IDEOGRAPH-947F */
#define SJISLIT_TABLE_钁(f) f("\xe8\x76", 0xe876u)  /* U+9481 CJK UNIFIED IDEOGRAPH-9481 */
#define SJISLIT_TABLE_長(f) f("\x92\xb7", 0x92b7u)  /* U+9577 CJK UNIFIED IDEOGRAPH-9577 */
#define SJISLIT_TABLE_門(f) f("\x96\xe5", 0x96e5u)  /* U+9580 CJK UNIFIED IDEOGRAPH-9580 */
#define SJISLIT_TABLE_閂(f) f("\xe8\x78", 0xe878u)  /* U+9582 CJK UNIFIED IDEOGRAPH-9582 */
#define SJISLIT_TABLE_閃(f) f("\x91\x4d", 0x914du)  /* U+9583 CJK UNIFIED IDEOGRAPH-9583 */
#define SJISLIT_TABLE_閇(f) f("\xe8\x79", 0xe879u)  /* U+9587 CJK UNIFIED IDEOGRAPH-9587 */
#define SJISLIT_TABLE_閉(f) f("\x95\xc2", 0x95c2u)  /* U+9589 CJK UNIFIED IDEOGRAPH-9589 */
#define SJISLIT_TABLE_閊(f) f("\xe8\x7a", 0xe87au)  /* U+958A CJK UNIFIED IDEOGRAPH-958A */
#define SJISLIT_TABLE_開(f) f("\x8a\x4a", 0x8a4au)  /* U+958B CJK UNIFIED IDEOGRAPH-958B */
#define SJISLIT_TABLE_閏(f) f("\x89\x5b", 0x895bu)  /* U+958F CJK UNIFIED IDEOGRAPH-958F */
#define SJISLIT_TABLE_閑(f) f("\x8a\xd5", 0x8ad5u)  /* U+9591 CJK UNIFIED IDEOGRAPH-9591 */
#define SJISLIT_TABLE_閒(f) f("\xee\xcc", 0xeeccu)  /* U+9592 CJK UNIFIED IDEOGRAPH-9592 */
#define SJISLIT_TABLE_間(f) f("\x8a\xd4", 0x8ad4u)  /* U+9593 CJK UNIFIED IDEOGRAPH-9593 */
#define SJISLIT_TABLE_閔(f) f("\xe8\x7b", 0xe87bu)  /* U+9594 CJK UNIFIED IDEOGRAPH-9594 */
#define SJISLIT_TABLE_閖(f) f("\xe8\x7c", 0xe87cu)  /* U+9596 CJK UNIFIED IDEOGRAPH-9596 */
#define SJISLIT_TABLE_閘(f) f("\xe8\x7d", 0xe87du)  /* U+9598 CJK UNIFIED IDEOGRAPH-9598 */
#define SJISLIT_TABLE_閙(f) f("\xe8\x7e", 0xe87eu)  /* U+9599 CJK UNIFIED IDEOGRAPH-9599 */
#define SJISLIT_TABLE_閠(f) f("\xe8\x80", 0xe880u)  /* U+95A0 CJK UNIFIED IDEOGRAPH-95A0 */
#define SJISLIT_TABLE_関(f) f("\x8a\xd6", 0x8ad6u)  /* U+95A2 CJK UNIFIED IDEOGRAPH-95A2 */
#define SJISLIT_TABLE_閣(f) f("\x8a\x74", 0x8a74u)  /* U+95A3 CJK UNIFIED IDEOGRAPH-95A3 */
#define SJISLIT_TABLE_閤(f) f("\x8d\x7d", 0x8d7du)  /* U+95A4 CJK UNIFIED IDEOGRAPH-95A4 */
#define SJISLIT_TABLE_閥(f) f("\x94\xb4", 0x94b4u)  /* U+95A5 CJK UNIFIED IDEOGRAPH-95A5 */
#define SJISLIT_TABLE_閧(f) f("\xe8\x82", 0xe882u)  /* U+95A7 CJK UNIFIED IDEOGRAPH-95A7 */
#define SJISLIT_TABLE_閨(f) f("\xe8\x81", 0xe881u)  /* U+95A8 CJK UNIFIED IDEOGRAPH-95A8 */
#define SJISLIT_TABLE_閭(f) f("\xe8\x83", 0xe883u)  /* U+95AD CJK UNIFIED IDEOGRAPH-95AD */
#define SJISLIT_TABLE_閲(f) f("\x89\x7b", 0x897bu)  /* U+95B2 CJK UNIFIED IDEOGRAPH-95B2 */
#define SJISLIT_TABLE_閹(f) f("\xe8\x86", 0xe886u)  /* U+95B9 CJK UNIFIED IDEOGRAPH-95B9 */
#define SJISLIT_TABLE_閻(f) f("\xe8\x85", 0xe885u)  /* U+95BB CJK UNIFIED IDEOGRAPH-95BB */
#define SJISLIT_TABLE_閼(f) f("\xe8\x84", 0xe884u)  /* U+95BC CJK UNIFIED IDEOGRAPH-95BC */
#define SJISLIT_TABLE_閾(f) f("\xe8\x87", 0xe887u)  /* U+95BE CJK UNIFIED IDEOGRAPH-95BE */
#define SJISLIT_TABLE_闃(f) f("\xe8\x8a", 0xe88au)  /* U+95C3 CJK UNIFIED IDEOGRAPH-95C3 */
#define SJISLIT_TABLE_闇(f) f("\x88\xc5", 0x88c5u)  /* U+95C7 CJK UNIFIED IDEOGRAPH-95C7 */
#define SJISLIT_TABLE_闊(f) f("\xe8\x88", 0xe888u)  /* U+95CA CJK UNIFIED IDEOGRAPH-95CA */
#define SJISLIT_TABLE_闌(f) f("\xe8\x8c", 0xe88cu)  /* U+95CC CJK UNIFIED IDEOGRAPH-95CC */
#define SJISLIT_TABLE_闍(f) f("\xe8\x8b", 0xe88bu)  /* U+95CD CJK UNIFIED IDEOGRAPH-95CD */
#define SJISLIT_TABLE_闔(f) f("\xe8\x8e", 0xe88eu)  /* U+95D4 CJK UNIFIED IDEOGRAPH-95D4 */
#define SJISLIT_TABLE_闕(f) f("\xe8\x8d", 0xe88du)  /* U+95D5 CJK UNIFIED IDEOGRAPH-95D5 */
#define SJISLIT_TABLE_闖(f) f("\xe8\x8f", 0xe88fu)  /* U+95D6 CJK UNIFIED IDEOGRAPH-95D6 */
#define SJISLIT_TABLE_闘(f) f("\x93\xac", 0x93acu)  /* U+95D8 CJK UNIFIED IDEOGRAPH-95D8 */
#define SJISLIT_TABLE_關(f) f("\xe8\x90", 0xe890u)  /* U+95DC CJK UNIFIED IDEOGRAPH-95DC */
#define SJISLIT_TABLE_闡(f) f("\xe8\x91", 0xe891u)  /* U+95E1 CJK UNIFIED IDEOGRAPH-95E1 */
#define SJISLIT_TABLE_闢(f) f("\xe8\x93", 0xe893u)  /* U+95E2 CJK UNIFIED IDEOGRAPH-95E2 */
#define SJISLIT_TABLE_闥(f) f("\xe8\x92", 0xe892u)  /* U+95E5 CJK UNIFIED IDEOGRAPH-95E5 */
#define SJISLIT_TABLE_阜(f) f("\x95\x8c", 0x958cu)  /* U+961C CJK UNIFIED IDEOGRAPH-961C */
#define SJISLIT_TABLE_阡(f) f("\xe8\x94", 0xe894u)  /* U+9621 CJK UNIFIED IDEOGRAPH-9621 */
#define SJISLIT_TABLE_阨(f) f("\xe8\x95", 0xe895u)  /* U+9628 CJK UNIFIED IDEOGRAPH-9628 */
#define SJISLIT_TABLE_阪(f) f("\x8d\xe3", 0x8de3u)  /* U+962A CJK UNIFIED IDEOGRAPH-962A */
#define SJISLIT_TABLE_阮(f) f("\xe8\x96", 0xe896u)  /* U+962E CJK UNIFIED IDEOGRAPH-962E */
#define SJISLIT_TABLE_阯(f) f("\xe8\x97", 0xe897u)  /* U+962F CJK UNIFIED IDEOGRAPH-962F */
#define SJISLIT_TABLE_防(f) f("\x96\x68", 0x9668u)  /* U+9632 CJK UNIFIED IDEOGRAPH-9632 */
#define SJISLIT_TABLE_阻(f) f("\x91\x6a", 0x916au)  /* U+963B CJK UNIFIED IDEOGRAPH-963B */
#define SJISLIT_TABLE_阿(f) f("\x88\xa2", 0x88a2u)  /* U+963F CJK UNIFIED IDEOGRAPH-963F */
#define SJISLIT_TABLE_陀(f) f("\x91\xc9", 0x91c9u)  /* U+9640 CJK UNIFIED IDEOGRAPH-9640 */
#define SJISLIT_TABLE_陂(f) f("\xe8\x98", 0xe898u)  /* U+9642 CJK UNIFIED IDEOGRAPH-9642 */
#define SJISLIT_TABLE_附(f) f("\x95\x8d", 0x958du)  /* U+9644 CJK UNIFIED IDEOGRAPH-9644 */
#define SJISLIT_TABLE_陋(f) f("\xe8\x9b", 0xe89bu)  /* U+964B CJK UNIFIED IDEOGRAPH-964B */
#define SJISLIT_TABLE_陌(f) f("\xe8\x99", 0xe899u)  /* U+964C CJK UNIFIED IDEOGRAPH-964C */
#define SJISLIT_TABLE_降(f) f("\x8d\x7e", 0x8d7eu)  /* U+964D CJK UNIFIED IDEOGRAPH-964D */
#define SJISLIT_TABLE_陏(f) f("\xe8\x9a", 0xe89au)  /* U+964F CJK UNIFIED IDEOGRAPH-964F */
#define SJISLIT_TABLE_限(f) f("\x8c\xc0", 0x8cc0u)  /* U+9650 CJK UNIFIED IDEOGRAPH-9650 */
#define SJISLIT_TABLE_陛(f) f("\x95\xc3", 0x95c3u)  /* U+965B CJK UNIFIED IDEOGRAPH-965B */
#define SJISLIT_TABLE_陜(f) f("\xe8\x9d", 0xe89du)  /* U+965C CJK UNIFIED IDEOGRAPH-965C */
#define SJISLIT_TABLE_陝(f) f("\xe8\x9f", 0xe89fu)  /* U+965D CJK UNIFIED IDEOGRAPH-965D */
#define SJISLIT_TABLE_陞(f) f("\xe8\x9e", 0xe89eu)  /* U+965E CJK UNIFIED IDEOGRAPH-965E */
#define SJISLIT_TABLE_陟(f) f("\xe8\xa0", 0xe8a0u)  /* U+965F CJK UNIFIED IDEOGRAPH-965F */
#define SJISLIT_TABLE_院(f) f("\x89\x40", 0x8940u)  /* U+9662 CJK UNIFIED IDEOGRAPH-9662 */
#define SJISLIT_TABLE_陣(f) f("\x90\x77", 0x9077u)  /* U+9663 CJK UNIFIED IDEOGRAPH-9663 */
#define SJISLIT_TABLE_除(f) f("\x8f\x9c", 0x8f9cu)  /* U+9664 CJK UNIFIED IDEOGRAPH-9664 */
#define SJISLIT_TABLE_陥(f) f("\x8a\xd7", 0x8ad7u)  /* U+9665 CJK UNIFIED IDEOGRAPH-9665 */
#define SJISLIT_TABLE_陦(f) f("\xe8\xa1", 0xe8a1u)  /* U+9666 CJK UNIFIED IDEOGRAPH-9666 */
#define SJISLIT_TABLE_陪(f) f("\x94\x86", 0x9486u)  /* U+966A CJK UNIFIED IDEOGRAPH-966A */
#define SJISLIT_TABLE_陬(f) f("\xe8\xa3", 0xe8a3u)  /* U+966C CJK UNIFIED IDEOGRAPH-966C */
#define SJISLIT_TABLE_陰(f) f("\x89\x41", 0x8941u)  /* U+9670 CJK UNIFIED IDEOGRAPH-9670 */
#define SJISLIT_TABLE_陲(f) f("\xe8\xa2", 0xe8a2u)  /* U+9672 CJK UNIFIED IDEOGRAPH-9672 */
#define SJISLIT_TABLE_陳(f) f("\x92\xc2", 0x92c2u)  /* U+9673 CJK UNIFIED IDEOGRAPH-9673 */
#define SJISLIT_TABLE_陵(f) f("\x97\xcb", 0x97cbu)  /* U+9675 CJK UNIFIED IDEOGRAPH-9675 */
#define SJISLIT_TABLE_陶(f) f("\x93\xa9", 0x93a9u)  /* U+9676 CJK UNIFIED IDEOGRAPH-9676 */
#define SJISLIT_TABLE_陷(f) f("\xe8\x9c", 0xe89cu)  /* U+9677 CJK UNIFIED IDEOGRAPH-9677 */
#define SJISLIT_TABLE_陸(f) f("\x97\xa4", 0x97a4u)  /* U+9678 CJK UNIFIED IDEOGRAPH-9678 */
#define SJISLIT_TABLE_険(f) f("\x8c\xaf", 0x8cafu)  /* U+967A CJK UNIFIED IDEOGRAPH-967A */
#define SJISLIT_TABLE_陽(f) f("\x97\x7a", 0x977au)  /* U+967D CJK UNIFIED IDEOGRAPH-967D */
#define SJISLIT_TABLE_隅(f) f("\x8b\xf7", 0x8bf7u)  /* U+9685 CJK UNIFIED IDEOGRAPH-9685 */
#define SJISLIT_TABLE_隆(f) f("\x97\xb2", 0x97b2u)  /* U+9686 CJK UNIFIED IDEOGRAPH-9686 */
#define SJISLIT_TABLE_隈(f) f("\x8c\x47", 0x8c47u)  /* U+9688 CJK UNIFIED IDEOGRAPH-9688 */
#define SJISLIT_TABLE_隊(f) f("\x91\xe0", 0x91e0u)  /* U+968A CJK UNIFIED IDEOGRAPH-968A */
#define SJISLIT_TABLE_隋(f) f("\xe4\x40", 0xe440u)  /* U+968B CJK UNIFIED IDEOGRAPH-968B */
#define SJISLIT_TABLE_隍(f) f("\xe8\xa4", 0xe8a4u)  /* U+968D CJK UNIFIED IDEOGRAPH-968D */
#define SJISLIT_TABLE_階(f) f("\x8a\x4b", 0x8a4bu)  /* U+968E CJK UNIFIED IDEOGRAPH-968E */
#define SJISLIT_TABLE_随(f) f("\x90\x8f", 0x908fu)  /* U+968F CJK UNIFIED IDEOGRAPH-968F */
#define SJISLIT_TABLE_隔(f) f("\x8a\x75", 0x8a75u)  /* U+9694 CJK UNIFIED IDEOGRAPH-9694 */
#define SJISLIT_TABLE_隕(f) f("\xe8\xa6", 0xe8a6u)  /* U+9695 CJK UNIFIED IDEOGRAPH-9695 */
#define SJISLIT_TABLE_隗(f) f("\xe8\xa7", 0xe8a7u)  /* U+9697 CJK UNIFIED IDEOGRAPH-9697 */
#define SJISLIT_TABLE_隘(f) f("\xe8\xa5", 0xe8a5u)  /* U+9698 CJK UNIFIED IDEOGRAPH-9698 */
#define SJISLIT_TABLE_隙(f) f("\x8c\x84", 0x8c84u)  /* U+9699 CJK UNIFIED IDEOGRAPH-9699 */
#define SJISLIT_TABLE_際(f) f("\x8d\xdb", 0x8ddbu)  /* U+969B CJK UNIFIED IDEOGRAPH-969B */
#define SJISLIT_TABLE_障(f) f("\x8f\xe1", 0x8fe1u)  /* U+969C CJK UNIFIED IDEOGRAPH-969C */
#define SJISLIT_TABLE_隝(f) f("\xee\xcf", 0xeecfu)  /* U+969D CJK UNIFIED IDEOGRAPH-969D */
#define SJISLIT_TABLE_隠(f) f("\x89\x42", 0x8942u)  /* U+96A0 CJK UNIFIED IDEOGRAPH-96A0 */
#define SJISLIT_TABLE_隣(f) f("\x97\xd7", 0x97d7u)  /* U+96A3 CJK UNIFIED IDEOGRAPH-96A3 */
#define SJISLIT_TABLE_隧(f) f("\xe8\xa9", 0xe8a9u)  /* U+96A7 CJK UNIFIED IDEOGRAPH-96A7 */
#define SJISLIT_TABLE_隨(f) f("\xe7\xac", 0xe7acu)  /* U+96A8 CJK UNIFIED IDEOGRAPH-96A8 */
#define SJISLIT_TABLE_險(f) f("\xe8\xa8", 0xe8a8u)  /* U+96AA CJK UNIFIED IDEOGRAPH-96AA */
#define SJISLIT_TABLE_隯(f) f("\xee\xd0", 0xeed0u)  /* U+96AF CJK UNIFIED IDEOGRAPH-96AF */
#define SJISLIT_TABLE_隰(f) f("\xe8\xac", 0xe8acu)  /* U+96B0 CJK UNIFIED IDEOGRAPH-96B0 */
#define SJISLIT_TABLE_隱(f) f("\xe8\xaa", 0xe8aau)  /* U+96B1 CJK UNIFIED IDEOGRAPH-96B1 */
#define SJISLIT_TABLE_隲(f) f("\xe8\xab", 0xe8abu)  /* U+96B2 CJK UNIFIED IDEOGRAPH-96B2 */
#define SJISLIT_TABLE_隴(f) f("\xe8\xad", 0xe8adu)  /* U+96B4 CJK UNIFIED IDEOGRAPH-96B4 */
#define SJISLIT_TABLE_隶(f) f("\xe8\xae", 0xe8aeu)  /* U+96B6 CJK UNIFIED IDEOGRAPH-96B6 */
#define SJISLIT_TABLE_隷(f) f("\x97\xea", 0x97eau)  /* U+96B7 CJK UNIFIED IDEOGRAPH-96B7 */
#define SJISLIT_TABLE_隸(f) f("\xe8\xaf", 0xe8afu)  /* U+96B8 CJK UNIFIED IDEOGRAPH-96B8 */
#define SJISLIT_TABLE_隹(f) f("\xe8\xb0", 0xe8b0u)  /* U+96B9 CJK UNIFIED IDEOGRAPH-96B9 */
#define SJISLIT_TABLE_隻(f) f("\x90\xc7", 0x90c7u)  /* U+96BB CJK UNIFIED IDEOGRAPH-96BB */
#define SJISLIT_TABLE_隼(f) f("\x94\xb9", 0x94b9u)  /* U+96BC CJK UNIFIED IDEOGRAPH-96BC */
#define SJISLIT_TABLE_雀(f) f("\x90\x9d", 0x909du)  /* U+96C0 CJK UNIFIED IDEOGRAPH-96C0 */
#define SJISLIT_TABLE_雁(f) f("\x8a\xe5", 0x8ae5u)  /* U+96C1 CJK UNIFIED IDEOGRAPH-96C1 */
#define SJISLIT_TABLE_雄(f) f("\x97\x59", 0x9759u)  /* U+96C4 CJK UNIFIED IDEOGRAPH-96C4 */
#define SJISLIT_TABLE_雅(f) f("\x89\xeb", 0x89ebu)  /* U+96C5 CJK UNIFIED IDEOGRAPH-96C5 */
#define SJISLIT_TABLE_集(f) f("\x8f\x57", 0x8f57u)  /* U+96C6 CJK UNIFIED IDEOGRAPH-96C6 */
#define SJISLIT_TABLE_雇(f) f("\x8c\xd9", 0x8cd9u)  /* U+96C7 CJK UNIFIED IDEOGRAPH-96C7 */
#define SJISLIT_TABLE_雉(f) f("\xe8\xb3", 0xe8b3u)  /* U+96C9 CJK UNIFIED IDEOGRAPH-96C9 */
#define SJISLIT_TABLE_雋(f) f("\xe8\xb2", 0xe8b2u)  /* U+96CB CJK UNIFIED IDEOGRAPH-96CB */
#define SJISLIT_TABLE_雌(f) f("\x8e\x93", 0x8e93u)  /* U+96CC CJK UNIFIED IDEOGRAPH-96CC */
#define SJISLIT_TABLE_雍(f) f("\xe8\xb4", 0xe8b4u)  /* U+96CD CJK UNIFIED IDEOGRAPH-96CD */
#define SJISLIT_TABLE_雎(f) f("\xe8\xb1", 0xe8b1u)  /* U+96CE CJK UNIFIED IDEOGRAPH-96CE */
#define SJISLIT_TABLE_雑(f) f("\x8e\x47", 0x8e47u)  /* U+96D1 CJK UNIFIED IDEOGRAPH-96D1 */
#define SJISLIT_TABLE_雕(f) f("\xe8\xb8", 0xe8b8u)  /* U+96D5 CJK UNIFIED IDEOGRAPH-96D5 */
#define SJISLIT_TABLE_雖(f) f("\xe5\xab", 0xe5abu)  /* U+96D6 CJK UNIFIED IDEOGRAPH-96D6 */
#define SJISLIT_TABLE_雙(f) f("\x99\xd4", 0x99d4u)  /* U+96D9 CJK UNIFIED IDEOGRAPH-96D9 */
#define SJISLIT_TABLE_雛(f) f("\x90\x97", 0x9097u)  /* U+96DB CJK UNIFIED IDEOGRAPH-96DB */
#define SJISLIT_TABLE_雜(f) f("\xe8\xb6", 0xe8b6u)  /* U+96DC CJK UNIFIED IDEOGRAPH-96DC */
#define SJISLIT_TABLE_離(f) f("\x97\xa3", 0x97a3u)  /* U+96E2 CJK UNIFIED IDEOGRAPH-96E2 */
#define SJISLIT_TABLE_難(f) f("\x93\xef", 0x93efu)  /* U+96E3 CJK UNIFIED IDEOGRAPH-96E3 */
#define SJISLIT_TABLE_雨(f) f("\x89\x4a", 0x894au)  /* U+96E8 CJK UNIFIED IDEOGRAPH-96E8 */
#define SJISLIT_TABLE_雪(f) f("\x90\xe1", 0x90e1u)  /* U+96EA CJK UNIFIED IDEOGRAPH-96EA */
#define SJISLIT_TABLE_雫(f) f("\x8e\xb4", 0x8eb4u)  /* U+96EB CJK UNIFIED IDEOGRAPH-96EB */
#define SJISLIT_TABLE_雰(f) f("\x95\xb5", 0x95b5u)  /* U+96F0 CJK UNIFIED IDEOGRAPH-96F0 */
#define SJISLIT_TABLE_雲(f) f("\x89\x5f", 0x895fu)  /* U+96F2 CJK UNIFIED IDEOGRAPH-96F2 */
#define SJISLIT_TABLE_零(f) f("\x97\xeb", 0x97ebu)  /* U+96F6 CJK UNIFIED IDEOGRAPH-96F6 */
#define SJISLIT_TABLE_雷(f) f("\x97\x8b", 0x978bu)  /* U+96F7 CJK UNIFIED IDEOGRAPH-96F7 */
#define SJISLIT_TABLE_雹(f) f("\xe8\xb9", 0xe8b9u)  /* U+96F9 CJK UNIFIED IDEOGRAPH-96F9 */
#define SJISLIT_TABLE_電(f) f("\x93\x64", 0x9364u)  /* U+96FB CJK UNIFIED IDEOGRAPH-96FB */
#define SJISLIT_TABLE_需(f) f("\x8e\xf9", 0x8ef9u)  /* U+9700 CJK UNIFIED IDEOGRAPH-9700 */
#define SJISLIT_TABLE_霄(f) f("\xe8\xba", 0xe8bau)  /* U+9704 CJK UNIFIED IDEOGRAPH-9704 */
#define SJISLIT_TABLE_霆(f) f("\xe8\xbb", 0xe8bbu)  /* U+9706 CJK UNIFIED IDEOGRAPH-9706 */
#define SJISLIT_TABLE_震(f) f("\x90\x6b", 0x906bu)  /* U+9707 CJK UNIFIED IDEOGRAPH-9707 */
#define SJISLIT_TABLE_霈(f) f("\xe8\xbc", 0xe8bcu)  /* U+9708 CJK UNIFIED IDEOGRAPH-9708 */
#define SJISLIT_TABLE_霊(f) f("\x97\xec", 0x97ecu)  /* U+970A CJK UNIFIED IDEOGRAPH-970A */
#define SJISLIT_TABLE_霍(f) f("\xe8\xb7", 0xe8b7u)  /* U+970D CJK UNIFIED IDEOGRAPH-970D */
#define SJISLIT_TABLE_霎(f) f("\xe8\xbe", 0xe8beu)  /* U+970E CJK UNIFIED IDEOGRAPH-970E */
#define SJISLIT_TABLE_霏(f) f("\xe8\xc0", 0xe8c0u)  /* U+970F CJK UNIFIED IDEOGRAPH-970F */
#define SJISLIT_TABLE_霑(f) f("\xe8\xbf", 0xe8bfu)  /* U+9711 CJK UNIFIED IDEOGRAPH-9711 */
#define SJISLIT_TABLE_霓(f) f("\xe8\xbd", 0xe8bdu)  /* U+9713 CJK UNIFIED IDEOGRAPH-9713 */
#define SJISLIT_TABLE_霖(f) f("\xe8\xc1", 0xe8c1u)  /* U+9716 CJK UNIFIED IDEOGRAPH-9716 */
#define SJISLIT_TABLE_霙(f) f("\xe8\xc2", 0xe8c2u)  /* U+9719 CJK UNIFIED IDEOGRAPH-9719 */
#define SJISLIT_TABLE_霜(f) f("\x91\x9a", 0x919au)  /* U+971C CJK UNIFIED IDEOGRAPH-971C */
#define SJISLIT_TABLE_霞(f) f("\x89\xe0", 0x89e0u)  /* U+971E CJK UNIFIED IDEOGRAPH-971E */
#define SJISLIT_TABLE_霤(f) f("\xe8\xc3", 0xe8c3u)  /* U+9724 CJK UNIFIED IDEOGRAPH-9724 */
#define SJISLIT_TABLE_霧(f) f("\x96\xb6", 0x96b6u)  /* U+9727 CJK UNIFIED IDEOGRAPH-9727 */
#define SJISLIT_TABLE_霪(f) f("\xe8\xc4", 0xe8c4u)  /* U+972A CJK UNIFIED IDEOGRAPH-972A */
#define SJISLIT_TABLE_霰(f) f("\xe8\xc5", 0xe8c5u)  /* U+9730 CJK UNIFIED IDEOGRAPH-9730 */
#define SJISLIT_TABLE_露(f) f("\x98\x49", 0x9849u)  /* U+9732 CJK UNIFIED IDEOGRAPH-9732 */
#define SJISLIT_TABLE_霳(f) f("\xee\xd1", 0xeed1u)  /* U+9733 CJK UNIFIED IDEOGRAPH-9733 */
#define SJISLIT_TABLE_霸(f) f("\x9e\x50", 0x9e50u)  /* U+9738 CJK UNIFIED IDEOGRAPH-9738 */
#define SJISLIT_TABLE_霹(f) f("\xe8\xc6", 0xe8c6u)  /* U+9739 CJK UNIFIED IDEOGRAPH-9739 */
#define SJISLIT_TABLE_霻(f) f("\xee\xd2", 0xeed2u)  /* U+973B CJK UNIFIED IDEOGRAPH-973B */
#define SJISLIT_TABLE_霽(f) f("\xe8\xc7", 0xe8c7u)  /* U+973D CJK UNIFIED IDEOGRAPH-973D */
#define SJISLIT_TABLE_霾(f) f("\xe8\xc8", 0xe8c8u)  /* U+973E CJK UNIFIED IDEOGRAPH-973E */
#define SJISLIT_TABLE_靂(f) f("\xe8\xcc", 0xe8ccu)  /* U+9742 CJK UNIFIED IDEOGRAPH-9742 */
#define SJISLIT_TABLE_靃(f) f("\xee\xd3", 0xeed3u)  /* U+9743 CJK UNIFIED IDEOGRAPH-9743 */
#define SJISLIT_TABLE_靄(f) f("\xe8\xc9", 0xe8c9u)  /* U+9744 CJK UNIFIED IDEOGRAPH-9744 */
#define SJISLIT_TABLE_靆(f) f("\xe8\xca", 0xe8cau)  /* U+9746 CJK UNIFIED IDEOGRAPH-9746 */
#define SJISLIT_TABLE_靈(f) f("\xe8\xcb", 0xe8cbu)  /* U+9748 CJK UNIFIED IDEOGRAPH-9748 */
#define SJISLIT_TABLE_靉(f) f("\xe8\xcd", 0xe8cdu)  /* U+9749 CJK UNIFIED IDEOGRAPH-9749 */
#define SJISLIT_TABLE_靍(f) f("\xee\xd4", 0xeed4u)  /* U+974D CJK UNIFIED IDEOGRAPH-974D */
#define SJISLIT_TABLE_靏(f) f("\xee\xd5", 0xeed5u)  /* U+974F CJK UNIFIED IDEOGRAPH-974F */
#define SJISLIT_TABLE_靑(f) f("\xee\xd6", 0xeed6u)  /* U+9751 CJK UNIFIED IDEOGRAPH-9751 */
#define SJISLIT_TABLE_青(f) f("\x90\xc2", 0x90c2u)  /* U+9752 CJK UNIFIED IDEOGRAPH-9752 */
#define SJISLIT_TABLE_靕(f) f("\xee\xd7", 0xeed7u)  /* U+9755 CJK UNIFIED IDEOGRAPH-9755 */
#define SJISLIT_TABLE_靖(f) f("\x96\xf5", 0x96f5u)  /* U+9756 CJK UNIFIED IDEOGRAPH-9756 */
#define SJISLIT_TABLE_静(f) f("\x90\xc3", 0x90c3u)  /* U+9759 CJK UNIFIED IDEOGRAPH-9759 */
#define SJISLIT_TABLE_靜(f) f("\xe8\xce", 0xe8ceu)  /* U+975C CJK UNIFIED IDEOGRAPH-975C */
#define SJISLIT_TABLE_非(f) f("\x94\xf1", 0x94f1u)  /* U+975E CJK UNIFIED IDEOGRAPH-975E */
#define SJISLIT_TABLE_靠(f) f("\xe8\xcf", 0xe8cfu)  /* U+9760 CJK UNIFIED IDEOGRAPH-9760 */
#define SJISLIT_TABLE_靡(f) f("\xea\x72", 0xea72u)  /* U+9761 CJK UNIFIED IDEOGRAPH-9761 */
#define SJISLIT_TABLE_面(f) f("\x96\xca", 0x96cau)  /* U+9762 CJK UNIFIED IDEOGRAPH-9762 */
#define SJISLIT_TABLE_靤(f) f("\xe8\xd0", 0xe8d0u)  /* U+9764 CJK UNIFIED IDEOGRAPH-9764 */
#define SJISLIT_TABLE_靦(f) f("\xe8\xd1", 0xe8d1u)  /* U+9766 CJK UNIFIED IDEOGRAPH-9766 */
#define SJISLIT_TABLE_靨(f) f("\xe8\xd2", 0xe8d2u)  /* U+9768 CJK UNIFIED IDEOGRAPH-9768 */
#define SJISLIT_TABLE_革(f) f("\x8a\x76", 0x8a76u)  /* U+9769 CJK UNIFIED IDEOGRAPH-9769 */
#define SJISLIT_TABLE_靫(f) f("\xe8\xd4", 0xe8d4u)  /* U+976B CJK UNIFIED IDEOGRAPH-976B */
#define SJISLIT_TABLE_靭(f) f("\x90\x78", 0x9078u)  /* U+976D CJK UNIFIED IDEOGRAPH-976D */
#define SJISLIT_TABLE_靱(f) f("\xe8\xd5", 0xe8d5u)  /* U+9771 CJK UNIFIED IDEOGRAPH-9771 */
#define SJISLIT_TABLE_靴(f) f("\x8c\x43", 0x8c43u)  /* U+9774 CJK UNIFIED IDEOGRAPH-9774 */
#define SJISLIT_TABLE_靹(f) f("\xe8\xd6", 0xe8d6u)  /* U+9779 CJK UNIFIED IDEOGRAPH-9779 */
#define SJISLIT_TABLE_靺(f) f("\xe8\xda", 0xe8dau)  /* U+977A CJK UNIFIED IDEOGRAPH-977A */
#define SJISLIT_TABLE_靼(f) f("\xe8\xd8", 0xe8d8u)  /* U+977C CJK UNIFIED IDEOGRAPH-977C */
#define SJISLIT_TABLE_鞁(f) f("\xe8\xd9", 0xe8d9u)  /* U+9781 CJK UNIFIED IDEOGRAPH-9781 */
#define SJISLIT_TABLE_鞄(f) f("\x8a\x93", 0x8a93u)  /* U+9784 CJK UNIFIED IDEOGRAPH-9784 */
#define SJISLIT_TABLE_鞅(f) f("\xe8\xd7", 0xe8d7u)  /* U+9785 CJK UNIFIED IDEOGRAPH-9785 */
#define SJISLIT_TABLE_鞆(f) f("\xe8\xdb", 0xe8dbu)  /* U+9786 CJK UNIFIED IDEOGRAPH-9786 */
#define SJISLIT_TABLE_鞋(f) f("\xe8\xdc", 0xe8dcu)  /* U+978B CJK UNIFIED IDEOGRAPH-978B */
#define SJISLIT_TABLE_鞍(f) f("\x88\xc6", 0x88c6u)  /* U+978D CJK UNIFIED IDEOGRAPH-978D */
#define SJISLIT_TABLE_鞏(f) f("\xe8\xdd", 0xe8ddu)  /* U+978F CJK UNIFIED IDEOGRAPH-978F */
#define SJISLIT_TABLE_鞐(f) f("\xe8\xde", 0xe8deu)  /* U+9790 CJK UNIFIED IDEOGRAPH-9790 */
#define SJISLIT_TABLE_鞘(f) f("\x8f\xe2", 0x8fe2u)  /* U+9798 CJK UNIFIED IDEOGRAPH-9798 */
#define SJISLIT_TABLE_鞜(f) f("\xe8\xdf", 0xe8dfu)  /* U+979C CJK UNIFIED IDEOGRAPH-979C */
#define SJISLIT_TABLE_鞠(f) f("\x8b\x66", 0x8b66u)  /* U+97A0 CJK UNIFIED IDEOGRAPH-97A0 */
#define SJISLIT_TABLE_鞣(f) f("\xe8\xe2", 0xe8e2u)  /* U+97A3 CJK UNIFIED IDEOGRAPH-97A3 */
#define SJISLIT_TABLE_鞦(f) f("\xe8\xe1", 0xe8e1u)  /* U+97A6 CJK UNIFIED IDEOGRAPH-97A6 */
#define SJISLIT_TABLE_鞨(f) f("\xe8\xe0", 0xe8e0u)  /* U+97A8 CJK UNIFIED IDEOGRAPH-97A8 */
#define SJISLIT_TABLE_鞫(f) f("\xe6\x91", 0xe691u)  /* U+97AB CJK UNIFIED IDEOGRAPH-97AB */
#define SJISLIT_TABLE_鞭(f) f("\x95\xda", 0x95dau)  /* U+97AD CJK UNIFIED IDEOGRAPH-97AD */
#define SJISLIT_TABLE_鞳(f) f("\xe8\xe3", 0xe8e3u)  /* U+97B3 CJK UNIFIED IDEOGRAPH-97B3 */
#define SJISLIT_TABLE_鞴(f) f("\xe8\xe4", 0xe8e4u)  /* U+97B4 CJK UNIFIED IDEOGRAPH-97B4 */
#define SJISLIT_TABLE_韃(f) f("\xe8\xe5", 0xe8e5u)  /* U+97C3 CJK UNIFIED IDEOGRAPH-97C3 */
#define SJISLIT_TABLE_韆(f) f("\xe8\xe6", 0xe8e6u)  /* U+97C6 CJK UNIFIED IDEOGRAPH-97C6 */
#define SJISLIT_TABLE_韈(f) f("\xe8\xe7", 0xe8e7u)  /* U+97C8 CJK UNIFIED IDEOGRAPH-97C8 */
#define SJISLIT_TABLE_韋(f) f("\xe8\xe8", 0xe8e8u)  /* U+97CB CJK UNIFIED IDEOGRAPH-97CB */
#define SJISLIT_TABLE_韓(f) f("\x8a\xd8", 0x8ad8u)  /* U+97D3 CJK UNIFIED IDEOGRAPH-97D3 */
#define SJISLIT_TABLE_韜(f) f("\xe8\xe9", 0xe8e9u)  /* U+97DC CJK UNIFIED IDEOGRAPH-97DC */
#define SJISLIT_TABLE_韭(f) f("\xe8\xea", 0xe8eau)  /* U+97ED CJK UNIFIED IDEOGRAPH-97ED */
#define SJISLIT_TABLE_韮(f) f("\x94\x42", 0x9442u)  /* U+97EE CJK UNIFIED IDEOGRAPH-97EE */
#define SJISLIT_TABLE_韲(f) f("\xe8\xec", 0xe8ecu)  /* U+97F2 CJK UNIFIED IDEOGRAPH-97F2 */
#define SJISLIT_TABLE_音(f) f("\x89\xb9", 0x89b9u)  /* U+97F3 CJK UNIFIED IDEOGRAPH-97F3 */
#define SJISLIT_TABLE_韵(f) f("\xe8\xef", 0xe8efu)  /* U+97F5 CJK UNIFIED IDEOGRAPH-97F5 */
#define SJISLIT_TABLE_韶(f) f("\xe8\xee", 0xe8eeu)  /* U+97F6 CJK UNIFIED IDEOGRAPH-97F6 */
#define SJISLIT_TABLE_韻(f) f("\x89\x43", 0x8943u)  /* U+97FB CJK UNIFIED IDEOGRAPH-97FB */
#define SJISLIT_TABLE_響(f) f("\x8b\xbf", 0x8bbfu)  /* U+97FF CJK UNIFIED IDEOGRAPH-97FF */
#define SJISLIT_TABLE_頁(f) f("\x95\xc5", 0x95c5u)  /* U+9801 CJK UNIFIED IDEOGRAPH-9801 */
#define SJISLIT_TABLE_頂(f) f("\x92\xb8", 0x92b8u)  /* U+9802 CJK UNIFIED IDEOGRAPH-9802 */
#define SJISLIT_TABLE_頃(f) f("\x8d\xa0", 0x8da0u)  /* U+9803 CJK UNIFIED IDEOGRAPH-9803 */
#define SJISLIT_TABLE_項(f) f("\x8d\x80", 0x8d80u)  /* U+9805 CJK UNIFIED IDEOGRAPH-9805 */
#define SJISLIT_TABLE_順(f) f("\x8f\x87", 0x8f87u)  /* U+9806 CJK UNIFIED IDEOGRAPH-9806 */
#define SJISLIT_TABLE_須(f) f("\x90\x7b", 0x907bu)  /* U+9808 CJK UNIFIED IDEOGRAPH-9808 */
#define SJISLIT_TABLE_頌(f) f("\xe8\xf1", 0xe8f1u)  /* U+980C CJK UNIFIED IDEOGRAPH-980C */
#define SJISLIT_TABLE_頏(f) f("\xe8\xf0", 0xe8f0u)  /* U+980F CJK UNIFIED IDEOGRAPH-980F */
#define SJISLIT_TABLE_預(f) f("\x97\x61", 0x9761u)  /* U+9810 CJK UNIFIED IDEOGRAPH-9810 */
#define SJISLIT_TABLE_頑(f) f("\x8a\xe6", 0x8ae6u)  /* U+9811 CJK UNIFIED IDEOGRAPH-9811 */
#define SJISLIT_TABLE_頒(f) f("\x94\xd0", 0x94d0u)  /* U+9812 CJK UNIFIED IDEOGRAPH-9812 */
#define SJISLIT_TABLE_頓(f) f("\x93\xda", 0x93dau)  /* U+9813 CJK UNIFIED IDEOGRAPH-9813 */
#define SJISLIT_TABLE_頗(f) f("\x90\x9c", 0x909cu)  /* U+9817 CJK UNIFIED IDEOGRAPH-9817 */
#define SJISLIT_TABLE_領(f) f("\x97\xcc", 0x97ccu)  /* U+9818 CJK UNIFIED IDEOGRAPH-9818 */
#define SJISLIT_TABLE_頚(f) f("\x8c\x7a", 0x8c7au)  /* U+981A CJK UNIFIED IDEOGRAPH-981A */
#define SJISLIT_TABLE_頡(f) f("\xe8\xf4", 0xe8f4u)  /* U+9821 CJK UNIFIED IDEOGRAPH-9821 */
#define SJISLIT_TABLE_頤(f) f("\xe8\xf3", 0xe8f3u)  /* U+9824 CJK UNIFIED IDEOGRAPH-9824 */
#define SJISLIT_TABLE_頬(f) f("\x96\x6a", 0x966au)  /* U+982C CJK UNIFIED IDEOGRAPH-982C */
#define SJISLIT_TABLE_頭(f) f("\x93\xaa", 0x93aau)  /* U+982D CJK UNIFIED IDEOGRAPH-982D */
#define SJISLIT_TABLE_頴(f) f("\x89\x6f", 0x896fu)  /* U+9834 CJK UNIFIED IDEOGRAPH-9834 */
#define SJISLIT_TABLE_頷(f) f("\xe8\xf5", 0xe8f5u)  /* U+9837 CJK UNIFIED IDEOGRAPH-9837 */
#define SJISLIT_TABLE_頸(f) f("\xe8\xf2", 0xe8f2u)  /* U+9838 CJK UNIFIED IDEOGRAPH-9838 */
#define SJISLIT_TABLE_頻(f) f("\x95\x70", 0x9570u)  /* U+983B CJK UNIFIED IDEOGRAPH-983B */
#define SJISLIT_TABLE_頼(f) f("\x97\x8a", 0x978au)  /* U+983C CJK UNIFIED IDEOGRAPH-983C */
#define SJISLIT_TABLE_頽(f) f("\xe8\xf6", 0xe8f6u)  /* U+983D CJK UNIFIED IDEOGRAPH-983D */
#define SJISLIT_TABLE_顆(f) f("\xe8\xf7", 0xe8f7u)  /* U+9846 CJK UNIFIED IDEOGRAPH-9846 */
#define SJISLIT_TABLE_顋(f) f("\xe8\xf9", 0xe8f9u)  /* U+984B CJK UNIFIED IDEOGRAPH-984B */
#define SJISLIT_TABLE_題(f) f("\x91\xe8", 0x91e8u)  /* U+984C CJK UNIFIED IDEOGRAPH-984C */
#define SJISLIT_TABLE_額(f) f("\x8a\x7a", 0x8a7au)  /* U+984D CJK UNIFIED IDEOGRAPH-984D */
#define SJISLIT_TABLE_顎(f) f("\x8a\x7b", 0x8a7bu)  /* U+984E CJK UNIFIED IDEOGRAPH-984E */
#define SJISLIT_TABLE_顏(f) f("\xe8\xf8", 0xe8f8u)  /* U+984F CJK UNIFIED IDEOGRAPH-984F */
#define SJISLIT_TABLE_顔(f) f("\x8a\xe7", 0x8ae7u)  /* U+9854 CJK UNIFIED IDEOGRAPH-9854 */
#define SJISLIT_TABLE_顕(f) f("\x8c\xb0", 0x8cb0u)  /* U+9855 CJK UNIFIED IDEOGRAPH-9855 */
#define SJISLIT_TABLE_顗(f) f("\xee\xd8", 0xeed8u)  /* U+9857 CJK UNIFIED IDEOGRAPH-9857 */
#define SJISLIT_TABLE_願(f) f("\x8a\xe8", 0x8ae8u)  /* U+9858 CJK UNIFIED IDEOGRAPH-9858 */
#define SJISLIT_TABLE_顛(f) f("\x93\x5e", 0x935eu)  /* U+985B CJK UNIFIED IDEOGRAPH-985B */
#define SJISLIT_TABLE_類(f) f("\x97\xde", 0x97deu)  /* U+985E CJK UNIFIED IDEOGRAPH-985E */
#define SJISLIT_TABLE_顥(f) f("\xee\xd9", 0xeed9u)  /* U+9865 CJK UNIFIED IDEOGRAPH-9865 */
#define SJISLIT_TABLE_顧(f) f("\x8c\xda", 0x8cdau)  /* U+9867 CJK UNIFIED IDEOGRAPH-9867 */
#define SJISLIT_TABLE_顫(f) f("\xe8\xfa", 0xe8fau)  /* U+986B CJK UNIFIED IDEOGRAPH-986B */
#define SJISLIT_TABLE_顯(f) f("\xe8\xfb", 0xe8fbu)  /* U+986F CJK UNIFIED IDEOGRAPH-986F */
#define SJISLIT_TABLE_顰(f) f("\xe8\xfc", 0xe8fcu)  /* U+9870 CJK UNIFIED IDEOGRAPH-9870 */
#define SJISLIT_TABLE_顱(f) f("\xe9\x40", 0xe940u)  /* U+9871 CJK UNIFIED IDEOGRAPH-9871 */
#define SJISLIT_TABLE_顳(f) f("\xe9\x42", 0xe942u)  /* U+9873 CJK UNIFIED IDEOGRAPH-9873 */
#define SJISLIT_TABLE_顴(f) f("\xe9\x41", 0xe941u)  /* U+9874 CJK UNIFIED IDEOGRAPH-9874 */
#define SJISLIT_TABLE_風(f) f("\x95\x97", 0x9597u)  /* U+98A8 CJK UNIFIED IDEOGRAPH-98A8 */
#define SJISLIT_TABLE_颪(f) f("\xe9\x43", 0xe943u)  /* U+98AA CJK UNIFIED IDEOGRAPH-98AA */
#define SJISLIT_TABLE_颯(f) f("\xe9\x44", 0xe944u)  /* U+98AF CJK UNIFIED IDEOGRAPH-98AF */
#define SJISLIT_TABLE_颱(f) f("\xe9\x45", 0xe945u)  /* U+98B1 CJK UNIFIED IDEOGRAPH-98B1 */
#define SJISLIT_TABLE_颶(f) f("\xe9\x46", 0xe946u)  /* U+98B6 CJK UNIFIED IDEOGRAPH-98B6 */
#define SJISLIT_TABLE_飃(f) f("\xe9\x48", 0xe948u)  /* U+98C3 CJK UNIFIED IDEOGRAPH-98C3 */
#define SJISLIT_TABLE_飄(f) f("\xe9\x47", 0xe947u)  /* U+98C4 CJK UNIFIED IDEOGRAPH-98C4 */
#define SJISLIT_TABLE_飆(f) f("\xe9\x49", 0xe949u)  /* U+98C6 CJK UNIFIED IDEOGRAPH-98C6 */
#define SJISLIT_TABLE_飛(f) f("\x94\xf2", 0x94f2u)  /* U+98DB CJK UNIFIED IDEOGRAPH-98DB */
#define SJISLIT_TABLE_飜(f) f("\xe3\xca", 0xe3cau)  /* U+98DC CJK UNIFIED IDEOGRAPH-98DC */
#define SJISLIT_TABLE_食(f) f("\x90\x48", 0x9048u)  /* U+98DF CJK UNIFIED IDEOGRAPH-98DF */
#define SJISLIT_TABLE_飢(f) f("\x8b\x51", 0x8b51u)  /* U+98E2 CJK UNIFIED IDEOGRAPH-98E2 */
#define SJISLIT_TABLE_飩(f) f("\xe9\x4a", 0xe94au)  /* U+98E9 CJK UNIFIED IDEOGRAPH-98E9 */
#define SJISLIT_TABLE_飫(f) f("\xe9\x4b", 0xe94bu)  /* U+98EB CJK UNIFIED IDEOGRAPH-98EB */
#define SJISLIT_TABLE_飭(f) f("\x99\xaa", 0x99aau)  /* U+98ED CJK UNIFIED IDEOGRAPH-98ED */
#define SJISLIT_TABLE_飮(f) f("\x9f\x5a", 0x9f5au)  /* U+98EE CJK UNIFIED IDEOGRAPH-98EE */
#define SJISLIT_TABLE_飯(f) f("\x94\xd1", 0x94d1u)  /* U+98EF CJK UNIFIED IDEOGRAPH-98EF */
#define SJISLIT_TABLE_飲(f) f("\x88\xf9", 0x88f9u)  /* U+98F2 CJK UNIFIED IDEOGRAPH-98F2 */
#define SJISLIT_TABLE_飴(f) f("\x88\xb9", 0x88b9u)  /* U+98F4 CJK UNIFIED IDEOGRAPH-98F4 */
#define SJISLIT_TABLE_飼(f) f("\x8e\x94", 0x8e94u)  /* U+98FC CJK UNIFIED IDEOGRAPH-98FC */
#define SJISLIT_TABLE_飽(f) f("\x96\x4f", 0x964fu)  /* U+98FD CJK UNIFIED IDEOGRAPH-98FD */
#define SJISLIT_TABLE_飾(f) f("\x8f\xfc", 0x8ffcu)  /* U+98FE CJK UNIFIED IDEOGRAPH-98FE */
#define SJISLIT_TABLE_餃(f) f("\xe9\x4c", 0xe94cu)  /* U+9903 CJK UNIFIED IDEOGRAPH-9903 */
#define SJISLIT_TABLE_餅(f) f("\x96\xdd", 0x96ddu)  /* U+9905 CJK UNIFIED IDEOGRAPH-9905 */
#define SJISLIT_TABLE_餉(f) f("\xe9\x4d", 0xe94du)  /* U+9909 CJK UNIFIED IDEOGRAPH-9909 */
#define SJISLIT_TABLE_養(f) f("\x97\x7b", 0x977bu)  /* U+990A CJK UNIFIED IDEOGRAPH-990A */
#define SJISLIT_TABLE_餌(f) f("\x89\x61", 0x8961u)  /* U+990C CJK UNIFIED IDEOGRAPH-990C */
#define SJISLIT_TABLE_餐(f) f("\x8e\x60", 0x8e60u)  /* U+9910 CJK UNIFIED IDEOGRAPH-9910 */
#define SJISLIT_TABLE_餒(f) f("\xe9\x4e", 0xe94eu)  /* U+9912 CJK UNIFIED IDEOGRAPH-9912 */
#define SJISLIT_TABLE_餓(f) f("\x89\xec", 0x89ecu)  /* U+9913 CJK UNIFIED IDEOGRAPH-9913 */
#define SJISLIT_TABLE_餔(f) f("\xe9\x4f", 0xe94fu)  /* U+9914 CJK UNIFIED IDEOGRAPH-9914 */
#define SJISLIT_TABLE_餘(f) f("\xe9\x50", 0xe950u)  /* U+9918 CJK UNIFIED IDEOGRAPH-9918 */
#define SJISLIT_TABLE_餝(f) f("\xe9\x52", 0xe952u)  /* U+991D CJK UNIFIED IDEOGRAPH-991D */
#define SJISLIT_TABLE_餞(f) f("\xe9\x53", 0xe953u)  /* U+991E CJK UNIFIED IDEOGRAPH-991E */
#define SJISLIT_TABLE_餠(f) f("\xe9\x55", 0xe955u)  /* U+9920 CJK UNIFIED IDEOGRAPH-9920 */
#define SJISLIT_TABLE_餡(f) f("\xe9\x51", 0xe951u)  /* U+9921 CJK UNIFIED IDEOGRAPH-9921 */
#define SJISLIT_TABLE_餤(f) f("\xe9\x54", 0xe954u)  /* U+9924 CJK UNIFIED IDEOGRAPH-9924 */
#define SJISLIT_TABLE_餧(f) f("\xee\xdc", 0xeedcu)  /* U+9927 CJK UNIFIED IDEOGRAPH-9927 */
#define SJISLIT_TABLE_館(f) f("\x8a\xd9", 0x8ad9u)  /* U+9928 CJK UNIFIED IDEOGRAPH-9928 */
#define SJISLIT_TABLE_餬(f) f("\xe9\x56", 0xe956u)  /* U+992C CJK UNIFIED IDEOGRAPH-992C */
#define SJISLIT_TABLE_餮(f) f("\xe9\x57", 0xe957u)  /* U+992E CJK UNIFIED IDEOGRAPH-992E */
#define SJISLIT_TABLE_餽(f) f("\xe9\x58", 0xe958u)  /* U+993D CJK UNIFIED IDEOGRAPH-993D */
#define SJISLIT_TABLE_餾(f) f("\xe9\x59", 0xe959u)  /* U+993E CJK UNIFIED IDEOGRAPH-993E */
#define SJISLIT_TABLE_饂(f) f("\xe9\x5a", 0xe95au)  /* U+9942 CJK UNIFIED IDEOGRAPH-9942 */
#define SJISLIT_TABLE_饅(f) f("\xe9\x5c", 0xe95cu)  /* U+9945 CJK UNIFIED IDEOGRAPH-9945 */
#define SJISLIT_TABLE_饉(f) f("\xe9\x5b", 0xe95bu)  /* U+9949 CJK UNIFIED IDEOGRAPH-9949 */
#define SJISLIT_TABLE_饋(f) f("\xe9\x5e", 0xe95eu)  /* U+994B CJK UNIFIED IDEOGRAPH-994B */
#define SJISLIT_TABLE_饌(f) f("\xe9\x61", 0xe961u)  /* U+994C CJK UNIFIED IDEOGRAPH-994C */
#define SJISLIT_TABLE_饐(f) f("\xe9\x5d", 0xe95du)  /* U+9950 CJK UNIFIED IDEOGRAPH-9950 */
#define SJISLIT_TABLE_饑(f) f("\xe9\x5f", 0xe95fu)  /* U+9951 CJK UNIFIED IDEOGRAPH-9951 */
#define SJISLIT_TABLE_饒(f) f("\xe9\x60", 0xe960u)  /* U+9952 CJK UNIFIED IDEOGRAPH-9952 */
#define SJISLIT_TABLE_饕(f) f("\xe9\x62", 0xe962u)  /* U+9955 CJK UNIFIED IDEOGRAPH-9955 */
#define SJISLIT_TABLE_饗(f) f("\x8b\xc0", 0x8bc0u)  /* U+9957 CJK UNIFIED IDEOGRAPH-9957 */
#define SJISLIT_TABLE_首(f) f("\x8e\xf1", 0x8ef1u)  /* U+9996 CJK UNIFIED IDEOGRAPH-9996 */
#define SJISLIT_TABLE_馗(f) f("\xe9\x63", 0xe963u)  /* U+9997 CJK UNIFIED IDEOGRAPH-9997 */
#define SJISLIT_TABLE_馘(f) f("\xe9\x64", 0xe964u)  /* U+9998 CJK UNIFIED IDEOGRAPH-9998 */
#define SJISLIT_TABLE_香(f) f("\x8d\x81", 0x8d81u)  /* U+9999 CJK UNIFIED IDEOGRAPH-9999 */
#define SJISLIT_TABLE_馞(f) f("\xee\xde", 0xeedeu)  /* U+999E CJK UNIFIED IDEOGRAPH-999E */
#define SJISLIT_TABLE_馥(f) f("\xe9\x65", 0xe965u)  /* U+99A5 CJK UNIFIED IDEOGRAPH-99A5 */
#define SJISLIT_TABLE_馨(f) f("\x8a\x5d", 0x8a5du)  /* U+99A8 CJK UNIFIED IDEOGRAPH-99A8 */
#define SJISLIT_TABLE_馬(f) f("\x94\x6e", 0x946eu)  /* U+99AC CJK UNIFIED IDEOGRAPH-99AC */
#define SJISLIT_TABLE_馭(f) f("\xe9\x66", 0xe966u)  /* U+99AD CJK UNIFIED IDEOGRAPH-99AD */
#define SJISLIT_TABLE_馮(f) f("\xe9\x67", 0xe967u)  /* U+99AE CJK UNIFIED IDEOGRAPH-99AE */
#define SJISLIT_TABLE_馳(f) f("\x92\x79", 0x9279u)  /* U+99B3 CJK UNIFIED IDEOGRAPH-99B3 */
#define SJISLIT_TABLE_馴(f) f("\x93\xe9", 0x93e9u)  /* U+99B4 CJK UNIFIED IDEOGRAPH-99B4 */
#define SJISLIT_TABLE_馼(f) f("\xe9\x68", 0xe968u)  /* U+99BC CJK UNIFIED IDEOGRAPH-99BC */
#define SJISLIT_TABLE_駁(f) f("\x94\x9d", 0x949du)  /* U+99C1 CJK UNIFIED IDEOGRAPH-99C1 */
#define SJISLIT_TABLE_駄(f) f("\x91\xca", 0x91cau)  /* U+99C4 CJK UNIFIED IDEOGRAPH-99C4 */
#define SJISLIT_TABLE_駅(f) f("\x89\x77", 0x8977u)  /* U+99C5 CJK UNIFIED IDEOGRAPH-99C5 */
#define SJISLIT_TABLE_駆(f) f("\x8b\xec", 0x8becu)  /* U+99C6 CJK UNIFIED IDEOGRAPH-99C6 */
#define SJISLIT_TABLE_駈(f) f("\x8b\xed", 0x8bedu)  /* U+99C8 CJK UNIFIED IDEOGRAPH-99C8 */
#define SJISLIT_TABLE_駐(f) f("\x92\x93", 0x9293u)  /* U+99D0 CJK UNIFIED IDEOGRAPH-99D0 */
#define SJISLIT_TABLE_駑(f) f("\xe9\x6d", 0xe96du)  /* U+99D1 CJK UNIFIED IDEOGRAPH-99D1 */
#define SJISLIT_TABLE_駒(f) f("\x8b\xee", 0x8beeu)  /* U+99D2 CJK UNIFIED IDEOGRAPH-99D2 */
#define SJISLIT_TABLE_駕(f) f("\x89\xed", 0x89edu)  /* U+99D5 CJK UNIFIED IDEOGRAPH-99D5 */
#define SJISLIT_TABLE_駘(f) f("\xe9\x6c", 0xe96cu)  /* U+99D8 CJK UNIFIED IDEOGRAPH-99D8 */
#define SJISLIT_TABLE_駛(f) f("\xe9\x6a", 0xe96au)  /* U+99DB CJK UNIFIED IDEOGRAPH-99DB */
#define SJISLIT_TABLE_駝(f) f("\xe9\x6b", 0xe96bu)  /* U+99DD CJK UNIFIED IDEOGRAPH-99DD */
#define SJISLIT_TABLE_駟(f) f("\xe9\x69", 0xe969u)  /* U+99DF CJK UNIFIED IDEOGRAPH-99DF */
#define SJISLIT_TABLE_駢(f) f("\xe9\x77", 0xe977u)  /* U+99E2 CJK UNIFIED IDEOGRAPH-99E2 */
#define SJISLIT_TABLE_駭(f) f("\xe9\x6e", 0xe96eu)  /* U+99ED CJK UNIFIED IDEOGRAPH-99ED */
#define SJISLIT_TABLE_駮(f) f("\xe9\x6f", 0xe96fu)  /* U+99EE CJK UNIFIED IDEOGRAPH-99EE */
#define SJISLIT_TABLE_駱(f) f("\xe9\x70", 0xe970u)  /* U+99F1 CJK UNIFIED IDEOGRAPH-99F1 */
#define SJISLIT_TABLE_駲(f) f("\xe9\x71", 0xe971u)  /* U+99F2 CJK UNIFIED IDEOGRAPH-99F2 */
#define SJISLIT_TABLE_駸(f) f("\xe9\x73", 0xe973u)  /* U+99F8 CJK UNIFIED IDEOGRAPH-99F8 */
#define SJISLIT_TABLE_駻(f) f("\xe9\x72", 0xe972u)  /* U+99FB CJK UNIFIED IDEOGRAPH-99FB */
#define SJISLIT_TABLE_駿(f) f("\x8f\x78", 0x8f78u)  /* U+99FF CJK UNIFIED IDEOGRAPH-99FF */
#define SJISLIT_TABLE_騁(f) f("\xe9\x74", 0xe974u)  /* U+9A01 CJK UNIFIED IDEOGRAPH-9A01 */
#define SJISLIT_TABLE_騅(f) f("\xe9\x76", 0xe976u)  /* U+9A05 CJK UNIFIED IDEOGRAPH-9A05 */
#define SJISLIT_TABLE_騎(f) f("\x8b\x52", 0x8b52u)  /* U+9A0E CJK UNIFIED IDEOGRAPH-9A0E */
#define SJISLIT_TABLE_騏(f) f("\xe9\x75", 0xe975u)  /* U+9A0F CJK UNIFIED IDEOGRAPH-9A0F */
#define SJISLIT_TABLE_騒(f) f("\x91\x9b", 0x919bu)  /* U+9A12 CJK UNIFIED IDEOGRAPH-9A12 */
#define SJISLIT_TABLE_験(f) f("\x8c\xb1", 0x8cb1u)  /* U+9A13 CJK UNIFIED IDEOGRAPH-9A13 */
#define SJISLIT_TABLE_騙(f) f("\xe9\x78", 0xe978u)  /* U+9A19 CJK UNIFIED IDEOGRAPH-9A19 */
#define SJISLIT_TABLE_騨(f) f("\x91\xcb", 0x91cbu)  /* U+9A28 CJK UNIFIED IDEOGRAPH-9A28 */
#define SJISLIT_TABLE_騫(f) f("\xe9\x79", 0xe979u)  /* U+9A2B CJK UNIFIED IDEOGRAPH-9A2B */
#define SJISLIT_TABLE_騰(f) f("\x93\xab", 0x93abu)  /* U+9A30 CJK UNIFIED IDEOGRAPH-9A30 */
#define SJISLIT_TABLE_騷(f) f("\xe9\x7a", 0xe97au)  /* U+9A37 CJK UNIFIED IDEOGRAPH-9A37 */
#define SJISLIT_TABLE_騾(f) f("\xe9\x80", 0xe980u)  /* U+9A3E CJK UNIFIED IDEOGRAPH-9A3E */
#define SJISLIT_TABLE_驀(f) f("\xe9\x7d", 0xe97du)  /* U+9A40 CJK UNIFIED IDEOGRAPH-9A40 */
#define SJISLIT_TABLE_驂(f) f("\xe9\x7c", 0xe97cu)  /* U+9A42 CJK UNIFIED IDEOGRAPH-9A42 */
#define SJISLIT_TABLE_驃(f) f("\xe9\x7e", 0xe97eu)  /* U+9A43 CJK UNIFIED IDEOGRAPH-9A43 */
#define SJISLIT_TABLE_驅(f) f("\xe9\x7b", 0xe97bu)  /* U+9A45 CJK UNIFIED IDEOGRAPH-9A45 */
#define SJISLIT_TABLE_驍(f) f("\xe9\x82", 0xe982u)  /* U+9A4D CJK UNIFIED IDEOGRAPH-9A4D */
#define SJISLIT_TABLE_驎(f) f("\xee\xdf", 0xeedfu)  /* U+9A4E CJK UNIFIED IDEOGRAPH-9A4E */
#define SJISLIT_TABLE_驕(f) f("\xe9\x81", 0xe981u)  /* U+9A55 CJK UNIFIED IDEOGRAPH-9A55 */
#define SJISLIT_TABLE_驗(f) f("\xe9\x84", 0xe984u)  /* U+9A57 CJK UNIFIED IDEOGRAPH-9A57 */
#define SJISLIT_TABLE_驚(f) f("\x8b\xc1", 0x8bc1u)  /* U+9A5A CJK UNIFIED IDEOGRAPH-9A5A */
#define SJISLIT_TABLE_驛(f) f("\xe9\x83", 0xe983u)  /* U+9A5B CJK UNIFIED IDEOGRAPH-9A5B */
#define SJISLIT_TABLE_驟(f) f("\xe9\x85", 0xe985u)  /* U+9A5F CJK UNIFIED IDEOGRAPH-9A5F */
#define SJISLIT_TABLE_驢(f) f("\xe9\x86", 0xe986u)  /* U+9A62 CJK UNIFIED IDEOGRAPH-9A62 */
#define SJISLIT_TABLE_驤(f) f("\xe9\x88", 0xe988u)  /* U+9A64 CJK UNIFIED IDEOGRAPH-9A64 */
#define SJISLIT_TABLE_驥(f) f("\xe9\x87", 0xe987u)  /* U+9A65 CJK UNIFIED IDEOGRAPH-9A65 */
#define SJISLIT_TABLE_驩(f) f("\xe9\x89", 0xe989u)  /* U+9A69 CJK UNIFIED IDEOGRAPH-9A69 */
#define SJISLIT_TABLE_驪(f) f("\xe9\x8b", 0xe98bu)  /* U+9A6A CJK UNIFIED IDEOGRAPH-9A6A */
#define SJISLIT_TABLE_驫(f) f("\xe9\x8a", 0xe98au)  /* U+9A6B CJK UNIFIED IDEOGRAPH-9A6B */
#define SJISLIT_TABLE_骨(f) f("\x8d\x9c", 0x8d9cu)  /* U+9AA8 CJK UNIFIED IDEOGRAPH-9AA8 */
#define SJISLIT_TABLE_骭(f) f("\xe9\x8c", 0xe98cu)  /* U+9AAD CJK UNIFIED IDEOGRAPH-9AAD */
#define SJISLIT_TABLE_骰(f) f("\xe9\x8d", 0xe98du)  /* U+9AB0 CJK UNIFIED IDEOGRAPH-9AB0 */
#define SJISLIT_TABLE_骸(f) f("\x8a\x5b", 0x8a5bu)  /* U+9AB8 CJK UNIFIED IDEOGRAPH-9AB8 */
#define SJISLIT_TABLE_骼(f) f("\xe9\x8e", 0xe98eu)  /* U+9ABC CJK UNIFIED IDEOGRAPH-9ABC */
#define SJISLIT_TABLE_髀(f) f("\xe9\x8f", 0xe98fu)  /* U+9AC0 CJK UNIFIED IDEOGRAPH-9AC0 */
#define SJISLIT_TABLE_髄(f) f("\x90\x91", 0x9091u)  /* U+9AC4 CJK UNIFIED IDEOGRAPH-9AC4 */
#define SJISLIT_TABLE_髏(f) f("\xe9\x90", 0xe990u)  /* U+9ACF CJK UNIFIED IDEOGRAPH-9ACF */
#define SJISLIT_TABLE_髑(f) f("\xe9\x91", 0xe991u)  /* U+9AD1 CJK UNIFIED IDEOGRAPH-9AD1 */
#define SJISLIT_TABLE_髓(f) f("\xe9\x92", 0xe992u)  /* U+9AD3 CJK UNIFIED IDEOGRAPH-9AD3 */
#define SJISLIT_TABLE_體(f) f("\xe9\x93", 0xe993u)  /* U+9AD4 CJK UNIFIED IDEOGRAPH-9AD4 */
#define SJISLIT_TABLE_高(f) f("\x8d\x82", 0x8d82u)  /* U+9AD8 CJK UNIFIED IDEOGRAPH-9AD8 */
#define SJISLIT_TABLE_髙(f) f("\xee\xe0", 0xeee0u)  /* U+9AD9 CJK UNIFIED IDEOGRAPH-9AD9 */
#define SJISLIT_TABLE_髜(f) f("\xee\xe1", 0xeee1u)  /* U+9ADC CJK UNIFIED IDEOGRAPH-9ADC */
#define SJISLIT_TABLE_髞(f) f("\xe9\x94", 0xe994u)  /* U+9ADE CJK UNIFIED IDEOGRAPH-9ADE */
#define SJISLIT_TABLE_髟(f) f("\xe9\x95", 0xe995u)  /* U+9ADF CJK UNIFIED IDEOGRAPH-9ADF */
#define SJISLIT_TABLE_髢(f) f("\xe9\x96", 0xe996u)  /* U+9AE2 CJK UNIFIED IDEOGRAPH-9AE2 */
#define SJISLIT_TABLE_髣(f) f("\xe9\x97", 0xe997u)  /* U+9AE3 CJK UNIFIED IDEOGRAPH-9AE3 */
#define SJISLIT_TABLE_髦(f) f("\xe9\x98", 0xe998u)  /* U+9AE6 CJK UNIFIED IDEOGRAPH-9AE6 */
#define SJISLIT_TABLE_髪(f) f("\x94\xaf", 0x94afu)  /* U+9AEA CJK UNIFIED IDEOGRAPH-9AEA */
#define SJISLIT_TABLE_髫(f) f("\xe9\x9a", 0xe99au)  /* U+9AEB CJK UNIFIED IDEOGRAPH-9AEB */
#define SJISLIT_TABLE_髭(f) f("\x95\x45", 0x9545u)  /* U+9AED CJK UNIFIED IDEOGRAPH-9AED */
#define SJISLIT_TABLE_髮(f) f("\xe9\x9b", 0xe99bu)  /* U+9AEE CJK UNIFIED IDEOGRAPH-9AEE */
#define SJISLIT_TABLE_髯(f) f("\xe9\x99", 0xe999u)  /* U+9AEF CJK UNIFIED IDEOGRAPH-9AEF */
#define SJISLIT_TABLE_髱(f) f("\xe9\x9d", 0xe99du)  /* U+9AF1 CJK UNIFIED IDEOGRAPH-9AF1 */
#define SJISLIT_TABLE_髴(f) f("\xe9\x9c", 0xe99cu)  /* U+9AF4 CJK UNIFIED IDEOGRAPH-9AF4 */
#define SJISLIT_TABLE_髷(f) f("\xe9\x9e", 0xe99eu)  /* U+9AF7 CJK UNIFIED IDEOGRAPH-9AF7 */
#define SJISLIT_TABLE_髻(f) f("\xe9\x9f", 0xe99fu)  /* U+9AFB CJK UNIFIED IDEOGRAPH-9AFB */
#define SJISLIT_TABLE_鬆(f) f("\xe9\xa0", 0xe9a0u)  /* U+9B06 CJK UNIFIED IDEOGRAPH-9B06 */
#define SJISLIT_TABLE_鬘(f) f("\xe9\xa1", 0xe9a1u)  /* U+9B18 CJK UNIFIED IDEOGRAPH-9B18 */
#define SJISLIT_TABLE_鬚(f) f("\xe9\xa2", 0xe9a2u)  /* U+9B1A CJK UNIFIED IDEOGRAPH-9B1A */
#define SJISLIT_TABLE_鬟(f) f("\xe9\xa3", 0xe9a3u)  /* U+9B1F CJK UNIFIED IDEOGRAPH-9B1F */
#define SJISLIT_TABLE_鬢(f) f("\xe9\xa4", 0xe9a4u)  /* U+9B22 CJK UNIFIED IDEOGRAPH-9B22 */
#define SJISLIT_TABLE_鬣(f) f("\xe9\xa5", 0xe9a5u)  /* U+9B23 CJK UNIFIED IDEOGRAPH-9B23 */
#define SJISLIT_TABLE_鬥(f) f("\xe9\xa6", 0xe9a6u)  /* U+9B25 CJK UNIFIED IDEOGRAPH-9B25 */
#define SJISLIT_TABLE_鬧(f) f("\xe9\xa7", 0xe9a7u)  /* U+9B27 CJK UNIFIED IDEOGRAPH-9B27 */
#define SJISLIT_TABLE_鬨(f) f("\xe9\xa8", 0xe9a8u)  /* U+9B28 CJK UNIFIED IDEOGRAPH-9B28 */
#define SJISLIT_TABLE_鬩(f) f("\xe9\xa9", 0xe9a9u)  /* U+9B29 CJK UNIFIED IDEOGRAPH-9B29 */
#define SJISLIT_TABLE_鬪(f) f("\xe9\xaa", 0xe9aau)  /* U+9B2A CJK UNIFIED IDEOGRAPH-9B2A */
#define SJISLIT_TABLE_鬮(f) f("\xe9\xab", 0xe9abu)  /* U+9B2E CJK UNIFIED IDEOGRAPH-9B2E */
#define SJISLIT_TABLE_鬯(f) f("\xe9\xac", 0xe9acu)  /* U+9B2F CJK UNIFIED IDEOGRAPH-9B2F */
#define SJISLIT_TABLE_鬱(f) f("\x9f\x54", 0x9f54u)  /* U+9B31 CJK UNIFIED IDEOGRAPH-9B31 */
#define SJISLIT_TABLE_鬲(f) f("\xe9\xad", 0xe9adu)  /* U+9B32 CJK UNIFIED IDEOGRAPH-9B32 */
#define SJISLIT_TABLE_鬻(f) f("\xe2\xf6", 0xe2f6u)  /* U+9B3B CJK UNIFIED IDEOGRAPH-9B3B */
#define SJISLIT_TABLE_鬼(f) f("\x8b\x53", 0x8b53u)  /* U+9B3C CJK UNIFIED IDEOGRAPH-9B3C */
#define SJISLIT_TABLE_魁(f) f("\x8a\x40", 0x8a40u)  /* U+9B41 CJK UNIFIED IDEOGRAPH-9B41 */
#define SJISLIT_TABLE_魂(f) f("\x8d\xb0", 0x8db0u)  /* U+9B42 CJK UNIFIED IDEOGRAPH-9B42 */
#define SJISLIT_TABLE_魃(f) f("\xe9\xaf", 0xe9afu)  /* U+9B43 CJK UNIFIED IDEOGRAPH-9B43 */
#define SJISLIT_TABLE_魄(f) f("\xe9\xae", 0xe9aeu)  /* U+9B44 CJK UNIFIED IDEOGRAPH-9B44 */
#define SJISLIT_TABLE_魅(f) f("\x96\xa3", 0x96a3u)  /* U+9B45 CJK UNIFIED IDEOGRAPH-9B45 */
#define SJISLIT_TABLE_魍(f) f("\xe9\xb1", 0xe9b1u)  /* U+9B4D CJK UNIFIED IDEOGRAPH-9B4D */
#define SJISLIT_TABLE_魎(f) f("\xe9\xb2", 0xe9b2u)  /* U+9B4E CJK UNIFIED IDEOGRAPH-9B4E */
#define SJISLIT_TABLE_魏(f) f("\xe9\xb0", 0xe9b0u)  /* U+9B4F CJK UNIFIED IDEOGRAPH-9B4F */
#define SJISLIT_TABLE_魑(f) f("\xe9\xb3", 0xe9b3u)  /* U+9B51 CJK UNIFIED IDEOGRAPH-9B51 */
#define SJISLIT_TABLE_魔(f) f("\x96\x82", 0x9682u)  /* U+9B54 CJK UNIFIED IDEOGRAPH-9B54 */
#define SJISLIT_TABLE_魘(f) f("\xe9\xb4", 0xe9b4u)  /* U+9B58 CJK UNIFIED IDEOGRAPH-9B58 */
#define SJISLIT_TABLE_魚(f) f("\x8b\x9b", 0x8b9bu)  /* U+9B5A CJK UNIFIED IDEOGRAPH-9B5A */
#define SJISLIT_TABLE_魯(f) f("\x98\x44", 0x9844u)  /* U+9B6F CJK UNIFIED IDEOGRAPH-9B6F */
#define SJISLIT_TABLE_魲(f) f("\xee\xe3", 0xeee3u)  /* U+9B72 CJK UNIFIED IDEOGRAPH-9B72 */
#define SJISLIT_TABLE_魴(f) f("\xe9\xb5", 0xe9b5u)  /* U+9B74 CJK UNIFIED IDEOGRAPH-9B74 */
#define SJISLIT_TABLE_魵(f) f("\xee\xe2", 0xeee2u)  /* U+9B75 CJK UNIFIED IDEOGRAPH-9B75 */
#define SJISLIT_TABLE_鮃(f) f("\xe9\xb7", 0xe9b7u)  /* U+9B83 CJK UNIFIED IDEOGRAPH-9B83 */
#define SJISLIT_TABLE_鮎(f) f("\x88\xbc", 0x88bcu)  /* U+9B8E CJK UNIFIED IDEOGRAPH-9B8E */
#define SJISLIT_TABLE_鮏(f) f("\xee\xe4", 0xeee4u)  /* U+9B8F CJK UNIFIED IDEOGRAPH-9B8F */
#define SJISLIT_TABLE_鮑(f) f("\xe9\xb8", 0xe9b8u)  /* U+9B91 CJK UNIFIED IDEOGRAPH-9B91 */
#define SJISLIT_TABLE_鮒(f) f("\x95\xa9", 0x95a9u)  /* U+9B92 CJK UNIFIED IDEOGRAPH-9B92 */
#define SJISLIT_TABLE_鮓(f) f("\xe9\xb6", 0xe9b6u)  /* U+9B93 CJK UNIFIED IDEOGRAPH-9B93 */
#define SJISLIT_TABLE_鮖(f) f("\xe9\xb9", 0xe9b9u)  /* U+9B96 CJK UNIFIED IDEOGRAPH-9B96 */
#define SJISLIT_TABLE_鮗(f) f("\xe9\xba", 0xe9bau)  /* U+9B97 CJK UNIFIED IDEOGRAPH-9B97 */
#define SJISLIT_TABLE_鮟(f) f("\xe9\xbb", 0xe9bbu)  /* U+9B9F CJK UNIFIED IDEOGRAPH-9B9F */
#define SJISLIT_TABLE_鮠(f) f("\xe9\xbc", 0xe9bcu)  /* U+9BA0 CJK UNIFIED IDEOGRAPH-9BA0 */
#define SJISLIT_TABLE_鮨(f) f("\xe9\xbd", 0xe9bdu)  /* U+9BA8 CJK UNIFIED IDEOGRAPH-9BA8 */
#define SJISLIT_TABLE_鮪(f) f("\x96\x8e", 0x968eu)  /* U+9BAA CJK UNIFIED IDEOGRAPH-9BAA */
#define SJISLIT_TABLE_鮫(f) f("\x8e\x4c", 0x8e4cu)  /* U+9BAB CJK UNIFIED IDEOGRAPH-9BAB */
#define SJISLIT_TABLE_鮭(f) f("\x8d\xf8", 0x8df8u)  /* U+9BAD CJK UNIFIED IDEOGRAPH-9BAD */
#define SJISLIT_TABLE_鮮(f) f("\x91\x4e", 0x914eu)  /* U+9BAE CJK UNIFIED IDEOGRAPH-9BAE */
#define SJISLIT_TABLE_鮱(f) f("\xee\xe5", 0xeee5u)  /* U+9BB1 CJK UNIFIED IDEOGRAPH-9BB1 */
#define SJISLIT_TABLE_鮴(f) f("\xe9\xbe", 0xe9beu)  /* U+9BB4 CJK UNIFIED IDEOGRAPH-9BB4 */
#define SJISLIT_TABLE_鮹(f) f("\xe9\xc1", 0xe9c1u)  /* U+9BB9 CJK UNIFIED IDEOGRAPH-9BB9 */
#define SJISLIT_TABLE_鮻(f) f("\xee\xe6", 0xeee6u)  /* U+9BBB CJK UNIFIED IDEOGRAPH-9BBB */
#define SJISLIT_TABLE_鯀(f) f("\xe9\xbf", 0xe9bfu)  /* U+9BC0 CJK UNIFIED IDEOGRAPH-9BC0 */
#define SJISLIT_TABLE_鯆(f) f("\xe9\xc2", 0xe9c2u)  /* U+9BC6 CJK UNIFIED IDEOGRAPH-9BC6 */
#define SJISLIT_TABLE_鯉(f) f("\x8c\xef", 0x8cefu)  /* U+9BC9 CJK UNIFIED IDEOGRAPH-9BC9 */
#define SJISLIT_TABLE_鯊(f) f("\xe9\xc0", 0xe9c0u)  /* U+9BCA CJK UNIFIED IDEOGRAPH-9BCA */
#define SJISLIT_TABLE_鯏(f) f("\xe9\xc3", 0xe9c3u)  /* U+9BCF CJK UNIFIED IDEOGRAPH-9BCF */
#define SJISLIT_TABLE_鯑(f) f("\xe9\xc4", 0xe9c4u)  /* U+9BD1 CJK UNIFIED IDEOGRAPH-9BD1 */
#define SJISLIT_TABLE_鯒(f) f("\xe9\xc5", 0xe9c5u)  /* U+9BD2 CJK UNIFIED IDEOGRAPH-9BD2 */
#define SJISLIT_TABLE_鯔(f) f("\xe9\xc9", 0xe9c9u)  /* U+9BD4 CJK UNIFIED IDEOGRAPH-9BD4 */
#define SJISLIT_TABLE_鯖(f) f("\x8e\x49", 0x8e49u)  /* U+9BD6 CJK UNIFIED IDEOGRAPH-9BD6 */
#define SJISLIT_TABLE_鯛(f) f("\x91\xe2", 0x91e2u)  /* U+9BDB CJK UNIFIED IDEOGRAPH-9BDB */
#define SJISLIT_TABLE_鯡(f) f("\xe9\xca", 0xe9cau)  /* U+9BE1 CJK UNIFIED IDEOGRAPH-9BE1 */
#define SJISLIT_TABLE_鯢(f) f("\xe9\xc7", 0xe9c7u)  /* U+9BE2 CJK UNIFIED IDEOGRAPH-9BE2 */
#define SJISLIT_TABLE_鯣(f) f("\xe9\xc6", 0xe9c6u)  /* U+9BE3 CJK UNIFIED IDEOGRAPH-9BE3 */
#define SJISLIT_TABLE_鯤(f) f("\xe9\xc8", 0xe9c8u)  /* U+9BE4 CJK UNIFIED IDEOGRAPH-9BE4 */
#define SJISLIT_TABLE_鯨(f) f("\x8c\x7e", 0x8c7eu)  /* U+9BE8 CJK UNIFIED IDEOGRAPH-9BE8 */
#define SJISLIT_TABLE_鯰(f) f("\xe9\xce", 0xe9ceu)  /* U+9BF0 CJK UNIFIED IDEOGRAPH-9BF0 */
#define SJISLIT_TABLE_鯱(f) f("\xe9\xcd", 0xe9cdu)  /* U+9BF1 CJK UNIFIED IDEOGRAPH-9BF1 */
#define SJISLIT_TABLE_鯲(f) f("\xe9\xcc", 0xe9ccu)  /* U+9BF2 CJK UNIFIED IDEOGRAPH-9BF2 */
#define SJISLIT_TABLE_鯵(f) f("\x88\xb1", 0x88b1u)  /* U+9BF5 CJK UNIFIED IDEOGRAPH-9BF5 */
#define SJISLIT_TABLE_鰀(f) f("\xee\xe7", 0xeee7u)  /* U+9C00 CJK UNIFIED IDEOGRAPH-9C00 */
#define SJISLIT_TABLE_鰄(f) f("\xe9\xd8", 0xe9d8u)  /* U+9C04 CJK UNIFIED IDEOGRAPH-9C04 */
#define SJISLIT_TABLE_鰆(f) f("\xe9\xd4", 0xe9d4u)  /* U+9C06 CJK UNIFIED IDEOGRAPH-9C06 */
#define SJISLIT_TABLE_鰈(f) f("\xe9\xd5", 0xe9d5u)  /* U+9C08 CJK UNIFIED IDEOGRAPH-9C08 */
#define SJISLIT_TABLE_鰉(f) f("\xe9\xd1", 0xe9d1u)  /* U+9C09 CJK UNIFIED IDEOGRAPH-9C09 */
#define SJISLIT_TABLE_鰊(f) f("\xe9\xd7", 0xe9d7u)  /* U+9C0A CJK UNIFIED IDEOGRAPH-9C0A */
#define SJISLIT_TABLE_鰌(f) f("\xe9\xd3", 0xe9d3u)  /* U+9C0C CJK UNIFIED IDEOGRAPH-9C0C */
#define SJISLIT_TABLE_鰍(f) f("\x8a\x82", 0x8a82u)  /* U+9C0D CJK UNIFIED IDEOGRAPH-9C0D */
#define SJISLIT_TABLE_鰐(f) f("\x98\x6b", 0x986bu)  /* U+9C10 CJK UNIFIED IDEOGRAPH-9C10 */
#define SJISLIT_TABLE_鰒(f) f("\xe9\xd6", 0xe9d6u)  /* U+9C12 CJK UNIFIED IDEOGRAPH-9C12 */
#define SJISLIT_TABLE_鰓(f) f("\xe9\xd2", 0xe9d2u)  /* U+9C13 CJK UNIFIED IDEOGRAPH-9C13 */
#define SJISLIT_TABLE_鰔(f) f("\xe9\xd0", 0xe9d0u)  /* U+9C14 CJK UNIFIED IDEOGRAPH-9C14 */
#define SJISLIT_TABLE_鰕(f) f("\xe9\xcf", 0xe9cfu)  /* U+9C15 CJK UNIFIED IDEOGRAPH-9C15 */
#define SJISLIT_TABLE_鰛(f) f("\xe9\xda", 0xe9dau)  /* U+9C1B CJK UNIFIED IDEOGRAPH-9C1B */
#define SJISLIT_TABLE_鰡(f) f("\xe9\xdd", 0xe9ddu)  /* U+9C21 CJK UNIFIED IDEOGRAPH-9C21 */
#define SJISLIT_TABLE_鰤(f) f("\xe9\xdc", 0xe9dcu)  /* U+9C24 CJK UNIFIED IDEOGRAPH-9C24 */
#define SJISLIT_TABLE_鰥(f) f("\xe9\xdb", 0xe9dbu)  /* U+9C25 CJK UNIFIED IDEOGRAPH-9C25 */
#define SJISLIT_TABLE_鰭(f) f("\x95\x68", 0x9568u)  /* U+9C2D CJK UNIFIED IDEOGRAPH-9C2D */
#define SJISLIT_TABLE_鰮(f) f("\xe9\xd9", 0xe9d9u)  /* U+9C2E CJK UNIFIED IDEOGRAPH-9C2E */
#define SJISLIT_TABLE_鰯(f) f("\x88\xf1", 0x88f1u)  /* U+9C2F CJK UNIFIED IDEOGRAPH-9C2F */
#define SJISLIT_TABLE_鰰(f) f("\xe9\xde", 0xe9deu)  /* U+9C30 CJK UNIFIED IDEOGRAPH-9C30 */
#define SJISLIT_TABLE_鰲(f) f("\xe9\xe0", 0xe9e0u)  /* U+9C32 CJK UNIFIED IDEOGRAPH-9C32 */
#define SJISLIT_TABLE_鰹(f) f("\x8a\x8f", 0x8a8fu)  /* U+9C39 CJK UNIFIED IDEOGRAPH-9C39 */
#define SJISLIT_TABLE_鰺(f) f("\xe9\xcb", 0xe9cbu)  /* U+9C3A CJK UNIFIED IDEOGRAPH-9C3A */
#define SJISLIT_TABLE_鰻(f) f("\x89\x56", 0x8956u)  /* U+9C3B CJK UNIFIED IDEOGRAPH-9C3B */
#define SJISLIT_TABLE_鰾(f) f("\xe9\xe2", 0xe9e2u)  /* U+9C3E CJK UNIFIED IDEOGRAPH-9C3E */
#define SJISLIT_TABLE_鱆(f) f("\xe9\xe1", 0xe9e1u)  /* U+9C46 CJK UNIFIED IDEOGRAPH-9C46 */
#define SJISLIT_TABLE_鱇(f) f("\xe9\xdf", 0xe9dfu)  /* U+9C47 CJK UNIFIED IDEOGRAPH-9C47 */
#define SJISLIT_TABLE_鱈(f) f("\x92\x4c", 0x924cu)  /* U+9C48 CJK UNIFIED IDEOGRAPH-9C48 */
#define SJISLIT_TABLE_鱒(f) f("\x96\x90", 0x9690u)  /* U+9C52 CJK UNIFIED IDEOGRAPH-9C52 */
#define SJISLIT_TABLE_鱗(f) f("\x97\xd8", 0x97d8u)  /* U+9C57 CJK UNIFIED IDEOGRAPH-9C57 */
#define SJISLIT_TABLE_鱚(f) f("\xe9\xe3", 0xe9e3u)  /* U+9C5A CJK UNIFIED IDEOGRAPH-9C5A */
#define SJISLIT_TABLE_鱠(f) f("\xe9\xe4", 0xe9e4u)  /* U+9C60 CJK UNIFIED IDEOGRAPH-9C60 */
#define SJISLIT_TABLE_鱧(f) f("\xe9\xe5", 0xe9e5u)  /* U+9C67 CJK UNIFIED IDEOGRAPH-9C67 */
#define SJISLIT_TABLE_鱶(f) f("\xe9\xe6", 0xe9e6u)  /* U+9C76 CJK UNIFIED IDEOGRAPH-9C76 */
#define SJISLIT_TABLE_鱸(f) f("\xe9\xe7", 0xe9e7u)  /* U+9C78 CJK UNIFIED IDEOGRAPH-9C78 */
#define SJISLIT_TABLE_鳥(f) f("\x92\xb9", 0x92b9u)  /* U+9CE5 CJK UNIFIED IDEOGRAPH-9CE5 */
#define SJISLIT_TABLE_鳧(f) f("\xe9\xe8", 0xe9e8u)  /* U+9CE7 CJK UNIFIED IDEOGRAPH-9CE7 */
#define SJISLIT_TABLE_鳩(f) f("\x94\xb5", 0x94b5u)  /* U+9CE9 CJK UNIFIED IDEOGRAPH-9CE9 */
#define SJISLIT_TABLE_鳫(f) f("\xe9\xed", 0xe9edu)  /* U+9CEB CJK UNIFIED IDEOGRAPH-9CEB */
#define SJISLIT_TABLE_鳬(f) f("\xe9\xe9", 0xe9e9u)  /* U+9CEC CJK UNIFIED IDEOGRAPH-9CEC */
#define SJISLIT_TABLE_鳰(f) f("\xe9\xea", 0xe9eau)  /* U+9CF0 CJK UNIFIED IDEOGRAPH-9CF0 */
#define SJISLIT_TABLE_鳳(f) f("\x96\x50", 0x9650u)  /* U+9CF3 CJK UNIFIED IDEOGRAPH-9CF3 */
#define SJISLIT_TABLE_鳴(f) f("\x96\xc2", 0x96c2u)  /* U+9CF4 CJK UNIFIED IDEOGRAPH-9CF4 */
#define SJISLIT_TABLE_鳶(f) f("\x93\xce", 0x93ceu)  /* U+9CF6 CJK UNIFIED IDEOGRAPH-9CF6 */
#define SJISLIT_TABLE_鴃(f) f("\xe9\xee", 0xe9eeu)  /* U+9D03 CJK UNIFIED IDEOGRAPH-9D03 */
#define SJISLIT_TABLE_鴆(f) f("\xe9\xef", 0xe9efu)  /* U+9D06 CJK UNIFIED IDEOGRAPH-9D06 */
#define SJISLIT_TABLE_鴇(f) f("\x93\xbc", 0x93bcu)  /* U+9D07 CJK UNIFIED IDEOGRAPH-9D07 */
#define SJISLIT_TABLE_鴈(f) f("\xe9\xec", 0xe9ecu)  /* U+9D08 CJK UNIFIED IDEOGRAPH-9D08 */
#define SJISLIT_TABLE_鴉(f) f("\xe9\xeb", 0xe9ebu)  /* U+9D09 CJK UNIFIED IDEOGRAPH-9D09 */
#define SJISLIT_TABLE_鴎(f) f("\x89\xa8", 0x89a8u)  /* U+9D0E CJK UNIFIED IDEOGRAPH-9D0E */
#define SJISLIT_TABLE_鴒(f) f("\xe9\xf7", 0xe9f7u)  /* U+9D12 CJK UNIFIED IDEOGRAPH-9D12 */
#define SJISLIT_TABLE_鴕(f) f("\xe9\xf6", 0xe9f6u)  /* U+9D15 CJK UNIFIED IDEOGRAPH-9D15 */
#define SJISLIT_TABLE_鴛(f) f("\x89\x95", 0x8995u)  /* U+9D1B CJK UNIFIED IDEOGRAPH-9D1B */
#define SJISLIT_TABLE_鴟(f) f("\xe9\xf4", 0xe9f4u)  /* U+9D1F CJK UNIFIED IDEOGRAPH-9D1F */
#define SJISLIT_TABLE_鴣(f) f("\xe9\xf3", 0xe9f3u)  /* U+9D23 CJK UNIFIED IDEOGRAPH-9D23 */
#define SJISLIT_TABLE_鴦(f) f("\xe9\xf1", 0xe9f1u)  /* U+9D26 CJK UNIFIED IDEOGRAPH-9D26 */
#define SJISLIT_TABLE_鴨(f) f("\x8a\x9b", 0x8a9bu)  /* U+9D28 CJK UNIFIED IDEOGRAPH-9D28 */
#define SJISLIT_TABLE_鴪(f) f("\xe9\xf0", 0xe9f0u)  /* U+9D2A CJK UNIFIED IDEOGRAPH-9D2A */
#define SJISLIT_TABLE_鴫(f) f("\x8e\xb0", 0x8eb0u)  /* U+9D2B CJK UNIFIED IDEOGRAPH-9D2B */
#define SJISLIT_TABLE_鴬(f) f("\x89\xa7", 0x89a7u)  /* U+9D2C CJK UNIFIED IDEOGRAPH-9D2C */
#define SJISLIT_TABLE_鴻(f) f("\x8d\x83", 0x8d83u)  /* U+9D3B CJK UNIFIED IDEOGRAPH-9D3B */
#define SJISLIT_TABLE_鴾(f) f("\xe9\xfa", 0xe9fau)  /* U+9D3E CJK UNIFIED IDEOGRAPH-9D3E */
#define SJISLIT_TABLE_鴿(f) f("\xe9\xf9", 0xe9f9u)  /* U+9D3F CJK UNIFIED IDEOGRAPH-9D3F */
#define SJISLIT_TABLE_鵁(f) f("\xe9\xf8", 0xe9f8u)  /* U+9D41 CJK UNIFIED IDEOGRAPH-9D41 */
#define SJISLIT_TABLE_鵄(f) f("\xe9\xf5", 0xe9f5u)  /* U+9D44 CJK UNIFIED IDEOGRAPH-9D44 */
#define SJISLIT_TABLE_鵆(f) f("\xe9\xfb", 0xe9fbu)  /* U+9D46 CJK UNIFIED IDEOGRAPH-9D46 */
#define SJISLIT_TABLE_鵈(f) f("\xe9\xfc", 0xe9fcu)  /* U+9D48 CJK UNIFIED IDEOGRAPH-9D48 */
#define SJISLIT_TABLE_鵐(f) f("\xea\x44", 0xea44u)  /* U+9D50 CJK UNIFIED IDEOGRAPH-9D50 */
#define SJISLIT_TABLE_鵑(f) f("\xea\x43", 0xea43u)  /* U+9D51 CJK UNIFIED IDEOGRAPH-9D51 */
#define SJISLIT_TABLE_鵙(f) f("\xea\x45", 0xea45u)  /* U+9D59 CJK UNIFIED IDEOGRAPH-9D59 */
#define SJISLIT_TABLE_鵜(f) f("\x89\x4c", 0x894cu)  /* U+9D5C CJK UNIFIED IDEOGRAPH-9D5C */
#define SJISLIT_TABLE_鵝(f) f("\xea\x40", 0xea40u)  /* U+9D5D CJK UNIFIED IDEOGRAPH-9D5D */
#define SJISLIT_TABLE_鵞(f) f("\xea\x41", 0xea41u)  /* U+9D5E CJK UNIFIED IDEOGRAPH-9D5E */
#define SJISLIT_TABLE_鵠(f) f("\x8d\x94", 0x8d94u)  /* U+9D60 CJK UNIFIED IDEOGRAPH-9D60 */
#define SJISLIT_TABLE_鵡(f) f("\x96\xb7", 0x96b7u)  /* U+9D61 CJK UNIFIED IDEOGRAPH-9D61 */
#define SJISLIT_TABLE_鵤(f) f("\xea\x42", 0xea42u)  /* U+9D64 CJK UNIFIED IDEOGRAPH-9D64 */
#define SJISLIT_TABLE_鵫(f) f("\xee\xe9", 0xeee9u)  /* U+9D6B CJK UNIFIED IDEOGRAPH-9D6B */
#define SJISLIT_TABLE_鵬(f) f("\x96\x51", 0x9651u)  /* U+9D6C CJK UNIFIED IDEOGRAPH-9D6C */
#define SJISLIT_TABLE_鵯(f) f("\xea\x4a", 0xea4au)  /* U+9D6F CJK UNIFIED IDEOGRAPH-9D6F */
#define SJISLIT_TABLE_鵰(f) f("\xee\xe8", 0xeee8u)  /* U+9D70 CJK UNIFIED IDEOGRAPH-9D70 */
#define SJISLIT_TABLE_鵲(f) f("\xea\x46", 0xea46u)  /* U+9D72 CJK UNIFIED IDEOGRAPH-9D72 */
#define SJISLIT_TABLE_鵺(f) f("\xea\x4b", 0xea4bu)  /* U+9D7A CJK UNIFIED IDEOGRAPH-9D7A */
#define SJISLIT_TABLE_鶇(f) f("\xea\x48", 0xea48u)  /* U+9D87 CJK UNIFIED IDEOGRAPH-9D87 */
#define SJISLIT_TABLE_鶉(f) f("\xea\x47", 0xea47u)  /* U+9D89 CJK UNIFIED IDEOGRAPH-9D89 */
#define SJISLIT_TABLE_鶏(f) f("\x8c\x7b", 0x8c7bu)  /* U+9D8F CJK UNIFIED IDEOGRAPH-9D8F */
#define SJISLIT_TABLE_鶚(f) f("\xea\x4c", 0xea4cu)  /* U+9D9A CJK UNIFIED IDEOGRAPH-9D9A */
#define SJISLIT_TABLE_鶤(f) f("\xea\x4d", 0xea4du)  /* U+9DA4 CJK UNIFIED IDEOGRAPH-9DA4 */
#define SJISLIT_TABLE_鶩(f) f("\xea\x4e", 0xea4eu)  /* U+9DA9 CJK UNIFIED IDEOGRAPH-9DA9 */
#define SJISLIT_TABLE_鶫(f) f("\xea\x49", 0xea49u)  /* U+9DAB CJK UNIFIED IDEOGRAPH-9DAB */
#define SJISLIT_TABLE_鶯(f) f("\xe9\xf2", 0xe9f2u)  /* U+9DAF CJK UNIFIED IDEOGRAPH-9DAF */
#define SJISLIT_TABLE_鶲(f) f("\xea\x4f", 0xea4fu)  /* U+9DB2 CJK UNIFIED IDEOGRAPH-9DB2 */
#define SJISLIT_TABLE_鶴(f) f("\x92\xdf", 0x92dfu)  /* U+9DB4 CJK UNIFIED IDEOGRAPH-9DB4 */
#define SJISLIT_TABLE_鶸(f) f("\xea\x53", 0xea53u)  /* U+9DB8 CJK UNIFIED IDEOGRAPH-9DB8 */
#define SJISLIT_TABLE_鶺(f) f("\xea\x54", 0xea54u)  /* U+9DBA CJK UNIFIED IDEOGRAPH-9DBA */
#define SJISLIT_TABLE_鶻(f) f("\xea\x52", 0xea52u)  /* U+9DBB CJK UNIFIED IDEOGRAPH-9DBB */
#define SJISLIT_TABLE_鷁(f) f("\xea\x51", 0xea51u)  /* U+9DC1 CJK UNIFIED IDEOGRAPH-9DC1 */
#define SJISLIT_TABLE_鷂(f) f("\xea\x57", 0xea57u)  /* U+9DC2 CJK UNIFIED IDEOGRAPH-9DC2 */
#define SJISLIT_TABLE_鷄(f) f("\xea\x50", 0xea50u)  /* U+9DC4 CJK UNIFIED IDEOGRAPH-9DC4 */
#define SJISLIT_TABLE_鷆(f) f("\xea\x55", 0xea55u)  /* U+9DC6 CJK UNIFIED IDEOGRAPH-9DC6 */
#define SJISLIT_TABLE_鷏(f) f("\xea\x56", 0xea56u)  /* U+9DCF CJK UNIFIED IDEOGRAPH-9DCF */
#define SJISLIT_TABLE_鷓(f) f("\xea\x59", 0xea59u)  /* U+9DD3 CJK UNIFIED IDEOGRAPH-9DD3 */
#define SJISLIT_TABLE_鷙(f) f("\xea\x58", 0xea58u)  /* U+9DD9 CJK UNIFIED IDEOGRAPH-9DD9 */
#define SJISLIT_TABLE_鷦(f) f("\xea\x5b", 0xea5bu)  /* U+9DE6 CJK UNIFIED IDEOGRAPH-9DE6 */
#define SJISLIT_TABLE_鷭(f) f("\xea\x5c", 0xea5cu)  /* U+9DED CJK UNIFIED IDEOGRAPH-9DED */
#define SJISLIT_TABLE_鷯(f) f("\xea\x5d", 0xea5du)  /* U+9DEF CJK UNIFIED IDEOGRAPH-9DEF */
#define SJISLIT_TABLE_鷲(f) f("\x98\x68", 0x9868u)  /* U+9DF2 CJK UNIFIED IDEOGRAPH-9DF2 */
#define SJISLIT_TABLE_鷸(f) f("\xea\x5a", 0xea5au)  /* U+9DF8 CJK UNIFIED IDEOGRAPH-9DF8 */
#define SJISLIT_TABLE_鷹(f) f("\x91\xe9", 0x91e9u)  /* U+9DF9 CJK UNIFIED IDEOGRAPH-9DF9 */
#define SJISLIT_TABLE_鷺(f) f("\x8d\xeb", 0x8debu)  /* U+9DFA CJK UNIFIED IDEOGRAPH-9DFA */
#define SJISLIT_TABLE_鷽(f) f("\xea\x5e", 0xea5eu)  /* U+9DFD CJK UNIFIED IDEOGRAPH-9DFD */
#define SJISLIT_TABLE_鸙(f) f("\xee\xeb", 0xeeebu)  /* U+9E19 CJK UNIFIED IDEOGRAPH-9E19 */
#define SJISLIT_TABLE_鸚(f) f("\xea\x5f", 0xea5fu)  /* U+9E1A CJK UNIFIED IDEOGRAPH-9E1A */
#define SJISLIT_TABLE_鸛(f) f("\xea\x60", 0xea60u)  /* U+9E1B CJK UNIFIED IDEOGRAPH-9E1B */
#define SJISLIT_TABLE_鸞(f) f("\xea\x61", 0xea61u)  /* U+9E1E CJK UNIFIED IDEOGRAPH-9E1E */
#define SJISLIT_TABLE_鹵(f) f("\xea\x62", 0xea62u)  /* U+9E75 CJK UNIFIED IDEOGRAPH-9E75 */
#define SJISLIT_TABLE_鹸(f) f("\x8c\xb2", 0x8cb2u)  /* U+9E78 CJK UNIFIED IDEOGRAPH-9E78 */
#define SJISLIT_TABLE_鹹(f) f("\xea\x63", 0xea63u)  /* U+9E79 CJK UNIFIED IDEOGRAPH-9E79 */
#define SJISLIT_TABLE_鹽(f) f("\xea\x64", 0xea64u)  /* U+9E7D CJK UNIFIED IDEOGRAPH-9E7D */
#define SJISLIT_TABLE_鹿(f) f("\x8e\xad", 0x8eadu)  /* U+9E7F CJK UNIFIED IDEOGRAPH-9E7F */
#define SJISLIT_TABLE_麁(f) f("\xea\x65", 0xea65u)  /* U+9E81 CJK UNIFIED IDEOGRAPH-9E81 */
#define SJISLIT_TABLE_麈(f) f("\xea\x66", 0xea66u)  /* U+9E88 CJK UNIFIED IDEOGRAPH-9E88 */
#define SJISLIT_TABLE_麋(f) f("\xea\x67", 0xea67u)  /* U+9E8B CJK UNIFIED IDEOGRAPH-9E8B */
#define SJISLIT_TABLE_麌(f) f("\xea\x68", 0xea68u)  /* U+9E8C CJK UNIFIED IDEOGRAPH-9E8C */
#define SJISLIT_TABLE_麑(f) f("\xea\x6b", 0xea6bu)  /* U+9E91 CJK UNIFIED IDEOGRAPH-9E91 */
#define SJISLIT_TABLE_麒(f) f("\xea\x69", 0xea69u)  /* U+9E92 CJK UNIFIED IDEOGRAPH-9E92 */
#define SJISLIT_TABLE_麓(f) f("\x98\x5b", 0x985bu)  /* U+9E93 CJK UNIFIED IDEOGRAPH-9E93 */
#define SJISLIT_TABLE_麕(f) f("\xea\x6a", 0xea6au)  /* U+9E95 CJK UNIFIED IDEOGRAPH-9E95 */
#define SJISLIT_TABLE_麗(f) f("\x97\xed", 0x97edu)  /* U+9E97 CJK UNIFIED IDEOGRAPH-9E97 */
#define SJISLIT_TABLE_麝(f) f("\xea\x6c", 0xea6cu)  /* U+9E9D CJK UNIFIED IDEOGRAPH-9E9D */
#define SJISLIT_TABLE_麟(f) f("\x97\xd9", 0x97d9u)  /* U+9E9F CJK UNIFIED IDEOGRAPH-9E9F */
#define SJISLIT_TABLE_麥(f) f("\xea\x6d", 0xea6du)  /* U+9EA5 CJK UNIFIED IDEOGRAPH-9EA5 */
#define SJISLIT_TABLE_麦(f) f("\x94\x9e", 0x949eu)  /* U+9EA6 CJK UNIFIED IDEOGRAPH-9EA6 */
#define SJISLIT_TABLE_麩(f) f("\xea\x6e", 0xea6eu)  /* U+9EA9 CJK UNIFIED IDEOGRAPH-9EA9 */
#define SJISLIT_TABLE_麪(f) f("\xea\x70", 0xea70u)  /* U+9EAA CJK UNIFIED IDEOGRAPH-9EAA */
#define SJISLIT_TABLE_麭(f) f("\xea\x71", 0xea71u)  /* U+9EAD CJK UNIFIED IDEOGRAPH-9EAD */
#define SJISLIT_TABLE_麸(f) f("\xea\x6f", 0xea6fu)  /* U+9EB8 CJK UNIFIED IDEOGRAPH-9EB8 */
#define SJISLIT_TABLE_麹(f) f("\x8d\x8d", 0x8d8du)  /* U+9EB9 CJK UNIFIED IDEOGRAPH-9EB9 */
#define SJISLIT_TABLE_麺(f) f("\x96\xcb", 0x96cbu)  /* U+9EBA CJK UNIFIED IDEOGRAPH-9EBA */
#define SJISLIT_TABLE_麻(f) f("\x96\x83", 0x9683u)  /* U+9EBB CJK UNIFIED IDEOGRAPH-9EBB */
#define SJISLIT_TABLE_麼(f) f("\x9b\xf5", 0x9bf5u)  /* U+9EBC CJK UNIFIED IDEOGRAPH-9EBC */
#define SJISLIT_TABLE_麾(f) f("\x9f\x80", 0x9f80u)  /* U+9EBE CJK UNIFIED IDEOGRAPH-9EBE */
#define SJISLIT_TABLE_麿(f) f("\x96\x9b", 0x969bu)  /* U+9EBF CJK UNIFIED IDEOGRAPH-9EBF */
#define SJISLIT_TABLE_黄(f) f("\x89\xa9", 0x89a9u)  /* U+9EC4 CJK UNIFIED IDEOGRAPH-9EC4 */
#define SJISLIT_TABLE_黌(f) f("\xea\x73", 0xea73u)  /* U+9ECC CJK UNIFIED IDEOGRAPH-9ECC */
#define SJISLIT_TABLE_黍(f) f("\x8b\x6f", 0x8b6fu)  /* U+9ECD CJK UNIFIED IDEOGRAPH-9ECD */
#define SJISLIT_TABLE_黎(f) f("\xea\x74", 0xea74u)  /* U+9ECE CJK UNIFIED IDEOGRAPH-9ECE */
#define SJISLIT_TABLE_黏(f) f("\xea\x75", 0xea75u)  /* U+9ECF CJK UNIFIED IDEOGRAPH-9ECF */
#define SJISLIT_TABLE_黐(f) f("\xea\x76", 0xea76u)  /* U+9ED0 CJK UNIFIED IDEOGRAPH-9ED0 */
#define SJISLIT_TABLE_黑(f) f("\xee\xec", 0xeeecu)  /* U+9ED1 CJK UNIFIED IDEOGRAPH-9ED1 */
#define SJISLIT_TABLE_黒(f) f("\x8d\x95", 0x8d95u)  /* U+9ED2 CJK UNIFIED IDEOGRAPH-9ED2 */
#define SJISLIT_TABLE_黔(f) f("\xea\x77", 0xea77u)  /* U+9ED4 CJK UNIFIED IDEOGRAPH-9ED4 */
#define SJISLIT_TABLE_默(f) f("\xe0\xd2", 0xe0d2u)  /* U+9ED8 CJK UNIFIED IDEOGRAPH-9ED8 */
#define SJISLIT_TABLE_黙(f) f("\x96\xd9", 0x96d9u)  /* U+9ED9 CJK UNIFIED IDEOGRAPH-9ED9 */
#define SJISLIT_TABLE_黛(f) f("\x91\xe1", 0x91e1u)  /* U+9EDB CJK UNIFIED IDEOGRAPH-9EDB */
#define SJISLIT_TABLE_黜(f) f("\xea\x78", 0xea78u)  /* U+9EDC CJK UNIFIED IDEOGRAPH-9EDC */
#define SJISLIT_TABLE_黝(f) f("\xea\x7a", 0xea7au)  /* U+9EDD CJK UNIFIED IDEOGRAPH-9EDD */
#define SJISLIT_TABLE_點(f) f("\xea\x79", 0xea79u)  /* U+9EDE CJK UNIFIED IDEOGRAPH-9EDE */
#define SJISLIT_TABLE_黠(f) f("\xea\x7b", 0xea7bu)  /* U+9EE0 CJK UNIFIED IDEOGRAPH-9EE0 */
#define SJISLIT_TABLE_黥(f) f("\xea\x7c", 0xea7cu)  /* U+9EE5 CJK UNIFIED IDEOGRAPH-9EE5 */
#define SJISLIT_TABLE_黨(f) f("\xea\x7d", 0xea7du)  /* U+9EE8 CJK UNIFIED IDEOGRAPH-9EE8 */
#define SJISLIT_TABLE_黯(f) f("\xea\x7e", 0xea7eu)  /* U+9EEF CJK UNIFIED IDEOGRAPH-9EEF */
#define SJISLIT_TABLE_黴(f) f("\xea\x80", 0xea80u)  /* U+9EF4 CJK UNIFIED IDEOGRAPH-9EF4 */
#define SJISLIT_TABLE_黶(f) f("\xea\x81", 0xea81u)  /* U+9EF6 CJK UNIFIED IDEOGRAPH-9EF6 */
#define SJISLIT_TABLE_黷(f) f("\xea\x82", 0xea82u)  /* U+9EF7 CJK UNIFIED IDEOGRAPH-9EF7 */
#define SJISLIT_TABLE_黹(f) f("\xea\x83", 0xea83u)  /* U+9EF9 CJK UNIFIED IDEOGRAPH-9EF9 */
#define SJISLIT_TABLE_黻(f) f("\xea\x84", 0xea84u)  /* U+9EFB CJK UNIFIED IDEOGRAPH-9EFB */
#define SJISLIT_TABLE_黼(f) f("\xea\x85", 0xea85u)  /* U+9EFC CJK UNIFIED IDEOGRAPH-9EFC */
#define SJISLIT_TABLE_黽(f) f("\xea\x86", 0xea86u)  /* U+9EFD CJK UNIFIED IDEOGRAPH-9EFD */
#define SJISLIT_TABLE_鼇(f) f("\xea\x87", 0xea87u)  /* U+9F07 CJK UNIFIED IDEOGRAPH-9F07 */
#define SJISLIT_TABLE_鼈(f) f("\xea\x88", 0xea88u)  /* U+9F08 CJK UNIFIED IDEOGRAPH-9F08 */
#define SJISLIT_TABLE_鼎(f) f("\x93\x43", 0x9343u)  /* U+9F0E CJK UNIFIED IDEOGRAPH-9F0E */
#define SJISLIT_TABLE_鼓(f) f("\x8c\xdb", 0x8cdbu)  /* U+9F13 CJK UNIFIED IDEOGRAPH-9F13 */
#define SJISLIT_TABLE_鼕(f) f("\xea\x8a", 0xea8au)  /* U+9F15 CJK UNIFIED IDEOGRAPH-9F15 */
#define SJISLIT_TABLE_鼠(f) f("\x91\x6c", 0x916cu)  /* U+9F20 CJK UNIFIED IDEOGRAPH-9F20 */
#define SJISLIT_TABLE_鼡(f) f("\xea\x8b", 0xea8bu)  /* U+9F21 CJK UNIFIED IDEOGRAPH-9F21 */
#define SJISLIT_TABLE_鼬(f) f("\xea\x8c", 0xea8cu)  /* U+9F2C CJK UNIFIED IDEOGRAPH-9F2C */
#define SJISLIT_TABLE_鼻(f) f("\x95\x40", 0x9540u)  /* U+9F3B CJK UNIFIED IDEOGRAPH-9F3B */
#define SJISLIT_TABLE_鼾(f) f("\xea\x8d", 0xea8du)  /* U+9F3E CJK UNIFIED IDEOGRAPH-9F3E */
#define SJISLIT_TABLE_齊(f) f("\xea\x8e", 0xea8eu)  /* U+9F4A CJK UNIFIED IDEOGRAPH-9F4A */
#define SJISLIT_TABLE_齋(f) f("\xe2\x56", 0xe256u)  /* U+9F4B CJK UNIFIED IDEOGRAPH-9F4B */
#define SJISLIT_TABLE_齎(f) f("\xe6\xd8", 0xe6d8u)  /* U+9F4E CJK UNIFIED IDEOGRAPH-9F4E */
#define SJISLIT_TABLE_齏(f) f("\xe8\xeb", 0xe8ebu)  /* U+9F4F CJK UNIFIED IDEOGRAPH-9F4F */
#define SJISLIT_TABLE_齒(f) f("\xea\x8f", 0xea8fu)  /* U+9F52 CJK UNIFIED IDEOGRAPH-9F52 */
#define SJISLIT_TABLE_齔(f) f("\xea\x90", 0xea90u)  /* U+9F54 CJK UNIFIED IDEOGRAPH-9F54 */
#define SJISLIT_TABLE_齟(f) f("\xea\x92", 0xea92u)  /* U+9F5F CJK UNIFIED IDEOGRAPH-9F5F */
#define SJISLIT_TABLE_齠(f) f("\xea\x93", 0xea93u)  /* U+9F60 CJK UNIFIED IDEOGRAPH-9F60 */
#define SJISLIT_TABLE_齡(f) f("\xea\x94", 0xea94u)  /* U+9F61 CJK UNIFIED IDEOGRAPH-9F61 */
#define SJISLIT_TABLE_齢(f) f("\x97\xee", 0x97eeu)  /* U+9F62 CJK UNIFIED IDEOGRAPH-9F62 */
#define SJISLIT_TABLE_齣(f) f("\xea\x91", 0xea91u)  /* U+9F63 CJK UNIFIED IDEOGRAPH-9F63 */
#define SJISLIT_TABLE_齦(f) f("\xea\x95", 0xea95u)  /* U+9F66 CJK UNIFIED IDEOGRAPH-9F66 */
#define SJISLIT_TABLE_齧(f) f("\xea\x96", 0xea96u)  /* U+9F67 CJK UNIFIED IDEOGRAPH-9F67 */
#define SJISLIT_TABLE_齪(f) f("\xea\x98", 0xea98u)  /* U+9F6A CJK UNIFIED IDEOGRAPH-9F6A */
#define SJISLIT_TABLE_齬(f) f("\xea\x97", 0xea97u)  /* U+9F6C CJK UNIFIED IDEOGRAPH-9F6C */
#define SJISLIT_TABLE_齲(f) f("\xea\x9a", 0xea9au)  /* U+9F72 CJK UNIFIED IDEOGRAPH-9F72 */
#define SJISLIT_TABLE_齶(f) f("\xea\x9b", 0xea9bu)  /* U+9F76 CJK UNIFIED IDEOGRAPH-9F76 */
#define SJISLIT_TABLE_齷(f) f("\xea\x99", 0xea99u)  /* U+9F77 CJK UNIFIED IDEOGRAPH-9F77 */
#define SJISLIT_TABLE_龍(f) f("\x97\xb4", 0x97b4u)  /* U+9F8D CJK UNIFIED IDEOGRAPH-9F8D */
#define SJISLIT_TABLE_龕(f) f("\xea\x9c", 0xea9cu)  /* U+9F95 CJK UNIFIED IDEOGRAPH-9F95 */
#define SJISLIT_TABLE_龜(f) f("\xea\x9d", 0xea9du)  /* U+9F9C CJK UNIFIED IDEOGRAPH-9F9C */
#define SJISLIT_TABLE_龝(f) f("\xe2\x73", 0xe273u)  /* U+9F9D CJK UNIFIED IDEOGRAPH-9F9D */
#define SJISLIT_TABLE_龠(f) f("\xea\x9e", 0xea9eu)  /* U+9FA0 CJK UNIFIED IDEOGRAPH-9FA0 */

#endif /* SJISLIT_H */
