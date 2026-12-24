#pragma once
// Tables of the MPEG video standard (ISO/IEC 13818-2) as the movie decoder keeps them. The code lists are written as the
// standard prints them; the decoder compares its bit window with the code moved to the left end of that window.
#include "ms2/scaleform/kernel/sf_tablegen.h"

namespace mpegtab {

struct Code16 {
    unsigned short code;
    unsigned char length;
    unsigned char value;
};
struct RunLevelCode {
    unsigned int code;
    unsigned char length;
    unsigned char run;
    unsigned char level;
    unsigned char pad;
};
struct RunLevel {
    unsigned char run;
    unsigned char level;
};

// "0000 0101 s": blanks do not count, s is the place of the sign bit
constexpr unsigned int Length(const char* bits) {
    unsigned int n = 0;
    for (; *bits; ++bits) n += *bits != ' ';
    return n;
}
constexpr unsigned int Code(const char* bits, unsigned int window) {
    unsigned int code = 0;
    unsigned int n = 0;
    for (; *bits; ++bits) {
        if (*bits == ' ') continue;
        code = code * 2 + (*bits == '1');
        ++n;
    }
    return code << (window - n);
}

// macroblock_type (tables B.2 to B.8)
enum MbType : unsigned char {
    kSpatialClass0 = 0x01,   // spatial_temporal_weight_class 0 not left open
    kSpatialFlag = 0x02,     // spatial_temporal_weight_code_flag
    kIntra = 0x04,
    kPattern = 0x08,
    kBackward = 0x10,
    kForward = 0x20,
    kQuant = 0x40,
};

// start_code_value -> kind of the unit it opens
constexpr unsigned char StartCodeKind(int value) {
    if (value == 0x00) return 0x04;   // picture
    if (value == 0x01) return 0x03;   // first slice
    if (value <= 0xaf) return 0x01;   // other slices
    switch (value) {
    case 0xb2: return 0x20;           // user data
    case 0xb3: return 0x40;           // sequence header
    case 0xb5: return 0x10;           // extension
    case 0xb7: return 0x80;           // sequence end
    case 0xb8: return 0x08;           // group of pictures
    }
    return 0;
}

// figure 7-2: place of the coefficient (x, y) in the zigzag order, and the order itself
constexpr unsigned char ZigzagPlace(int at) {
    int x = at & 7;
    int y = at >> 3;
    int d = x + y;
    int before = d < 8 ? d * (d + 1) / 2 : 64 - (15 - d) * (16 - d) / 2;
    int along = d & 1 ? y : x;
    return static_cast<unsigned char>(before + (d < 8 ? along : along - (d - 7)));
}
constexpr unsigned char ZigzagScan(int n) {
    int at = 0;
    while (ZigzagPlace(at) != n) ++at;
    return static_cast<unsigned char>(at);
}

// figure 7-3: the alternate scan
constexpr unsigned char kAlternatePlace[64] = {
    0,  4,  6,  20, 22, 36, 38, 52,
    1,  5,  7,  21, 23, 37, 39, 53,
    2,  8,  19, 24, 34, 40, 50, 54,
    3,  9,  18, 25, 35, 41, 51, 55,
    10, 17, 26, 30, 42, 46, 56, 60,
    11, 16, 27, 31, 43, 47, 57, 61,
    12, 15, 28, 32, 44, 48, 58, 62,
    13, 14, 29, 33, 45, 49, 59, 63,
};
// 6.3.11: the default matrix of intra blocks
constexpr unsigned char kIntraMatrix[64] = {
    8,  16, 19, 22, 26, 27, 29, 34,
    16, 16, 22, 24, 27, 29, 34, 37,
    19, 22, 26, 27, 29, 34, 34, 38,
    22, 22, 26, 27, 29, 34, 37, 40,
    22, 26, 27, 29, 32, 35, 40, 48,
    26, 27, 29, 32, 35, 40, 48, 58,
    26, 27, 29, 34, 38, 46, 56, 69,
    27, 29, 35, 38, 46, 56, 69, 83,
};
// the three scans in a row: zigzag, alternate, none
constexpr unsigned char ScanPlace(int i) {
    return i < 64 ? ZigzagPlace(i) : i < 128 ? kAlternatePlace[i - 64] : static_cast<unsigned char>(i - 128);
}
constexpr unsigned char IntraMatrix(int i) { return kIntraMatrix[i]; }

// table 7-6: quantiser_scale, first the linear type, then the other one
constexpr unsigned char QuantiserScale(int i) {
    int code = i & 31;
    if (i < 32) return static_cast<unsigned char>(code * 2);
    if (code <= 8) return static_cast<unsigned char>(code);
    if (code <= 16) return static_cast<unsigned char>(8 + (code - 8) * 2);
    if (code <= 24) return static_cast<unsigned char>(24 + (code - 16) * 4);
    return static_cast<unsigned char>(56 + (code - 24) * 8);
}

// byte i of the 16 masks 0xffff >> n
constexpr unsigned char LowMaskByte(int i) {
    return static_cast<unsigned char>((0xffff >> (i >> 1)) >> (i & 1 ? 8 : 0));
}
// zeros in front of the first 1 of a 5 bit number
constexpr unsigned char LeadingZeros5(int v) {
    int n = 5;
    for (; v; v >>= 1) --n;
    return static_cast<unsigned char>(n);
}
// a 4 bit number with sign
constexpr int Signed4(int v) { return v < 8 ? v : v - 16; }

}   // namespace mpegtab

// one row of a code table: bits as printed, window size, value
#define MPEG_CODE(bits, window, value) \
    { static_cast<unsigned short>(mpegtab::Code(bits, window)), mpegtab::Length(bits), static_cast<unsigned char>(value) }
#define MPEG_COEF(bits, run, level) \
    { mpegtab::Code(bits, 17), mpegtab::Length(bits), run, level, 0 }
