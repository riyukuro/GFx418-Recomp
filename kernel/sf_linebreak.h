// Asian word wrapping: the characters that may not start or may not end a line (kinsoku rule), for the two copies of the
// table in the program (Kernel and Render each have one).
//   S(c)  not at the start of a line     E(c)  not at the end of a line     B(c)  neither
// The search in the tables is a binary one, so the order is part of the behaviour.
#pragma once

#define SF_LINE_BREAK_CHARS(S, E, B) \
    /* Armenian hyphen */                                                                                \
    S(0x058A)                                                                                            \
    /* dashes, quotation marks, dot leaders, primes */                                                   \
    S(0x2010) S(0x2012) S(0x2013) S(0x2014) E(0x2018) S(0x2019) E(0x201C) S(0x201D) S(0x2024) S(0x2025)  \
    S(0x2026) S(0x2027) S(0x2032) S(0x2033) E(0x2035)                                                    \
    /* currency and unit signs, plus-minus, trade mark (out of order, as in the original) */             \
    E(0x20A7) S(0x2103) S(0x2109) E(0x2116) E(0x2212) E(0x2213) S(0x2122)                                \
    /* box line, music sharp */                                                                          \
    S(0x2574) E(0x266F)                                                                                  \
    /* CJK marks and brackets */                                                                         \
    S(0x3001) S(0x3002) S(0x3005) E(0x3008) S(0x3009) E(0x300A) S(0x300B) E(0x300C) S(0x300D) E(0x300E)  \
    S(0x300F) E(0x3010) S(0x3011) E(0x3012) E(0x3014) S(0x3015) S(0x301C) E(0x301D) S(0x301E) S(0x301F)  \
    /* small hiragana, voicing and repeat marks */                                                       \
    S(0x3041) S(0x3043) S(0x3045) S(0x3047) S(0x3049) S(0x3063) S(0x3083) S(0x3085) S(0x3087) S(0x308E)  \
    S(0x309B) S(0x309C) S(0x309D) S(0x309E)                                                              \
    /* small katakana, middle dot, length and repeat marks */                                            \
    S(0x30A1) S(0x30A3) S(0x30A5) S(0x30A7) S(0x30A9) S(0x30C3) S(0x30E3) S(0x30E5) S(0x30E7) S(0x30EE)  \
    S(0x30F5) S(0x30F6) S(0x30FB) S(0x30FC) S(0x30FD) S(0x30FE)                                          \
    /* rial sign */                                                                                      \
    S(0xFDFC)                                                                                            \
    /* small forms */                                                                                    \
    S(0xFE50) S(0xFE51) S(0xFE52) S(0xFE54) S(0xFE55) S(0xFE56) S(0xFE57) E(0xFE59) S(0xFE5A) E(0xFE5B)  \
    S(0xFE5C) E(0xFE5D) S(0xFE5E) S(0xFE6A)                                                              \
    /* full width and half width forms */                                                                \
    S(0xFF01) E(0xFF04) S(0xFF05) E(0xFF08) S(0xFF09) S(0xFF0C) S(0xFF0E) S(0xFF1A) S(0xFF1B) S(0xFF1F)  \
    E(0xFF20) E(0xFF3B) S(0xFF3D) E(0xFF5B) S(0xFF5D) S(0xFF61) S(0xFF64) B(0xFFE0) E(0xFFE1) E(0xFFE5)  \
    E(0xFFE6)
