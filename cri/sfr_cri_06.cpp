// Recovered from MapleStory2.exe KMS2_DEV x64 (2022-04-13): CRI MvCore / Sofdec vendor middleware (YUV->RGB
// converters, MPEG-2 video decode kernels and the CRI support layer), written from the executable. The CRI library was
// built with VS2008 SP1, and so is this unit (MS2-TOOLSET: vc9, cmake/ms2-unit-profiles.cmake): keep it C++03 (no auto,
// decltype, variadic templates, brace-init or nullptr). Every function is a behaviour-equivalent transcription. Its
// FUN_ prototypes list the parameters the body reads instead of `...` (the decompile's unknown-arity guess); callers in
// other units still declare the old variadic names, which the fullexe binds by FUN_<va>.
// MS2-UNIT: sfr_cri_06
// MS2-TOOLSET: vc9
// MS2-FLAGS: scaleform
// MS2-RANGE: 0x140054250-0x1400627a0 .text$mn
// MS2-RANGE: 0x140062c10-0x140066180 .text$mn
// MS2-PINS-BEGIN tplpin
// MS2-PINS-END tplpin
struct Unk_M2vCtx;
#include "../include/cri/cri_vendor_shim.h"
// The exe takes these table addresses with a plain lea, and VC9 keeps the fill loops at their full length, so the
// launder (and its stack spill) is only needed where clang could bound a loop by the scalar declaration.
#if defined(__clang__)
#define CRI_FILL_ADDR(x) CRI_ADDR(x)
#else
#define CRI_FILL_ADDR(x) (&(x))
#endif
// A big-endian stream word as the CRI bit reader loads it: the first byte sign-extended, 32-bit shifts.
#define CRI06_BE32(a, b, c, d) ((((((int)(signed char)(a) << 8) | (b)) << 8 | (c)) << 8) | (d))

// A bit-reader step of the CRI header parsers: n bits off the top of buf into dst, pulling the next big-endian
// word into nxt when buf runs out. The caller's locals hold the state: pos (bits used of the word in buf), buf,
// nxt and the read pointer p.
#ifndef MS2_GMS2
#define CRI06_GETBITS(dst, n) \
  if (pos >= 32 - (n)) { \
    pos = pos - (32 - (n)); \
    if (pos != 0) { \
      dst = (nxt >> ((n) - pos) | buf) >> (32 - (n)); \
      buf = nxt << pos; \
    } \
    else { \
      dst = buf >> (32 - (n)); \
      buf = nxt; \
    } \
    nxt = CRI06_BE32(p[0],p[1],p[2],p[3]); \
    p = p + 4; \
  } \
  else { \
    dst = buf >> (32 - (n)); \
    pos = pos + (n); \
    buf = buf << (n); \
  }
#else   // MS2_GMS2
// Loads the next big-endian word as the reader of the image does: byte by byte, the pointer moves with each of them.
#define CRI06_READ32(value, p) \
  { \
    value = (signed char)*p++; \
    value = value << 8 | *p++; \
    value = value << 8 | *p++; \
    value = value << 8 | *p++; \
  }
#define CRI06_GETBITS(value, n) \
  { \
    if (pos >= 32 - (n)) { \
      pos -= 32 - (n); \
      if (pos != 0) { \
        value = (buf | nxt >> ((n) - pos)) >> (32 - (n)); \
        buf = nxt << pos; \
      } \
      else { \
        value = buf >> (32 - (n)); \
        buf = nxt; \
      } \
      CRI06_READ32(nxt, p) \
    } \
    else { \
      pos += (n); \
      value = buf >> (32 - (n)); \
      buf <<= (n); \
    } \
  }
#endif  // !MS2_GMS2

// A byte-stream chunk as SJ_SplitChunk (0x140069020) splits it: data pointer and a 32-bit size, 16 bytes on the stack.
// Typed by its fields rather than as a byte array, which the exe would not guard with a /GS cookie.
struct cri06_chunk { cri_u1* data; int size; };
struct cri06_plane3 { cri_u8 p0; cri_u8 p1; cri_u8 p2; cri_u4 s0; cri_u4 s1; cri_u4 s2; };
struct cri06_plane1 { cri_u8 p; uint w; uint f; uint h; };
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" const char* _DAT_143c494f0;
extern "C" cri_code* DAT_143e64b00;
extern "C" cri_code* DAT_143e64b08;
extern "C" cri_code* DAT_143e64b10;
extern "C" cri_code* DAT_143e64b18;
extern "C" cri_code* DAT_143e64b28;
extern "C" cri_code* DAT_143e64b30;
extern "C" cri_code* DAT_143e64b38;
extern "C" cri_code* DAT_143e64b40;
extern "C" cri_code* DAT_143e64b48;
extern "C" cri_code* DAT_143e64b50;
extern "C" cri_code* DAT_143e64b58;
extern "C" cri_code* DAT_143e64b68;
extern "C" cri_code* DAT_143e64b70;
extern "C" cri_code* DAT_143e64b78;
extern "C" cri_code* DAT_143e64b80;
extern "C" cri_code* DAT_143e64b90;
extern "C" cri_code* DAT_143e64b98;
extern "C" cri_code* DAT_143e64ba0;
extern "C" cri_code* DAT_143e64ba8;
extern "C" cri_u1* PTR_FUN_143a4a0d8;
extern "C" cri_u1* PTR_LAB_1431bab50[];
extern "C" cri_u1* PTR_LAB_1431bab60[];
extern "C" cri_u1* PTR_s_This_CFT_function_doesn_t_suppor_143a4a0c0;
extern "C" float* DAT_143d4ab80;
void FUN_1400662f0(char *ctx);
extern "C" int DAT_1431ba950;
extern "C" int DAT_1431ba990;
extern "C" unsigned char DAT_1431baa10;
extern "C" unsigned char DAT_1431baa20;
extern "C" int DAT_1431baa28;
extern "C" unsigned char DAT_1431baa30;
extern "C" unsigned char DAT_1431baa31;
extern "C" unsigned char DAT_1431baa32;
extern "C" unsigned char DAT_1431baa33;
extern "C" unsigned char DAT_1431baaf0;
extern "C" unsigned char DAT_1431baaf1;
extern "C" unsigned char DAT_1431baaf2;
extern "C" unsigned char DAT_1431baaf3;
extern "C" unsigned char DAT_1431bab30;
extern "C" unsigned char DAT_1431bab40;
extern "C" int DAT_1431bac00;
extern "C" int DAT_1431bac90;
extern "C" int DAT_1431bac98;
extern "C" int DAT_1431bacb8;
extern "C" int DAT_1431bace8;
extern "C" int DAT_1431bad00;
extern "C" int DAT_1431bad40;
extern "C" int DAT_1431bad90;
extern "C" int DAT_1431bada0;
extern "C" int DAT_1431bae28;
extern "C" int DAT_1431bae40;
extern "C" int DAT_1431baf40;
extern "C" int DAT_1431baf70;
extern "C" int DAT_1431bafa0;
extern "C" int DAT_1431bb320;
extern "C" int DAT_1431bb6b0;
extern "C" unsigned char DAT_1431bba40;
extern "C" unsigned char DAT_1431bba50;
extern "C" unsigned char DAT_1431bba60;
extern "C" int DAT_1431bbbd8;
extern "C" int DAT_1431bbbf8;
extern "C" int DAT_1431bbc18;
extern "C" int DAT_1431bbc38;
extern "C" int DAT_1431bbc58;
extern "C" int DAT_1431bbc78;
extern "C" int DAT_1431bbc90;
extern "C" int DAT_1431bbcd0;
extern "C" int DAT_143a488c0;
extern "C" int DAT_143a4a0c8;
extern "C" int DAT_143a4a0cc;
extern "C" int DAT_143a4a0d0;
extern "C" unsigned long long DAT_143a4a5e8;
extern "C" int DAT_143badb84;
extern "C" int DAT_143badb88;
extern "C" unsigned char DAT_143badbb8;
extern "C" int DAT_143badbdc;
extern "C" int DAT_143badc00;
extern "C" int DAT_143badf80;
extern "C" int DAT_143c49100;
extern "C" int DAT_143c494e8;
extern "C" int DAT_143c494f8;
extern "C" int DAT_143c49500;
extern "C" __declspec(align(16)) unsigned char DAT_143d49580[0x400];
extern "C" int DAT_143d49680;
extern "C" int DAT_143d49780;
extern "C" int DAT_143d49880;
extern "C" unsigned char DAT_143d4997c;
extern "C" unsigned char DAT_143d4997d;
extern "C" unsigned char DAT_143d4997e;
extern "C" unsigned char DAT_143d4997f;
extern "C" int DAT_143d49980;
extern "C" int DAT_143d49d80;
extern "C" int DAT_143d49f00;
extern "C" int DAT_143d49f80;
extern "C" int DAT_143d49fb0;
extern "C" int DAT_143d4a080;
extern "C" int DAT_143d4a0c0;
extern "C" int DAT_143d4a0e0;
extern "C" int DAT_143d4a100;
extern "C" int DAT_143d4a130;
#ifndef MS2_GMS2
extern "C" int DAT_143d4a200;
#else   // MS2_GMS2
extern "C" short DAT_143d4a200[];
#endif  // !MS2_GMS2
extern "C" int DAT_143d4a204;
#ifndef MS2_GMS2
extern "C" int DAT_143d4a240;
#else   // MS2_GMS2
extern "C" short DAT_143d4a240[];
#endif  // !MS2_GMS2
extern "C" int DAT_143d4a248;
extern "C" int DAT_143d4a2c0;
extern "C" int DAT_143d4a2e0;
extern "C" int DAT_143d4a300;
extern "C" int DAT_143d4a320;
extern "C" __declspec(align(16)) unsigned char DAT_143d4a340[0x80];
extern "C" unsigned char DAT_143d4a3bc;
extern "C" unsigned char DAT_143d4a3bd;
extern "C" unsigned char DAT_143d4a3be;
extern "C" unsigned char DAT_143d4a3bf;
extern "C" int DAT_143d4a3c0;
extern "C" int DAT_143d4a3c4;
extern "C" __declspec(align(16)) unsigned char DAT_143d4a400[0x80];
extern "C" unsigned char DAT_143d4a47c;
extern "C" unsigned char DAT_143d4a47d;
extern "C" unsigned char DAT_143d4a47e;
extern "C" unsigned char DAT_143d4a47f;
extern "C" __declspec(align(16)) unsigned char DAT_143d4a480[0x400];
extern "C" int DAT_143d4a580;
extern "C" int DAT_143d4a680;
extern "C" int DAT_143d4a700;
extern "C" int DAT_143d4a780;
extern "C" unsigned char DAT_143d4a87c;
extern "C" unsigned char DAT_143d4a87d;
extern "C" unsigned char DAT_143d4a87e;
extern "C" unsigned char DAT_143d4a87f;
#ifndef MS2_GMS2
extern "C" int DAT_143d4a880;
#else   // MS2_GMS2
extern "C" short DAT_143d4a880[];
#endif  // !MS2_GMS2
extern "C" int DAT_143d4a8a4;
extern "C" int DAT_143d4a8c0;
extern "C" int DAT_143d4a8e0;
#ifndef MS2_GMS2
extern "C" int DAT_143d4aa80;
#else   // MS2_GMS2
extern "C" short DAT_143d4aa80[];
#endif  // !MS2_GMS2
extern "C" int DAT_143d4aab0;
extern "C" int DAT_143d4ab90;
extern "C" int DAT_143d4abf8;
extern "C" int DAT_143d4adf8;

#ifdef MS2_GMS2
extern "C" double DAT_143d4abf0[8][8];   // the scaled weights of the inverse DCT; DCT_FsriInitScaleTbl and FUN_1400661e0 read them
#endif  // MS2_GMS2
extern "C" unsigned int DAT_143d74a80;    // uint32 entries (CFT_Ycc420plnToArgb8888IntInit builds it)
extern "C" int DAT_143d74a84;
extern "C" int DAT_143db4a84;
extern "C" unsigned char DAT_143db4ac0;
extern "C" int DAT_143db4ac1;
extern "C" unsigned short DAT_143dc4b00;  // u16 entries
extern "C" int DAT_143dc4b02;
extern "C" unsigned short DAT_143e44b00;  // u16 entries
extern "C" int DAT_143e64b88;
extern "C" int DAT_143e64bc0;
extern "C" unsigned char DAT_143e64be0;
extern "C" unsigned char DAT_143e64be1;
extern "C" unsigned char DAT_143e64c00;
extern "C" int DAT_143e64c01;
extern "C" unsigned char DAT_143e65400;
extern "C" unsigned char DAT_143e65401;
extern "C" int DAT_143e65801;
extern "C" unsigned char DAT_143e65820;
extern "C" unsigned char DAT_143e65821;
extern "C" unsigned char DAT_143e66820;
extern "C" unsigned char DAT_143e66821;
extern "C" unsigned char DAT_143e66830;

#ifdef MS2_GMS2
extern "C" unsigned char DAT_143e65800;
#endif  // MS2_GMS2
extern "C" unsigned char DAT_143e66831;
extern "C" unsigned char DAT_143e66840;
extern "C" unsigned char DAT_143e66841;
extern "C" unsigned char DAT_143e668c0;
extern "C" int DAT_143e668c1;
extern "C" unsigned char DAT_143ee68c0;
extern "C" unsigned char DAT_143ee68c1;
extern "C" unsigned char DAT_143ee78c0;
extern "C" int DAT_143ee78c1;
extern "C" unsigned char DAT_143ee7cc0;
extern "C" int DAT_143ee7cc1;
extern "C" unsigned char DAT_143f67cc0;
extern "C" unsigned char DAT_143f67cc1;
extern "C" unsigned char DAT_143f680c0;
extern "C" unsigned char DAT_143f680c1;
extern "C" unsigned char DAT_143f68140;
extern "C" unsigned char DAT_143f68141;
extern "C" unsigned char DAT_143f68240;
extern "C" int DAT_143f68241;
extern "C" unsigned char DAT_143fe8240;
extern "C" unsigned char DAT_143fe8241;
extern "C" unsigned char DAT_143fe8260;
extern "C" unsigned char DAT_143fe8261;
extern "C" unsigned char DAT_143fe8262;
extern "C" unsigned char DAT_143fe8263;
extern "C" unsigned char DAT_143fe8268;
extern "C" unsigned char DAT_143fe8270;
extern "C" unsigned char DAT_143fe8278;
extern "C" unsigned char DAT_143fe8280;
extern "C" unsigned char DAT_143fe8288;
extern "C" unsigned char DAT_143fe8290;
extern "C" unsigned char DAT_143fe8298;
extern "C" unsigned char DAT_143fe82a0;
extern "C" int DAT_143fe82e0;
extern "C" int DAT_143fe83e0;
extern "C" int DAT_143fe8420;
extern "C" longlong _DAT_143d49900;
extern "C" longlong _DAT_143d49908;
extern "C" longlong _DAT_143d49910;
extern "C" longlong _DAT_143d49918;
extern "C" longlong _DAT_143d49920;
extern "C" longlong _DAT_143d49928;
extern "C" longlong _DAT_143d49930;
extern "C" longlong _DAT_143d49938;
extern "C" longlong _DAT_143d49940;
extern "C" longlong _DAT_143d49948;
extern "C" longlong _DAT_143d49950;
extern "C" longlong _DAT_143d49958;
extern "C" longlong _DAT_143d49960;
extern "C" longlong _DAT_143d49968;
extern "C" longlong _DAT_143d49970;
extern "C" int _DAT_143d49978;
extern "C" longlong _DAT_143d49d80;
extern "C" longlong _DAT_143d49d88;
extern "C" longlong _DAT_143d49d90;
extern "C" longlong _DAT_143d49d98;
extern "C" longlong _DAT_143d49da0;
extern "C" longlong _DAT_143d49da8;
extern "C" longlong _DAT_143d49db0;
extern "C" longlong _DAT_143d49db8;
extern "C" longlong _DAT_143d49dc0;
extern "C" longlong _DAT_143d49dc8;
extern "C" longlong _DAT_143d49dd0;
extern "C" longlong _DAT_143d49dd8;
extern "C" longlong _DAT_143d49de0;
extern "C" longlong _DAT_143d49de8;
extern "C" longlong _DAT_143d49df0;
extern "C" longlong _DAT_143d49df8;
extern "C" int _DAT_143d49e00;
extern "C" int _DAT_143d49e04;
extern "C" int _DAT_143d49e08;
extern "C" int _DAT_143d49e0c;
extern "C" int _DAT_143d49e10;
extern "C" int _DAT_143d49e14;
extern "C" int _DAT_143d49e18;
extern "C" int _DAT_143d49e1c;
extern "C" longlong _DAT_143d49e20;
extern "C" longlong _DAT_143d49e28;
extern "C" longlong _DAT_143d49e30;
extern "C" longlong _DAT_143d49e38;
extern "C" longlong _DAT_143d49e40;
extern "C" longlong _DAT_143d49e48;
extern "C" longlong _DAT_143d49e50;
extern "C" longlong _DAT_143d49e58;
extern "C" longlong _DAT_143d49e60;
extern "C" longlong _DAT_143d49e68;
extern "C" longlong _DAT_143d49e70;
extern "C" longlong _DAT_143d49e78;
extern "C" longlong _DAT_143d49e80;
extern "C" longlong _DAT_143d49e88;
extern "C" longlong _DAT_143d49e90;
extern "C" longlong _DAT_143d49e98;
extern "C" longlong _DAT_143d49ea0;
extern "C" longlong _DAT_143d49ea8;
extern "C" longlong _DAT_143d49eb0;
extern "C" longlong _DAT_143d49eb8;
extern "C" longlong _DAT_143d49ec0;
extern "C" longlong _DAT_143d49ec8;
extern "C" longlong _DAT_143d49ed0;
extern "C" longlong _DAT_143d49ed8;
extern "C" longlong _DAT_143d49ee0;
extern "C" longlong _DAT_143d49ee8;
extern "C" longlong _DAT_143d49ef0;
extern "C" longlong _DAT_143d49ef8;
// _DAT_143d49f80: stored through DAT_143d49f80 (data_cri), no alias
extern "C" unsigned short _DAT_143d49f82;
extern "C" unsigned short _DAT_143d49f84;
extern "C" unsigned short _DAT_143d49f86;
extern "C" unsigned short _DAT_143d49f88;
extern "C" unsigned short _DAT_143d49f8a;
extern "C" unsigned short _DAT_143d49f8c;
extern "C" unsigned short _DAT_143d49f8e;
extern "C" unsigned short _DAT_143d49f90;
extern "C" unsigned short _DAT_143d49f92;
extern "C" unsigned short _DAT_143d49f94;
extern "C" unsigned short _DAT_143d49f96;
extern "C" unsigned short _DAT_143d49f98;
extern "C" unsigned short _DAT_143d49f9a;
extern "C" unsigned short _DAT_143d49f9c;
extern "C" unsigned short _DAT_143d49f9e;
extern "C" unsigned short _DAT_143d49fa0;
extern "C" unsigned short _DAT_143d49fa2;
extern "C" unsigned short _DAT_143d49fa4;
extern "C" unsigned short _DAT_143d49fa6;
extern "C" unsigned short _DAT_143d49fa8;
extern "C" unsigned short _DAT_143d49faa;
extern "C" unsigned short _DAT_143d49fac;
extern "C" unsigned short _DAT_143d49fae;
// _DAT_143d4a080: stored through DAT_143d4a080 (data_cri), no alias
extern "C" unsigned short _DAT_143d4a082;
extern "C" unsigned short _DAT_143d4a084;
extern "C" unsigned short _DAT_143d4a086;
extern "C" unsigned short _DAT_143d4a088;
extern "C" unsigned short _DAT_143d4a08a;
extern "C" unsigned short _DAT_143d4a08c;
extern "C" unsigned short _DAT_143d4a08e;
extern "C" unsigned short _DAT_143d4a090;
extern "C" unsigned short _DAT_143d4a092;
extern "C" unsigned short _DAT_143d4a094;
extern "C" unsigned short _DAT_143d4a096;
extern "C" unsigned short _DAT_143d4a098;
extern "C" unsigned short _DAT_143d4a09a;
extern "C" unsigned short _DAT_143d4a09c;
extern "C" unsigned short _DAT_143d4a09e;
extern "C" unsigned short _DAT_143d4a0a0;
extern "C" unsigned short _DAT_143d4a0a2;
extern "C" unsigned short _DAT_143d4a0a4;
extern "C" unsigned short _DAT_143d4a0a6;
extern "C" unsigned short _DAT_143d4a0a8;
extern "C" unsigned short _DAT_143d4a0aa;
extern "C" unsigned short _DAT_143d4a0ac;
extern "C" unsigned short _DAT_143d4a0ae;
extern "C" unsigned short _DAT_143d4a0b0;
extern "C" unsigned short _DAT_143d4a0b2;
extern "C" unsigned short _DAT_143d4a0b4;
extern "C" unsigned short _DAT_143d4a0b6;
extern "C" unsigned short _DAT_143d4a0b8;
extern "C" unsigned short _DAT_143d4a0ba;
extern "C" unsigned short _DAT_143d4a0bc;
extern "C" unsigned short _DAT_143d4a0be;
// _DAT_143d4a200: stored through DAT_143d4a200 (data_cri), no alias
extern "C" unsigned short _DAT_143d4a202;
// _DAT_143d4a240: stored through DAT_143d4a240 (data_cri), no alias
extern "C" unsigned short _DAT_143d4a242;
extern "C" unsigned short _DAT_143d4a244;
extern "C" unsigned short _DAT_143d4a246;
// _DAT_143d4a2c0: stored through DAT_143d4a2c0 (data_cri), no alias
extern "C" unsigned short _DAT_143d4a2c2;
extern "C" unsigned short _DAT_143d4a2c4;
extern "C" unsigned short _DAT_143d4a2c6;
extern "C" unsigned short _DAT_143d4a2c8;
extern "C" unsigned short _DAT_143d4a2ca;
extern "C" unsigned short _DAT_143d4a2cc;
extern "C" unsigned short _DAT_143d4a2ce;
extern "C" unsigned short _DAT_143d4a2d0;
extern "C" unsigned short _DAT_143d4a2d2;
extern "C" unsigned short _DAT_143d4a2d4;
extern "C" unsigned short _DAT_143d4a2d6;
extern "C" unsigned short _DAT_143d4a2d8;
extern "C" unsigned short _DAT_143d4a2da;
extern "C" unsigned short _DAT_143d4a2dc;
extern "C" unsigned short _DAT_143d4a2de;
// _DAT_143d4a300: stored through DAT_143d4a300 (data_cri), no alias
extern "C" unsigned short _DAT_143d4a302;
extern "C" unsigned short _DAT_143d4a304;
extern "C" unsigned short _DAT_143d4a306;
extern "C" unsigned short _DAT_143d4a308;
extern "C" unsigned short _DAT_143d4a30a;
extern "C" unsigned short _DAT_143d4a30c;
extern "C" unsigned short _DAT_143d4a30e;
extern "C" unsigned short _DAT_143d4a310;
extern "C" unsigned short _DAT_143d4a312;
extern "C" unsigned short _DAT_143d4a314;
extern "C" unsigned short _DAT_143d4a316;
extern "C" unsigned short _DAT_143d4a318;
extern "C" unsigned short _DAT_143d4a31a;
extern "C" unsigned short _DAT_143d4a31c;
extern "C" unsigned short _DAT_143d4a31e;
extern "C" longlong _DAT_143d4a340;
extern "C" longlong _DAT_143d4a348;
extern "C" longlong _DAT_143d4a350;
extern "C" longlong _DAT_143d4a358;
extern "C" longlong _DAT_143d4a360;
extern "C" longlong _DAT_143d4a368;
extern "C" longlong _DAT_143d4a370;
extern "C" longlong _DAT_143d4a378;
extern "C" longlong _DAT_143d4a380;
extern "C" longlong _DAT_143d4a388;
extern "C" longlong _DAT_143d4a390;
extern "C" longlong _DAT_143d4a398;
extern "C" longlong _DAT_143d4a3a0;
extern "C" longlong _DAT_143d4a3a8;
extern "C" longlong _DAT_143d4a3b0;
extern "C" int _DAT_143d4a3b8;
// _DAT_143d4a3c0: stored through DAT_143d4a3c0 (data_cri), no alias
extern "C" unsigned short _DAT_143d4a3c2;
extern "C" longlong _DAT_143d4a400;
extern "C" longlong _DAT_143d4a408;
extern "C" longlong _DAT_143d4a410;
extern "C" longlong _DAT_143d4a418;
extern "C" longlong _DAT_143d4a420;
extern "C" longlong _DAT_143d4a428;
extern "C" longlong _DAT_143d4a430;
extern "C" longlong _DAT_143d4a438;
extern "C" longlong _DAT_143d4a440;
extern "C" longlong _DAT_143d4a448;
extern "C" longlong _DAT_143d4a450;
extern "C" longlong _DAT_143d4a458;
extern "C" longlong _DAT_143d4a460;
extern "C" longlong _DAT_143d4a468;
extern "C" longlong _DAT_143d4a470;
extern "C" int _DAT_143d4a478;
extern "C" longlong _DAT_143d4a800;
extern "C" longlong _DAT_143d4a808;
extern "C" longlong _DAT_143d4a810;
extern "C" longlong _DAT_143d4a818;
extern "C" longlong _DAT_143d4a820;
extern "C" longlong _DAT_143d4a828;
extern "C" longlong _DAT_143d4a830;
extern "C" longlong _DAT_143d4a838;
extern "C" longlong _DAT_143d4a840;
extern "C" longlong _DAT_143d4a848;
extern "C" longlong _DAT_143d4a850;
extern "C" longlong _DAT_143d4a858;
extern "C" longlong _DAT_143d4a860;
extern "C" longlong _DAT_143d4a868;
extern "C" longlong _DAT_143d4a870;
extern "C" int _DAT_143d4a878;
extern "C" unsigned short _DAT_143d4a8a0;
extern "C" unsigned short _DAT_143d4a8a2;
extern "C" unsigned short _DAT_143d4a8bc;
extern "C" unsigned short _DAT_143d4a8be;
// _DAT_143d4aa80: stored through DAT_143d4aa80 (data_cri), no alias
extern "C" unsigned short _DAT_143d4aa82;
extern "C" unsigned short _DAT_143d4aa84;
extern "C" unsigned short _DAT_143d4aa86;
extern "C" unsigned short _DAT_143d4aa88;
extern "C" unsigned short _DAT_143d4aa8a;
extern "C" unsigned short _DAT_143d4aa8c;
extern "C" unsigned short _DAT_143d4aa8e;
extern "C" unsigned short _DAT_143d4aa90;
extern "C" unsigned short _DAT_143d4aa92;
extern "C" unsigned short _DAT_143d4aa94;
extern "C" unsigned short _DAT_143d4aa96;
extern "C" unsigned short _DAT_143d4aa98;
extern "C" unsigned short _DAT_143d4aa9a;
extern "C" unsigned short _DAT_143d4aa9c;
extern "C" unsigned short _DAT_143d4aa9e;
extern "C" unsigned short _DAT_143d4aaa0;
extern "C" unsigned short _DAT_143d4aaa2;
extern "C" unsigned short _DAT_143d4aaa4;
extern "C" unsigned short _DAT_143d4aaa6;
extern "C" unsigned short _DAT_143d4aaa8;
extern "C" unsigned short _DAT_143d4aaaa;
extern "C" unsigned short _DAT_143d4aaac;
extern "C" unsigned short _DAT_143d4aaae;
extern "C" unsigned short _DAT_143e65802;
extern "C" longlong DAT_143c490e0;
extern "C" longlong DAT_143c490f0;
extern "C" longlong DAT_143d749b8;
extern "C" longlong DAT_143d749c0;
extern "C" longlong DAT_143d749c8;
extern "C" longlong DAT_143d749d0;
extern "C" longlong DAT_143d749d8;
extern "C" longlong DAT_143d749e0;
extern "C" longlong DAT_143d749e8;
extern "C" longlong DAT_143d749f0;
extern "C" longlong DAT_143d749f8;
extern "C" longlong DAT_143d74a00;
extern "C" longlong DAT_143d74a08;
extern "C" longlong DAT_143d74a10;
extern "C" longlong DAT_143d74a18;
extern "C" longlong DAT_143d74a20;
extern "C" longlong DAT_143d74a28;
extern "C" longlong DAT_143d74a30;
extern "C" longlong DAT_143d74a38;
extern "C" longlong DAT_143d74a40;
extern "C" longlong DAT_143d74a48;
extern "C" longlong DAT_143d74a50;
extern "C" longlong DAT_143d74a58;
extern "C" longlong DAT_143d74a60;
extern "C" void* DAT_143c490f8;
extern "C" void* DAT_143fe8248;
extern "C" void* DAT_143fe8250;
void FUN_140054100(char *ctx);  // C3: the 05c definition, whose address is stored as the decode callback

int SelectM2vContext(Unk_M2vCtx *);  // C3: the definition's signature
void FUN_1400479e0();
void CFT_Ycc420plnToArgb8888Init();
void FUN_14004de60(__int64);  // C3: the definition's signature
void FUN_14004dfc0(__int64);  // C3: the definition's signature
unsigned int FUN_14004ff50(__int64, unsigned int);  // C3: the definition's signature
DWORD mpvmulti_GetNumberOfProcessors();   // sfr_cri_05b
void MPVMULTI_Init();   // sfr_cri_05b
void MPVMULTI_Finish();   // sfr_cri_05b
void m2vidct_InitIdctTbls();   // sfr_cri_05b
void MPVMULTI_SetProcessorMask(longlong, cri_u4);   // sfr_cri_05b, 0x140050210
void MPVMULTI_Destroy(unsigned int *);  // sfr_cri_05b, 0x140050310
longlong MPVMULTI_Create();   // sfr_cri_05b
unsigned __int64 MPVMULTI_DecPicture(__int64, unsigned __int64, unsigned __int64, unsigned __int64 *);  // sfr_cri_05b, 0x140050820
unsigned int FUN_140051d90(__int64 *);  // C3: the definition's signature
unsigned int FUN_140051ec0(__int64 *, unsigned int *);  // C3: the definition's signature
cri_u4 FUN_140052010(longlong *a1, int a2, int a3);   // sfr_cri_05b
int FUN_140052950(__int64, unsigned int, unsigned __int64);  // C3: the definition's signature
long FUN_140053000(unsigned char *);  // C3: the definition's signature
void m2vidct_Isse2Trans(cri_any = cri_any());
int M2VIDCT_IsIsse2(cri_any = cri_any());
int M2VIDCT_IsFsri(cri_any = cri_any());
void m2vidct_SetFunctionPtr(cri_any = cri_any());
void M2VIDCT_SetWork(cri_any = cri_any());
void M2VIDCT_SetFunction(cri_u8);
void FUN_1400544b0();
void FUN_1400544e0(void* = 0);
void m2vhdec_SetPicAtr(cri_any = cri_any());
void resetQuantiserMatrix(longlong arg1);
void calcHvSize(cri_any = cri_any());
void calcNumberOfFrameCentreOffsets(cri_any = cri_any());
void calcPictureCodingExt(cri_any = cri_any());
void calcQuantMatrix(longlong arg1);
longlong parseShc(uint *arg1, ulonglong arg2);
longlong parseSec(longlong arg1, ulonglong arg2);
void appendUd(longlong, void *, int);
longlong parseEsc(longlong arg1, ulonglong arg2);
longlong parseGsc(longlong arg1, ulonglong arg2);
longlong parsePsc(longlong arg1, ulonglong arg2);
void m2vhdec_AnalyUd(longlong, void *, int);
longlong parseUdsc(longlong arg1, ulonglong arg2);
uint m2vhdec_ParseSj(cri_any = cri_any(), cri_any = cri_any());
cri_u4 FUN_140059030(cri_u8, cri_u8);
void M2VAMC_Init();
struct cri06_block;
void FUN_140059170(const cri06_block* rec);
void M2VAPRD_Init();
void FUN_1400593f0(const cri_u1* src, cri_u1* dst, int off, int stride, int h);
void FUN_140059810(const cri_u1* src, cri_u1* dst, int off, int stride, int h);
void FUN_140059c40(const cri_u1* src, cri_u1* dst, int off, int stride, int h);
void FUN_14005a1b0(const cri_u1* src, cri_u1* dst, int off, int stride, int h);
void m2vvlc_InitMbai();
void m2vvlc_InitMbType();
void m2vvlc_InitMotion();
void m2vvlc_InitCbp();
void m2vvlc_InitDcSiz();
void m2vvlc_InitRunLevel();
void M2VVLC_SetFunction(cri_any = cri_any());
void M2VVLC_Init();
void M2VERR_InitErrInf(cri_any = cri_any());
void m2verr_SetCodeSub(cri_u8 *, int);
void M2VERR_Init();
cri_u4 FUN_14005af30(longlong, cri_u4);
void FUN_14005af70(longlong, cri_u8, cri_u8);
void FUN_14005afd0(longlong, cri_u8 *);
cri_u4 M2V_IsSetup();
void M2V_Init(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void M2V_Finish();
ulonglong M2V_Create(ulonglong);
void M2V_Destroy(cri_any = cri_any());
void M2V_SetCond(cri_any = cri_any());
void FUN_14005b130(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void FUN_14005b150(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void FUN_14005b170(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void M2V_DecodeFrm(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void FUN_14005b1b0(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void M2V_SetUsrSj(cri_any = cri_any(), int = 0, cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void M2V_SetPicUsrBuf(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void M2V_GetPicUsr(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
cri_u8 M2V_DecodePicAtr(cri_u8, cri_u8);
extern "C" void M2V_GetPicAtr(cri_any = cri_any(), cri_any = cri_any());
extern "C" void M2V_GetBitRate(cri_any = cri_any(), cri_any = cri_any());
extern "C" void M2V_GetVbvBufSiz(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
extern "C" void M2V_GetLinkFlg(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void M2V_RequestStop(cri_any = cri_any());
void FUN_14005b300(cri_u8, cri_u8);
void FUN_14005b390(longlong, cri_u8, void *);
void resetDcDctPred(cri_any = cri_any());
void resetVector(cri_any = cri_any());
void calcFrameMotionType(cri_any = cri_any());
void calcFieldMotionType(cri_any = cri_any());
void calcVector(longlong arg1, int arg2, int arg3, int arg4);
void calcPatternCode(cri_any = cri_any());
void FUN_14005b860(longlong);
void calcMotionType(longlong);
#ifndef MS2_GMS2
cri_u8 parseMb(longlong arg1);
#else   // MS2_GMS2
int parseMb(longlong arg1);
#endif  // !MS2_GMS2
void M2VFRM_ParseSsc(cri_any = cri_any(), cri_any = cri_any());
void FUN_14005e5b0(longlong, void *);
void FUN_14005e600(longlong, cri_u4 *);
void FUN_14005e650(longlong, int *, cri_u4 *, cri_u4 *);
void FUN_14005e6c0(longlong, cri_u4 *, cri_u4 *);
void CFT_Ycc420plnToArgb8888IntInit();
void CFT_Ycc420plnToArgb8888PrgInit();
void cft_c_Ycc420plnToArgb8888Int2smp(cri_u8 *arg1, cri_u8 *arg2);
void cft_c_Ycc420plnToRgb888Int2smp(cri_u8 *arg1, cri_u8 *arg2);
void cft_c_Ycc420plnToArgb8888Prg(cri_u8 *arg1, longlong *arg2);
void cft_c_Ycc420plnToRgb888Prg(cri_u8 *arg1, cri_u8 *arg2);
void cft_c_Ycc420plnToYcc422pix2Int2smp(cri_u8 *arg1, longlong *arg2);
void CFT_Ycc420plnToArgb8888Int(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void CFT_Ycc420plnToRgb888Int(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void CFT_Ycc420plnToArgb8888Prg(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void CFT_Ycc420plnToRgb888Prg(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void CFT_Ycc420plnToYcc422pix2Int(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void CFT_Init();
void CFTCOM_SetCftFunctionName(cri_any = cri_any());
cri_u4 CFTCOM_GetOptimizeSpeed();
int UTY_SupportSse2();
int UTY_SupportSse();
int FUN_140062890();
void MPVM2V_Init();
ulonglong MPVM2V_Create(longlong);
void MPVM2V_Destroy(longlong);
void MPVM2V_SetCond(longlong);
extern "C" void mpvm2v_CopyPicAtr(cri_any = cri_any());
cri_u8 MPVM2V_DecodeFrm(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void MPVM2V_RequestStop(cri_any = cri_any());
int MPVM2V_DecodePicAtr(cri_any = cri_any(), cri_any = cri_any());
int MPVDEC_CheckVersion(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void MPVDEC_DecDpicMb(longlong arg1, longlong *arg2);
cri_u8 MPVVLC_IsVlcSizErr();
void mpvvlc_InitMbaiIpic();
void mpvvlc_InitMbaiPpic();
void mpvvlc_InitMbaiBpic();
void mpvvlc_InitMbTypePpic();
void mpvvlc_InitMbTypeBpic();
void mpvvlc_InitMotion();
cri_u8 mpvvlc_InitCbpSub1(cri_any = cri_any());
cri_u2 * mpvvlc_InitCbpSub2(cri_any = cri_any());
void mpvvlc_InitDcSizY();
void mpvvlc_InitDcSizC();
void mpvvlc2_InitDcSizY();
void mpvvlc2_InitDcSizC();
void mpvvlc_InitIntRunLevel();
void mpvvlc_SetDflPtr();
longlong mpvvlc_SetVlcRunLevel(cri_any = cri_any());
longlong mpvvlc_SetVlcDcSiz(cri_any = cri_any());
longlong mpvvlc_SetVlcMotion(cri_any = cri_any());
longlong mpvvlc_SetVlcMbType(cri_any = cri_any());
void mpvvlc_InitMbai();
void mpvvlc_InitMbType();
void mpvvlc_InitCbp();
void mpvvlc_InitDcSiz();
void mpvvlc_SetupVlc(longlong);
void MPVVLC_Init(cri_any = cri_any());
void UTY_MemcpyDword(void *dst, const void *src, ulonglong n);
void * MEM_Copy(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void * FUN_140064ed0(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void * FUN_140064ef0(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void * FUN_140064f10(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void UTY_MemsetDword(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
void MPVSL_Create(cri_any = cri_any());
void MPVSL_Destroy(cri_any = cri_any());
void MPVSL_DecSliceOne(longlong arg1, longlong *arg2, int *arg3);
void * mpvsl_DuplicateObj(cri_any = cri_any(), cri_any = cri_any());
void FUN_140065410(cri_any = cri_any(), cri_any = cri_any(), cri_any = cri_any());
#ifndef MS2_GMS2
cri_u8 MPVSL_DecPicture(longlong arg1, longlong *arg2);
#else   // MS2_GMS2
uint MPVSL_DecPicture(longlong arg1, longlong *arg2);
#endif  // !MS2_GMS2
void mpvsl_DecTaskOne(longlong arg1, cri_u8 arg2, int *arg3);
void MPVUMC_Init();
void MPVUMC_Finish();
void MPVUMC_InitOutRfb(cri_any = cri_any());
void MPVUMC_EndOfFrame();
void FUN_140065800();
void DCT_FsriInitPa(void *);
int seq2dctfsir(int);
void DCT_FsriInitScanTbl(const cri_u1 *, cri_u1 *);
void initB0Tbl();
void DCT_FsriTrans(longlong arg1, longlong arg2, longlong arg3);
void DCT_FsriTransCore(char *, int);
void FUN_140066320(cri_any = cri_any());
void MPVCONCEAL_StartFrame(__int64);  // sfr_cri_07, 0x140066370
void MPVCONCEAL_StartTask(__int64);  // sfr_cri_07, 0x1400663b0
void MPVCONCEAL_GetMbaInfo(__int64, unsigned int *, unsigned int *);  // sfr_cri_07, 0x1400663d0
void FUN_1400677f0(cri_any = cri_any());
void FUN_140067840(cri_any = cri_any());
cri_u8 FUN_140067890(cri_any = cri_any(), cri_any = cri_any());
void FUN_140067a90(cri_any = cri_any());
cri_u4 FUN_140067f40(cri_any = cri_any());
cri_u8 FUN_1400682e0(cri_any = cri_any(), cri_any = cri_any());
cri_u8 FUN_140068380(cri_any = cri_any());
void SJ_SplitChunk(__int64 *, int, __int64 *, __int64 *);  // 0x140069020
void FUN_14006aa90(cri_any = cri_any());
void DCT_Isse2Trans(V16 *, V16 *, int);
#ifndef MS2_GMS2
__int64 FUN_14006b0d0(__int64);  // C3: the definition's signature
#else   // MS2_GMS2
int FUN_14006b0d0(__int64);  // the definition's signature
#endif  // !MS2_GMS2
#ifndef MS2_GMS2
__int64 FUN_140073c80(__int64);  // C3: the definition's signature
#else   // MS2_GMS2
int FUN_140073c80(__int64);  // the definition's signature
#endif  // !MS2_GMS2
#ifndef MS2_GMS2
__int64 FUN_14007ba60(__int64);  // C3: the definition's signature
__int64 FUN_140083350(__int64);  // C3: the definition's signature
#else   // MS2_GMS2
int FUN_14007ba60(__int64);  // the definition's signature
int FUN_140083350(__int64);  // the definition's signature
#endif  // !MS2_GMS2
void M2VSL_DecPicture(__int64, unsigned __int64);  // C3: the definition's signature
void M2VMC_MacroBlock(__int64);  // sfr_cri_07, 0x14008a3c0
void M2VMC_Skipped(__int64, unsigned int);  // sfr_cri_07, 0x14008a970
void M2VMC_StartFrame(__int64);  // C3: the definition's signature
void M2VPRD_SetFunction(__int64);  // C3: the definition's signature
void M2VCONCEAL_SkippedMb(__int64);  // sfr_cri_07, 0x14008c820
void FUN_14008d2a0(__int64 *, __int64 *, __int64, __int64);  // C3: the definition's signature
void cft_sse_Ycc420plnToRgb888Int2smp(__int64 *, __int64 *, __int64, __int64);  // C3: the definition's signature
void cft_sse_Ycc420plnToArgb8888Prg(__int64 *, __int64 *, __int64, __int64);  // C3: the definition's signature
void cft_sse_Ycc420plnToRgb888Prg(__int64 *, __int64 *, __int64, __int64);  // C3: the definition's signature
void FUN_140090730(unsigned __int64 *, __int64 *, unsigned __int64, __int64);  // C3: the definition's signature
void CFT_Ycc420plnToArgb8888Int1smp(unsigned char *, unsigned char *, unsigned __int64, unsigned __int64);  // C3: the definition's signature
void CFT_Ycc420plnToArgb8888Prg1smp(unsigned char *, unsigned char *, unsigned __int64, unsigned __int64);  // C3: the definition's signature
void CFT_Ycc420plnToYcc422pix2Int1smp(unsigned char *, unsigned char *, unsigned __int64, unsigned __int64);  // C3: the definition's signature
void CFT_Ycc420plnToRgb555Init();
void CFT_Ycc420plnToRgb565Init();
void DCTVER_Error(unsigned int);  // sfr_cri_07, 0x140095450
struct CriMpvDecoderState;
void MPVDEC_ResetMv(CriMpvDecoderState* state);  // C3: sfr_cri_03's definitions (0x142ccb4f0/0x142ccb500)
void MPVDEC_ResetDc(CriMpvDecoderState* state);

void m2vidct_Isse2Trans(cri_any cri_p0);

void FUN_1400541f0(char *ctx);

void thunk_FUN_140054080();

int M2VIDCT_IsIsse2(cri_any cri_p0);

int M2VIDCT_IsFsri(cri_any cri_p0);

// @0x140054250
void m2vidct_SetFunctionPtr(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  int i_v1;
  
  if (*(int *)((char *)arg1 + 0x1a78) != 0) {
    *(cri_u1 **)((char *)arg1 + 0x1bc8) = (cri_u1 *)&FUN_140054100;
    return;
  }
  *(cri_u8 *)((char *)arg1 + 0x1bc8) = 0;
  switch (*(int *)((char *)arg1 + 0x1a7c)) {
  case 1:
    i_v1 = UTY_SupportSse();
    if (i_v1 != 0) {
      *(cri_u1 **)((char *)arg1 + 0x1bc8) = (cri_u1 *)&FUN_1400541f0;
    }
    break;
  case 2:
    i_v1 = UTY_SupportSse2();
    if (i_v1 != 0) {
      *(cri_code **)((char *)arg1 + 0x1bc8) = (cri_code *)m2vidct_Isse2Trans;
    }
    break;
  default:
    i_v1 = UTY_SupportSse();
    if (i_v1 != 0) {
      *(cri_u1 **)((char *)arg1 + 0x1bc8) = (cri_u1 *)&FUN_1400541f0;
    }
    i_v1 = UTY_SupportSse2();
    if ((i_v1 != 0) && (*(longlong *)((char *)arg1 + 0x1bc8) == 0)) {
      *(cri_code **)((char *)arg1 + 0x1bc8) = (cri_code *)m2vidct_Isse2Trans;
    }
    break;
  }
  if (*(longlong *)((char *)arg1 + 0x1bc8) == 0) {
    *(cri_u1 **)((char *)arg1 + 0x1bc8) = (cri_u1 *)&FUN_1400541f0;
  }
  return;
}

// @0x140054320
void M2VIDCT_SetWork(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  cri_code *pc_v1;
  
  pc_v1 = *(cri_code **)((char *)arg1 + 0x1bc8);
  if (pc_v1 == (cri_code *)&FUN_140054100) {
    *(longlong *)((char *)arg1 + 0x1980) = arg1 + 0x780;
    *(longlong *)((char *)arg1 + 0x1988) = arg1 + 0x800;
    *(longlong *)((char *)arg1 + 0x1990) = arg1 + 0x880;
    *(longlong *)((char *)arg1 + 0x1998) = arg1 + 0x900;
    *(longlong *)((char *)arg1 + 0x19a0) = arg1 + 0x980;
    *(longlong *)((char *)arg1 + 0x19a8) = arg1 + 0xa00;
  }
  if (pc_v1 == (cri_code *)m2vidct_Isse2Trans) {
    *(longlong *)((char *)arg1 + 0x1980) = arg1 + 0x1380;
    *(longlong *)((char *)arg1 + 0x1988) = arg1 + 0x1400;
    *(longlong *)((char *)arg1 + 0x1990) = arg1 + 0x1480;
    *(longlong *)((char *)arg1 + 0x1998) = arg1 + 0x1500;
    *(longlong *)((char *)arg1 + 0x19a0) = arg1 + 0x1580;
    *(longlong *)((char *)arg1 + 0x19a8) = arg1 + 0x1600;
  }
  if (pc_v1 == (cri_code *)&FUN_1400541f0) {
    DCT_FsriInitPa((char *)arg1 + 0x19b0);
    *(longlong *)((char *)arg1 + 0x1a18) = arg1 + 0x1380;
    *(longlong *)((char *)arg1 + 0x19e8) = arg1 + 0xd80;
    *(longlong *)((char *)arg1 + 0x1980) = arg1 + 0x780;
    *(longlong *)((char *)arg1 + 0x1988) = arg1 + 0x800;
    *(longlong **)((char *)arg1 + 0x19f0) = (longlong *)((char *)arg1 + 0x1980);
    *(longlong *)((char *)arg1 + 0x1990) = arg1 + 0x880;
    *(longlong *)((char *)arg1 + 0x1998) = arg1 + 0x900;
    *(longlong *)((char *)arg1 + 0x19a0) = arg1 + 0x980;
    *(longlong *)((char *)arg1 + 0x19a8) = arg1 + 0xa00;
  }
  return;
}

// @0x140054490
void M2VIDCT_SetFunction(cri_u8 arg1)
{
  m2vidct_SetFunctionPtr(arg1);  // the exe passes rcx through
  M2VIDCT_SetWork(arg1);
  return;
}

// @0x1400544b0
void FUN_1400544b0()
{
  int i_v1;
  char *pc_v2;
  
  i_v1 = 0;
  pc_v2 = (char *)&DAT_1431baa30 + 0x40;  // the alternate scan; [-0x40] is the zigzag scan
  do {
    (&DAT_143fe8260)[pc_v2[-0x40]] = (char)i_v1;
    (&DAT_143fe8260 + 0x40)[*pc_v2] = (char)i_v1;   // DAT_143fe82a0: the exe addresses both tables from one base
    i_v1 = i_v1 + 1;
    pc_v2 = pc_v2 + 1;
  } while (i_v1 < 0x40);
  return;
}

// @0x1400544e0
void FUN_1400544e0(void* arg1)
{
  memset(arg1,0,0xd58);
  *(cri_u4 *)((longlong)arg1 + 0x24c) = 1;
  *(cri_u4 *)((longlong)arg1 + 0x270) = 0;
  *(cri_u4 *)((longlong)arg1 + 0xc78) = 0;
  *(cri_u4 *)((longlong)arg1 + 0xc7c) = 0;
  *(cri_u4 *)((longlong)arg1 + 0xc80) = 0;
  *(cri_u8 *)((longlong)arg1 + 0xc88) = 0;
  *(cri_u4 *)((longlong)arg1 + 0xc90) = 0;
  *(cri_u4 *)((longlong)arg1 + 0xc94) = 0;
  *(cri_u4 *)((longlong)arg1 + 0xca0) = 0;
  *(cri_u4 *)((longlong)arg1 + 0xc10) = 0;
  *(cri_u4 *)((longlong)arg1 + 0xd14) = 0;
  *(cri_u4 *)((longlong)arg1 + 0xd18) = 0;
  *(cri_u4 *)((longlong)arg1 + 0xd28) = 0;
  *(cri_u4 *)((longlong)arg1 + 0x2d0) = 0;
  *(cri_u4 *)((longlong)arg1 + 0xd44) = 0;
  *(cri_u4 *)((longlong)arg1 + 0x274) = 0xff;
  *(cri_u4 *)((longlong)arg1 + 0x278) = 0xff;
  *(cri_u4 *)((longlong)arg1 + 0x27c) = 0xff;
  *(cri_u4 *)((longlong)arg1 + 0x2d4) = 1;
  return;
}

// The decoder table entries unit_140047430's FUN_1400478a0 stores by address (LAB_140054590/5c0/5d0; Ghidra made no
// functions here): set callback slot nIndex (0x18 bytes from +0x1be8), set the +0x1c48 pointer and count, and read
// the +0x1c48 pointer and the +0x1c54 count back.
// @0x140054590
void FUN_140054590(void* pCtx, int nIndex, cri_u8 a3, cri_u8 a4, cri_u8 a5)
{
  cri_u8* pSlot = (cri_u8*)((cri_u1*)pCtx + 0x1be8 + (longlong)nIndex * 0x18);
  pSlot[2] = a5;
  pSlot[0] = a3;
  pSlot[1] = a4;
}

// @0x1400545c0
void FUN_1400545c0(void* pCtx, cri_u8 a2, cri_u4 a3)
{
  *(cri_u8*)((cri_u1*)pCtx + 0x1c48) = a2;
  *(cri_u4*)((cri_u1*)pCtx + 0x1c50) = a3;
}

// @0x1400545d0
void FUN_1400545d0(void* pCtx, cri_u8* pOut, cri_u4* pCount)
{
  if (pOut)
    *pOut = *(cri_u8*)((cri_u1*)pCtx + 0x1c48);
  if (pCount)
    *pCount = *(cri_u4*)((cri_u1*)pCtx + 0x1c54);
}

// @0x1400545f0
void m2vhdec_SetPicAtr(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  *(cri_u4 *)((char *)arg1 + 0x1aa8) = *(cri_u4 *)((char *)arg1 + 0x6c4);
  *(cri_u4 *)((char *)arg1 + 0x1aac) = *(cri_u4 *)((char *)arg1 + 0x6c8);
  *(cri_u4 *)((char *)arg1 + 0x1ab0) = *(cri_u4 *)((char *)arg1 + 0x6cc);
  *(cri_u4 *)((char *)arg1 + 0x1ab4) = *(cri_u4 *)((char *)arg1 + 0x6d0);
  *(cri_u4 *)((char *)arg1 + 0x1ab8) = *(cri_u4 *)((char *)arg1 + 0x10);
  *(cri_u4 *)((char *)arg1 + 0x1abc) = *(cri_u4 *)((char *)arg1 + 0x2dc);
  *(cri_u4 *)((char *)arg1 + 0x1ac0) = *(cri_u4 *)((char *)arg1 + 0x2e0);
  *(cri_u4 *)((char *)arg1 + 0x1ac4) = *(cri_u4 *)(arg1 + 700);
  *(cri_u4 *)((char *)arg1 + 0x1ac8) = *(cri_u4 *)((char *)arg1 + 0x2c0);
  *(cri_u4 *)((char *)arg1 + 0x1acc) = *(cri_u4 *)((char *)arg1 + 0x2c4);
  *(cri_u4 *)((char *)arg1 + 0x1ad0) = *(cri_u4 *)((char *)arg1 + 0x2c8);
  *(cri_u4 *)((char *)arg1 + 0x1ad4) = *(cri_u4 *)((char *)arg1 + 0x2cc);
  *(cri_u4 *)((char *)arg1 + 0x1ad8) = *(cri_u4 *)((char *)arg1 + 0xcb4);
  *(cri_u4 *)((char *)arg1 + 0x1adc) = *(cri_u4 *)((char *)arg1 + 0xca4);
  *(cri_u4 *)((char *)arg1 + 0x1ae0) = *(cri_u4 *)((char *)arg1 + 0x318);
  *(cri_u4 volatile *)((char *)arg1 + 0x1ae8) = 0;   // volatile (with 0x1aec and the 0x6d4 read): the exe keeps these in source order
  *(cri_u4 *)((char *)arg1 + 0x1ae4) = *(cri_u4 *)((char *)arg1 + 0x24c);
  *(cri_u4 volatile *)((char *)arg1 + 0x1aec) = 1;
  *(cri_u4 *)((char *)arg1 + 0x1af0) = *(cri_u4 volatile *)((char *)arg1 + 0x6d4);
  *(cri_u4 *)((char *)arg1 + 0x1af4) = *(cri_u4 *)((char *)arg1 + 0x6d8);
  *(cri_u2 *)((char *)arg1 + 0x1af8) = *(cri_u2 *)((char *)arg1 + 0x280);
  *(cri_u2 *)((char *)arg1 + 0x1afa) = *(cri_u2 *)((char *)arg1 + 0x284);
  *(cri_u1 *)((char *)arg1 + 0x1afc) =
       (&DAT_1431baa20)
       [(ulonglong)*(uint *)((char *)arg1 + 0x31c) +
        ((ulonglong)*(uint *)((char *)arg1 + 0x334) + (ulonglong)*(uint *)((char *)arg1 + 0x248) * 2) * 2];
  *(cri_u1 *)((char *)arg1 + 0x1afd) = *(cri_u1 *)((char *)arg1 + 0x33c);
  *(cri_u1 *)((char *)arg1 + 0x1afe) = *(cri_u1 *)((char *)arg1 + 0x31c);
  *(cri_u1 *)((char *)arg1 + 0x1aff) = *(cri_u1 *)((char *)arg1 + 0x334);
  *(cri_u1 *)((char *)arg1 + 0x1b00) = *(cri_u1 *)((char *)arg1 + 0xc0c);
  *(cri_u1 *)((char *)arg1 + 0x1b01) = *(cri_u1 *)((char *)arg1 + 0xc);
  *(cri_u1 *)((char *)arg1 + 0x1b02) = *(cri_u1 *)((char *)arg1 + 0x20);
  *(cri_u1 *)((char *)arg1 + 0x1b03) = *(cri_u1 *)((char *)arg1 + 0x264);
  *(cri_u1 *)((char *)arg1 + 0x1b04) = *(cri_u1 *)((char *)arg1 + 0x268);
  *(cri_u1 *)((char *)arg1 + 0x1b05) = *(cri_u1 *)((char *)arg1 + 0x244);
  *(cri_u1 *)((char *)arg1 + 0x1b06) = *(cri_u1 *)((char *)arg1 + 0x248);
  *(cri_u1 *)((char *)arg1 + 0x1b07) = *(cri_u1 *)((char *)arg1 + 0x260);
  *(cri_u1 *)((char *)arg1 + 0x1b08) = *(cri_u1 *)((char *)arg1 + 0x26c);
  *(cri_u1 *)((char *)arg1 + 0x1b09) = *(cri_u1 *)((char *)arg1 + 0x270);
  *(cri_u1 *)((char *)arg1 + 0x1b0a) = *(cri_u1 *)((char *)arg1 + 0x274);
  *(cri_u1 *)((char *)arg1 + 0x1b0b) = *(cri_u1 *)((char *)arg1 + 0x278);
  *(cri_u1 *)((char *)arg1 + 0x1b0c) = *(cri_u1 *)((char *)arg1 + 0x27c);
  *(cri_u4 *)((char *)arg1 + 0x1b10) = *(cri_u4 *)((char *)arg1 + 0xd24);
  return;
}

// @0x140054820
void resetQuantiserMatrix(longlong arg1)
{
  longlong l_v1;
  
  for (l_v1 = 0; l_v1 < 0x40; l_v1++) {
    *(int *)(arg1 + 0x28 + (longlong)(char)(&DAT_1431baa30)[l_v1] * 4) =
         (int)(char)(&DAT_1431baaf0)[l_v1];
    *(int *)(arg1 + 0x35c + (longlong)(char)(&DAT_1431baa30)[l_v1] * 4) =
         (int)(char)(&DAT_1431baaf0)[l_v1];
    *(cri_u4 *)(arg1 + 300 + (longlong)(char)(&DAT_1431baa30)[l_v1] * 4) = 0x10;
    *(cri_u4 *)(arg1 + 0x460 + (longlong)(char)(&DAT_1431baa30)[l_v1] * 4) = 0x10;
  }
  return;
}

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x1400549b0
// Picture size from the sequence header (12-bit extensions at +0x250/+0x254), then the macroblock counts and the
// luma/chroma line sizes. Field pictures count rows in 32-line pairs.
void calcHvSize(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  uint mbw;
  uint mbh;
  uint h;
  uint w;
  
  w = *(int *)((char *)arg1 + 0x250) << 0xc | *(uint *)((char *)arg1 + 4);
  h = *(int *)((char *)arg1 + 0x254) << 0xc | *(uint *)((char *)arg1 + 8);
  *(uint *)((char *)arg1 + 0x6c4) = w;
  *(uint *)((char *)arg1 + 0x6c8) = h;
  *(uint *)((char *)arg1 + 0x6cc) = w + 0xf >> 4;
  if (*(int *)((char *)arg1 + 0x248) == 1) {
    mbh = h + 0xf >> 4;
  }
  else {
    mbh = h + 0x1f >> 5;
    if (*(int *)((char *)arg1 + 0x318) == 3) {
      mbh = mbh * 2;
    }
  }
  *(uint *)((char *)arg1 + 0x6d0) = mbh;
  *(uint *)((char *)arg1 + 0xc00) = mbh << 4;
  mbw = *(uint *)((char *)arg1 + 0x6cc);
  *(int *)((char *)arg1 + 0xbfc) = mbw << 4;
  *(int *)((char *)arg1 + 0xc08) = (int)(mbh << 4) >> 1;
  *(int *)((char *)arg1 + 0xc04) = (int)(mbw << 4) >> 1;
}

// @0x140054a40
void calcNumberOfFrameCentreOffsets(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  if (((*(int *)((char *)arg1 + 0x248) != 1) && (*(int *)((char *)arg1 + 0x318) != 1)) &&
     (*(int *)((char *)arg1 + 0x318) != 2)) {
    *(uint *)((char *)arg1 + 0x238) = (*(int *)((char *)arg1 + 0x334) == 1) + 2;
    return;
  }
  *(cri_u4 *)((char *)arg1 + 0x238) = 1;
  return;
}

// @0x140054a80
void calcPictureCodingExt(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  int i_v2;
  longlong l_v3;
  
  if (*(int *)((char *)arg1 + 0x318) == 3) {
    i_v2 = 0;
    *(cri_u4 *)((char *)arg1 + 0xc10) = 0;
  }
  else {
    *(int *)((char *)arg1 + 0xc10) = *(int *)((char *)arg1 + 0xc10) + 1;
    i_v2 = (*(int *)((char *)arg1 + 0xc10) - 1) % 2;
  }
  *(int *)((char *)arg1 + 0xc0c) = i_v2;
  *(cri_u4 *)((char *)arg1 + 0x720) =
       *(cri_u4 *)(&DAT_1431bab30 + (ulonglong)*(uint *)((char *)arg1 + 0x314) * 4);
  *(cri_u4 *)((char *)arg1 + 0x730) =
       *(cri_u4 *)(&DAT_1431bab40 + (ulonglong)*(uint *)((char *)arg1 + 0x314) * 4);
  l_v3 = (ulonglong)*(uint *)((char *)arg1 + 0x330) * 0x40;
  *(cri_u8 *)((char *)arg1 + 0x734) = *(cri_u8 *)(&DAT_143fe8260 + l_v3);
  *(cri_u8 *)((char *)arg1 + 0x73c) = *(cri_u8 *)(&DAT_143fe8268 + l_v3);
  *(cri_u8 *)((char *)arg1 + 0x744) = *(cri_u8 *)(&DAT_143fe8270 + l_v3);
  *(cri_u8 *)((char *)arg1 + 0x74c) = *(cri_u8 *)(&DAT_143fe8278 + l_v3);
  *(cri_u8 *)((char *)arg1 + 0x754) = *(cri_u8 *)(&DAT_143fe8280 + l_v3);
  *(cri_u8 *)((char *)arg1 + 0x75c) = *(cri_u8 *)(&DAT_143fe8288 + l_v3);
  *(cri_u8 *)((char *)arg1 + 0x764) = *(cri_u8 *)(&DAT_143fe8290 + l_v3);
  *(cri_u8 *)((char *)arg1 + 0x76c) = *(cri_u8 *)(&DAT_143fe8298 + l_v3);
  return;
}

// @0x140054b60
void calcQuantMatrix(longlong arg1)
{
  longlong l_v2;
  
  /* the exe's x4-unrolled body is the compiler's: one byte of each of four int tables, scattered by DAT_143fe8260.
     The `+ 1 - 1` index is what makes VC9 bias the table base by one (lea DAT+1, disp -1) as the exe does. */
  for (l_v2 = 0; l_v2 < 0x40; l_v2++) {
    *(cri_u1 *)((longlong)(char)(&DAT_143fe8260)[l_v2 + 1 - 1] + 0xa80 + arg1) = *(cri_u1 *)(arg1 + 0x28 + l_v2 * 4);
    *(cri_u1 *)((longlong)(char)(&DAT_143fe8260)[l_v2 + 1 - 1] + 0xac0 + arg1) = *(cri_u1 *)(arg1 + 0x12c + l_v2 * 4);
    *(cri_u1 *)((longlong)(char)(&DAT_143fe8260)[l_v2 + 1 - 1] + 0xb00 + arg1) = *(cri_u1 *)(arg1 + 0x35c + l_v2 * 4);
    *(cri_u1 *)((longlong)(char)(&DAT_143fe8260)[l_v2 + 1 - 1] + 0xb40 + arg1) = *(cri_u1 *)(arg1 + 0x460 + l_v2 * 4);
  }
  return;
}

// MS2-FUNCTIONAL: written as CRI06_GETBITS steps (VS2008 build, our toolset differs). What is left is register
// choice (the exe keeps pos in edi and p in rbx, ours pos in ebx and p in rdi) and a loop-alignment nop of ours.
// @0x140054cf0
longlong parseShc(uint *arg1, ulonglong arg2)
#ifndef MS2_GMS2
{
  cri_u1 *p;
  int pos;
  uint buf;
  uint nxt;
  int i;
  
  arg1[0x329] = arg1[0x329] + 1;
  arg1[0x347] = 0;
  arg1[0x348] = 0;
  arg1[0x349] = 0;
  arg1[0x325] = 1;
  if (((arg1[0x1c2] != 0) && (arg1[0x1c2] != 0x40)) || (arg1[0x1c3] != 0)) {
    arg1[0x343] = arg1[0x343] + 1;
  }
  resetQuantiserMatrix((longlong)arg1);  // the exe passes rcx through
  p = (cri_u1 *)(arg2 & 0xfffffffffffffffc);
  pos = ((int)arg2 << 3) - ((int)p << 3);
  buf = CRI06_BE32(p[0],p[1],p[2],p[3]) << pos;
  nxt = CRI06_BE32(p[4],p[5],p[6],p[7]);
  if (pos != 0) {
    arg1[0] = nxt >> (32 - pos) | buf;
    nxt = nxt << pos;
  }
  else {
    arg1[0] = buf;
  }
  buf = nxt;
  nxt = CRI06_BE32(p[8],p[9],p[10],p[11]);
  p = p + 12;
  CRI06_GETBITS(arg1[1], 12);
  CRI06_GETBITS(arg1[2], 12);
  CRI06_GETBITS(arg1[3], 4);
  CRI06_GETBITS(arg1[4], 4);
  CRI06_GETBITS(arg1[5], 18);
  CRI06_GETBITS(arg1[6], 1);
  CRI06_GETBITS(arg1[7], 10);
  CRI06_GETBITS(arg1[8], 1);
  CRI06_GETBITS(arg1[9], 1);
  if (arg1[9] != 0) {
    for (i = 0; i < 0x40; i++) {
      CRI06_GETBITS(arg1[10 + i], 8);
    }
  }
  CRI06_GETBITS(arg1[0x4a], 1);
  if (arg1[0x4a] != 0) {
    for (i = 0; i < 0x40; i++) {
      CRI06_GETBITS(arg1[0x4b + i], 8);
    }
  }
  calcHvSize(arg1);
  calcQuantMatrix((longlong)arg1);  // calcHvSize keeps rcx
  if (arg1[0x1b1] == 0) {
    arg1[0x343] = arg1[0x343] + 1;
  }
  if (arg1[0x1b2] == 0) {
    arg1[0x343] = arg1[0x343] + 1;
  }
  if ((arg1[3] == 0) || (arg1[3] >= 5)) {
    arg1[0x343] = arg1[0x343] + 1;
  }
  if ((arg1[4] == 0) || (arg1[4] >= 9)) {
    arg1[0x343] = arg1[0x343] + 1;
  }
  arg1[0x1c2] = 0x10;
  arg1[0x1c3] = 1;
  pos = pos + ((int)p - (int)arg2) * 8 - 0x39;
  return (longlong)(pos / 8) + arg2;
}
#else   // MS2_GMS2
{
  cri_u1 *p;
  int pos;
  uint buf;
  uint nxt;
  int i;
  
  arg1[0x329] = arg1[0x329] + 1;
  arg1[0x347] = 0;
  arg1[0x348] = 0;
  arg1[0x349] = 0;
  arg1[0x325] = 1;
  if (((arg1[0x1c2] != 0) && (arg1[0x1c2] != 0x40)) || (arg1[0x1c3] != 0)) {
    arg1[0x343] = arg1[0x343] + 1;
  }
  resetQuantiserMatrix((longlong)arg1);  // the exe passes rcx through
  p = (cri_u1 *)(arg2 & 0xfffffffffffffffc);
  pos = ((int)arg2 << 3) - ((int)p << 3);
  CRI06_READ32(buf, p)
  CRI06_READ32(nxt, p)
  buf <<= pos;
  if (pos != 0) {
    arg1[0] = buf | nxt >> (32 - pos);
    buf = nxt << pos;
  }
  else {
    arg1[0] = buf;
    buf = nxt;
  }
  CRI06_READ32(nxt, p)
  CRI06_GETBITS(arg1[1], 12);
  CRI06_GETBITS(arg1[2], 12);
  CRI06_GETBITS(arg1[3], 4);
  CRI06_GETBITS(arg1[4], 4);
  CRI06_GETBITS(arg1[5], 18);
  CRI06_GETBITS(arg1[6], 1);
  CRI06_GETBITS(arg1[7], 10);
  CRI06_GETBITS(arg1[8], 1);
  CRI06_GETBITS(arg1[9], 1);
  if (arg1[9] != 0) {
    for (i = 0; i < 0x40; i++) {
      CRI06_GETBITS(arg1[10 + i], 8);
    }
  }
  CRI06_GETBITS(arg1[0x4a], 1);
  if (arg1[0x4a] != 0) {
    for (i = 0; i < 0x40; i++) {
      CRI06_GETBITS(arg1[0x4b + i], 8);
    }
  }
  calcHvSize(arg1);
  calcQuantMatrix((longlong)arg1);  // calcHvSize keeps rcx
  if (arg1[0x1b1] == 0) {
    arg1[0x343] = arg1[0x343] + 1;
  }
  if (arg1[0x1b2] == 0) {
    arg1[0x343] = arg1[0x343] + 1;
  }
  if ((arg1[3] == 0) || (arg1[3] >= 5)) {
    arg1[0x343] = arg1[0x343] + 1;
  }
  if ((arg1[4] == 0) || (arg1[4] >= 9)) {
    arg1[0x343] = arg1[0x343] + 1;
  }
  arg1[0x1c2] = 0x10;
  arg1[0x1c3] = 1;
  pos = pos + ((int)p - (int)arg2) * 8 - 0x39;
  return (longlong)(pos / 8) + arg2;
}
#endif  // !MS2_GMS2


// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x140055410
longlong parseSec(longlong arg1, ulonglong arg2)
#ifndef MS2_GMS2
{
  int i_v1;
  cri_u1 *pu_v2;
  uint u_v3;
  uint u_v4;
  
  *(int *)((char *)arg1 + 0xca8) = *(int *)((char *)arg1 + 0xca8) + 1;
  *(cri_u4 *)((char *)arg1 + 0xc94) = 1;
  if (((*(int *)((char *)arg1 + 0x708) != 0) && (*(int *)((char *)arg1 + 0x708) != 0x80)) ||
     (*(int *)((char *)arg1 + 0x70c) != 0)) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  pu_v2 = (cri_u1 *)(arg2 & 0xfffffffffffffffc);
  i_v1 = ((int)arg2 << 3) - ((int)pu_v2 << 3);
  u_v3 = CRI06_BE32(pu_v2[0],pu_v2[1],pu_v2[2],pu_v2[3]);
  u_v4 = CRI06_BE32(pu_v2[4],pu_v2[5],pu_v2[6],pu_v2[7]);
  pu_v2 = pu_v2 + 8;
  u_v3 = u_v3 << i_v1;
  if (i_v1 != 0) {
    *(uint *)((char *)arg1 + 0x22c) = u_v4 >> (0x20 - i_v1) | u_v3;
  }
  else {
    *(uint *)((char *)arg1 + 0x22c) = u_v3;
  }
  *(cri_u4 *)((char *)arg1 + 0x708) = 0;
  *(cri_u4 *)((char *)arg1 + 0x70c) = 0;
  i_v1 = i_v1 + -0x19 + ((int)pu_v2 - (int)arg2) * 8;
  return (longlong)(i_v1 / 8) + arg2;
}
#else   // MS2_GMS2
{
  int i_v1;
  cri_u1 *pu_v2;
  uint u_v3;
  uint u_v4;
  
  *(int *)((char *)arg1 + 0xca8) = *(int *)((char *)arg1 + 0xca8) + 1;
  *(cri_u4 *)((char *)arg1 + 0xc94) = 1;
  if (((*(int *)((char *)arg1 + 0x708) != 0) && (*(int *)((char *)arg1 + 0x708) != 0x80)) ||
     (*(int *)((char *)arg1 + 0x70c) != 0)) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  pu_v2 = (cri_u1 *)(arg2 & 0xfffffffffffffffc);
  i_v1 = ((int)arg2 << 3) - ((int)pu_v2 << 3);
  CRI06_READ32(u_v3, pu_v2)
  CRI06_READ32(u_v4, pu_v2)
  u_v3 <<= i_v1;
  if (i_v1 != 0) {
    *(uint *)((char *)arg1 + 0x22c) = u_v3 | u_v4 >> (0x20 - i_v1);
  }
  else {
    *(uint *)((char *)arg1 + 0x22c) = u_v3;
  }
  *(cri_u4 *)((char *)arg1 + 0x708) = 0;
  *(cri_u4 *)((char *)arg1 + 0x70c) = 0;
  i_v1 = i_v1 + -0x19 + ((int)pu_v2 - (int)arg2) * 8;
  return (longlong)(i_v1 / 8) + arg2;
}
#endif  // !MS2_GMS2

// @0x140055510
void appendUd(longlong arg1, void *arg2, int arg3)
{
  int i_v1;
  int i_v2;
  char *dst;
  
  i_v1 = *(int *)((char *)arg1 + 0x1c54);
  dst = *(char **)((char *)arg1 + 0x1c48) + i_v1;
  i_v2 = *(int *)((char *)arg1 + 0x1c50) - i_v1;
  if (arg3 < i_v2) {
    i_v2 = arg3;
  }
  *(int *)((char *)arg1 + 0x1c54) = i_v1 + i_v2;
  memcpy(dst,arg2,(longlong)i_v2);
  return;
}

// Big-endian 32-bit word from four stream bytes; the top byte goes through movsx as in the exe.
#define CRI06_BE32(a, b, c, d) ((((((int)(signed char)(a) << 8) | (b)) << 8 | (c)) << 8) | (d))
// MS2-FUNCTIONAL: written as CRI06_GETBITS steps (VS2008 build, our toolset differs). What is left: the exe
// compares the start-code type field in memory for each test of the 0xc94 check, and register choice (the exe
// keeps pos in edi, ours in ebx).
// @0x140055550
longlong parseEsc(longlong arg1, ulonglong arg2)
#ifndef MS2_GMS2
{
  cri_u1 *p;
  int pos;
  uint buf;
  uint nxt;
  int i_v9;
  uint *pu;
  longlong l;

  *(int *)((char *)arg1 + 0xcb0) = *(int *)((char *)arg1 + 0xcb0) + 1;
  p = (cri_u1 *)(arg2 & 0xfffffffffffffffc);
  pos = ((int)arg2 << 3) - ((int)p << 3);
  buf = CRI06_BE32(p[0],p[1],p[2],p[3]) << pos;
  nxt = CRI06_BE32(p[4],p[5],p[6],p[7]);
  if (pos != 0) {
    *(uint *)((char *)arg1 + 0x234) = nxt >> (32 - pos) | buf;
    nxt = nxt << pos;
  }
  else {
    *(uint *)((char *)arg1 + 0x234) = buf;
  }
  buf = nxt;
  nxt = CRI06_BE32(p[8],p[9],p[10],p[11]);
  p = p + 12;
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x240), 4)
  if (((*(int *)((char *)arg1 + 0x708) != 0) && (*(int *)((char *)arg1 + 0x708) != 0x10)) ||
     ((*(int *)((char *)arg1 + 0x70c) != 0 && (*(int *)((char *)arg1 + 0x70c) != *(int *)((char *)arg1 + 0x240)))))
  {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  i_v9 = *(int *)((char *)arg1 + 0xc94);
  if (((((i_v9 != 1) && (*(int *)((char *)arg1 + 0x240) == 1)) ||
       (((i_v9 != 1 && (*(int *)((char *)arg1 + 0x240) == 2)) ||
        ((i_v9 != 1 && (*(int *)((char *)arg1 + 0x240) == 5)))))) ||
      (((i_v9 != 3 && (*(int *)((char *)arg1 + 0x240) == 3)) ||
       ((((i_v9 != 3 && (*(int *)((char *)arg1 + 0x240) == 4)) ||
         ((i_v9 != 3 && (*(int *)((char *)arg1 + 0x240) == 7)))) ||
        ((i_v9 != 3 && (*(int *)((char *)arg1 + 0x240) == 8)))))))) ||
     (((i_v9 != 3 && (*(int *)((char *)arg1 + 0x240) == 9)) ||
      ((i_v9 != 3 && (*(int *)((char *)arg1 + 0x240) == 10)))))) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  switch(*(cri_u4 *)((char *)arg1 + 0x240)) {
  case 1:
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x244), 8)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x248), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x24c), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x250), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x254), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x258), 12)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x25c), 8)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x260), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x264), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x268), 5)
    if (*(int *)((char *)arg1 + 0x24c) != 1) {
      *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
      *(cri_u4 *)((char *)arg1 + 0x24c) = 1;
    }
    *(cri_u4 *)((char *)arg1 + 0x718) =
         *(cri_u4 *)(&DAT_1431baa10 + (ulonglong)*(uint *)((char *)arg1 + 0x24c) * 4);
    calcHvSize(arg1);
    *(uint *)((char *)arg1 + 0x6d4) = *(int *)(arg1 + 600) << 0x12 | *(uint *)((char *)arg1 + 0x14);
    *(uint *)((char *)arg1 + 0x6d8) = *(int *)((char *)arg1 + 0x25c) << 10 | *(uint *)((char *)arg1 + 0x1c);
    break;
  case 2:
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x26c), 3)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x270), 1)
    if (*(int *)((char *)arg1 + 0x270) != 0) {
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x274), 8)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x278), 8)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x27c), 8)
    }
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x280), 14)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x284), 14)
    break;
  case 3:
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x24), 1)
    if (*(int *)((char *)arg1 + 0x24) != 0) {
      pu = (uint *)((char *)arg1 + 0x28);
      l = 0x40;
      do {
        CRI06_GETBITS(*pu, 8)
        pu = pu + 1;
        l = l - 1;
      } while (l != 0);
    }
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x128), 1)
    if (*(int *)((char *)arg1 + 0x128) != 0) {
      pu = (uint *)((char *)arg1 + 0x12c);
      l = 0x40;
      do {
        CRI06_GETBITS(*pu, 8)
        pu = pu + 1;
        l = l - 1;
      } while (l != 0);
    }
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x358), 1)
    if (*(int *)((char *)arg1 + 0x358) != 0) {
      pu = (uint *)((char *)arg1 + 0x35c);
      l = 0x40;
      do {
        CRI06_GETBITS(*pu, 8)
        pu = pu + 1;
        l = l - 1;
      } while (l != 0);
    }
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x45c), 1)
    if (*(int *)((char *)arg1 + 0x45c) != 0) {
      pu = (uint *)((char *)arg1 + 0x460);
      l = 0x40;
      do {
        CRI06_GETBITS(*pu, 8)
        pu = pu + 1;
        l = l - 1;
      } while (l != 0);
    }
    calcQuantMatrix((longlong)arg1);
    break;
  case 4:
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x59c), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5a0), 8)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5a4), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5a8), 7)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5ac), 20)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5b0), 22)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5b4), 22)
    break;
  case 5:
    *(cri_u4 *)((char *)arg1 + 0x710) = 1;
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x288), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x28c), 4)
    if (*(int *)((char *)arg1 + 0x288) == 1) {
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x290), 14)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x294), 14)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x298), 5)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x29c), 5)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2a0), 5)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2a4), 5)
    }
    else if (*(int *)((char *)arg1 + 0x288) == 3) {
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2a8), 1)
      if (*(int *)((char *)arg1 + 0x2a8) != 0) {
        CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2ac), 1)
      }
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2b0), 3)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2b4), 3)
    }
    break;
  default:
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
    break;
  case 7:
    calcNumberOfFrameCentreOffsets(arg1);
    i_v9 = 0;
    if (0 < *(int *)((char *)arg1 + 0x238)) {
      pu = (uint *)((char *)arg1 + 0x56c);
      do {
        CRI06_GETBITS(pu[-3], 16)
        CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
        CRI06_GETBITS(*pu, 16)
        CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
        i_v9 = i_v9 + 1;
        pu = pu + 1;
      } while (i_v9 < *(int *)((char *)arg1 + 0x238));
    }
    break;
  case 8:
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x304), 4)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x308), 4)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x30c), 4)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x310), 4)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x314), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x318), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x31c), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x320), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x324), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x328), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x32c), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x330), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x334), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x338), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x33c), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x340), 1)
    if (*(int *)((char *)arg1 + 0x340) != 0) {
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x344), 1)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x348), 3)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x34c), 1)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x350), 7)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x354), 8)
    }
    calcHvSize(arg1);
    calcPictureCodingExt(arg1);
    if (*(int *)((char *)arg1 + 0xc0c) == 0) {
      *(cri_u4 *)((char *)arg1 + 0x1c54) = 0;
    }
    break;
  case 9:
    *(cri_u4 *)((char *)arg1 + 0x714) = 1;
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x584), 10)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x588), 15)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x58c), 15)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x590), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x594), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x598), 1)
    break;
  case 10:
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x578), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x57c), 10)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x580), 10)
  }
  pos = pos + ((int)p - (int)arg2) * 8 - 0x39;
  *(cri_u4 *)((char *)arg1 + 0x708) = 0;
  *(cri_u4 *)((char *)arg1 + 0x70c) = 0;
  return (longlong)(pos / 8) + arg2;
}
#else   // MS2_GMS2
{
  cri_u1 *p;
  int pos;
  uint buf;
  uint nxt;
  int i_v9;
  uint *pu;
  longlong l;

  *(int *)((char *)arg1 + 0xcb0) = *(int *)((char *)arg1 + 0xcb0) + 1;
  p = (cri_u1 *)(arg2 & 0xfffffffffffffffc);
  pos = ((int)arg2 << 3) - ((int)p << 3);
  CRI06_READ32(buf, p)
  CRI06_READ32(nxt, p)
  buf <<= pos;
  if (pos != 0) {
    *(uint *)((char *)arg1 + 0x234) = buf | nxt >> (32 - pos);
    buf = nxt << pos;
  }
  else {
    *(uint *)((char *)arg1 + 0x234) = buf;
    buf = nxt;
  }
  CRI06_READ32(nxt, p)
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x240), 4)
  if (((*(int *)((char *)arg1 + 0x708) != 0) && (*(int *)((char *)arg1 + 0x708) != 0x10)) ||
     ((*(int *)((char *)arg1 + 0x70c) != 0 && (*(int *)((char *)arg1 + 0x70c) != *(int *)((char *)arg1 + 0x240)))))
  {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  // the part of the stream must be followed by an extension that belongs to it
  if ((*(int *)((char *)arg1 + 0xc94) != 1 && *(int *)((char *)arg1 + 0x240) == 1) ||
      (*(int *)((char *)arg1 + 0xc94) != 1 && *(int *)((char *)arg1 + 0x240) == 2) ||
      (*(int *)((char *)arg1 + 0xc94) != 1 && *(int *)((char *)arg1 + 0x240) == 5) ||
      (*(int *)((char *)arg1 + 0xc94) != 3 && *(int *)((char *)arg1 + 0x240) == 3) ||
      (*(int *)((char *)arg1 + 0xc94) != 3 && *(int *)((char *)arg1 + 0x240) == 4) ||
      (*(int *)((char *)arg1 + 0xc94) != 3 && *(int *)((char *)arg1 + 0x240) == 7) ||
      (*(int *)((char *)arg1 + 0xc94) != 3 && *(int *)((char *)arg1 + 0x240) == 8) ||
      (*(int *)((char *)arg1 + 0xc94) != 3 && *(int *)((char *)arg1 + 0x240) == 9) ||
      (*(int *)((char *)arg1 + 0xc94) != 3 && *(int *)((char *)arg1 + 0x240) == 10)) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  switch(*(cri_u4 *)((char *)arg1 + 0x240)) {
  case 1:
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x244), 8)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x248), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x24c), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x250), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x254), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x258), 12)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x25c), 8)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x260), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x264), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x268), 5)
    if (*(int *)((char *)arg1 + 0x24c) != 1) {
      *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
      *(cri_u4 *)((char *)arg1 + 0x24c) = 1;
    }
    *(cri_u4 *)((char *)arg1 + 0x718) =
         *(cri_u4 *)(&DAT_1431baa10 + (ulonglong)*(uint *)((char *)arg1 + 0x24c) * 4);
    calcHvSize(arg1);
    *(uint *)((char *)arg1 + 0x6d4) = *(int *)(arg1 + 600) << 0x12 | *(uint *)((char *)arg1 + 0x14);
    *(uint *)((char *)arg1 + 0x6d8) = *(int *)((char *)arg1 + 0x25c) << 10 | *(uint *)((char *)arg1 + 0x1c);
    break;
  case 2:
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x26c), 3)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x270), 1)
    if (*(int *)((char *)arg1 + 0x270) != 0) {
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x274), 8)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x278), 8)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x27c), 8)
    }
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x280), 14)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x284), 14)
    break;
  case 3:
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x24), 1)
    if (*(int *)((char *)arg1 + 0x24) != 0) {
      pu = (uint *)((char *)arg1 + 0x28);
      l = 0x40;
      do {
        CRI06_GETBITS(*pu, 8)
        pu = pu + 1;
        l = l - 1;
      } while (l != 0);
    }
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x128), 1)
    if (*(int *)((char *)arg1 + 0x128) != 0) {
      pu = (uint *)((char *)arg1 + 0x12c);
      l = 0x40;
      do {
        CRI06_GETBITS(*pu, 8)
        pu = pu + 1;
        l = l - 1;
      } while (l != 0);
    }
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x358), 1)
    if (*(int *)((char *)arg1 + 0x358) != 0) {
      pu = (uint *)((char *)arg1 + 0x35c);
      l = 0x40;
      do {
        CRI06_GETBITS(*pu, 8)
        pu = pu + 1;
        l = l - 1;
      } while (l != 0);
    }
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x45c), 1)
    if (*(int *)((char *)arg1 + 0x45c) != 0) {
      pu = (uint *)((char *)arg1 + 0x460);
      l = 0x40;
      do {
        CRI06_GETBITS(*pu, 8)
        pu = pu + 1;
        l = l - 1;
      } while (l != 0);
    }
    calcQuantMatrix((longlong)arg1);
    break;
  case 4:
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x59c), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5a0), 8)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5a4), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5a8), 7)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5ac), 20)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5b0), 22)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5b4), 22)
    break;
  case 5:
    *(cri_u4 *)((char *)arg1 + 0x710) = 1;
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x288), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x28c), 4)
    if (*(int *)((char *)arg1 + 0x288) == 1) {
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x290), 14)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x294), 14)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x298), 5)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x29c), 5)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2a0), 5)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2a4), 5)
    }
    else if (*(int *)((char *)arg1 + 0x288) == 3) {
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2a8), 1)
      if (*(int *)((char *)arg1 + 0x2a8) != 0) {
        CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2ac), 1)
      }
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2b0), 3)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2b4), 3)
    }
    break;
  default:
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
    break;
  case 7:
    calcNumberOfFrameCentreOffsets(arg1);
    i_v9 = 0;
    if (0 < *(int *)((char *)arg1 + 0x238)) {
      pu = (uint *)((char *)arg1 + 0x56c);
      do {
        CRI06_GETBITS(pu[-3], 16)
        CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
        CRI06_GETBITS(*pu, 16)
        CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
        i_v9 = i_v9 + 1;
        pu = pu + 1;
      } while (i_v9 < *(int *)((char *)arg1 + 0x238));
    }
    break;
  case 8:
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x304), 4)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x308), 4)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x30c), 4)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x310), 4)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x314), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x318), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x31c), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x320), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x324), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x328), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x32c), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x330), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x334), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x338), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x33c), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x340), 1)
    if (*(int *)((char *)arg1 + 0x340) != 0) {
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x344), 1)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x348), 3)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x34c), 1)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x350), 7)
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x354), 8)
    }
    calcHvSize(arg1);
    calcPictureCodingExt(arg1);
    if (*(int *)((char *)arg1 + 0xc0c) == 0) {
      *(cri_u4 *)((char *)arg1 + 0x1c54) = 0;
    }
    break;
  case 9:
    *(cri_u4 *)((char *)arg1 + 0x714) = 1;
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x584), 10)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x588), 15)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x58c), 15)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x590), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x594), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x598), 1)
    break;
  case 10:
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x578), 2)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x57c), 10)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1)
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x580), 10)
  }
  pos = pos + ((int)p - (int)arg2) * 8 - 0x39;
  *(cri_u4 *)((char *)arg1 + 0x708) = 0;
  *(cri_u4 *)((char *)arg1 + 0x70c) = 0;
  return (longlong)(pos / 8) + arg2;
}
#endif  // !MS2_GMS2


// MS2-FUNCTIONAL: written as CRI06_GETBITS steps (VS2008 build, our toolset differs). What is left is register
// choice: the exe keeps p in r10 and arg1 in rbx, ours p in rbx and arg1 in r11.
// @0x140057fe0
longlong parseGsc(longlong arg1, ulonglong arg2)
#ifndef MS2_GMS2
{
  cri_u1 *p;
  int pos;
  uint buf;
  uint nxt;
  
  *(int *)((char *)arg1 + 0xcb4) = *(int *)((char *)arg1 + 0xcb4) + 1;
  *(cri_u4 *)((char *)arg1 + 0xd1c) = 0;
  *(cri_u4 *)((char *)arg1 + 0xd20) = 0;
  *(cri_u4 *)((char *)arg1 + 0xd24) = 0;
  *(cri_u4 *)((char *)arg1 + 0xc94) = 2;
  if (((*(int *)((char *)arg1 + 0x708) != 0) && (*(int *)((char *)arg1 + 0x708) != 8)) || (*(int *)((char *)arg1 + 0x70c) != 0)) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  p = (cri_u1 *)(arg2 & 0xfffffffffffffffc);
  pos = ((int)arg2 << 3) - ((int)p << 3);
  buf = CRI06_BE32(p[0],p[1],p[2],p[3]) << pos;
  nxt = CRI06_BE32(p[4],p[5],p[6],p[7]);
  if (pos != 0) {
    *(uint *)((char *)arg1 + 0x2b8) = nxt >> (32 - pos) | buf;
    nxt = nxt << pos;
  }
  else {
    *(uint *)((char *)arg1 + 0x2b8) = buf;
  }
  buf = nxt;
  nxt = CRI06_BE32(p[8],p[9],p[10],p[11]);
  p = p + 12;
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2bc), 1);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2c0), 5);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2c4), 6);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2c8), 6);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2cc), 6);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2d0), 1);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2d4), 1);
  pos = pos + ((int)p - (int)arg2) * 8 - 0x39;
  return (longlong)(pos / 8) + arg2;
}
#else   // MS2_GMS2
{
  cri_u1 *p;
  int pos;
  uint buf;
  uint nxt;
  
  *(int *)((char *)arg1 + 0xcb4) = *(int *)((char *)arg1 + 0xcb4) + 1;
  *(cri_u4 *)((char *)arg1 + 0xd1c) = 0;
  *(cri_u4 *)((char *)arg1 + 0xd20) = 0;
  *(cri_u4 *)((char *)arg1 + 0xd24) = 0;
  *(cri_u4 *)((char *)arg1 + 0xc94) = 2;
  if (((*(int *)((char *)arg1 + 0x708) != 0) && (*(int *)((char *)arg1 + 0x708) != 8)) || (*(int *)((char *)arg1 + 0x70c) != 0)) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  p = (cri_u1 *)(arg2 & 0xfffffffffffffffc);
  pos = ((int)arg2 << 3) - ((int)p << 3);
  CRI06_READ32(buf, p)
  CRI06_READ32(nxt, p)
  buf <<= pos;
  if (pos != 0) {
    *(uint *)((char *)arg1 + 0x2b8) = buf | nxt >> (32 - pos);
    buf = nxt << pos;
  }
  else {
    *(uint *)((char *)arg1 + 0x2b8) = buf;
    buf = nxt;
  }
  CRI06_READ32(nxt, p)
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2bc), 1);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2c0), 5);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2c4), 6);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x18), 1);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2c8), 6);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2cc), 6);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2d0), 1);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2d4), 1);
  pos = pos + ((int)p - (int)arg2) * 8 - 0x39;
  return (longlong)(pos / 8) + arg2;
}
#endif  // !MS2_GMS2

// MS2-FUNCTIONAL: written as CRI06_GETBITS steps (VS2008 build, our toolset differs). What is left is register
// choice: the exe keeps arg1 in rbx and p in r10, ours arg1 in r11 and p in rbx.
// @0x1400584e0
longlong parsePsc(longlong arg1, ulonglong arg2)
#ifndef MS2_GMS2
{
  cri_u1 *p;
  int pos;
  uint buf;
  uint nxt;
  uint type;
  
  *(int *)((char *)arg1 + 0xcb8) = *(int *)((char *)arg1 + 0xcb8) + 1;
  *(cri_u4 *)((char *)arg1 + 0xc94) = 3;
  if (((*(int *)((char *)arg1 + 0x708) != 0) && (*(int *)((char *)arg1 + 0x708) != 4)) || (*(int *)((char *)arg1 + 0x70c) != 0)) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  p = (cri_u1 *)(arg2 & 0xfffffffffffffffc);
  pos = ((int)arg2 << 3) - ((int)p << 3);
  buf = CRI06_BE32(p[0],p[1],p[2],p[3]) << pos;
  nxt = CRI06_BE32(p[4],p[5],p[6],p[7]);
  if (pos != 0) {
    *(uint *)((char *)arg1 + 0x2d8) = nxt >> (32 - pos) | buf;
    nxt = nxt << pos;
  }
  else {
    *(uint *)((char *)arg1 + 0x2d8) = buf;
  }
  buf = nxt;
  nxt = CRI06_BE32(p[8],p[9],p[10],p[11]);
  p = p + 12;
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2dc), 10);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2e0), 3);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2e4), 16);
  type = *(uint *)((char *)arg1 + 0x2e0);
  if ((type == 0) || (type >= 4)) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  if ((type == 1) || (type == 2)) {
    *(int *)((char *)arg1 + 0xd1c) = *(int *)((char *)arg1 + 0xd1c) + 1;
    *(cri_u4 *)((char *)arg1 + 0xd20) = 0;
    *(uint *)((char *)arg1 + 0xd24) = *(int *)((char *)arg1 + 0xd1c) << 0x10;
  }
  else {
    *(int *)((char *)arg1 + 0xd20) = *(int *)((char *)arg1 + 0xd20) + 1;
    *(uint *)((char *)arg1 + 0xd24) = (*(int *)((char *)arg1 + 0xd1c) << 0x10) - 0x10000 | *(uint *)((char *)arg1 + 0xd20);
  }
  if ((type == 2) || (type == 3)) {
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2e8), 1);
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2ec), 3);
    if (type == 3) {
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2f0), 1);
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2f4), 3);
    }
  }
  for (;;) {
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2f8), 1);
    if (*(int *)((char *)arg1 + 0x2f8) == 0) break;
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2fc), 8);
  }
  *(int *)((char *)arg1 + 0xcbc + (ulonglong)type * 4) = *(int *)((char *)arg1 + 0xcbc + (ulonglong)type * 4) + 1;
  *(cri_u4 *)((char *)arg1 + 0x708) = 0x10;
  *(cri_u4 *)((char *)arg1 + 0x70c) = 8;
  pos = pos + ((int)p - (int)arg2) * 8 - 0x39;
  return (longlong)(pos / 8) + arg2;
}
#else   // MS2_GMS2
{
  cri_u1 *p;
  int pos;
  uint buf;
  uint nxt;
  uint type;
  
  *(int *)((char *)arg1 + 0xcb8) = *(int *)((char *)arg1 + 0xcb8) + 1;
  *(cri_u4 *)((char *)arg1 + 0xc94) = 3;
  if (((*(int *)((char *)arg1 + 0x708) != 0) && (*(int *)((char *)arg1 + 0x708) != 4)) || (*(int *)((char *)arg1 + 0x70c) != 0)) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  p = (cri_u1 *)(arg2 & 0xfffffffffffffffc);
  pos = ((int)arg2 << 3) - ((int)p << 3);
  CRI06_READ32(buf, p)
  CRI06_READ32(nxt, p)
  buf <<= pos;
  if (pos != 0) {
    *(uint *)((char *)arg1 + 0x2d8) = buf | nxt >> (32 - pos);
    buf = nxt << pos;
  }
  else {
    *(uint *)((char *)arg1 + 0x2d8) = buf;
    buf = nxt;
  }
  CRI06_READ32(nxt, p)
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2dc), 10);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2e0), 3);
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2e4), 16);
  type = *(uint *)((char *)arg1 + 0x2e0);
  if ((type == 0) || (type >= 4)) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  if ((type == 1) || (type == 2)) {
    *(int *)((char *)arg1 + 0xd1c) = *(int *)((char *)arg1 + 0xd1c) + 1;
    *(cri_u4 *)((char *)arg1 + 0xd20) = 0;
    *(uint *)((char *)arg1 + 0xd24) = *(int *)((char *)arg1 + 0xd1c) << 0x10;
  }
  else {
    *(int *)((char *)arg1 + 0xd20) = *(int *)((char *)arg1 + 0xd20) + 1;
    *(uint *)((char *)arg1 + 0xd24) = (*(int *)((char *)arg1 + 0xd1c) << 0x10) - 0x10000 | *(uint *)((char *)arg1 + 0xd20);
  }
  if ((type == 2) || (type == 3)) {
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2e8), 1);
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2ec), 3);
    if (type == 3) {
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2f0), 1);
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2f4), 3);
    }
  }
  for (;;) {
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2f8), 1);
    if (*(int *)((char *)arg1 + 0x2f8) == 0) break;
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x2fc), 8);
  }
  *(int *)((char *)arg1 + 0xcbc + (ulonglong)type * 4) = *(int *)((char *)arg1 + 0xcbc + (ulonglong)type * 4) + 1;
  *(cri_u4 *)((char *)arg1 + 0x708) = 0x10;
  *(cri_u4 *)((char *)arg1 + 0x70c) = 8;
  pos = pos + ((int)p - (int)arg2) * 8 - 0x39;
  return (longlong)(pos / 8) + arg2;
}
#endif  // !MS2_GMS2


// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x140058b10
void m2vhdec_AnalyUd(longlong arg1, void *arg2, int arg3)
{
  int i_v1;
  longlong *pl_v2;
  cri_code *pc_v3;
  longlong l_v4;
  // Two {ptr, len} out-structs at rsp+0x20 / rsp+0x30 in the exe; slots 0x30 and 0x40 take their address.
  struct Chunk { void *Data; int Size; } frame_[2];
  void *&loc_38 = frame_[0].Data;
  int &loc_30 = frame_[0].Size;
  void *&loc_28 = frame_[1].Data;
  int &loc_20 = frame_[1].Size;
  
  i_v1 = *(int *)((char *)arg1 + 0xc94);
  l_v4 = (longlong)i_v1;
  pl_v2 = *(longlong **)(arg1 + 0x1be8 + l_v4 * 0x18);
  if (pl_v2 != (longlong *)0x0) {
    (**(cri_code **)(*pl_v2 + 0x30))(pl_v2,0,arg3,&loc_38);
    memcpy(loc_38,arg2,(longlong)loc_30);
    (**(cri_code **)(*pl_v2 + 0x40))(pl_v2,1,&loc_38);
    if (loc_30 < (int)arg3) {
      (**(cri_code **)(*pl_v2 + 0x30))(pl_v2,0,(int)arg3 - loc_30,&loc_28);
      memcpy(loc_28,(void *)((longlong)loc_30 + (longlong)arg2),(longlong)loc_20);
      (**(cri_code **)(*pl_v2 + 0x40))(pl_v2,1,&loc_28);
    }
    pc_v3 = *(cri_code **)(arg1 + (l_v4 * 3 + 0x37e) * 8);
    if (pc_v3 != (cri_code *)0x0) {
      (*pc_v3)(*(cri_u8 *)(arg1 + 0x1bf8 + l_v4 * 0x18),i_v1);
    }
  }
  if ((i_v1 == 3) && (*(longlong *)((char *)arg1 + 0x1c48) != 0)) {
    if (*(int *)((char *)arg1 + 0xc0c) != 0) {
      appendUd(arg1,&DAT_1431baa28,8);
    }
    appendUd(arg1,arg2,arg3);
  }
  return;
}

// MS2-FUNCTIONAL: written as a bit reader that peeks 24 bits per byte step (VS2008 build, our toolset differs).
// What is left is register choice: the exe keeps p in rbx and pos in edi, ours the other way round.
// @0x140058c50
longlong parseUdsc(longlong arg1, ulonglong arg2)
#ifndef MS2_GMS2
{
  cri_u1 *p;
  int pos;
  uint buf;
  uint nxt;
  uint code;
  int sh;
  int n;
  
  *(int *)((char *)arg1 + 0xcac) = *(int *)((char *)arg1 + 0xcac) + 1;
  if (((*(int *)((char *)arg1 + 0x708) != 0) && (*(int *)((char *)arg1 + 0x708) != 0x20)) ||
     (*(int *)((char *)arg1 + 0x70c) != 0)) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  p = (cri_u1 *)(arg2 & 0xfffffffffffffffc);
  pos = (int)arg2 * 8 - ((int)p << 3);
  buf = CRI06_BE32(p[0],p[1],p[2],p[3]) << pos;
  nxt = CRI06_BE32(p[4],p[5],p[6],p[7]);
  if (pos != 0) {
    *(uint *)((char *)arg1 + 0x230) = nxt >> (32 - pos) | buf;
    nxt = nxt << pos;
  }
  else {
    *(uint *)((char *)arg1 + 0x230) = buf;
  }
  buf = nxt;
  nxt = CRI06_BE32(p[8],p[9],p[10],p[11]);
  p = p + 12;
  n = 0;
  sh = 0x28 - pos;
  do {
    code = buf >> 8;
    if (pos > 8) {
      code = code | nxt >> sh;
    }
    if (code == 1) break;
    pos = pos + 8;
    sh = sh - 8;
    if (pos >= 32) {
      pos = pos - 32;
      sh = sh + 32;
      buf = nxt << pos;
      nxt = CRI06_BE32(p[0],p[1],p[2],p[3]);
      p = p + 4;
    }
    else {
      buf = buf << 8;
    }
    n = n + 1;
  } while (n < 0x100000);
  m2vhdec_AnalyUd(arg1,(void *)arg2,n + 4);
  pos = pos + ((int)p - (int)arg2) * 8 - 0x39;
  return (longlong)(pos / 8) + arg2;
}
#else   // MS2_GMS2
{
  cri_u1 *p;
  int pos;
  uint buf;
  uint nxt;
  uint code;
  int sh;
  int n;
  
  *(int *)((char *)arg1 + 0xcac) = *(int *)((char *)arg1 + 0xcac) + 1;
  if (((*(int *)((char *)arg1 + 0x708) != 0) && (*(int *)((char *)arg1 + 0x708) != 0x20)) ||
     (*(int *)((char *)arg1 + 0x70c) != 0)) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  p = (cri_u1 *)(arg2 & 0xfffffffffffffffc);
  pos = (int)arg2 * 8 - ((int)p << 3);
  CRI06_READ32(buf, p)
  CRI06_READ32(nxt, p)
  buf <<= pos;
  if (pos != 0) {
    *(uint *)((char *)arg1 + 0x230) = buf | nxt >> (32 - pos);
    buf = nxt << pos;
  }
  else {
    *(uint *)((char *)arg1 + 0x230) = buf;
    buf = nxt;
  }
  CRI06_READ32(nxt, p)
  n = 0;
  sh = 0x28 - pos;
  do {
    code = buf >> 8;
    if (pos > 8) {
      code = code | nxt >> sh;
    }
    if (code == 1) break;
    pos = pos + 8;
    sh = sh - 8;
    if (pos >= 32) {
      pos = pos - 32;
      sh = sh + 32;
      buf = nxt << pos;
      CRI06_READ32(nxt, p)
    }
    else {
      buf = buf << 8;
    }
    n = n + 1;
  } while (n < 0x100000);
  m2vhdec_AnalyUd(arg1,(void *)arg2,n + 4);
  pos = pos + ((int)p - (int)arg2) * 8 - 0x39;
  return (longlong)(pos / 8) + arg2;
}
#endif  // !MS2_GMS2

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x140058e00
uint m2vhdec_ParseSj(cri_any cri_p0, cri_any cri_p1)
{
  longlong arg1 = cri_p0;
  longlong *arg2 = cri_p1;
  int i_v1;
  longlong l_v2;
  // The stream hands back a {ptr, len @+8} chunk at rsp+0x20; the parsers take the pointer by value.
  struct Head { longlong Data; int Size; } head;
  struct Chunk { void *Data; int Size; } loc_18;
  
  *(cri_u4 *)((char *)arg1 + 0xd0c) = 0;
  *(cri_u4 *)((char *)arg1 + 0xd10) = 0;
  *(cri_u4 *)((char *)arg1 + 0x708) = 0;
  *(cri_u4 *)((char *)arg1 + 0x70c) = 0;
  i_v1 = FUN_140051d90(arg2);
  if (i_v1 != 0) {
    do {
      (**(cri_code **)(*arg2 + 0x30))(arg2,1,0x7fffffff,&head);
      switch(i_v1) {
      case 0x40:
        l_v2 = parseShc((uint *)arg1,head.Data);
        break;
      case 0x80:
        l_v2 = parseSec(arg1,head.Data);
        break;
      case 0x20:
        l_v2 = parseUdsc(arg1,head.Data);
        break;
      case 0x10:
        l_v2 = parseEsc(arg1,head.Data);
        break;
      case 8:
        l_v2 = parseGsc(arg1,head.Data);
        break;
      case 4:
        l_v2 = parsePsc(arg1,head.Data);
        break;
      default:
        l_v2 = 0;
      }
      if (l_v2 == 0) {
        (**(cri_code **)(*arg2 + 0x38))(arg2,1,&head);
        break;
      }
      SJ_SplitChunk((__int64 *)&head,(int)l_v2 - (int)head.Data,(__int64 *)&head,(__int64 *)&loc_18);
      (**(cri_code **)(*arg2 + 0x40))(arg2,0,&head);
      (**(cri_code **)(*arg2 + 0x38))(arg2,1,&loc_18);
    } while ((*(int *)((char *)arg1 + 0xd0c) == 0) && ((i_v1 = FUN_140051d90(arg2)) != 0));
  }
  i_v1 = *(int *)((char *)arg1 + 0xd0c);
  *(int *)((char *)arg1 + 0xd18) = *(int *)((char *)arg1 + 0xd18) + *(int *)((char *)arg1 + 0xd10);
  *(int *)((char *)arg1 + 0xd14) = *(int *)((char *)arg1 + 0xd14) + i_v1;
  return (i_v1 != 0) ? 0xfffffffe : 0;
}

// @0x140059030
cri_u4 FUN_140059030(cri_u8 arg1, cri_u8 arg2)
{
  int i_v1;
  uint u_v2;
  
  i_v1 = SelectM2vContext((Unk_M2vCtx *)arg1);  // the exe passes rcx through (the handle check returns -1 for 0)
  if (i_v1 != 0) {
    return FUN_14005af30(0,0xff05020c);
  }
  u_v2 = m2vhdec_ParseSj(arg1,arg2);
  if (u_v2 == 0) {
    m2vhdec_SetPicAtr(arg1);
  }
  return u_v2;
}

// @0x140059090
void M2VAMC_Init()
{
  int i_v1;
  
  i_v1 = UTY_SupportSse2();
  if (i_v1 != 0) {
    DAT_143fe8250 = &PTR_LAB_1431bab50;
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

#define CRI_MC_LDQ(p) _mm_loadl_epi64((const __m128i*)(p))
struct cri06_block { const short* coef; cri_u1* dst; int stride; };

// MS2-FUNCTIONAL: SSE2 residual add in the exe's instruction order; left: VC9 regalloc (record base offset, rows 4-7 xmm1/xmm2).
// Each 8x8 block of shorts is added to its destination pixels with unsigned saturation, two rows per
// packuswb; the list ends at a NULL coefficient pointer.
// @0x140059170
void FUN_140059170(const cri06_block* rec)
{
  const __m128i* c = (const __m128i*)rec->coef;
  __m128i x0, x1, x2, x3, x4;
  do {
    __int64 s = rec->stride;
    cri_u1* d = rec->dst;
    x4 = _mm_xor_si128(x4, x4);
    __int64 s2 = (int)s * 2;
    ++rec;
    x0 = _mm_add_epi16(_mm_unpacklo_epi8(CRI_MC_LDQ(d + s), x4), c[1]);
    x3 = _mm_add_epi16(_mm_unpacklo_epi8(CRI_MC_LDQ(d), x4), c[0]);
    cri_u1* p = d + s2;
    x2 = CRI_MC_LDQ(p);
    x1 = CRI_MC_LDQ(p + s);
    x3 = _mm_packus_epi16(x3, x0);
    x2 = _mm_add_epi16(_mm_unpacklo_epi8(x2, x4), c[2]);
    cri_u1* q = p + s2;
    x1 = _mm_unpacklo_epi8(x1, x4);
    x4 = c[3];
    _mm_storel_epi64((__m128i*)d, x3);
    _mm_storel_epi64((__m128i*)(d + s), _mm_shuffle_epi32(x3, 0x4e));
    x1 = _mm_add_epi16(x1, x4);
    x2 = _mm_packus_epi16(x2, x1);
    x4 = _mm_xor_si128(x4, x4);
    _mm_storel_epi64((__m128i*)p, x2);
    _mm_storel_epi64((__m128i*)(p + s), _mm_shuffle_epi32(x2, 0x4e));
    x3 = CRI_MC_LDQ(q);
    x1 = CRI_MC_LDQ(q + s);
    p += s2;
    q += s2;
    x2 = CRI_MC_LDQ(q);
    x0 = CRI_MC_LDQ(q + s);
    x3 = _mm_add_epi16(_mm_unpacklo_epi8(x3, x4), c[4]);
    x0 = _mm_unpacklo_epi8(x0, x4);
    x2 = _mm_add_epi16(_mm_unpacklo_epi8(x2, x4), c[6]);
    x1 = _mm_unpacklo_epi8(x1, x4);
    x4 = c[7];
    x1 = _mm_add_epi16(x1, c[5]);
    x0 = _mm_add_epi16(x0, x4);
    x2 = _mm_packus_epi16(x2, x0);
    x3 = _mm_packus_epi16(x3, x1);
    _mm_storel_epi64((__m128i*)p, x3);
    _mm_storel_epi64((__m128i*)(p + s), _mm_shuffle_epi32(x3, 0x4e));
    x0 = _mm_shuffle_epi32(x2, 0x4e);
    p += s2;
    _mm_storel_epi64((__m128i*)p, x2);
    _mm_storel_epi64((__m128i*)(p + s), x0);
    c = (const __m128i*)rec->coef;
  } while (c);
}

// @0x140059290
void M2VAPRD_Init()
{
  int i_v1;
  
  i_v1 = UTY_SupportSse2();
  if (i_v1 != 0) {
    DAT_143fe8248 = &PTR_LAB_1431bab60;
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// The four SSE2 motion-compensation kernels: 8- and 16-wide half-pel averages in both directions (the average of
// four samples with MPEG-2 rounding: the average of the two horizontal averages, minus 1 where the two-step
// average rounds up and the exact one does not). The c40/a1b0 pair averages the result into the destination
// (bidirectional prediction). With off == stride the second row is the next row of the same block, so each
// horizontal average is computed once and reused for two output rows.
static __forceinline void criMcXyHalfPel8Rows(const cri_u1* src, cri_u1* dst, int stride, int h, __m128i one)
{
  __m128i a = CRI_MC_LDQ(src);
  __m128i b = CRI_MC_LDQ(src + 1);
  __m128i m0 = _mm_avg_epu8(a, b);
  __m128i x0 = _mm_xor_si128(a, b);
  const cri_u1* p = src + stride;
  for (int i = 0; i < h; i += 2) {
    __m128i c = CRI_MC_LDQ(p + 1);
    __m128i d = CRI_MC_LDQ(p);
    p += stride;
    __m128i m1 = _mm_avg_epu8(d, c);
    __m128i x1 = _mm_xor_si128(d, c);
    _mm_storel_epi64((__m128i*)dst, _mm_sub_epi8(_mm_avg_epu8(m1, m0),
        _mm_and_si128(_mm_and_si128(_mm_or_si128(x1, x0), _mm_xor_si128(m1, m0)), one)));
    c = CRI_MC_LDQ(p + 1);
    d = CRI_MC_LDQ(p);
    dst += stride;
    p += stride;
    m0 = _mm_avg_epu8(d, c);
    x0 = _mm_xor_si128(d, c);
    _mm_storel_epi64((__m128i*)dst, _mm_sub_epi8(_mm_avg_epu8(m0, m1),
        _mm_and_si128(_mm_and_si128(_mm_or_si128(x0, x1), _mm_xor_si128(m0, m1)), one)));
    dst += stride;
  }
}

static __forceinline void criMcXyHalfPel8RowsAvg(const cri_u1* src, const cri_u1* p, cri_u1* dst, int stride, int h,
                                                   __m128i one)
{
  __m128i a = CRI_MC_LDQ(src);
  __m128i b = CRI_MC_LDQ(src + 1);
  __m128i m0 = _mm_avg_epu8(a, b);
  __m128i x0 = _mm_xor_si128(a, b);
  for (int i = 0; i < h; i += 2) {
    __m128i c = CRI_MC_LDQ(p + 1);
    __m128i d = CRI_MC_LDQ(p);
    p += stride;
    __m128i m1 = _mm_avg_epu8(d, c);
    __m128i x1 = _mm_xor_si128(d, c);
    _mm_storel_epi64((__m128i*)dst, _mm_avg_epu8(_mm_sub_epi8(_mm_avg_epu8(m1, m0),
        _mm_and_si128(_mm_and_si128(_mm_or_si128(x1, x0), _mm_xor_si128(m1, m0)), one)), CRI_MC_LDQ(dst)));
    c = CRI_MC_LDQ(p + 1);
    d = CRI_MC_LDQ(p);
    dst += stride;
    p += stride;
    x0 = _mm_xor_si128(d, c);
    m0 = _mm_avg_epu8(d, c);
    _mm_storel_epi64((__m128i*)dst, _mm_avg_epu8(_mm_sub_epi8(_mm_avg_epu8(m0, m1),
        _mm_and_si128(_mm_and_si128(_mm_or_si128(x0, x1), _mm_xor_si128(m0, m1)), one)), CRI_MC_LDQ(dst)));
    dst += stride;
  }
}

// one 8-wide output row from two independent source rows (off != stride)
static __forceinline __m128i criMcXyHalfPel8(const cri_u1* src, const cri_u1* q, __m128i one)
{
  __m128i c = CRI_MC_LDQ(q + 1);
  __m128i d = CRI_MC_LDQ(q);
  __m128i a = CRI_MC_LDQ(src);
  __m128i b = CRI_MC_LDQ(src + 1);
  __m128i m1 = _mm_avg_epu8(d, c);
  __m128i x1 = _mm_xor_si128(d, c);
  __m128i m0 = _mm_avg_epu8(a, b);
  __m128i x0 = _mm_xor_si128(a, b);
  return _mm_sub_epi8(_mm_avg_epu8(m1, m0), _mm_and_si128(_mm_and_si128(_mm_or_si128(x1, x0), _mm_xor_si128(m1, m0)), one));
}

// MS2-FUNCTIONAL: the logic and length match the exe; the exe copies registers with movq where cl 15 uses movdqa.
// @0x1400593f0
void FUN_1400593f0(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  const __m128i one = CRI_MC_LDQ(PTR_LAB_1431bab60 + 0x12);
  if (off == stride) {
    criMcXyHalfPel8Rows(src, dst, stride, h, one);
  }
  else {
    const cri_u1* q = src + off;
    for (; h > 0; h--) {
      _mm_storel_epi64((__m128i*)dst, criMcXyHalfPel8(src, q, one));
      src += stride;
      q += stride;
      dst += stride;
    }
  }
}

// MS2-FUNCTIONAL: as FUN_1400593f0 (movq register copies).
// @0x140059810
void FUN_140059810(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  const __m128i one = CRI_MC_LDQ(PTR_LAB_1431bab60 + 0x12);
  if (off == stride) {
    criMcXyHalfPel8Rows(src, dst, stride, h, one);
    criMcXyHalfPel8Rows(src + 8, dst + 8, stride, h, one);
  }
  else {
    const cri_u1* q = src + off;
    for (; h > 0; h--) {
      _mm_storel_epi64((__m128i*)dst, criMcXyHalfPel8(src, q, one));
      _mm_storel_epi64((__m128i*)(dst + 8), criMcXyHalfPel8(src + 8, q + 8, one));
      src += stride;
      q += stride;
      dst += stride;
    }
  }
}

// MS2-FUNCTIONAL: the off != stride loop addresses the source rows relative to dst in the exe.
// @0x140059c40
void FUN_140059c40(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  const __m128i one = CRI_MC_LDQ(PTR_LAB_1431bab60 + 0x12);
  const cri_u1* q = src + off;
  if (off == stride) {
    criMcXyHalfPel8RowsAvg(src, q, dst, stride, h, one);
  }
  else {
    for (int i = 0; i < h; i++) {
      _mm_storel_epi64((__m128i*)dst, _mm_avg_epu8(criMcXyHalfPel8(src, q, one), CRI_MC_LDQ(dst)));
      src += stride;
      q += stride;
      dst += stride;
    }
  }
}

// MS2-FUNCTIONAL: as FUN_140059c40; the exe also recomputes src + off + 8 for the second column.
// @0x14005a1b0
void FUN_14005a1b0(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  const __m128i one = CRI_MC_LDQ(PTR_LAB_1431bab60 + 0x12);
  if (off == stride) {
    const cri_u1* q = src + off;
    criMcXyHalfPel8RowsAvg(src, q, dst, stride, h, one);
    criMcXyHalfPel8RowsAvg(src + 8, q + 8, dst + 8, stride, h, one);
  }
  else {
    const cri_u1* q = src + off;
    for (int i = 0; i < h; i++) {
      _mm_storel_epi64((__m128i*)dst, _mm_avg_epu8(criMcXyHalfPel8(src, q, one), CRI_MC_LDQ(dst)));
      _mm_storel_epi64((__m128i*)(dst + 8), _mm_avg_epu8(criMcXyHalfPel8(src + 8, q + 8, one), CRI_MC_LDQ(dst + 8)));
      src += stride;
      q += stride;
      dst += stride;
    }
  }
}
#undef CRI_MC_LDQ


#ifdef MS2_GMS2
// A code of a variable length table: its length in bits and the decoded value. The defining lists hold the code itself in front.
struct cri06_vlc { byte Length; byte Value; };
struct cri06_vlc_def { ushort Code; cri06_vlc Vlc; };

// every entry of a decoder table: no code, the value for "not found"
inline void m2vvlc_Clear(cri06_vlc* table, uint size, byte none)
{
  for (uint i = 0; i < size; i++) {
    table[i].Length = 0;
    table[i].Value = none;
  }
}

// writes each code of the list to all entries that begin with it
inline void m2vvlc_Fill(cri06_vlc* table, ulonglong size, const cri06_vlc_def* def, int count)
{
  for (int i = 0; i < count; i++, def++) {
    cri06_vlc vlc = def->Vlc;
    int n = (int)(size >> vlc.Length);
    for (int j = 0; j < n; j++) {
      table[def->Code + j] = vlc;
    }
  }
}
#endif  // MS2_GMS2
// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x14005a4b0
void m2vvlc_InitMbai()
#ifndef MS2_GMS2
{
  uint u_v1;
  cri_u1 *pu_v2;
  longlong l_v3;
  int i_v5;
  int i_v4;
  ushort *pu_v7;
  
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143ee68c1);
  l_v3 = 0x800;
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x24;
    pu_v2 = pu_v2 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v7 = (ushort *)CRI_FILL_ADDR(DAT_1431bac00);
  l_v3 = 0x23;
  do {
    u_v1 = pu_v7[1];
    i_v5 = (int)(0x800ULL >> (byte)u_v1);
    for (i_v4 = 0; i_v4 < i_v5; i_v4++) {
      ((ushort *)(&DAT_143ee68c0 + (ulonglong)*pu_v7 * 2))[i_v4] = (ushort)u_v1;
    }
    pu_v7 = pu_v7 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  return;
}
#else   // MS2_GMS2
{
  m2vvlc_Clear((cri06_vlc*)&DAT_143ee68c0, 0x800, 0x24);
  m2vvlc_Fill((cri06_vlc*)&DAT_143ee68c0, 0x800, (const cri06_vlc_def*)&DAT_1431bac00, 0x23);
}
#endif  // !MS2_GMS2

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x14005a530
void m2vvlc_InitMbType()
#ifndef MS2_GMS2
{
  uint u_v1;
  cri_u1 *pu_v2;
  longlong l_v3;
  int i_v5;
  int i_v4;
  ushort *pu_v7;
  longlong l_v8;
  
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143fe8241);
  l_v3 = 4;
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x7f;
    pu_v2 = pu_v2 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  l_v8 = 2;
  pu_v7 = (ushort *)CRI_FILL_ADDR(DAT_1431bac90);
  l_v3 = 2;
  do {
    u_v1 = pu_v7[1];
    i_v5 = (int)(4ULL >> (byte)u_v1);
    for (i_v4 = 0; i_v4 < i_v5; i_v4++) {
      ((ushort *)(&DAT_143fe8240 + (ulonglong)*pu_v7 * 2))[i_v4] = (ushort)u_v1;
    }
    pu_v7 = pu_v7 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143e66841);
  l_v3 = 0x40;
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x7f;
    pu_v2 = pu_v2 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v7 = (ushort *)CRI_FILL_ADDR(DAT_1431bac98);
  l_v3 = 7;
  do {
    u_v1 = pu_v7[1];
    i_v5 = (int)(0x40ULL >> (byte)u_v1);
    for (i_v4 = 0; i_v4 < i_v5; i_v4++) {
      ((ushort *)(&DAT_143e66840 + (ulonglong)*pu_v7 * 2))[i_v4] = (ushort)u_v1;
    }
    pu_v7 = pu_v7 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143f680c1);
  l_v3 = 0x40;
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x7f;
    pu_v2 = pu_v2 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v7 = (ushort *)CRI_FILL_ADDR(DAT_1431bacb8);
  l_v3 = 0xb;
  do {
    u_v1 = pu_v7[1];
    i_v5 = (int)(0x40ULL >> (byte)u_v1);
    for (i_v4 = 0; i_v4 < i_v5; i_v4++) {
      ((ushort *)(&DAT_143f680c0 + (ulonglong)*pu_v7 * 2))[i_v4] = (ushort)u_v1;
    }
    pu_v7 = pu_v7 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143e65801);
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x7f;
    pu_v2 = pu_v2 + 2;
    l_v8 = l_v8 + -1;
  } while (l_v8 != 0);
  l_v8 = 0x10;
  _DAT_143e65802 = 0x401;
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143e64be1);
  l_v3 = 0x10;
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x7f;
    pu_v2 = pu_v2 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v7 = (ushort *)CRI_FILL_ADDR(DAT_1431bace8);
  l_v3 = 5;
  do {
    u_v1 = pu_v7[1];
    i_v5 = (int)(0x10ULL >> (byte)u_v1);
    for (i_v4 = 0; i_v4 < i_v5; i_v4++) {
      ((ushort *)(&DAT_143e64be0 + (ulonglong)*pu_v7 * 2))[i_v4] = (ushort)u_v1;
    }
    pu_v7 = pu_v7 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143f68141);
  l_v3 = 0x80;
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x7f;
    pu_v2 = pu_v2 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v7 = (ushort *)CRI_FILL_ADDR(DAT_1431bad00);
  do {
    u_v1 = pu_v7[1];
    i_v5 = (int)(0x80ULL >> (byte)u_v1);
    for (i_v4 = 0; i_v4 < i_v5; i_v4++) {
      ((ushort *)(&DAT_143f68140 + (ulonglong)*pu_v7 * 2))[i_v4] = (ushort)u_v1;
    }
    pu_v7 = pu_v7 + 2;
    l_v8 = l_v8 + -1;
  } while (l_v8 != 0);
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143f67cc1);
  l_v3 = 0x200;
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x7f;
    pu_v2 = pu_v2 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v7 = (ushort *)CRI_FILL_ADDR(DAT_1431bad40);
  l_v3 = 0x14;
  do {
    u_v1 = pu_v7[1];
    i_v5 = (int)(0x200ULL >> (byte)u_v1);
    for (i_v4 = 0; i_v4 < i_v5; i_v4++) {
      ((ushort *)(&DAT_143f67cc0 + (ulonglong)*pu_v7 * 2))[i_v4] = (ushort)u_v1;
    }
    pu_v7 = pu_v7 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143e66831);
  l_v3 = 8;
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x7f;
    pu_v2 = pu_v2 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v7 = (ushort *)CRI_FILL_ADDR(DAT_1431bad90);
  l_v3 = 3;
  do {
    u_v1 = pu_v7[1];
    i_v5 = (int)(8ULL >> (byte)u_v1);
    for (i_v4 = 0; i_v4 < i_v5; i_v4++) {
      ((ushort *)(&DAT_143e66830 + (ulonglong)*pu_v7 * 2))[i_v4] = (ushort)u_v1;
    }
    pu_v7 = pu_v7 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  return;
}
#else   // MS2_GMS2
{
  m2vvlc_Clear((cri06_vlc*)&DAT_143fe8240, 4, 0x7f);
  m2vvlc_Fill((cri06_vlc*)&DAT_143fe8240, 4, (const cri06_vlc_def*)&DAT_1431bac90, 2);
  m2vvlc_Clear((cri06_vlc*)&DAT_143e66840, 0x40, 0x7f);
  m2vvlc_Fill((cri06_vlc*)&DAT_143e66840, 0x40, (const cri06_vlc_def*)&DAT_1431bac98, 7);
  m2vvlc_Clear((cri06_vlc*)&DAT_143f680c0, 0x40, 0x7f);
  m2vvlc_Fill((cri06_vlc*)&DAT_143f680c0, 0x40, (const cri06_vlc_def*)&DAT_1431bacb8, 0xb);
  m2vvlc_Clear((cri06_vlc*)&DAT_143e65800, 2, 0x7f);
  // the one bit code: the last entry of the macroblock address list
  ((cri06_vlc*)&DAT_143e65800)[1] = ((const cri06_vlc_def*)&DAT_1431bac00)[35].Vlc;
  m2vvlc_Clear((cri06_vlc*)&DAT_143e64be0, 0x10, 0x7f);
  m2vvlc_Fill((cri06_vlc*)&DAT_143e64be0, 0x10, (const cri06_vlc_def*)&DAT_1431bace8, 5);
  m2vvlc_Clear((cri06_vlc*)&DAT_143f68140, 0x80, 0x7f);
  m2vvlc_Fill((cri06_vlc*)&DAT_143f68140, 0x80, (const cri06_vlc_def*)&DAT_1431bad00, 0x10);
  m2vvlc_Clear((cri06_vlc*)&DAT_143f67cc0, 0x200, 0x7f);
  m2vvlc_Fill((cri06_vlc*)&DAT_143f67cc0, 0x200, (const cri06_vlc_def*)&DAT_1431bad40, 0x14);
  m2vvlc_Clear((cri06_vlc*)&DAT_143e66830, 8, 0x7f);
  m2vvlc_Fill((cri06_vlc*)&DAT_143e66830, 8, (const cri06_vlc_def*)&DAT_1431bad90, 3);
}
#endif  // !MS2_GMS2

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x14005a820
void m2vvlc_InitMotion()
#ifndef MS2_GMS2
{
  uint u_v1;
  cri_u1 *pu_v2;
  longlong l_v3;
  int i_v4;
  int i_v5;
  ushort *pu_v7;
  
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143e65821);
  l_v3 = 0x800;
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x80;
    pu_v2 = pu_v2 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v7 = (ushort *)CRI_FILL_ADDR(DAT_1431bada0);
  l_v3 = 0x21;
  do {
    u_v1 = pu_v7[1];
    i_v5 = (int)(0x800ULL >> (byte)u_v1);
    for (i_v4 = 0; i_v4 < i_v5; i_v4++) {
      ((ushort *)(&DAT_143e65820 + (ulonglong)*pu_v7 * 2))[i_v4] = (ushort)u_v1;
    }
    pu_v7 = pu_v7 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143e66821);
  l_v3 = 4;
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x80;
    pu_v2 = pu_v2 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v7 = (ushort *)CRI_FILL_ADDR(DAT_1431bae28);
  l_v3 = 3;
  do {
    u_v1 = pu_v7[1];
    i_v5 = (int)(4ULL >> (byte)u_v1);
    for (i_v4 = 0; i_v4 < i_v5; i_v4++) {
      ((ushort *)(&DAT_143e66820 + (ulonglong)*pu_v7 * 2))[i_v4] = (ushort)u_v1;
    }
    pu_v7 = pu_v7 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  return;
}
#else   // MS2_GMS2
{
  m2vvlc_Clear((cri06_vlc*)&DAT_143e65820, 0x800, 0x80);
  m2vvlc_Fill((cri06_vlc*)&DAT_143e65820, 0x800, (const cri06_vlc_def*)&DAT_1431bada0, 0x21);
  m2vvlc_Clear((cri06_vlc*)&DAT_143e66820, 4, 0x80);
  m2vvlc_Fill((cri06_vlc*)&DAT_143e66820, 4, (const cri06_vlc_def*)&DAT_1431bae28, 3);
}
#endif  // !MS2_GMS2

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x14005a900
void m2vvlc_InitCbp()
#ifndef MS2_GMS2
{
  uint u_v1;
  cri_u1 *pu_v2;
  longlong l_v3;
  int i_v5;
  int i_v4;
  ushort *pu_v7;
  
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143e65401);
  l_v3 = 0x200;
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x80;
    pu_v2 = pu_v2 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v7 = (ushort *)CRI_FILL_ADDR(DAT_1431bae40);
  l_v3 = 0x40;
  do {
    u_v1 = pu_v7[1];
    i_v5 = (int)(0x200ULL >> (byte)u_v1);
    for (i_v4 = 0; i_v4 < i_v5; i_v4++) {
      ((ushort *)(&DAT_143e65400 + (ulonglong)*pu_v7 * 2))[i_v4] = (ushort)u_v1;
    }
    pu_v7 = pu_v7 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  return;
}
#else   // MS2_GMS2
{
  m2vvlc_Clear((cri06_vlc*)&DAT_143e65400, 0x200, 0x80);
  m2vvlc_Fill((cri06_vlc*)&DAT_143e65400, 0x200, (const cri06_vlc_def*)&DAT_1431bae40, 0x40);
}
#endif  // !MS2_GMS2

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x14005a980
void m2vvlc_InitDcSiz()
#ifndef MS2_GMS2
{
  uint u_v1;
  cri_u1 *pu_v2;
  longlong l_v3;
  int i_v5;
  int i_v4;
  ushort *pu_v7;
  longlong l_v8;
  
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143ee78c1);
  l_v3 = 0x200;
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x80;
    pu_v2 = pu_v2 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  l_v8 = 0xc;
  pu_v7 = (ushort *)CRI_FILL_ADDR(DAT_1431baf40);
  l_v3 = 0xc;
  do {
    u_v1 = pu_v7[1];
    i_v5 = (int)(0x200ULL >> (byte)u_v1);
    for (i_v4 = 0; i_v4 < i_v5; i_v4++) {
      ((ushort *)(&DAT_143ee78c0 + (ulonglong)*pu_v7 * 2))[i_v4] = (ushort)u_v1;
    }
    pu_v7 = pu_v7 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v2 = (cri_u1 *)CRI_FILL_ADDR(DAT_143e64c01);
  l_v3 = 0x400;
  do {
    pu_v2[-1] = 0;
    *pu_v2 = 0x80;
    pu_v2 = pu_v2 + 2;
    l_v3 = l_v3 + -1;
  } while (l_v3 != 0);
  pu_v7 = (ushort *)CRI_FILL_ADDR(DAT_1431baf70);
  do {
    u_v1 = pu_v7[1];
    i_v5 = (int)(0x400ULL >> (byte)u_v1);
    for (i_v4 = 0; i_v4 < i_v5; i_v4++) {
      ((ushort *)(&DAT_143e64c00 + (ulonglong)*pu_v7 * 2))[i_v4] = (ushort)u_v1;
    }
    pu_v7 = pu_v7 + 2;
    l_v8 = l_v8 + -1;
  } while (l_v8 != 0);
  return;
}
#else   // MS2_GMS2
{
  m2vvlc_Clear((cri06_vlc*)&DAT_143ee78c0, 0x200, 0x80);
  m2vvlc_Fill((cri06_vlc*)&DAT_143ee78c0, 0x200, (const cri06_vlc_def*)&DAT_1431baf40, 0xc);
  m2vvlc_Clear((cri06_vlc*)&DAT_143e64c00, 0x400, 0x80);
  m2vvlc_Fill((cri06_vlc*)&DAT_143e64c00, 0x400, (const cri06_vlc_def*)&DAT_1431baf70, 0xc);
}
#endif  // !MS2_GMS2


#ifdef MS2_GMS2
// A code of the run and level tables. The escape code has the level 0x81.
struct cri06_rl { byte Length; byte Run; byte Level; byte Pad; };
struct cri06_rl_def { int Code; cri06_rl Rl; };

// every entry of a run and level table: no code
__forceinline void m2vvlc_ClearRunLevel(cri06_rl* table, uint size)
{
  for (uint i = 0; i < size; i++) {
    table[i].Length = 0;
    table[i].Run = 0x80;
    table[i].Level = 0x80;
    table[i].Pad = 0;
  }
}

// writes each code of the list to all entries that begin with it, a second time with the sign bit set and the level negated
__forceinline void m2vvlc_FillRunLevel(cri06_rl* table, ulonglong size, const cri06_rl_def* def, int count)
{
  for (int i = 0; i < count; i++, def++) {
    int code = def->Code;
    cri06_rl rl = def->Rl;
    int n = (int)(size >> rl.Length);
    int j;
    for (j = 0; j < n; j++) table[code + j] = rl;
    if (rl.Level == 0) {
      for (j = 0; j < n; j++) table[code + j] = rl;
    } else if (rl.Level == 0x81) {
      // escape: the run follows in the next six bits
      for (uint run = 0; run < 0x40; run++) {
        rl.Run = (byte)run;
        int first = code | (run * n >> 6);
        for (j = 0; j < (n >> 6); j++) table[first + j] = rl;
      }
    } else {
      for (j = 0; j < n; j++) table[code + j] = rl;
      rl.Level = -rl.Level;
      code |= n;
      for (j = 0; j < n; j++) table[code + j] = rl;
    }
  }
}
#endif  // MS2_GMS2
// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x14005aa60
void m2vvlc_InitRunLevel()
#ifndef MS2_GMS2
{
  uint u_v1;
  uint u_v2;
  cri_u1 *pu_v3;
  longlong l_v4;
  longlong l_v5;
  longlong l_v6;
  ulonglong u_v7;
  uint u_v8;
  uint *pu_v9;
  uint *pu_v10;
  uint u_v11;
  longlong l_v12;
  uint u_v13;
  longlong l_v14;
  cri_u4 local_res8;
  
  pu_v3 = CRI_ADDR(DAT_143ee7cc1);
  l_v4 = 0x20000;
  do {
    pu_v3[-1] = 0;
    *pu_v3 = 0x80;
    pu_v3[1] = 0x80;
    pu_v3[2] = 0;
    pu_v3 = pu_v3 + 4;
    l_v4 = l_v4 + -1;
  } while (l_v4 != 0);
  pu_v9 = CRI_ADDR(DAT_1431bafa0);
  l_v4 = 0x70;
  do {
    u_v1 = pu_v9[1];
    u_v2 = *pu_v9;
    l_v14 = (longlong)(int)u_v2;
    CRI_IPART(local_res8,0,1) = (byte)u_v1;
    u_v13 = (uint)(0x20000L >> ((byte)local_res8 & 0x3f));
    l_v12 = (longlong)(int)u_v13;
    if (0 < (int)u_v13) {
      pu_v10 = (uint *)(&DAT_143ee7cc0 + l_v14 * 4);
      for (l_v5 = l_v12; l_v5 != 0; l_v5 = l_v5 + -1) {
        *pu_v10 = u_v1;
        pu_v10 = pu_v10 + 1;
      }
    }
    CRI_IPART(local_res8,2,1) = (char)(u_v1 >> 0x10);
    if (CRI_IPART(local_res8,2,1) == '\0') {
joined_r0x00014005ab78:
      if (0 < (int)u_v13) {
        pu_v10 = (uint *)(&DAT_143ee7cc0 + l_v14 * 4);
        for (; l_v12 != 0; l_v12 = l_v12 + -1) {
          *pu_v10 = u_v1;
          pu_v10 = pu_v10 + 1;
        }
      }
    }
    else {
      if ((char)CRI_IPART(local_res8,2,1) != -0x7f) {
        if (0 < (int)u_v13) {
          pu_v10 = (uint *)(&DAT_143ee7cc0 + l_v14 * 4);
          for (l_v5 = l_v12; l_v5 != 0; l_v5 = l_v5 + -1) {
            *pu_v10 = u_v1;
            pu_v10 = pu_v10 + 1;
          }
        }
        CRI_IPART(local_res8,3,1) = (cri_u1)(u_v1 >> 0x18);
        CRI_IPART(local_res8,0,2) = (cri_u2)u_v1;
        CRI_IPART(local_res8,0,3) = CONCAT12(-CRI_IPART(local_res8,2,1),(cri_u2)local_res8);
        l_v14 = (longlong)(int)(u_v2 | u_v13);
        u_v1 = local_res8;
        goto joined_r0x00014005ab78;
      }
      u_v8 = 0;
      u_v11 = 0;
      local_res8 = u_v1;
      do {
        CRI_IPART(local_res8,0,2) = CONCAT11((char)u_v8,(byte)local_res8);
        if (0 < (int)u_v13 >> 6) {
          pu_v10 = (uint *)(&DAT_143ee7cc0 + (longlong)(int)(u_v11 >> 6 | u_v2) * 4);
          for (u_v7 = (ulonglong)(uint)((int)u_v13 >> 6); u_v7 != 0; u_v7 = u_v7 - 1) {
            *pu_v10 = local_res8;
            pu_v10 = pu_v10 + 1;
          }
        }
        u_v8 = u_v8 + 1;
        u_v11 = u_v11 + u_v13;
      } while (u_v8 < 0x40);
    }
    pu_v9 = pu_v9 + 2;
    l_v4 = l_v4 + -1;
  } while (l_v4 != 0);
  pu_v3 = CRI_ADDR(DAT_143e668c1);
  l_v4 = 0x20000;
  do {
    pu_v3[-1] = 0;
    *pu_v3 = 0x80;
    pu_v3[1] = 0x80;
    pu_v3[2] = 0;
    pu_v3 = pu_v3 + 4;
    l_v4 = l_v4 + -1;
  } while (l_v4 != 0);
  l_v14 = 0x71;
  pu_v9 = CRI_ADDR(DAT_1431bb320);
  l_v4 = 0x71;
  do {
    u_v1 = pu_v9[1];
    u_v2 = *pu_v9;
    l_v12 = (longlong)(int)u_v2;
    CRI_IPART(local_res8,0,1) = (byte)u_v1;
    u_v13 = (uint)(0x20000L >> ((byte)local_res8 & 0x3f));
    l_v5 = (longlong)(int)u_v13;
    if (0 < (int)u_v13) {
      pu_v10 = (uint *)(&DAT_143e668c0 + l_v12 * 4);
      for (l_v6 = l_v5; l_v6 != 0; l_v6 = l_v6 + -1) {
        *pu_v10 = u_v1;
        pu_v10 = pu_v10 + 1;
      }
    }
    CRI_IPART(local_res8,2,1) = (char)(u_v1 >> 0x10);
    if (CRI_IPART(local_res8,2,1) == '\0') {
joined_r0x00014005aca8:
      if (0 < (int)u_v13) {
        pu_v10 = (uint *)(&DAT_143e668c0 + l_v12 * 4);
        for (; l_v5 != 0; l_v5 = l_v5 + -1) {
          *pu_v10 = u_v1;
          pu_v10 = pu_v10 + 1;
        }
      }
    }
    else {
      if ((char)CRI_IPART(local_res8,2,1) != -0x7f) {
        if (0 < (int)u_v13) {
          pu_v10 = (uint *)(&DAT_143e668c0 + l_v12 * 4);
          for (l_v6 = l_v5; l_v6 != 0; l_v6 = l_v6 + -1) {
            *pu_v10 = u_v1;
            pu_v10 = pu_v10 + 1;
          }
        }
        CRI_IPART(local_res8,3,1) = (cri_u1)(u_v1 >> 0x18);
        CRI_IPART(local_res8,0,2) = (cri_u2)u_v1;
        CRI_IPART(local_res8,0,3) = CONCAT12(-CRI_IPART(local_res8,2,1),(cri_u2)local_res8);
        l_v12 = (longlong)(int)(u_v2 | u_v13);
        u_v1 = local_res8;
        goto joined_r0x00014005aca8;
      }
      u_v8 = 0;
      u_v11 = 0;
      local_res8 = u_v1;
      do {
        CRI_IPART(local_res8,0,2) = CONCAT11((char)u_v8,(byte)local_res8);
        if (0 < (int)u_v13 >> 6) {
          pu_v10 = (uint *)(&DAT_143e668c0 + (longlong)(int)(u_v11 >> 6 | u_v2) * 4);
          for (u_v7 = (ulonglong)(uint)((int)u_v13 >> 6); u_v7 != 0; u_v7 = u_v7 - 1) {
            *pu_v10 = local_res8;
            pu_v10 = pu_v10 + 1;
          }
        }
        u_v8 = u_v8 + 1;
        u_v11 = u_v11 + u_v13;
      } while (u_v8 < 0x40);
    }
    pu_v9 = pu_v9 + 2;
    l_v4 = l_v4 + -1;
  } while (l_v4 != 0);
  pu_v3 = CRI_ADDR(DAT_143f68241);
  l_v4 = 0x20000;
  do {
    pu_v3[-1] = 0;
    *pu_v3 = 0x80;
    pu_v3[1] = 0x80;
    pu_v3[2] = 0;
    pu_v3 = pu_v3 + 4;
    l_v4 = l_v4 + -1;
  } while (l_v4 != 0);
  pu_v9 = CRI_ADDR(DAT_1431bb6b0);
  do {
    u_v1 = pu_v9[1];
    u_v2 = *pu_v9;
    l_v4 = (longlong)(int)u_v2;
    CRI_IPART(local_res8,0,1) = (byte)u_v1;
    u_v13 = (uint)(0x20000L >> ((byte)local_res8 & 0x3f));
    l_v12 = (longlong)(int)u_v13;
    if (0 < (int)u_v13) {
      pu_v10 = (uint *)(&DAT_143f68240 + l_v4 * 4);
      for (l_v5 = l_v12; l_v5 != 0; l_v5 = l_v5 + -1) {
        *pu_v10 = u_v1;
        pu_v10 = pu_v10 + 1;
      }
    }
    CRI_IPART(local_res8,2,1) = (char)(u_v1 >> 0x10);
    if (CRI_IPART(local_res8,2,1) == '\0') {
joined_r0x00014005adc8:
      if (0 < (int)u_v13) {
        pu_v10 = (uint *)(&DAT_143f68240 + l_v4 * 4);
        for (; l_v12 != 0; l_v12 = l_v12 + -1) {
          *pu_v10 = u_v1;
          pu_v10 = pu_v10 + 1;
        }
      }
    }
    else {
      if ((char)CRI_IPART(local_res8,2,1) != -0x7f) {
        if (0 < (int)u_v13) {
          pu_v10 = (uint *)(&DAT_143f68240 + l_v4 * 4);
          for (l_v5 = l_v12; l_v5 != 0; l_v5 = l_v5 + -1) {
            *pu_v10 = u_v1;
            pu_v10 = pu_v10 + 1;
          }
        }
        CRI_IPART(local_res8,3,1) = (cri_u1)(u_v1 >> 0x18);
        CRI_IPART(local_res8,0,2) = (cri_u2)u_v1;
        CRI_IPART(local_res8,0,3) = CONCAT12(-CRI_IPART(local_res8,2,1),(cri_u2)local_res8);
        l_v4 = (longlong)(int)(u_v2 | u_v13);
        u_v1 = local_res8;
        goto joined_r0x00014005adc8;
      }
      u_v8 = 0;
      u_v11 = 0;
      local_res8 = u_v1;
      do {
        CRI_IPART(local_res8,0,2) = CONCAT11((char)u_v8,(byte)local_res8);
        if (0 < (int)u_v13 >> 6) {
          pu_v10 = (uint *)(&DAT_143f68240 + (longlong)(int)(u_v11 >> 6 | u_v2) * 4);
          for (u_v7 = (ulonglong)(uint)((int)u_v13 >> 6); u_v7 != 0; u_v7 = u_v7 - 1) {
            *pu_v10 = local_res8;
            pu_v10 = pu_v10 + 1;
          }
        }
        u_v8 = u_v8 + 1;
        u_v11 = u_v11 + u_v13;
      } while (u_v8 < 0x40);
    }
    pu_v9 = pu_v9 + 2;
    l_v14 = l_v14 + -1;
    if (l_v14 == 0) {
      return;
    }
  } while( true );
}
#else   // MS2_GMS2
{
  m2vvlc_ClearRunLevel((cri06_rl*)&DAT_143ee7cc0, 0x20000);
  m2vvlc_FillRunLevel((cri06_rl*)&DAT_143ee7cc0, 0x20000, (const cri06_rl_def*)&DAT_1431bafa0, 0x70);
  m2vvlc_ClearRunLevel((cri06_rl*)&DAT_143e668c0, 0x20000);
  m2vvlc_FillRunLevel((cri06_rl*)&DAT_143e668c0, 0x20000, (const cri06_rl_def*)&DAT_1431bb320, 0x71);
  m2vvlc_ClearRunLevel((cri06_rl*)&DAT_143f68240, 0x20000);
  m2vvlc_FillRunLevel((cri06_rl*)&DAT_143f68240, 0x20000, (const cri06_rl_def*)&DAT_1431bb6b0, 0x71);
}
#endif  // !MS2_GMS2

// @0x14005ae00
void M2VVLC_SetFunction(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  int i_v1;
  
  if (*(int *)((char *)arg1 + 0x1a78) != 0) {
    *(cri_code **)((char *)arg1 + 0x1bd0) = (cri_code *)FUN_140083350;
    *(cri_code **)((char *)arg1 + 0x1bd8) = (cri_code *)FUN_14007ba60;
    return;
  }
  *(cri_u8 *)((char *)arg1 + 0x1bd0) = 0;
  i_v1 = M2VIDCT_IsIsse2(arg1);  // the exe passes rcx through
  if (i_v1 == 0) {
    i_v1 = M2VIDCT_IsFsri(arg1);
    if (i_v1 != 0) {
      *(cri_code **)((char *)arg1 + 0x1bd0) = (cri_code *)FUN_140073c80;
      *(cri_code **)((char *)arg1 + 0x1bd8) = (cri_code *)FUN_14006b0d0;
      return;
    }
  }
  *(cri_code **)((char *)arg1 + 0x1bd0) = (cri_code *)FUN_140083350;
  *(cri_code **)((char *)arg1 + 0x1bd8) = (cri_code *)FUN_14007ba60;
  return;
}

// @0x14005aea0
void M2VVLC_Init()
{
  if (DAT_143c494e8 != 1) {
    DAT_143c494e8 = 1;
    m2vvlc_InitMbai();
    m2vvlc_InitMbType();
    m2vvlc_InitMotion();
    m2vvlc_InitCbp();
    m2vvlc_InitDcSiz();
    m2vvlc_InitRunLevel();
  }
  return;
}

// @0x14005aee0
void M2VERR_InitErrInf(cri_any cri_p0)
{
  cri_u8 *arg1 = cri_p0;
  *arg1 = 0;
  arg1[1] = 0;
  *(cri_u4 *)(arg1 + 2) = 0;
  *(cri_u4 *)((longlong)arg1 + 0x14) = 0;
  *(cri_u4 *)(arg1 + 3) = 0;
  return;
}

// @0x14005af00
void m2verr_SetCodeSub(cri_u8 *arg1, int arg2)
{
  *(int *)(arg1 + 2) = arg2;
  if ((arg2 != 0) && ((cri_code *)*arg1 != (cri_code *)0x0)) {
    (*(cri_code *)*arg1)(arg1[1]);
  }
  return;
}

// @0x14005af20
void M2VERR_Init()
{
  M2VERR_InitErrInf(&DAT_143e64bc0);
  return;
}

// @0x14005af30
cri_u4 FUN_14005af30(longlong arg1, cri_u4 arg2)
{
  if (arg1 == 0) {
    m2verr_SetCodeSub((cri_u8 *)&DAT_143e64bc0,arg2);  // edx = arg2 in the exe
    return arg2;
  }
  m2verr_SetCodeSub((cri_u8 *)arg1 + 0x1a30 / 8,arg2);
  return arg2;
}

// @0x14005af70
void FUN_14005af70(longlong arg1, cri_u8 arg2, cri_u8 arg3)
{
  int i_v1;
  
  i_v1 = SelectM2vContext((Unk_M2vCtx *)arg1);  // the exe passes rcx through (the handle check returns -1 for 0)
  if (i_v1 != 0) {
    FUN_14005af30(0,0xff050203);
    return;
  }
  *(cri_u8 *)((char *)arg1 + 0x1a30) = arg2;
  *(cri_u8 *)((char *)arg1 + 0x1a38) = arg3;
  return;
}

// @0x14005afd0
void FUN_14005afd0(longlong arg1, cri_u8 *arg2)
{
  int i_v1;
  
  i_v1 = SelectM2vContext((Unk_M2vCtx *)arg1);  // the exe passes rcx through (the handle check returns -1 for 0)
  if (i_v1 != 0) {
    FUN_14005af30(0,0xff050204);
    return;
  }
  *arg2 = *(cri_u8 *)((char *)arg1 + 0x1a30);
  arg2[1] = *(cri_u8 *)((char *)arg1 + 0x1a38);
  arg2[2] = *(cri_u8 *)((char *)arg1 + 0x1a40);
  arg2[3] = *(cri_u8 *)((char *)arg1 + 0x1a48);
  return;
}

// @0x14005b040
cri_u4 M2V_IsSetup()
{
  return DAT_143e64b88;
}

// @0x14005b090
void M2V_Init(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  if (DAT_143e64b80 != (cri_code *)0x0) {
    ((void (*)(cri_u8,cri_u8,cri_u8))DAT_143e64b80)((cri_u8)cri_p0,(cri_u8)cri_p1,(cri_u8)cri_p2);
  }
  return;
}

// @0x14005b0b0
void M2V_Finish()
{
  if (DAT_143e64b78 != (cri_code *)0x0) {
    ((void (*)())DAT_143e64b78)();
  }
  return;
}

// @0x14005b0d0
// The exe tail-jumps to the hook (jmp rax) with rcx untouched: the hook gets the argument and its rax is the result.
ulonglong M2V_Create(ulonglong arg1)
{
  if (DAT_143e64b58 != (cri_code *)0x0) {
    return ((ulonglong (*)(ulonglong))DAT_143e64b58)(arg1);
  }
  return 0;
}

// @0x14005b0f0
void M2V_Destroy(cri_any cri_p0)
{
  if (DAT_143e64b50 != (cri_code *)0x0) {
    ((void (*)(ulonglong))DAT_143e64b50)((ulonglong)(longlong)cri_p0);
  }
  return;
}

// @0x14005b110
void M2V_SetCond(cri_any cri_p0)
{
  if (DAT_143e64b28 != (cri_code *)0x0) {
    ((void (*)(cri_u8))DAT_143e64b28)((cri_u8)cri_p0);
  }
  return;
}

// @0x14005b130
void FUN_14005b130(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2, cri_any cri_p3)
{
  if (DAT_143e64b90 != (cri_code *)0x0) {
    ((void (*)(cri_u8,cri_u8,cri_u8,cri_u8))DAT_143e64b90)((cri_u8)cri_p0,(cri_u8)cri_p1,(cri_u8)cri_p2,(cri_u8)cri_p3);
  }
  return;
}

// @0x14005b150
void FUN_14005b150(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2, cri_any cri_p3)
{
  if (DAT_143e64b08 != (cri_code *)0x0) {
    ((void (*)(cri_u8,cri_u8,cri_u8,cri_u8))DAT_143e64b08)((cri_u8)cri_p0,(cri_u8)cri_p1,(cri_u8)cri_p2,(cri_u8)cri_p3);
  }
  return;
}

// @0x14005b170
void FUN_14005b170(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2, cri_any cri_p3)
{
  if (DAT_143e64b68 != (cri_code *)0x0) {
    ((void (*)(cri_u8,cri_u8,cri_u8,cri_u8))DAT_143e64b68)((cri_u8)cri_p0,(cri_u8)cri_p1,(cri_u8)cri_p2,(cri_u8)cri_p3);
  }
  return;
}

// @0x14005b190
void M2V_DecodeFrm(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  if (DAT_143e64b10 != (cri_code *)0x0) {
    ((void (*)(cri_u8,cri_u8,cri_u8))DAT_143e64b10)((cri_u8)cri_p0,(cri_u8)cri_p1,(cri_u8)cri_p2);
  }
  return;
}

// @0x14005b1b0
void FUN_14005b1b0(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2, cri_any cri_p3)
{
  if (DAT_143e64b00 != (cri_code *)0x0) {
    ((void (*)(cri_u8,cri_u8,cri_u8,cri_u8))DAT_143e64b00)((cri_u8)cri_p0,(cri_u8)cri_p1,(cri_u8)cri_p2,(cri_u8)cri_p3);
  }
  return;
}

// @0x14005b1d0
void M2V_SetUsrSj(cri_any cri_p0, int cri_p1, cri_any cri_p2, cri_any cri_p3, cri_any cri_p4)
{
  if (DAT_143e64b98 != (cri_code *)0x0) {
    ((void (*)(cri_u8,int,cri_u8,cri_u8,cri_u8))DAT_143e64b98)((cri_u8)cri_p0,cri_p1,(cri_u8)cri_p2,(cri_u8)cri_p3,(cri_u8)cri_p4);
  }
  return;
}

// @0x14005b200
void M2V_SetPicUsrBuf(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  if (DAT_143e64b70 != (cri_code *)0x0) {
    ((void (*)(cri_u8,cri_u8,cri_u8))DAT_143e64b70)((cri_u8)cri_p0,(cri_u8)cri_p1,(cri_u8)cri_p2);
  }
  return;
}

// @0x14005b220
void M2V_GetPicUsr(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  if (DAT_143e64b40 != (cri_code *)0x0) {
    ((void (*)(cri_u8,cri_u8,cri_u8))DAT_143e64b40)((cri_u8)cri_p0,(cri_u8)cri_p1,(cri_u8)cri_p2);
  }
  return;
}

// @0x14005b240
cri_u8 M2V_DecodePicAtr(cri_u8 arg1, cri_u8 arg2)
{
  if (DAT_143e64b48 != (cri_code *)0x0) {
    return ((cri_u8 (*)(cri_u8,cri_u8))DAT_143e64b48)(arg1,arg2);
  }
  return 0;
}

// @0x14005b260
extern "C" void M2V_GetPicAtr(cri_any cri_p0, cri_any cri_p1)
{
  if (DAT_143e64ba0 != (cri_code *)0x0) {
    ((void (*)(cri_u8,cri_u8))DAT_143e64ba0)((cri_u8)cri_p0,(cri_u8)cri_p1);
  }
  return;
}

// @0x14005b280
extern "C" void M2V_GetBitRate(cri_any cri_p0, cri_any cri_p1)
{
  if (DAT_143e64b18 != (cri_code *)0x0) {
    ((void (*)(cri_u8,cri_u8))DAT_143e64b18)((cri_u8)cri_p0,(cri_u8)cri_p1);
  }
  return;
}

// @0x14005b2a0
extern "C" void M2V_GetVbvBufSiz(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2, cri_any cri_p3)
{
  if (DAT_143e64ba8 != (cri_code *)0x0) {
    ((void (*)(cri_u8,cri_u8,cri_u8,cri_u8))DAT_143e64ba8)((cri_u8)cri_p0,(cri_u8)cri_p1,(cri_u8)cri_p2,(cri_u8)cri_p3);
  }
  return;
}

// @0x14005b2c0
extern "C" void M2V_GetLinkFlg(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  if (DAT_143e64b38 != (cri_code *)0x0) {
    ((void (*)(cri_u8,cri_u8,cri_u8))DAT_143e64b38)((cri_u8)cri_p0,(cri_u8)cri_p1,(cri_u8)cri_p2);
  }
  return;
}

// @0x14005b2e0
void M2V_RequestStop(cri_any cri_p0)
{
  if (DAT_143e64b30 != (cri_code *)0x0) {
    ((void (*)(cri_u8))DAT_143e64b30)((cri_u8)cri_p0);
  }
  return;
}

// @0x14005b300
void FUN_14005b300(cri_u8 arg1, cri_u8 arg2)
{
  int i_v1;
  uint u_v2;
  cri_u8 u_v3;
  
  i_v1 = SelectM2vContext((Unk_M2vCtx *)arg1);  // the exe passes rcx through (the handle check returns -1 for 0)
  if (i_v1 != 0) {
    FUN_14005af30(0,0xff05020a);
    return;
  }
  u_v3 = 0xff030305;
  u_v2 = FUN_140051d90((__int64 *)arg2);
  while (u_v2 != 0) {
    if ((u_v2 & 0xcc) != 0) {
      u_v3 = 0;
      break;
    }
    i_v1 = FUN_140052010((longlong *)arg2,1,4);
    if (i_v1 != 4) break;
    u_v2 = FUN_140051d90((__int64 *)arg2);
  }
  FUN_14005af30(arg1,u_v3);
  return;
}

// @0x14005b390
void FUN_14005b390(longlong arg1, cri_u8 arg2, void *arg3)
{
  short s_w;
  short s_h;
  int i_v3;
  ulonglong u_v4;
  ulonglong u_v5;
  ulonglong u_v6;
  int i_v7;

  if (SelectM2vContext((Unk_M2vCtx *)arg1) != 0) {  // the exe passes rcx through (the handle check returns -1 for 0)
    FUN_14005af30(0,0xff050209);
    return;
  }
  if ((u_v4 = *(ulonglong *)((longlong)arg3 + 0x50)) != 0 &&
      (u_v5 = *(ulonglong *)((longlong)arg3 + 0x40)) != 0 &&
      (u_v6 = *(ulonglong *)((longlong)arg3 + 0x48)) != 0 &&
      (u_v4 & 0x7f) == 0 && (u_v5 & 0x7f) == 0 && (u_v6 & 0x7f) == 0 &&
      u_v4 != u_v5 && u_v4 != u_v6 && u_v5 != u_v6 &&
      (s_w = *(short *)((longlong)arg3 + 0x5a)) > 0 &&
      (s_h = *(short *)((longlong)arg3 + 0x58)) > 0 &&
      s_w <= 0x4000 && s_h <= 0x4000 && (s_w & 0x7f) == 0 && (s_h & 0x7f) == 0) {
    memcpy((void *)((char *)arg1 + 0x1b28),arg3,0x78);
    i_v7 = *(int *)((char *)arg1 + 0x1a44);
    i_v3 = *(int *)((char *)arg1 + 0x1a48);
    *(cri_u8 *)((char *)arg1 + 0x1ba0) = *(cri_u8 *)((char *)arg1 + 0x1b68);
    *(cri_u8 *)((char *)arg1 + 0x1ba8) = *(cri_u8 *)((char *)arg1 + 0x1b70);
    *(cri_u8 *)((char *)arg1 + 0x1bb0) = *(cri_u8 *)((char *)arg1 + 0x1b78);
    *(cri_u8 *)((char *)arg1 + 0x1bb8) = *(cri_u8 *)((char *)arg1 + 0x1b80);
    *(cri_u4 *)((char *)arg1 + 0xd44) = *(cri_u4 *)((char *)arg1 + 0x1a78);
    M2VPRD_SetFunction(arg1);
    M2VMC_StartFrame(arg1);
    M2VIDCT_SetFunction(arg1);
    M2VVLC_SetFunction(arg1);
    M2VSL_DecPicture(arg1,arg2);
    *(int *)((longlong)arg3 + 0x68) = *(int *)((char *)arg1 + 0x1a44) - i_v7;
    *(int *)((longlong)arg3 + 0x6c) = *(int *)((char *)arg1 + 0x1a48) - i_v3;
    *(cri_u2 *)((longlong)arg3 + 0x70) = *(cri_u2 *)((char *)arg1 + 0x1b98);
    *(int *)((char *)arg1 + 0xd28) = *(int *)((char *)arg1 + 0xd28) + 1;
    return;
  }
  FUN_14005af30(arg1,0xff050306);
  return;
}

// @0x14005b560
void resetDcDctPred(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  cri_u4 u_v1;
  
  u_v1 = *(cri_u4 *)((char *)arg1 + 0x720);
  *(cri_u4 *)((char *)arg1 + 0x72c) = u_v1;
  *(cri_u4 *)((char *)arg1 + 0x728) = u_v1;
  *(cri_u4 *)((char *)arg1 + 0x724) = u_v1;
  return;
}

// @0x14005b580
void resetVector(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  *(cri_u8 *)((char *)arg1 + 0xb9c) = 0;
  *(cri_u8 *)((char *)arg1 + 0xba4) = 0;
  *(cri_u8 *)((char *)arg1 + 0xbac) = 0;
  *(cri_u8 *)((char *)arg1 + 0xbb4) = 0;
  *(cri_u8 *)((char *)arg1 + 0xbbc) = 0;
  *(cri_u8 *)((char *)arg1 + 0xbc4) = 0;
  *(cri_u8 *)((char *)arg1 + 0xbcc) = 0;
  *(cri_u8 *)((char *)arg1 + 0xbd4) = 0;
  return;
}

// @0x14005b5c0
void calcFrameMotionType(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  unsigned int mode;
  
  mode = *(unsigned int *)((char *)arg1 + 0x5f0);
  switch (mode) {
  case 1:
    *(int *)((char *)arg1 + 0xb90) = 1;
    *(int *)((char *)arg1 + 0xb98) = 0;
    *(int *)((char *)arg1 + 0xb94) = 1;
    *(int *)((char *)arg1 + 0xb8c) = (*(uint *)((char *)arg1 + 0xb84) <= 1) + 1;
    break;
  case 2:
    *(int *)((char *)arg1 + 0xb8c) = 1;
    *(int *)((char *)arg1 + 0xb90) = 0;
    *(int *)((char *)arg1 + 0xb94) = 0;
    *(int *)((char *)arg1 + 0xb98) = 0;
    break;
  case 3:
    *(int *)((char *)arg1 + 0xb90) = 2;
    *(int *)((char *)arg1 + 0xb98) = 1;
    *(int *)((char *)arg1 + 0xb8c) = 1;
    *(int *)((char *)arg1 + 0xb94) = 1;
    break;
  }
}

// @0x14005b650
void calcFieldMotionType(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  unsigned int mode;
  
  mode = *(unsigned int *)((char *)arg1 + 0x5f4);
  switch (mode) {
  case 1:
    *(int *)((char *)arg1 + 0xb90) = 1;
    *(int *)((char *)arg1 + 0xb98) = 0;
    *(int *)((char *)arg1 + 0xb8c) = 1;
    *(int *)((char *)arg1 + 0xb94) = 1;
    break;
  case 2:
    *(int *)((char *)arg1 + 0xb90) = 3;
    *(int *)((char *)arg1 + 0xb98) = 0;
    *(int *)((char *)arg1 + 0xb8c) = 2;
    *(int *)((char *)arg1 + 0xb94) = 1;
    break;
  case 3:
    *(int *)((char *)arg1 + 0xb90) = 2;
    *(int *)((char *)arg1 + 0xb98) = 1;
    *(int *)((char *)arg1 + 0xb8c) = 1;
    *(int *)((char *)arg1 + 0xb94) = 1;
    break;
  }
}

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x14005b6d0
#ifndef MS2_GMS2
void calcVector(longlong arg1, int arg2, int arg3, int arg4)
{
  longlong l_v1;
  longlong l_v2;
  int b_v3;
  int i_v4;
  int i_v5;
  int f;
  int delta;
  int vec;
  int high;
  int low;
  int range;
  
  l_v1 = (longlong)arg3 + (longlong)arg2 * 2;
  b_v3 = 1;
  l_v2 = (longlong)arg4 + l_v1 * 2;
  i_v5 = *(int *)(arg1 + 0x60c + l_v2 * 4);
  f = 1 << (*(int *)(arg1 + 0x304 + ((longlong)arg4 + (longlong)arg3 * 2) * 4) - 1);
  high = f * 0x10 - 1;
  low = -f * 0x10;
  range = f * 0x20;
  if ((f != 1) && (i_v5 != 0)) {
    if (i_v5 < 0) {
      delta = (-1 - *(int *)(arg1 + 0x64c + l_v2 * 4)) - (-1 - i_v5) * f;
    }
    else {
      delta = *(int *)(arg1 + 0x64c + l_v2 * 4) + 1 + (i_v5 + -1) * f;
    }
  }
  else {
    delta = i_v5;
  }
  if (((*(int *)((char *)arg1 + 0xb94) == 1) && (arg4 == 1)) && (*(int *)((char *)arg1 + 0x318) == 3)) {
    i_v4 = *(int *)(arg1 + 0xba0 + l_v1 * 8) >> 1;
  }
  else {
    i_v4 = *(int *)(arg1 + 0xb9c + l_v2 * 4);
    b_v3 = 0;
  }
  vec = i_v4 + delta;
  *(int *)(arg1 + 0xbbc + l_v2 * 4) = vec;
  if (vec < low) {
    *(int *)(arg1 + 0xbbc + l_v2 * 4) = vec + range;
  }
  if (*(int *)(arg1 + 0xbbc + l_v2 * 4) > high) {
    *(int *)(arg1 + 0xbbc + l_v2 * 4) = *(int *)(arg1 + 0xbbc + l_v2 * 4) - range;
  }
  i_v5 = *(int *)(arg1 + 0xbbc + l_v2 * 4);
  if (b_v3) {
    i_v5 = i_v5 * 2;
  }
  *(int *)(arg1 + 0xb9c + l_v2 * 4) = i_v5;
  return;
}
#else   // MS2_GMS2
// One component of a motion vector: code and residual give the difference to the predicted value.
// The result wraps into the range of the f code; field vectors of a frame picture count half vertically.
void calcVector(longlong arg1, int r, int s, int t)
{
  typedef int VectorTable[2][2];
  int code = ((VectorTable *)(arg1 + 0x60c))[r][s][t];
  int f = 1 << (((int (*)[2])(arg1 + 0x304))[s][t] - 1);
  int high = f * 16 - 1;
  int range = f * 32;
  int low = -f * 16;
  int delta;
  int scale = 1;
  int pred;
  int vec;

  if (f != 1 && code != 0) {
    if (code < 0) {
      delta = (-1 - ((VectorTable *)(arg1 + 0x64c))[r][s][t]) - (-1 - code) * f;
    }
    else {
      delta = ((VectorTable *)(arg1 + 0x64c))[r][s][t] + 1 + (code - 1) * f;
    }
  }
  else {
    delta = code;
  }
  if (*(int *)(arg1 + 0xb94) == 1 && t == 1 && *(int *)(arg1 + 0x318) == 3) {
    pred = ((VectorTable *)(arg1 + 0xb9c))[r][s][t] >> 1;
  }
  else {
    pred = ((VectorTable *)(arg1 + 0xb9c))[r][s][t];
    scale = 0;
  }
  ((VectorTable *)(arg1 + 0xbbc))[r][s][t] = pred + delta;
  if (((VectorTable *)(arg1 + 0xbbc))[r][s][t] < low) {
    ((VectorTable *)(arg1 + 0xbbc))[r][s][t] += range;
  }
  if (((VectorTable *)(arg1 + 0xbbc))[r][s][t] > high) {
    ((VectorTable *)(arg1 + 0xbbc))[r][s][t] -= range;
  }
  vec = ((VectorTable *)(arg1 + 0xbbc))[r][s][t];
  if (scale) {
    vec = vec * 2;
  }
  ((VectorTable *)(arg1 + 0xb9c))[r][s][t] = vec;
}
#endif  // !MS2_GMS2

// @0x14005b810
// Builds the 6-bit mask at +0x71c: all set under flag 4, else bit 5-k of +0x694 lands in bit k under flag 8.
void calcPatternCode(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  uint flags;
  uint bit;
  int i;
  uint v;
  
  flags = *(uint *)((char *)arg1 + 0x5e8);
  if ((flags & 4) != 0) {
    *(uint *)((char *)arg1 + 0x71c) = 0x3f;
    return;
  }
  *(uint *)((char *)arg1 + 0x71c) = 0;
  if ((flags & 8) != 0) {
    v = *(uint *)((char *)arg1 + 0x694);
    bit = 1;
    i = 5;
    do {
      if ((v & 1 << i) != 0) {
        *(uint *)((char *)arg1 + 0x71c) |= bit;
      }
      bit = _rotl(bit,1);
      i--;
    } while (i > -1);
  }
}

// @0x14005b860
void FUN_14005b860(longlong arg1)
{
  int i_v1;
  
  i_v1 = SelectM2vContext((Unk_M2vCtx *)arg1);  // the exe passes rcx through (the handle check returns -1 for 0)
  if (i_v1 != 0) {
    FUN_14005af30(0,0xff050210);
    return;
  }
  *(cri_u4 *)((char *)arg1 + 0x1bc0) = 1;
  return;
}

// @0x14005b8a0
void calcMotionType(longlong arg1)
{
  if (*(int *)((char *)arg1 + 0x318) == 3) {
    calcFrameMotionType(arg1);  // tail jmp keeps rcx
    return;
  }
  calcFieldMotionType(arg1);
  return;
}

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs). Shift counts are plain int and the pos >= limit refill arms come first, as in the exe; left: block placement inside the 0x5e8 motion-vector blocks and register choice.
// @0x14005b8c0
#ifndef MS2_GMS2
cri_u8 parseMb(longlong arg1)
{
  int *pi_v1;
  char c_v2;
  int i_v3;
  int i_v4;
  int i_v5;
  byte b_v6;
  int i_v7;
  uint u_v8;
  uint u_v9;
  uint u_v10;
  uint u_v11;
  int i_v12;
  cri_u8 u_v13;
  cri_u1 *pu_v14;
  
  i_v12 = *(int *)((char *)arg1 + 0xc94);
  *(cri_u4 *)((char *)arg1 + 0xc94) = 5;
  pi_v1 = (int *)(arg1 + 0xce4 + (ulonglong)*(uint *)((char *)arg1 + 0x2e0) * 4);
  *pi_v1 = *pi_v1 + 1;
  u_v8 = *(uint *)((char *)arg1 + 0xc7c);
  u_v9 = *(uint *)((char *)arg1 + 0xc80);
  i_v7 = *(int *)((char *)arg1 + 0xc78);
  pu_v14 = *(cri_u1 **)((char *)arg1 + 0xc88);
  i_v3 = *(int *)((char *)arg1 + 0x6f0);
  do {
    u_v10 = u_v8 >> 0x15;
    u_v11 = u_v10;
    if (0x15 < i_v7) {
      u_v11 = u_v10 | u_v9 >> (0x35 - i_v7);
    }
    if (u_v11 != 8) {
      u_v11 = u_v8 >> 0x15;
      if (0x15 < i_v7) {
        u_v11 = u_v11 | u_v9 >> (0x35 - i_v7);
      }
      c_v2 = (&DAT_143ee68c1)[(ulonglong)u_v11 * 2];
      *(int *)((char *)arg1 + 0x5e4) = (int)c_v2;
      if (c_v2 == 0x24) {
        *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
      }
      else {
        i_v7 = i_v7 + (char)(&DAT_143ee68c0)[(ulonglong)u_v11 * 2];
        if (i_v7 >= 0x20) {
          i_v7 = i_v7 + -0x20;
          u_v8 = u_v9 << i_v7;
          u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
          pu_v14 = pu_v14 + 4;
        }
        else {
          u_v8 = u_v8 << (&DAT_143ee68c0)[(ulonglong)u_v11 * 2];
        }
      }
      i_v4 = *(int *)((char *)arg1 + 0x5e4);
      if (i_v4 == 0x24) {
        *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
        goto LAB_14005dbf5;
      }
      if (i_v4 == 0x22) {
        *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
        goto LAB_14005dbf5;
      }
      *(int *)((char *)arg1 + 0x6f0) = *(int *)((char *)arg1 + 0x6f0) + i_v4;
      i_v4 = *(int *)((char *)arg1 + 0x6cc);
      i_v5 = *(int *)((char *)arg1 + 0x6f0);
      if (((i_v4 != 0) && (*(int *)((char *)arg1 + 0x6d0) != 0)) &&
         (*(int *)((char *)arg1 + 0x6d0) * i_v4 <= i_v5)) {
        *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
        goto LAB_14005dbf5;
      }
      if (i_v12 != 4) {
        if ((i_v4 != 0) && (i_v5 / i_v4 != i_v3 / i_v4)) {
          *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
          goto LAB_14005dbf5;
        }
        if (1 < (uint)(i_v5 - i_v3)) {
          resetDcDctPred(arg1);
          if (*(int *)((char *)arg1 + 0x2e0) == 2) {
            resetVector(arg1);  // resetDcDctPred keeps rcx
          }
          M2VMC_Skipped(arg1,i_v3);  // edx = r10d, the subtrahend of the test above
          M2VCONCEAL_SkippedMb(arg1);
        }
      }
      (**(cri_code **)((char *)arg1 + 0x1be0))(arg1);
      *(uint *)((char *)arg1 + 0x6f8) = *(uint *)((char *)arg1 + 0x6f0) % *(uint *)((char *)arg1 + 0x6cc);
      if ((*(int *)((char *)arg1 + 0x710) == 1) && (*(int *)((char *)arg1 + 0x288) == 2)) {
        u_v11 = u_v8 >> 0x1d;
        if (0x1d < i_v7) {
          u_v11 = u_v11 | u_v9 >> (0x3d - i_v7);
        }
        c_v2 = (&DAT_143e66831)[(ulonglong)u_v11 * 2];
        *(int *)((char *)arg1 + 0x5e8) = (int)c_v2;
        if (c_v2 == 0x7f) {
          *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
        }
        else {
          i_v7 = i_v7 + (char)(&DAT_143e66830)[(ulonglong)u_v11 * 2];
          if (i_v7 >= 0x20) {
            i_v7 = i_v7 + -0x20;
            u_v8 = u_v9 << i_v7;
            u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
            pu_v14 = pu_v14 + 4;
          }
          else {
            u_v8 = u_v8 << (&DAT_143e66830)[(ulonglong)u_v11 * 2];
          }
        }
      }
      else if ((*(int *)((char *)arg1 + 0x710) == 1) &&
              ((*(int *)((char *)arg1 + 0x288) == 1 && (*(int *)((char *)arg1 + 0x714) == 1)))) {
        i_v12 = *(int *)((char *)arg1 + 0x2e0);
        if (i_v12 == 1) {
          u_v11 = u_v8 >> 0x1c;
          if (0x1c < i_v7) {
            u_v11 = u_v11 | u_v9 >> (0x3c - i_v7);
          }
          c_v2 = (&DAT_143e64be1)[(ulonglong)u_v11 * 2];
          *(int *)((char *)arg1 + 0x5e8) = (int)c_v2;
          if (c_v2 == 0x7f) {
            *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
          }
          else {
            i_v7 = i_v7 + (char)(&DAT_143e64be0)[(ulonglong)u_v11 * 2];
            if (i_v7 >= 0x20) {
              i_v7 = i_v7 + -0x20;
              u_v8 = u_v9 << i_v7;
              u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
              pu_v14 = pu_v14 + 4;
            }
            else {
              u_v8 = u_v8 << (&DAT_143e64be0)[(ulonglong)u_v11 * 2];
            }
          }
        }
        else if (i_v12 == 2) {
          u_v11 = u_v8 >> 0x19;
          if (0x19 < i_v7) {
            u_v11 = u_v11 | u_v9 >> (0x39 - i_v7);
          }
          c_v2 = (&DAT_143f68141)[(ulonglong)u_v11 * 2];
          *(int *)((char *)arg1 + 0x5e8) = (int)c_v2;
          if (c_v2 == 0x7f) {
            *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
          }
          else {
            i_v7 = i_v7 + (char)(&DAT_143f68140)[(ulonglong)u_v11 * 2];
            if (i_v7 >= 0x20) {
              i_v7 = i_v7 + -0x20;
              u_v8 = u_v9 << i_v7;
              u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
              pu_v14 = pu_v14 + 4;
            }
            else {
              u_v8 = u_v8 << (&DAT_143f68140)[(ulonglong)u_v11 * 2];
            }
          }
        }
        else if (i_v12 == 3) {
          u_v11 = u_v8 >> 0x17;
          if (0x17 < i_v7) {
            u_v11 = u_v11 | u_v9 >> (0x37 - i_v7);
          }
          c_v2 = (&DAT_143f67cc1)[(ulonglong)u_v11 * 2];
          *(int *)((char *)arg1 + 0x5e8) = (int)c_v2;
          if (c_v2 == 0x7f) {
            *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
          }
          else {
            i_v7 = i_v7 + (char)(&DAT_143f67cc0)[(ulonglong)u_v11 * 2];
            if (i_v7 >= 0x20) {
              i_v7 = i_v7 + -0x20;
              u_v8 = u_v9 << i_v7;
              u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
              pu_v14 = pu_v14 + 4;
            }
            else {
              u_v8 = u_v8 << (&DAT_143f67cc0)[(ulonglong)u_v11 * 2];
            }
          }
        }
      }
      else {
        i_v12 = *(int *)((char *)arg1 + 0x2e0);
        if (i_v12 == 1) {
          u_v11 = u_v8 >> 0x1e;
          if (0x1e < i_v7) {
            u_v11 = u_v11 | u_v9 >> (0x3e - i_v7);
          }
          c_v2 = (&DAT_143fe8241)[(ulonglong)u_v11 * 2];
          *(int *)((char *)arg1 + 0x5e8) = (int)c_v2;
          if (c_v2 == 0x7f) {
            *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
          }
          else {
            i_v7 = i_v7 + (char)(&DAT_143fe8240)[(ulonglong)u_v11 * 2];
            if (i_v7 >= 0x20) {
              i_v7 = i_v7 + -0x20;
              u_v8 = u_v9 << i_v7;
              u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
              pu_v14 = pu_v14 + 4;
            }
            else {
              u_v8 = u_v8 << (&DAT_143fe8240)[(ulonglong)u_v11 * 2];
            }
          }
        }
        else if (i_v12 == 2) {
          u_v11 = u_v8 >> 0x1a;
          if (0x1a < i_v7) {
            u_v11 = u_v11 | u_v9 >> (0x3a - i_v7);
          }
          c_v2 = (&DAT_143e66841)[(ulonglong)u_v11 * 2];
          *(int *)((char *)arg1 + 0x5e8) = (int)c_v2;
          if (c_v2 == 0x7f) {
            *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
          }
          else {
            i_v7 = i_v7 + (char)(&DAT_143e66840)[(ulonglong)u_v11 * 2];
            if (i_v7 >= 0x20) {
              i_v7 = i_v7 + -0x20;
              u_v8 = u_v9 << i_v7;
              u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
              pu_v14 = pu_v14 + 4;
            }
            else {
              u_v8 = u_v8 << (&DAT_143e66840)[(ulonglong)u_v11 * 2];
            }
          }
        }
        else if (i_v12 == 3) {
          u_v11 = u_v8 >> 0x1a;
          if (0x1a < i_v7) {
            u_v11 = u_v11 | u_v9 >> (0x3a - i_v7);
          }
          c_v2 = (&DAT_143f680c1)[(ulonglong)u_v11 * 2];
          *(int *)((char *)arg1 + 0x5e8) = (int)c_v2;
          if (c_v2 == 0x7f) {
            *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
          }
          else {
            i_v7 = i_v7 + (char)(&DAT_143f680c0)[(ulonglong)u_v11 * 2];
            if (i_v7 >= 0x20) {
              i_v7 = i_v7 + -0x20;
              u_v8 = u_v9 << i_v7;
              u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
              pu_v14 = pu_v14 + 4;
            }
            else {
              u_v8 = u_v8 << (&DAT_143f680c0)[(ulonglong)u_v11 * 2];
            }
          }
        }
      }
      if (*(uint *)((char *)arg1 + 0x5e8) == 0x7f) {
        *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
      }
      else {
        if ((*(uint *)((char *)arg1 + 0x5e8) & 4) == 0) {
          resetDcDctPred(arg1);
        }
        if ((*(int *)((char *)arg1 + 0x324) == 0) && ((*(byte *)((char *)arg1 + 0x5e8) & 4) != 0)) {
          resetVector(arg1);
        }
        u_v13 = 0;
        i_v12 = 0;
        if (((*(int *)((char *)arg1 + 0x2e0) == 2) && ((*(uint *)((char *)arg1 + 0x5e8) & 0x20) == 0)) &&
           ((*(uint *)((char *)arg1 + 0x5e8) & 4) == 0)) {
          resetVector(arg1);
          i_v12 = (int)u_v13;
          *(int *)((char *)arg1 + 0x5fc) =
               (int)CONCAT71((int7)((ulonglong)u_v13 >> 8),*(int *)((char *)arg1 + 0x318) == 2);
        }
        u_v11 = *(uint *)((char *)arg1 + 0x5e8);
        if ((u_v11 & 8) == 0) {
          *(int *)((char *)arg1 + 0x694) = i_v12;
        }
        if ((u_v11 & 2) == 0) {
          *(uint *)((char *)arg1 + 0xc14) = (u_v11 & 1) << 3;
        }
        else if (*(int *)((char *)arg1 + 0x590) == 0) {
          *(cri_u4 *)((char *)arg1 + 0xc14) = 4;
        }
        else {
          if (i_v7 >= 0x1e) {
            i_v7 = i_v7 + -0x1e;
            if (i_v7 != 0) {
              *(uint *)((char *)arg1 + 0x5ec) = (u_v9 >> (2 - i_v7) | u_v8) >> 0x1e;
              u_v8 = u_v9 << i_v7;
            }
            else {
              *(uint *)((char *)arg1 + 0x5ec) = u_v8 >> 0x1e;
              u_v8 = u_v9;
            }
            u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
            pu_v14 = pu_v14 + 4;
          }
          else {
            i_v7 = i_v7 + 2;
            u_v10 = u_v8 >> 0x1e;
            u_v8 = u_v8 << 2;
            *(uint *)((char *)arg1 + 0x5ec) = u_v10;
          }
          *(uint *)((char *)arg1 + 0xc14) =
               (uint)(byte)(&DAT_1431bba40)
                           [(ulonglong)*(uint *)((char *)arg1 + 0x5ec) +
                            (ulonglong)(*(int *)((char *)arg1 + 0x590) - 1) * 4];
        }
        b_v6 = (&DAT_1431bba50)[*(int *)((char *)arg1 + 0xc14)];
        *(cri_u4 *)((char *)arg1 + 0x5f0) = 2;
        *(cri_u4 *)((char *)arg1 + 0x5f4) = 1;
        *(uint *)((char *)arg1 + 0xb84) = (uint)b_v6;
        if (((u_v11 & 0x20) != 0) || ((u_v11 & 0x10) != 0)) {
          if (*(int *)((char *)arg1 + 0x318) == 3) {
            if (*(int *)(arg1 + 800) == i_v12) {
              if (i_v7 >= 0x1e) {
                i_v7 = i_v7 + -0x1e;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x5f0) = (u_v9 >> (2 - i_v7) | u_v8) >> 0x1e;
                  u_v8 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x5f0) = u_v8 >> 0x1e;
                  u_v8 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + 2;
                u_v11 = u_v8 >> 0x1e;
                u_v8 = u_v8 << 2;
                *(uint *)((char *)arg1 + 0x5f0) = u_v11;
              }
            }
          }
          else if (i_v7 < 0x1e) {
            i_v7 = i_v7 + 2;
            u_v11 = u_v8 >> 0x1e;
            u_v8 = u_v8 << 2;
            *(uint *)((char *)arg1 + 0x5f4) = u_v11;
          }
          else {
            i_v7 = i_v7 + -0x1e;
            if (i_v7 != 0) {
              *(uint *)((char *)arg1 + 0x5f4) = (u_v9 >> (2 - i_v7) | u_v8) >> 0x1e;
              u_v8 = u_v9 << i_v7;
            }
            else {
              *(uint *)((char *)arg1 + 0x5f4) = u_v8 >> 0x1e;
              u_v8 = u_v9;
            }
            u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
            pu_v14 = pu_v14 + 4;
          }
        }
        calcMotionType(arg1);
        if (((*(int *)((char *)arg1 + 0x318) == 3) && (*(int *)(arg1 + 800) == i_v12)) &&
           (((*(uint *)((char *)arg1 + 0x5e8) & 4) != 0 || ((*(uint *)((char *)arg1 + 0x5e8) & 8) != 0)))) {
          if (i_v7 >= 0x1f) {
            i_v7 = i_v7 + -0x1f;
            if (i_v7 != 0) {
              *(uint *)((char *)arg1 + 0x5f8) = (u_v9 >> (1 - i_v7) | u_v8) >> 0x1f;
              u_v8 = u_v9 << i_v7;
            }
            else {
              *(uint *)((char *)arg1 + 0x5f8) = u_v8 >> 0x1f;
              u_v8 = u_v9;
            }
            u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
            pu_v14 = pu_v14 + 4;
          }
          else {
            i_v7 = i_v7 + 1;
            u_v11 = u_v8 >> 0x1f;
            u_v8 = u_v8 * 2;
            *(uint *)((char *)arg1 + 0x5f8) = u_v11;
          }
        }
        else {
          *(int *)((char *)arg1 + 0x5f8) = i_v12;
        }
        u_v11 = *(uint *)((char *)arg1 + 0x5e8);
        if ((u_v11 & 0x40) != 0) {
          if (i_v7 >= 0x1b) {
            i_v7 = i_v7 + -0x1b;
            if (i_v7 != 0) {
              *(uint *)((char *)arg1 + 0x5c4) = (u_v9 >> (5 - i_v7) | u_v8) >> 0x1b;
              u_v8 = u_v9 << i_v7;
            }
            else {
              *(uint *)((char *)arg1 + 0x5c4) = u_v8 >> 0x1b;
              u_v8 = u_v9;
            }
            u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
            pu_v14 = pu_v14 + 4;
          }
          else {
            i_v7 = i_v7 + 5;
            u_v10 = u_v8 >> 0x1b;
            u_v8 = u_v8 << 5;
            *(uint *)((char *)arg1 + 0x5c4) = u_v10;
          }
          *(cri_u1 *)((char *)arg1 + 0x774) =
               (&DAT_1431bba60)
               [(ulonglong)*(uint *)((char *)arg1 + 0x328) * 0x20 + (ulonglong)*(uint *)((char *)arg1 + 0x5c4)
               ];
        }
        if (((u_v11 & 0x20) != 0) || (((u_v11 & 4) != 0 && (*(int *)((char *)arg1 + 0x324) != i_v12)))
           ) {
          if (*(int *)((char *)arg1 + 0xb8c) == 1) {
            if ((*(int *)((char *)arg1 + 0xb94) == 1) && (*(int *)((char *)arg1 + 0xb98) != 1)) {
              if (i_v7 >= 0x1f) {
                i_v7 = i_v7 + -0x1f;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x5fc) = (u_v9 >> (1 - i_v7) | u_v8) >> 0x1f;
                  u_v8 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x5fc) = u_v8 >> 0x1f;
                  u_v8 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + 1;
                u_v11 = u_v8 >> 0x1f;
                u_v8 = u_v8 * 2;
                *(uint *)((char *)arg1 + 0x5fc) = u_v11;
              }
            }
            u_v11 = u_v8 >> 0x15;
            if (0x15 < i_v7) {
              u_v11 = u_v11 | u_v9 >> (0x35 - i_v7);
            }
            c_v2 = (&DAT_143e65821)[(ulonglong)u_v11 * 2];
            *(int *)((char *)arg1 + 0x60c) = (int)c_v2;
            if (c_v2 == -0x80) {
              *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
            }
            else {
              i_v7 = i_v7 + (char)(&DAT_143e65820)[(ulonglong)u_v11 * 2];
              if (i_v7 >= 0x20) {
                i_v7 = i_v7 + -0x20;
                u_v8 = u_v9 << i_v7;
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                u_v8 = u_v8 << (&DAT_143e65820)[(ulonglong)u_v11 * 2];
              }
            }
            i_v3 = *(int *)((char *)arg1 + 0x304);
            if ((i_v3 != 1) && (*(int *)((char *)arg1 + 0x60c) != i_v12)) {
              b_v6 = (byte)(0x21 - i_v3);
              if (i_v7 >= 0x21 - i_v3) {
                i_v7 = i_v7 + -0x21 + i_v3;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x64c) =
                       (u_v9 >> (i_v3 - 1 - i_v7) | u_v8) >> b_v6
                  ;
                  u_v8 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x64c) = u_v8 >> b_v6;
                  u_v8 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + -1 + i_v3;
                u_v11 = u_v8 >> b_v6;
                u_v8 = u_v8 << (i_v3 - 1);
                *(uint *)((char *)arg1 + 0x64c) = u_v11;
              }
            }
            if (*(int *)((char *)arg1 + 0xb98) == 1) {
              u_v11 = u_v8 >> 0x1e;
              if (0x1e < i_v7) {
                u_v11 = u_v11 | u_v9 >> (0x3e - i_v7);
              }
              c_v2 = (&DAT_143e66821)[(ulonglong)u_v11 * 2];
              *(int *)((char *)arg1 + 0x68c) = (int)c_v2;
              if (c_v2 == -0x80) {
                *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
              }
              else {
                i_v7 = i_v7 + (char)(&DAT_143e66820)[(ulonglong)u_v11 * 2];
                if (i_v7 >= 0x20) {
                  i_v7 = i_v7 + -0x20;
                  u_v8 = u_v9 << i_v7;
                  u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                  pu_v14 = pu_v14 + 4;
                }
                else {
                  u_v8 = u_v8 << (&DAT_143e66820)[(ulonglong)u_v11 * 2];
                }
              }
            }
            calcVector(arg1,0,0,0);
            u_v11 = u_v8 >> 0x15;
            if (0x15 < i_v7) {
              u_v11 = u_v11 | u_v9 >> (0x35 - i_v7);
            }
            c_v2 = (&DAT_143e65821)[(ulonglong)u_v11 * 2];
            *(int *)((char *)arg1 + 0x610) = (int)c_v2;
            if (c_v2 == -0x80) {
              *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
            }
            else {
              i_v7 = i_v7 + (char)(&DAT_143e65820)[(ulonglong)u_v11 * 2];
              if (i_v7 >= 0x20) {
                i_v7 = i_v7 + -0x20;
                u_v8 = u_v9 << i_v7;
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                u_v8 = u_v8 << (&DAT_143e65820)[(ulonglong)u_v11 * 2];
              }
            }
            i_v12 = *(int *)((char *)arg1 + 0x308);
            if ((i_v12 != 1) && (*(int *)((char *)arg1 + 0x610) != 0)) {
              b_v6 = (byte)(0x21 - i_v12);
              if (i_v7 >= 0x21 - i_v12) {
                i_v7 = i_v7 + -0x21 + i_v12;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x650) =
                       (u_v9 >> (i_v12 - 1 - i_v7) | u_v8) >>
                       b_v6;
                  u_v8 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x650) = u_v8 >> b_v6;
                  u_v8 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + -1 + i_v12;
                u_v11 = u_v8 >> b_v6;
                u_v8 = u_v8 << (i_v12 - 1);
                *(uint *)((char *)arg1 + 0x650) = u_v11;
              }
            }
            if (*(int *)((char *)arg1 + 0xb98) == 1) {
              u_v11 = u_v8 >> 0x1e;
              if (0x1e < i_v7) {
                u_v11 = u_v11 | u_v9 >> (0x3e - i_v7);
              }
              c_v2 = (&DAT_143e66821)[(ulonglong)u_v11 * 2];
              *(int *)((char *)arg1 + 0x690) = (int)c_v2;
              if (c_v2 == -0x80) {
                *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
              }
              else {
                i_v7 = i_v7 + (char)(&DAT_143e66820)[(ulonglong)u_v11 * 2];
                if (i_v7 >= 0x20) {
                  i_v7 = i_v7 + -0x20;
                  u_v8 = u_v9 << i_v7;
                  u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                  pu_v14 = pu_v14 + 4;
                }
                else {
                  u_v8 = u_v8 << (&DAT_143e66820)[(ulonglong)u_v11 * 2];
                }
              }
            }
            calcVector(arg1,0,0,1);
            *(cri_u4 *)((char *)arg1 + 0xbac) = *(cri_u4 *)((char *)arg1 + 0xb9c);
            *(cri_u4 *)((char *)arg1 + 0xbb0) = *(cri_u4 *)((char *)arg1 + 0xba0);
          }
          else {
            if (i_v7 >= 0x1f) {
              i_v7 = i_v7 + -0x1f;
              if (i_v7 != 0) {
                *(uint *)((char *)arg1 + 0x5fc) = (u_v9 >> (1 - i_v7) | u_v8) >> 0x1f;
                u_v11 = u_v9 << i_v7;
              }
              else {
                *(uint *)((char *)arg1 + 0x5fc) = u_v8 >> 0x1f;
                u_v11 = u_v9;
              }
              u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
              pu_v14 = pu_v14 + 4;
            }
            else {
              i_v7 = i_v7 + 1;
              u_v11 = u_v8 * 2;
              *(uint *)((char *)arg1 + 0x5fc) = u_v8 >> 0x1f;
            }
            u_v8 = u_v11 >> 0x15;
            if (0x15 < i_v7) {
              u_v8 = u_v8 | u_v9 >> (0x35 - i_v7);
            }
            c_v2 = (&DAT_143e65821)[(ulonglong)u_v8 * 2];
            *(int *)((char *)arg1 + 0x60c) = (int)c_v2;
            if (c_v2 == -0x80) {
              *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
            }
            else {
              i_v7 = i_v7 + (char)(&DAT_143e65820)[(ulonglong)u_v8 * 2];
              if (i_v7 >= 0x20) {
                i_v7 = i_v7 + -0x20;
                u_v11 = u_v9 << i_v7;
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                u_v11 = u_v11 << (&DAT_143e65820)[(ulonglong)u_v8 * 2];
              }
            }
            i_v3 = *(int *)((char *)arg1 + 0x304);
            if ((i_v3 != 1) && (*(int *)((char *)arg1 + 0x60c) != i_v12)) {
              b_v6 = (byte)(0x21 - i_v3);
              if (i_v7 >= 0x21 - i_v3) {
                i_v7 = i_v7 + -0x21 + i_v3;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x64c) =
                       (u_v9 >> (i_v3 - 1 - i_v7) | u_v11) >>
                       b_v6;
                  u_v11 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x64c) = u_v11 >> b_v6;
                  u_v11 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + -1 + i_v3;
                u_v8 = u_v11 >> b_v6;
                u_v11 = u_v11 << (i_v3 - 1);
                *(uint *)((char *)arg1 + 0x64c) = u_v8;
              }
            }
            if (*(int *)((char *)arg1 + 0xb98) == 1) {
              u_v8 = u_v11 >> 0x1e;
              if (0x1e < i_v7) {
                u_v8 = u_v8 | u_v9 >> (0x3e - i_v7);
              }
              c_v2 = (&DAT_143e66821)[(ulonglong)u_v8 * 2];
              *(int *)((char *)arg1 + 0x68c) = (int)c_v2;
              if (c_v2 == -0x80) {
                *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
              }
              else {
                i_v7 = i_v7 + (char)(&DAT_143e66820)[(ulonglong)u_v8 * 2];
                if (i_v7 >= 0x20) {
                  i_v7 = i_v7 + -0x20;
                  u_v11 = u_v9 << i_v7;
                  u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                  pu_v14 = pu_v14 + 4;
                }
                else {
                  u_v11 = u_v11 << (&DAT_143e66820)[(ulonglong)u_v8 * 2];
                }
              }
            }
            calcVector(arg1,0,0,0);
            u_v8 = u_v11 >> 0x15;
            if (0x15 < i_v7) {
              u_v8 = u_v8 | u_v9 >> (0x35 - i_v7);
            }
            c_v2 = (&DAT_143e65821)[(ulonglong)u_v8 * 2];
            *(int *)((char *)arg1 + 0x610) = (int)c_v2;
            if (c_v2 == -0x80) {
              *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
            }
            else {
              i_v7 = i_v7 + (char)(&DAT_143e65820)[(ulonglong)u_v8 * 2];
              if (i_v7 >= 0x20) {
                i_v7 = i_v7 + -0x20;
                u_v11 = u_v9 << i_v7;
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                u_v11 = u_v11 << (&DAT_143e65820)[(ulonglong)u_v8 * 2];
              }
            }
            i_v12 = *(int *)((char *)arg1 + 0x308);
            if ((i_v12 != 1) && (*(int *)((char *)arg1 + 0x610) != 0)) {
              b_v6 = (byte)(0x21 - i_v12);
              if (i_v7 >= 0x21 - i_v12) {
                i_v7 = i_v7 + -0x21 + i_v12;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x650) =
                       (u_v9 >> (i_v12 - 1 - i_v7) | u_v11) >>
                       b_v6;
                  u_v11 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x650) = u_v11 >> b_v6;
                  u_v11 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + -1 + i_v12;
                u_v8 = u_v11 >> b_v6;
                u_v11 = u_v11 << (i_v12 - 1);
                *(uint *)((char *)arg1 + 0x650) = u_v8;
              }
            }
            if (*(int *)((char *)arg1 + 0xb98) == 1) {
              u_v8 = u_v11 >> 0x1e;
              if (0x1e < i_v7) {
                u_v8 = u_v8 | u_v9 >> (0x3e - i_v7);
              }
              c_v2 = (&DAT_143e66821)[(ulonglong)u_v8 * 2];
              *(int *)((char *)arg1 + 0x690) = (int)c_v2;
              if (c_v2 == -0x80) {
                *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
              }
              else {
                i_v7 = i_v7 + (char)(&DAT_143e66820)[(ulonglong)u_v8 * 2];
                if (i_v7 >= 0x20) {
                  i_v7 = i_v7 + -0x20;
                  u_v11 = u_v9 << i_v7;
                  u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                  pu_v14 = pu_v14 + 4;
                }
                else {
                  u_v11 = u_v11 << (&DAT_143e66820)[(ulonglong)u_v8 * 2];
                }
              }
            }
            calcVector(arg1,0,0,1);
            if (i_v7 >= 0x1f) {
              i_v7 = i_v7 + -0x1f;
              if (i_v7 != 0) {
                *(uint *)((char *)arg1 + 0x604) = (u_v9 >> (1 - i_v7) | u_v11) >> 0x1f;
                u_v8 = u_v9 << i_v7;
              }
              else {
                *(uint *)((char *)arg1 + 0x604) = u_v11 >> 0x1f;
                u_v8 = u_v9;
              }
              u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
              pu_v14 = pu_v14 + 4;
            }
            else {
              i_v7 = i_v7 + 1;
              u_v8 = u_v11 * 2;
              *(uint *)((char *)arg1 + 0x604) = u_v11 >> 0x1f;
            }
            u_v11 = u_v8 >> 0x15;
            if (0x15 < i_v7) {
              u_v11 = u_v11 | u_v9 >> (0x35 - i_v7);
            }
            c_v2 = (&DAT_143e65821)[(ulonglong)u_v11 * 2];
            *(int *)((char *)arg1 + 0x61c) = (int)c_v2;
            if (c_v2 == -0x80) {
              *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
            }
            else {
              i_v7 = i_v7 + (char)(&DAT_143e65820)[(ulonglong)u_v11 * 2];
              if (i_v7 >= 0x20) {
                i_v7 = i_v7 + -0x20;
                u_v8 = u_v9 << i_v7;
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                u_v8 = u_v8 << (&DAT_143e65820)[(ulonglong)u_v11 * 2];
              }
            }
            i_v12 = *(int *)((char *)arg1 + 0x304);
            if ((i_v12 != 1) && (*(int *)((char *)arg1 + 0x61c) != 0)) {
              b_v6 = (byte)(0x21 - i_v12);
              if (i_v7 >= 0x21 - i_v12) {
                i_v7 = i_v7 + -0x21 + i_v12;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x65c) =
                       (u_v9 >> (i_v12 - 1 - i_v7) | u_v8) >>
                       b_v6;
                  u_v8 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x65c) = u_v8 >> b_v6;
                  u_v8 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + -1 + i_v12;
                u_v11 = u_v8 >> b_v6;
                u_v8 = u_v8 << (i_v12 - 1);
                *(uint *)((char *)arg1 + 0x65c) = u_v11;
              }
            }
            if (*(int *)((char *)arg1 + 0xb98) == 1) {
              u_v11 = u_v8 >> 0x1e;
              if (0x1e < i_v7) {
                u_v11 = u_v11 | u_v9 >> (0x3e - i_v7);
              }
              c_v2 = (&DAT_143e66821)[(ulonglong)u_v11 * 2];
              *(int *)((char *)arg1 + 0x68c) = (int)c_v2;
              if (c_v2 == -0x80) {
                *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
              }
              else {
                i_v7 = i_v7 + (char)(&DAT_143e66820)[(ulonglong)u_v11 * 2];
                if (i_v7 >= 0x20) {
                  i_v7 = i_v7 + -0x20;
                  u_v8 = u_v9 << i_v7;
                  u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                  pu_v14 = pu_v14 + 4;
                }
                else {
                  u_v8 = u_v8 << (&DAT_143e66820)[(ulonglong)u_v11 * 2];
                }
              }
            }
            calcVector(arg1,1,0,0);
            u_v11 = u_v8 >> 0x15;
            if (0x15 < i_v7) {
              u_v11 = u_v11 | u_v9 >> (0x35 - i_v7);
            }
            c_v2 = (&DAT_143e65821)[(ulonglong)u_v11 * 2];
            *(int *)((char *)arg1 + 0x620) = (int)c_v2;
            if (c_v2 == -0x80) {
              *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
            }
            else {
              i_v7 = i_v7 + (char)(&DAT_143e65820)[(ulonglong)u_v11 * 2];
              if (i_v7 >= 0x20) {
                i_v7 = i_v7 + -0x20;
                u_v8 = u_v9 << i_v7;
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                u_v8 = u_v8 << (&DAT_143e65820)[(ulonglong)u_v11 * 2];
              }
            }
            i_v12 = *(int *)((char *)arg1 + 0x308);
            if ((i_v12 != 1) && (*(int *)((char *)arg1 + 0x620) != 0)) {
              b_v6 = (byte)(0x21 - i_v12);
              if (i_v7 >= 0x21 - i_v12) {
                i_v7 = i_v7 + -0x21 + i_v12;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x660) =
                       (u_v9 >> (i_v12 - 1 - i_v7) | u_v8) >>
                       b_v6;
                  u_v8 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x660) = u_v8 >> b_v6;
                  u_v8 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + -1 + i_v12;
                u_v11 = u_v8 >> b_v6;
                u_v8 = u_v8 << (i_v12 - 1);
                *(uint *)((char *)arg1 + 0x660) = u_v11;
              }
            }
            if (*(int *)((char *)arg1 + 0xb98) == 1) {
              u_v11 = u_v8 >> 0x1e;
              if (0x1e < i_v7) {
                u_v11 = u_v11 | u_v9 >> (0x3e - i_v7);
              }
              c_v2 = (&DAT_143e66821)[(ulonglong)u_v11 * 2];
              *(int *)((char *)arg1 + 0x690) = (int)c_v2;
              if (c_v2 == -0x80) {
                *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
              }
              else {
                i_v7 = i_v7 + (char)(&DAT_143e66820)[(ulonglong)u_v11 * 2];
                if (i_v7 >= 0x20) {
                  i_v7 = i_v7 + -0x20;
                  u_v8 = u_v9 << i_v7;
                  u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                  pu_v14 = pu_v14 + 4;
                }
                else {
                  u_v8 = u_v8 << (&DAT_143e66820)[(ulonglong)u_v11 * 2];
                }
              }
            }
            calcVector(arg1,1,0,1);
          }
        }
        if ((*(byte *)((char *)arg1 + 0x5e8) & 0x10) != 0) {
          if (*(int *)((char *)arg1 + 0xb8c) == 1) {
            if ((*(int *)((char *)arg1 + 0xb94) == 1) && (*(int *)((char *)arg1 + 0xb98) != 1)) {
              if (i_v7 >= 0x1f) {
                i_v7 = i_v7 + -0x1f;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x600) = (u_v9 >> (1 - i_v7) | u_v8) >> 0x1f;
                  u_v8 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x600) = u_v8 >> 0x1f;
                  u_v8 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + 1;
                u_v11 = u_v8 >> 0x1f;
                u_v8 = u_v8 * 2;
                *(uint *)((char *)arg1 + 0x600) = u_v11;
              }
            }
            u_v11 = u_v8 >> 0x15;
            if (0x15 < i_v7) {
              u_v11 = u_v11 | u_v9 >> (0x35 - i_v7);
            }
            c_v2 = (&DAT_143e65821)[(ulonglong)u_v11 * 2];
            *(int *)((char *)arg1 + 0x614) = (int)c_v2;
            if (c_v2 == -0x80) {
              *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
            }
            else {
              i_v7 = i_v7 + (char)(&DAT_143e65820)[(ulonglong)u_v11 * 2];
              if (i_v7 >= 0x20) {
                i_v7 = i_v7 + -0x20;
                u_v8 = u_v9 << i_v7;
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                u_v8 = u_v8 << (&DAT_143e65820)[(ulonglong)u_v11 * 2];
              }
            }
            i_v12 = *(int *)((char *)arg1 + 0x30c);
            if ((i_v12 != 1) && (*(int *)((char *)arg1 + 0x614) != 0)) {
              b_v6 = (byte)(0x21 - i_v12);
              if (i_v7 >= 0x21 - i_v12) {
                i_v7 = i_v7 + -0x21 + i_v12;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x654) =
                       (u_v9 >> (i_v12 - 1 - i_v7) | u_v8) >>
                       b_v6;
                  u_v8 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x654) = u_v8 >> b_v6;
                  u_v8 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + -1 + i_v12;
                u_v11 = u_v8 >> b_v6;
                u_v8 = u_v8 << (i_v12 - 1);
                *(uint *)((char *)arg1 + 0x654) = u_v11;
              }
            }
            if (*(int *)((char *)arg1 + 0xb98) == 1) {
              u_v11 = u_v8 >> 0x1e;
              if (0x1e < i_v7) {
                u_v11 = u_v11 | u_v9 >> (0x3e - i_v7);
              }
              c_v2 = (&DAT_143e66821)[(ulonglong)u_v11 * 2];
              *(int *)((char *)arg1 + 0x68c) = (int)c_v2;
              if (c_v2 == -0x80) {
                *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
              }
              else {
                i_v7 = i_v7 + (char)(&DAT_143e66820)[(ulonglong)u_v11 * 2];
                if (i_v7 >= 0x20) {
                  i_v7 = i_v7 + -0x20;
                  u_v8 = u_v9 << i_v7;
                  u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                  pu_v14 = pu_v14 + 4;
                }
                else {
                  u_v8 = u_v8 << (&DAT_143e66820)[(ulonglong)u_v11 * 2];
                }
              }
            }
            calcVector(arg1,0,1,0);
            u_v11 = u_v8 >> 0x15;
            if (0x15 < i_v7) {
              u_v11 = u_v11 | u_v9 >> (0x35 - i_v7);
            }
            c_v2 = (&DAT_143e65821)[(ulonglong)u_v11 * 2];
            *(int *)((char *)arg1 + 0x618) = (int)c_v2;
            if (c_v2 == -0x80) {
              *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
            }
            else {
              i_v7 = i_v7 + (char)(&DAT_143e65820)[(ulonglong)u_v11 * 2];
              if (i_v7 >= 0x20) {
                i_v7 = i_v7 + -0x20;
                u_v8 = u_v9 << i_v7;
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                u_v8 = u_v8 << (&DAT_143e65820)[(ulonglong)u_v11 * 2];
              }
            }
            i_v12 = *(int *)((char *)arg1 + 0x310);
            if ((i_v12 != 1) && (*(int *)((char *)arg1 + 0x618) != 0)) {
              b_v6 = (byte)(0x21 - i_v12);
              if (i_v7 >= 0x21 - i_v12) {
                i_v7 = i_v7 + -0x21 + i_v12;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x658) =
                       (u_v9 >> (i_v12 - 1 - i_v7) | u_v8) >>
                       b_v6;
                  u_v8 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x658) = u_v8 >> b_v6;
                  u_v8 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + -1 + i_v12;
                u_v11 = u_v8 >> b_v6;
                u_v8 = u_v8 << (i_v12 - 1);
                *(uint *)((char *)arg1 + 0x658) = u_v11;
              }
            }
            if (*(int *)((char *)arg1 + 0xb98) == 1) {
              u_v11 = u_v8 >> 0x1e;
              if (0x1e < i_v7) {
                u_v11 = u_v11 | u_v9 >> (0x3e - i_v7);
              }
              c_v2 = (&DAT_143e66821)[(ulonglong)u_v11 * 2];
              *(int *)((char *)arg1 + 0x690) = (int)c_v2;
              if (c_v2 == -0x80) {
                *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
              }
              else {
                i_v7 = i_v7 + (char)(&DAT_143e66820)[(ulonglong)u_v11 * 2];
                if (i_v7 >= 0x20) {
                  i_v7 = i_v7 + -0x20;
                  u_v8 = u_v9 << i_v7;
                  u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                  pu_v14 = pu_v14 + 4;
                }
                else {
                  u_v8 = u_v8 << (&DAT_143e66820)[(ulonglong)u_v11 * 2];
                }
              }
            }
            calcVector(arg1,0,1,1);
            *(cri_u4 *)((char *)arg1 + 0xbb4) = *(cri_u4 *)((char *)arg1 + 0xba4);
            *(cri_u4 *)(arg1 + 3000) = *(cri_u4 *)((char *)arg1 + 0xba8);
          }
          else {
            if (i_v7 >= 0x1f) {
              i_v7 = i_v7 + -0x1f;
              if (i_v7 != 0) {
                *(uint *)((char *)arg1 + 0x600) = (u_v9 >> (1 - i_v7) | u_v8) >> 0x1f;
                u_v11 = u_v9 << i_v7;
              }
              else {
                *(uint *)((char *)arg1 + 0x600) = u_v8 >> 0x1f;
                u_v11 = u_v9;
              }
              u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
              pu_v14 = pu_v14 + 4;
            }
            else {
              i_v7 = i_v7 + 1;
              u_v11 = u_v8 * 2;
              *(uint *)((char *)arg1 + 0x600) = u_v8 >> 0x1f;
            }
            u_v8 = u_v11 >> 0x15;
            if (0x15 < i_v7) {
              u_v8 = u_v8 | u_v9 >> (0x35 - i_v7);
            }
            c_v2 = (&DAT_143e65821)[(ulonglong)u_v8 * 2];
            *(int *)((char *)arg1 + 0x614) = (int)c_v2;
            if (c_v2 == -0x80) {
              *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
            }
            else {
              i_v7 = i_v7 + (char)(&DAT_143e65820)[(ulonglong)u_v8 * 2];
              if (i_v7 >= 0x20) {
                i_v7 = i_v7 + -0x20;
                u_v11 = u_v9 << i_v7;
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                u_v11 = u_v11 << (&DAT_143e65820)[(ulonglong)u_v8 * 2];
              }
            }
            i_v12 = *(int *)((char *)arg1 + 0x30c);
            if ((i_v12 != 1) && (*(int *)((char *)arg1 + 0x614) != 0)) {
              b_v6 = (byte)(0x21 - i_v12);
              if (i_v7 >= 0x21 - i_v12) {
                i_v7 = i_v7 + -0x21 + i_v12;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x654) =
                       (u_v9 >> (i_v12 - 1 - i_v7) | u_v11) >>
                       b_v6;
                  u_v11 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x654) = u_v11 >> b_v6;
                  u_v11 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + -1 + i_v12;
                u_v8 = u_v11 >> b_v6;
                u_v11 = u_v11 << (i_v12 - 1);
                *(uint *)((char *)arg1 + 0x654) = u_v8;
              }
            }
            if (*(int *)((char *)arg1 + 0xb98) == 1) {
              u_v8 = u_v11 >> 0x1e;
              if (0x1e < i_v7) {
                u_v8 = u_v8 | u_v9 >> (0x3e - i_v7);
              }
              c_v2 = (&DAT_143e66821)[(ulonglong)u_v8 * 2];
              *(int *)((char *)arg1 + 0x68c) = (int)c_v2;
              if (c_v2 == -0x80) {
                *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
              }
              else {
                i_v7 = i_v7 + (char)(&DAT_143e66820)[(ulonglong)u_v8 * 2];
                if (i_v7 >= 0x20) {
                  i_v7 = i_v7 + -0x20;
                  u_v11 = u_v9 << i_v7;
                  u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                  pu_v14 = pu_v14 + 4;
                }
                else {
                  u_v11 = u_v11 << (&DAT_143e66820)[(ulonglong)u_v8 * 2];
                }
              }
            }
            calcVector(arg1,0,1,0);
            u_v8 = u_v11 >> 0x15;
            if (0x15 < i_v7) {
              u_v8 = u_v8 | u_v9 >> (0x35 - i_v7);
            }
            c_v2 = (&DAT_143e65821)[(ulonglong)u_v8 * 2];
            *(int *)((char *)arg1 + 0x618) = (int)c_v2;
            if (c_v2 == -0x80) {
              *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
            }
            else {
              i_v7 = i_v7 + (char)(&DAT_143e65820)[(ulonglong)u_v8 * 2];
              if (i_v7 >= 0x20) {
                i_v7 = i_v7 + -0x20;
                u_v11 = u_v9 << i_v7;
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                u_v11 = u_v11 << (&DAT_143e65820)[(ulonglong)u_v8 * 2];
              }
            }
            i_v12 = *(int *)((char *)arg1 + 0x310);
            if ((i_v12 != 1) && (*(int *)((char *)arg1 + 0x618) != 0)) {
              b_v6 = (byte)(0x21 - i_v12);
              if (i_v7 >= 0x21 - i_v12) {
                i_v7 = i_v7 + -0x21 + i_v12;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x658) =
                       (u_v9 >> (i_v12 - 1 - i_v7) | u_v11) >>
                       b_v6;
                  u_v11 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x658) = u_v11 >> b_v6;
                  u_v11 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + -1 + i_v12;
                u_v8 = u_v11 >> b_v6;
                u_v11 = u_v11 << (i_v12 - 1);
                *(uint *)((char *)arg1 + 0x658) = u_v8;
              }
            }
            if (*(int *)((char *)arg1 + 0xb98) == 1) {
              u_v8 = u_v11 >> 0x1e;
              if (0x1e < i_v7) {
                u_v8 = u_v8 | u_v9 >> (0x3e - i_v7);
              }
              c_v2 = (&DAT_143e66821)[(ulonglong)u_v8 * 2];
              *(int *)((char *)arg1 + 0x690) = (int)c_v2;
              if (c_v2 == -0x80) {
                *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
              }
              else {
                i_v7 = i_v7 + (char)(&DAT_143e66820)[(ulonglong)u_v8 * 2];
                if (i_v7 >= 0x20) {
                  i_v7 = i_v7 + -0x20;
                  u_v11 = u_v9 << i_v7;
                  u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                  pu_v14 = pu_v14 + 4;
                }
                else {
                  u_v11 = u_v11 << (&DAT_143e66820)[(ulonglong)u_v8 * 2];
                }
              }
            }
            calcVector(arg1,0,1,1);
            if (i_v7 >= 0x1f) {
              i_v7 = i_v7 + -0x1f;
              if (i_v7 != 0) {
                *(uint *)((char *)arg1 + 0x608) = (u_v9 >> (1 - i_v7) | u_v11) >> 0x1f;
                u_v8 = u_v9 << i_v7;
              }
              else {
                *(uint *)((char *)arg1 + 0x608) = u_v11 >> 0x1f;
                u_v8 = u_v9;
              }
              u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
              pu_v14 = pu_v14 + 4;
            }
            else {
              i_v7 = i_v7 + 1;
              u_v8 = u_v11 * 2;
              *(uint *)((char *)arg1 + 0x608) = u_v11 >> 0x1f;
            }
            u_v11 = u_v8 >> 0x15;
            if (0x15 < i_v7) {
              u_v11 = u_v11 | u_v9 >> (0x35 - i_v7);
            }
            c_v2 = (&DAT_143e65821)[(ulonglong)u_v11 * 2];
            *(int *)((char *)arg1 + 0x624) = (int)c_v2;
            if (c_v2 == -0x80) {
              *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
            }
            else {
              i_v7 = i_v7 + (char)(&DAT_143e65820)[(ulonglong)u_v11 * 2];
              if (i_v7 >= 0x20) {
                i_v7 = i_v7 + -0x20;
                u_v8 = u_v9 << i_v7;
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                u_v8 = u_v8 << (&DAT_143e65820)[(ulonglong)u_v11 * 2];
              }
            }
            i_v12 = *(int *)((char *)arg1 + 0x30c);
            if ((i_v12 != 1) && (*(int *)((char *)arg1 + 0x624) != 0)) {
              b_v6 = (byte)(0x21 - i_v12);
              if (i_v7 >= 0x21 - i_v12) {
                i_v7 = i_v7 + -0x21 + i_v12;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x664) =
                       (u_v9 >> (i_v12 - 1 - i_v7) | u_v8) >>
                       b_v6;
                  u_v8 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x664) = u_v8 >> b_v6;
                  u_v8 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + -1 + i_v12;
                u_v11 = u_v8 >> b_v6;
                u_v8 = u_v8 << (i_v12 - 1);
                *(uint *)((char *)arg1 + 0x664) = u_v11;
              }
            }
            if (*(int *)((char *)arg1 + 0xb98) == 1) {
              u_v11 = u_v8 >> 0x1e;
              if (0x1e < i_v7) {
                u_v11 = u_v11 | u_v9 >> (0x3e - i_v7);
              }
              c_v2 = (&DAT_143e66821)[(ulonglong)u_v11 * 2];
              *(int *)((char *)arg1 + 0x68c) = (int)c_v2;
              if (c_v2 == -0x80) {
                *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
              }
              else {
                i_v7 = i_v7 + (char)(&DAT_143e66820)[(ulonglong)u_v11 * 2];
                if (i_v7 >= 0x20) {
                  i_v7 = i_v7 + -0x20;
                  u_v8 = u_v9 << i_v7;
                  u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                  pu_v14 = pu_v14 + 4;
                }
                else {
                  u_v8 = u_v8 << (&DAT_143e66820)[(ulonglong)u_v11 * 2];
                }
              }
            }
            calcVector(arg1,1,1,0);
            u_v11 = u_v8 >> 0x15;
            if (0x15 < i_v7) {
              u_v11 = u_v11 | u_v9 >> (0x35 - i_v7);
            }
            c_v2 = (&DAT_143e65821)[(ulonglong)u_v11 * 2];
            *(int *)((char *)arg1 + 0x628) = (int)c_v2;
            if (c_v2 == -0x80) {
              *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
            }
            else {
              i_v7 = i_v7 + (char)(&DAT_143e65820)[(ulonglong)u_v11 * 2];
              if (i_v7 >= 0x20) {
                i_v7 = i_v7 + -0x20;
                u_v8 = u_v9 << i_v7;
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                u_v8 = u_v8 << (&DAT_143e65820)[(ulonglong)u_v11 * 2];
              }
            }
            i_v12 = *(int *)((char *)arg1 + 0x310);
            if ((i_v12 != 1) && (*(int *)((char *)arg1 + 0x628) != 0)) {
              b_v6 = (byte)(0x21 - i_v12);
              if (i_v7 >= 0x21 - i_v12) {
                i_v7 = i_v7 + -0x21 + i_v12;
                if (i_v7 != 0) {
                  *(uint *)((char *)arg1 + 0x668) =
                       (u_v9 >> (i_v12 - 1 - i_v7) | u_v8) >>
                       b_v6;
                  u_v8 = u_v9 << i_v7;
                }
                else {
                  *(uint *)((char *)arg1 + 0x668) = u_v8 >> b_v6;
                  u_v8 = u_v9;
                }
                u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                pu_v14 = pu_v14 + 4;
              }
              else {
                i_v7 = i_v7 + -1 + i_v12;
                u_v11 = u_v8 >> b_v6;
                u_v8 = u_v8 << (i_v12 - 1);
                *(uint *)((char *)arg1 + 0x668) = u_v11;
              }
            }
            if (*(int *)((char *)arg1 + 0xb98) == 1) {
              u_v11 = u_v8 >> 0x1e;
              if (0x1e < i_v7) {
                u_v11 = u_v11 | u_v9 >> (0x3e - i_v7);
              }
              c_v2 = (&DAT_143e66821)[(ulonglong)u_v11 * 2];
              *(int *)((char *)arg1 + 0x690) = (int)c_v2;
              if (c_v2 == -0x80) {
                *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
              }
              else {
                i_v7 = i_v7 + (char)(&DAT_143e66820)[(ulonglong)u_v11 * 2];
                if (i_v7 >= 0x20) {
                  i_v7 = i_v7 + -0x20;
                  u_v8 = u_v9 << i_v7;
                  u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
                  pu_v14 = pu_v14 + 4;
                }
                else {
                  u_v8 = u_v8 << (&DAT_143e66820)[(ulonglong)u_v11 * 2];
                }
              }
            }
            calcVector(arg1,1,1,1);
          }
        }
        if (((*(uint *)((char *)arg1 + 0x5e8) & 4) != 0) && (*(int *)((char *)arg1 + 0x324) != 0)) {
          if (i_v7 >= 0x1f) {
            i_v7 = i_v7 + -0x1f;
            if (i_v7 != 0) {
              *(uint *)((char *)arg1 + 0x18) = (u_v9 >> (1 - i_v7) | u_v8) >> 0x1f;
              u_v8 = u_v9 << i_v7;
            }
            else {
              *(uint *)((char *)arg1 + 0x18) = u_v8 >> 0x1f;
              u_v8 = u_v9;
            }
            u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
            pu_v14 = pu_v14 + 4;
          }
          else {
            i_v7 = i_v7 + 1;
            u_v11 = u_v8 >> 0x1f;
            u_v8 = u_v8 * 2;
            *(uint *)((char *)arg1 + 0x18) = u_v11;
          }
        }
        if ((*(uint *)((char *)arg1 + 0x5e8) & 8) != 0) {
          u_v11 = u_v8 >> 0x17;
          if (0x17 < i_v7) {
            u_v11 = u_v11 | u_v9 >> (0x37 - i_v7);
          }
          c_v2 = (&DAT_143e65401)[(ulonglong)u_v11 * 2];
          *(int *)((char *)arg1 + 0x694) = (int)c_v2;
          if (c_v2 == -0x80) {
            *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
          }
          else {
            i_v7 = i_v7 + (char)(&DAT_143e65400)[(ulonglong)u_v11 * 2];
            if (i_v7 >= 0x20) {
              i_v7 = i_v7 + -0x20;
              u_v8 = u_v9 << i_v7;
              u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
              pu_v14 = pu_v14 + 4;
            }
            else {
              u_v8 = u_v8 << (&DAT_143e65400)[(ulonglong)u_v11 * 2];
            }
          }
          if (*(int *)((char *)arg1 + 0x694) == -0x80) {
            *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
          }
        }
      }
      goto LAB_14005dbf5;
    }
    if (i_v7 >= 0x15) {
      i_v7 = i_v7 + -0x15;
      if (i_v7 != 0) {
        *(uint *)((char *)arg1 + 0x5e0) = (u_v9 >> (0xb - i_v7) | u_v8) >> 0x15;
        u_v8 = u_v9 << i_v7;
      }
      else {
        *(uint *)((char *)arg1 + 0x5e0) = u_v10;
        u_v8 = u_v9;
      }
      u_v9 = CRI06_BE32(*pu_v14,pu_v14[1],pu_v14[2],pu_v14[3]);
      pu_v14 = pu_v14 + 4;
    }
    else {
      i_v7 = i_v7 + 0xb;
      *(uint *)((char *)arg1 + 0x5e0) = u_v10;
      u_v8 = u_v8 << 0xb;
    }
    *(int *)((char *)arg1 + 0x6f0) = *(int *)((char *)arg1 + 0x6f0) + 0x21;
  } while (((*(int *)((char *)arg1 + 0x6cc) == 0) || (*(int *)((char *)arg1 + 0x6d0) == 0)) ||
          (*(int *)((char *)arg1 + 0x6f0) < *(int *)((char *)arg1 + 0x6d0) * *(int *)((char *)arg1 + 0x6cc)));
  *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
LAB_14005dbf5:
  if (*(int *)((char *)arg1 + 0xd0c) == 0) {
    calcPatternCode(arg1);
    *(uint *)((char *)arg1 + 0xc7c) = u_v8;
    *(uint *)((char *)arg1 + 0xc80) = u_v9;
    *(int *)((char *)arg1 + 0xc78) = i_v7;
    *(cri_u1 **)((char *)arg1 + 0xc88) = pu_v14;
    *(cri_u4 *)((char *)arg1 + 0xc94) = 6;
    if ((*(byte *)((char *)arg1 + 0x5e8) & 4) == 0) {
      i_v7 = (**(cri_code **)((char *)arg1 + 0x1bd8))(arg1);  // the exe passes rcx = arg1 through (calcPatternCode leaves it intact)
    }
    else {
      i_v7 = (**(cri_code **)((char *)arg1 + 0x1bd0))(arg1);
    }
    if (i_v7 == 0) {
      return 0;
    }
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  return 0xffffffff;
}
#else   // MS2_GMS2
#define CRI06_MB(offset) (*(int *)(arg1 + (offset)))
// A code of the table with 1 << bits entries: the decoded value goes to dst, the reader moves on by the code's length.
#define CRI06_GETVLC(dst, table, bits, none) \
  { \
    uint code = buf >> (32 - (bits)); \
    if (pos > 32 - (bits)) { \
      code |= nxt >> (64 - (bits) - pos); \
    } \
    dst = (signed char)((const cri06_vlc*)&table)[code].Value; \
    int length = (signed char)((const cri06_vlc*)&table)[code].Length; \
    if (dst == (none)) { \
      CRI06_MB(0xd0c)++; \
    } \
    else { \
      pos += length; \
      if (pos >= 32) { \
        pos -= 32; \
        buf = nxt << pos; \
        CRI06_READ32(nxt, p) \
      } \
      else { \
        buf <<= length; \
      } \
    } \
  }
// One component of a motion vector: its code, the residual of (f_code - 1) bits, the dual prime difference.
#define CRI06_VECTOR(code, f_code, residual, dual, r, s, t) \
  CRI06_GETVLC(CRI06_MB(code), DAT_143e65820, 11, -0x80) \
  size = CRI06_MB(f_code); \
  if (size != 1 && CRI06_MB(code) != 0) { \
    CRI06_GETBITS(CRI06_MB(residual), size - 1) \
  } \
  if (CRI06_MB(0xb98) == 1) { \
    CRI06_GETVLC(CRI06_MB(dual), DAT_143e66820, 2, -0x80) \
  } \
  calcVector(arg1, r, s, t);
int parseMb(longlong arg1)
{
  int state = CRI06_MB(0xc94);
  CRI06_MB(0xc94) = 5;
  ((int *)(arg1 + 0xce4))[*(uint *)(arg1 + 0x2e0)]++;
  uint buf = *(uint *)(arg1 + 0xc7c);
  uint nxt = *(uint *)(arg1 + 0xc80);
  int pos = CRI06_MB(0xc78);
  cri_u1 *p = *(cri_u1 **)(arg1 + 0xc88);
  int previous = CRI06_MB(0x6f0);
  int size;

  // macroblock_escape: 33 more macroblocks each
  for (;;) {
    uint escape = buf >> 21;
    if (pos > 21) {
      escape |= nxt >> (53 - pos);
    }
    if (escape != 8) {
      break;
    }
    CRI06_GETBITS(CRI06_MB(0x5e0), 11)
    CRI06_MB(0x6f0) += 33;
    if (CRI06_MB(0x6cc) != 0 && CRI06_MB(0x6d0) != 0 && CRI06_MB(0x6f0) >= CRI06_MB(0x6d0) * CRI06_MB(0x6cc)) {
      CRI06_MB(0xd0c)++;
      goto done;
    }
  }
  CRI06_GETVLC(CRI06_MB(0x5e4), DAT_143ee68c0, 11, 0x24)
  if (CRI06_MB(0x5e4) == 0x24) {
    CRI06_MB(0xd0c)++;
    goto done;
  }
  if (CRI06_MB(0x5e4) == 0x22) {
    CRI06_MB(0xd0c)++;
    goto done;
  }
  CRI06_MB(0x6f0) += CRI06_MB(0x5e4);
  if (CRI06_MB(0x6cc) != 0 && CRI06_MB(0x6d0) != 0 && CRI06_MB(0x6f0) >= CRI06_MB(0x6d0) * CRI06_MB(0x6cc)) {
    CRI06_MB(0xd0c)++;
    goto done;
  }
  if (state != 4) {
    if (CRI06_MB(0x6cc) != 0 && previous / CRI06_MB(0x6cc) != CRI06_MB(0x6f0) / CRI06_MB(0x6cc)) {
      CRI06_MB(0xd0c)++;
      goto done;
    }
    if ((uint)(CRI06_MB(0x6f0) - previous) > 1) {
      resetDcDctPred(arg1);
      if (CRI06_MB(0x2e0) == 2) {
        resetVector(arg1);
      }
      M2VMC_Skipped(arg1, previous);
      M2VCONCEAL_SkippedMb(arg1);
    }
  }
  (**(cri_code **)(arg1 + 0x1be0))(arg1);
  CRI06_MB(0x6f8) = *(uint *)(arg1 + 0x6f0) % *(uint *)(arg1 + 0x6cc);

  int type;
  // macroblock_type
  if (CRI06_MB(0x710) == 1 && CRI06_MB(0x288) == 2) {
    CRI06_GETVLC(CRI06_MB(0x5e8), DAT_143e66830, 3, 0x7f)
  }
  else if (CRI06_MB(0x710) == 1 && CRI06_MB(0x288) == 1 && CRI06_MB(0x714) == 1) {
    switch (*(uint *)(arg1 + 0x2e0)) {
    case 1:
      CRI06_GETVLC(CRI06_MB(0x5e8), DAT_143e64be0, 4, 0x7f)
      break;
    case 2:
      CRI06_GETVLC(CRI06_MB(0x5e8), DAT_143f68140, 7, 0x7f)
      break;
    case 3:
      CRI06_GETVLC(CRI06_MB(0x5e8), DAT_143f67cc0, 9, 0x7f)
      break;
    }
  }
  else {
    switch (*(uint *)(arg1 + 0x2e0)) {
    case 1:
      CRI06_GETVLC(CRI06_MB(0x5e8), DAT_143fe8240, 2, 0x7f)
      break;
    case 2:
      CRI06_GETVLC(CRI06_MB(0x5e8), DAT_143e66840, 6, 0x7f)
      break;
    case 3:
      CRI06_GETVLC(CRI06_MB(0x5e8), DAT_143f680c0, 6, 0x7f)
      break;
    }
  }
  if (CRI06_MB(0x5e8) == 0x7f) {
    CRI06_MB(0xd0c)++;
    goto done;
  }
  if (!(CRI06_MB(0x5e8) & 4)) {
    resetDcDctPred(arg1);
  }
  if (CRI06_MB(0x324) == 0 && (CRI06_MB(0x5e8) & 4)) {
    resetVector(arg1);
  }
  if (CRI06_MB(0x2e0) == 2 && !(CRI06_MB(0x5e8) & 0x20) && !(CRI06_MB(0x5e8) & 4)) {
    resetVector(arg1);
    CRI06_MB(0x5fc) = CRI06_MB(0x318) == 2;
  }
  type = CRI06_MB(0x5e8);
  if (!(type & 8)) {
    CRI06_MB(0x694) = 0;
  }
  if (type & 2) {
    if (CRI06_MB(0x590) != 0) {
      CRI06_GETBITS(CRI06_MB(0x5ec), 2)
      CRI06_MB(0xc14) = ((const cri_u1 (*)[4])&DAT_1431bba40)[*(uint *)(arg1 + 0x590) - 1][*(uint *)(arg1 + 0x5ec)];
    }
    else {
      CRI06_MB(0xc14) = 4;
    }
  }
  else {
    CRI06_MB(0xc14) = (type & 1) << 3;
  }
  CRI06_MB(0xb84) = (&DAT_1431bba50)[CRI06_MB(0xc14)];

  // motion type and dct type
  CRI06_MB(0x5f0) = 2;
  CRI06_MB(0x5f4) = 1;
  if ((type & 0x20) || (type & 0x10)) {
    if (CRI06_MB(0x318) == 3) {
      if (CRI06_MB(0x320) == 0) {
        CRI06_GETBITS(CRI06_MB(0x5f0), 2)
      }
    }
    else {
      CRI06_GETBITS(CRI06_MB(0x5f4), 2)
    }
  }
  calcMotionType(arg1);
  if (CRI06_MB(0x318) == 3 && CRI06_MB(0x320) == 0 && ((CRI06_MB(0x5e8) & 4) || (CRI06_MB(0x5e8) & 8))) {
    CRI06_GETBITS(CRI06_MB(0x5f8), 1)
  }
  else {
    CRI06_MB(0x5f8) = 0;
  }
  type = CRI06_MB(0x5e8);
  if (type & 0x40) {
    CRI06_GETBITS(CRI06_MB(0x5c4), 5)
    *(cri_u1 *)(arg1 + 0x774) = ((const cri_u1 (*)[32])&DAT_1431bba60)[*(uint *)(arg1 + 0x328)][*(uint *)(arg1 + 0x5c4)];
  }

  // forward motion vectors
  if ((type & 0x20) || ((type & 4) && CRI06_MB(0x324) != 0)) {
    if (CRI06_MB(0xb8c) == 1) {
      if (CRI06_MB(0xb94) == 1 && CRI06_MB(0xb98) != 1) {
        CRI06_GETBITS(CRI06_MB(0x5fc), 1)
      }
      CRI06_VECTOR(0x60c, 0x304, 0x64c, 0x68c, 0, 0, 0)
      CRI06_VECTOR(0x610, 0x308, 0x650, 0x690, 0, 0, 1)
      CRI06_MB(0xbac) = CRI06_MB(0xb9c);
      CRI06_MB(0xbb0) = CRI06_MB(0xba0);
    }
    else {
      CRI06_GETBITS(CRI06_MB(0x5fc), 1)
      CRI06_VECTOR(0x60c, 0x304, 0x64c, 0x68c, 0, 0, 0)
      CRI06_VECTOR(0x610, 0x308, 0x650, 0x690, 0, 0, 1)
      CRI06_GETBITS(CRI06_MB(0x604), 1)
      CRI06_VECTOR(0x61c, 0x304, 0x65c, 0x68c, 1, 0, 0)
      CRI06_VECTOR(0x620, 0x308, 0x660, 0x690, 1, 0, 1)
    }
  }
  // backward motion vectors
  if (CRI06_MB(0x5e8) & 0x10) {
    if (CRI06_MB(0xb8c) == 1) {
      if (CRI06_MB(0xb94) == 1 && CRI06_MB(0xb98) != 1) {
        CRI06_GETBITS(CRI06_MB(0x600), 1)
      }
      CRI06_VECTOR(0x614, 0x30c, 0x654, 0x68c, 0, 1, 0)
      CRI06_VECTOR(0x618, 0x310, 0x658, 0x690, 0, 1, 1)
      CRI06_MB(0xbb4) = CRI06_MB(0xba4);
      CRI06_MB(0xbb8) = CRI06_MB(0xba8);
    }
    else {
      CRI06_GETBITS(CRI06_MB(0x600), 1)
      CRI06_VECTOR(0x614, 0x30c, 0x654, 0x68c, 0, 1, 0)
      CRI06_VECTOR(0x618, 0x310, 0x658, 0x690, 0, 1, 1)
      CRI06_GETBITS(CRI06_MB(0x608), 1)
      CRI06_VECTOR(0x624, 0x30c, 0x664, 0x68c, 1, 1, 0)
      CRI06_VECTOR(0x628, 0x310, 0x668, 0x690, 1, 1, 1)
    }
  }
  type = CRI06_MB(0x5e8);
  if ((type & 4) && CRI06_MB(0x324) != 0) {
    CRI06_GETBITS(CRI06_MB(0x18), 1)
  }
  // coded_block_pattern
  if (type & 8) {
    CRI06_GETVLC(CRI06_MB(0x694), DAT_143e65400, 9, -0x80)
    if (CRI06_MB(0x694) == -0x80) {
      CRI06_MB(0xd0c)++;
    }
  }

done:
  if (CRI06_MB(0xd0c) == 0) {
    calcPatternCode(arg1);
    *(uint *)(arg1 + 0xc7c) = buf;
    *(uint *)(arg1 + 0xc80) = nxt;
    CRI06_MB(0xc78) = pos;
    *(cri_u1 **)(arg1 + 0xc88) = p;
    CRI06_MB(0xc94) = 6;
    int result;
    if (CRI06_MB(0x5e8) & 4) {
      result = (**(cri_code **)(arg1 + 0x1bd0))(arg1);
    }
    else {
      result = (**(cri_code **)(arg1 + 0x1bd8))(arg1);
    }
    if (result != 0) {
      CRI06_MB(0xd0c)++;
      return -1;
    }
    return 0;
  }
  return -1;
}
#undef CRI06_VECTOR
#undef CRI06_GETVLC
#undef CRI06_MB
#endif  // !MS2_GMS2

// MS2-FUNCTIONAL: written as CRI06_GETBITS steps (VS2008 build, our toolset differs). The bit offsets are shifts
// ((addr << 3) - (p << 3)); `* 8 - * 8` folds to (addr - p) << 3. What is left: the exe reads the +0x5b8 low byte
// as a dword then movzx, our toolset adds a loop-alignment nop, and register choice.
// @0x14005dc70
void M2VFRM_ParseSsc(cri_any cri_p0, cri_any cri_p1)
#ifndef MS2_GMS2
{
  longlong arg1 = cri_p0;
  longlong *arg2 = cri_p1;
  int *pi_v3;
  cri_u4 u_v6;
  int i_v8;
  int i_v12;
  cri_u1 *p;
  int pos;
  uint buf;
  uint nxt;
  uint rem;
  uint peek;
  cri06_chunk loc_18;
  
  *(cri_u4 *)((char *)arg1 + 0xc94) = 4;
  pi_v3 = (int *)(arg1 + 0xcd0 + (ulonglong)*(uint *)((char *)arg1 + 0x2e0) * 4);
  *pi_v3 = *pi_v3 + 1;
  *(cri_u4 *)((char *)arg1 + 0xb80) = 0;
  if (((*(int *)((char *)arg1 + 0x708) != 0) && (*(int *)((char *)arg1 + 0x708) != 1)) ||
     (*(int *)((char *)arg1 + 0x70c) != 0)) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
    return;
  }
  resetDcDctPred(arg1);  // the exe passes rcx through
  resetVector(arg1);  // resetDcDctPred keeps rcx
  (**(cri_code **)(*arg2 + 0x30))(arg2,1,0x7fffffff,arg1 + 0xd30);
  p = (cri_u1 *)(*(ulonglong *)((char *)arg1 + 0xd30) & 0xfffffffffffffffc);
  pos = (*(int *)((char *)arg1 + 0xd30) << 3) - ((int)p << 3);
  buf = CRI06_BE32(p[0],p[1],p[2],p[3]) << pos;
  nxt = CRI06_BE32(p[4],p[5],p[6],p[7]);
  if (pos != 0) {
    *(uint *)((char *)arg1 + 0x5b8) = nxt >> (32 - pos) | buf;
    nxt = nxt << pos;
  }
  else {
    *(uint *)((char *)arg1 + 0x5b8) = buf;
  }
  buf = nxt;
  nxt = CRI06_BE32(p[8],p[9],p[10],p[11]);
  p = p + 12;
  if (0xaf0 < *(uint *)((char *)arg1 + 0x6c8)) {
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5bc), 3);
  }
  if ((*(int *)((char *)arg1 + 0x710) == 1) && (*(int *)((char *)arg1 + 0x288) == 0)) {
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5c0), 7);
  }
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5c4), 5);
  *(cri_u1 *)((char *)arg1 + 0x774) =
       (&DAT_1431bba60)
       [(ulonglong)*(uint *)((char *)arg1 + 0x328) * 0x20 + (ulonglong)*(uint *)((char *)arg1 + 0x5c4)];
  if ((int)buf < 0) {
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5c8), 1);
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5cc), 1);
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5d0), 7);
    while ((int)buf < 0) {
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5d4), 1);
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5d8), 8);
    }
  }
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5d4), 1);
  rem = *(uint *)((char *)arg1 + 0x5b8) & 0xff;
  *(uint *)((char *)arg1 + 0x6ec) = rem;
  if (0xaf0 < *(uint *)((char *)arg1 + 0x6c8)) {
    *(uint *)((char *)arg1 + 0x6f4) = *(int *)((char *)arg1 + 0x5bc) * 0x80 + -1 + rem;
  }
  else {
    *(uint *)((char *)arg1 + 0x6f4) = rem - 1;
  }
  i_v12 = *(int *)((char *)arg1 + 0x6cc);
  i_v8 = i_v12 * *(int *)((char *)arg1 + 0x6f4) + -1;
  *(int *)((char *)arg1 + 0x6f0) = i_v8;
  if (((i_v12 == 0) || (*(int *)((char *)arg1 + 0x6d0) == 0)) ||
     (i_v8 < *(int *)((char *)arg1 + 0x6d0) * i_v12)) {
    do {
      rem = pos & 7;
      i_v12 = (((int)((pos - rem) + 7) >> 3) - *(int *)((char *)arg1 + 0xd30)) + -8 + (int)p;
      if (*(int *)((char *)arg1 + 0xd38) - i_v12 <= 0x800) {
        SJ_SplitChunk((__int64 *)((char *)arg1 + 0xd30),i_v12,(__int64 *)((char *)arg1 + 0xd30),(__int64 *)&loc_18);
        (**(cri_code **)(*arg2 + 0x40))(arg2,0,arg1 + 0xd30);
        (**(cri_code **)(*arg2 + 0x38))(arg2,1,&loc_18);
        (**(cri_code **)(*arg2 + 0x30))(arg2,1,0x7fffffff,arg1 + 0xd30);
        p = (cri_u1 *)(*(ulonglong *)((char *)arg1 + 0xd30) & 0xfffffffffffffffc);
        i_v12 = (*(int *)((char *)arg1 + 0xd30) << 3) - ((int)p << 3);
        pos = i_v12 + rem;
        buf = CRI06_BE32(p[0],p[1],p[2],p[3]) << i_v12;
        nxt = CRI06_BE32(p[4],p[5],p[6],p[7]);
        p = p + 8;
        if (pos >= 0x20) {
          pos = pos - 0x20;
          buf = nxt << pos;
          nxt = CRI06_BE32(p[0],p[1],p[2],p[3]);
          p = p + 4;
        }
        else {
          buf = buf << rem;
        }
      }
      *(uint *)((char *)arg1 + 0xc7c) = buf;
      *(uint *)((char *)arg1 + 0xc80) = nxt;
      *(int *)((char *)arg1 + 0xc78) = pos;
      *(cri_u1 **)((char *)arg1 + 0xc88) = p;
      i_v12 = parseMb(arg1);  // rcx = rbx = arg1 in the exe
      if (i_v12 == 0) {
        (**(cri_code **)((char *)arg1 + 0x1bc8))(arg1);
        M2VMC_MacroBlock(arg1);
      }
      buf = *(uint *)((char *)arg1 + 0xc7c);
      nxt = *(uint *)((char *)arg1 + 0xc80);
      pos = *(int *)((char *)arg1 + 0xc78);
      p = *(cri_u1 **)((char *)arg1 + 0xc88);
      if ((i_v12 != 0) || (*(int *)((char *)arg1 + 0x1bc0) != 0)) break;
      peek = buf >> 9;
      if (9 < pos) {
        peek = peek | nxt >> (0x29 - pos);
      }
    } while (peek != 0);
    u_v6 = 0;
    if (((*(int *)((char *)arg1 + 0x6cc) != 0) && (*(int *)((char *)arg1 + 0x6d0) != 0)) &&
       (u_v6 = 0,
       *(int *)((char *)arg1 + 0x6f0) != *(int *)((char *)arg1 + 0x6d0) * *(int *)((char *)arg1 + 0x6cc) + -1)) {
      u_v6 = 1;
    }
    *(cri_u4 *)((char *)arg1 + 0x708) = u_v6;
    *(cri_u4 *)((char *)arg1 + 0x70c) = 0;
  }
  else {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  SJ_SplitChunk((__int64 *)((char *)arg1 + 0xd30),
                (((int)(pos + 7) >> 3) - *(int *)((char *)arg1 + 0xd30)) + -8 + (int)p,
                (__int64 *)((char *)arg1 + 0xd30),(__int64 *)&loc_18);
  (**(cri_code **)(*arg2 + 0x40))(arg2,0,arg1 + 0xd30);
  (**(cri_code **)(*arg2 + 0x38))(arg2,1,&loc_18);
  if (*(int *)((char *)arg1 + 0xb80) != 0) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  return;
}
#else   // MS2_GMS2
{
  longlong arg1 = cri_p0;
  longlong *arg2 = cri_p1;
  int *pi_v3;
  cri_u4 u_v6;
  int i_v12;
  cri_u1 *p;
  int pos;
  uint buf;
  uint nxt;
  uint rem;
  uint peek;
  cri06_chunk loc_18;
  
  *(cri_u4 *)((char *)arg1 + 0xc94) = 4;
  pi_v3 = (int *)(arg1 + 0xcd0 + (ulonglong)*(uint *)((char *)arg1 + 0x2e0) * 4);
  *pi_v3 = *pi_v3 + 1;
  *(cri_u4 *)((char *)arg1 + 0xb80) = 0;
  if (((*(int *)((char *)arg1 + 0x708) != 0) && (*(int *)((char *)arg1 + 0x708) != 1)) ||
     (*(int *)((char *)arg1 + 0x70c) != 0)) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
    return;
  }
  resetDcDctPred(arg1);
  resetVector(arg1);
  (**(cri_code **)(*arg2 + 0x30))(arg2,1,0x7fffffff,arg1 + 0xd30);
  p = (cri_u1 *)(*(ulonglong *)((char *)arg1 + 0xd30) & 0xfffffffffffffffc);
  pos = (*(int *)((char *)arg1 + 0xd30) << 3) - ((int)p << 3);
  CRI06_READ32(buf, p)
  CRI06_READ32(nxt, p)
  buf <<= pos;
  if (pos != 0) {
    *(uint *)((char *)arg1 + 0x5b8) = buf | nxt >> (32 - pos);
    buf = nxt << pos;
  }
  else {
    *(uint *)((char *)arg1 + 0x5b8) = buf;
    buf = nxt;
  }
  CRI06_READ32(nxt, p)
  if (0xaf0 < *(uint *)((char *)arg1 + 0x6c8)) {
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5bc), 3);
  }
  if ((*(int *)((char *)arg1 + 0x710) == 1) && (*(int *)((char *)arg1 + 0x288) == 0)) {
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5c0), 7);
  }
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5c4), 5);
  *(cri_u1 *)((char *)arg1 + 0x774) =
       (&DAT_1431bba60)
       [(ulonglong)*(uint *)((char *)arg1 + 0x328) * 0x20 + (ulonglong)*(uint *)((char *)arg1 + 0x5c4)];
  if ((int)buf < 0) {
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5c8), 1);
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5cc), 1);
    CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5d0), 7);
    while ((int)buf < 0) {
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5d4), 1);
      CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5d8), 8);
    }
  }
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x5d4), 1);
  *(uint *)((char *)arg1 + 0x6ec) = *(uint *)((char *)arg1 + 0x5b8);
  *(uint *)((char *)arg1 + 0x6ec) &= 0xff;
  if (0xaf0 < *(uint *)((char *)arg1 + 0x6c8)) {
    *(uint *)((char *)arg1 + 0x6f4) = *(int *)((char *)arg1 + 0x5bc) * 0x80 - 1 + *(uint *)((char *)arg1 + 0x6ec);
  }
  else {
    *(uint *)((char *)arg1 + 0x6f4) = *(uint *)((char *)arg1 + 0x6ec) - 1;
  }
  *(int *)((char *)arg1 + 0x6f0) = *(int *)((char *)arg1 + 0x6cc) * *(int *)((char *)arg1 + 0x6f4) - 1;
  if (((*(int *)((char *)arg1 + 0x6cc) == 0) || (*(int *)((char *)arg1 + 0x6d0) == 0)) ||
     (*(int *)((char *)arg1 + 0x6f0) < *(int *)((char *)arg1 + 0x6d0) * *(int *)((char *)arg1 + 0x6cc))) {
    do {
      rem = pos & 7;
      i_v12 = (((int)((pos - rem) + 7) >> 3) - *(int *)((char *)arg1 + 0xd30)) + -8 + (int)p;
      if (*(int *)((char *)arg1 + 0xd38) - i_v12 <= 0x800) {
        SJ_SplitChunk((__int64 *)((char *)arg1 + 0xd30),i_v12,(__int64 *)((char *)arg1 + 0xd30),(__int64 *)&loc_18);
        (**(cri_code **)(*arg2 + 0x40))(arg2,0,arg1 + 0xd30);
        (**(cri_code **)(*arg2 + 0x38))(arg2,1,&loc_18);
        (**(cri_code **)(*arg2 + 0x30))(arg2,1,0x7fffffff,arg1 + 0xd30);
        p = (cri_u1 *)(*(ulonglong *)((char *)arg1 + 0xd30) & 0xfffffffffffffffc);
        pos = (*(int *)((char *)arg1 + 0xd30) << 3) - ((int)p << 3);
        CRI06_READ32(buf, p)
        CRI06_READ32(nxt, p)
        buf <<= pos;
        pos += rem;
        if (pos >= 0x20) {
          pos -= 0x20;
          buf = nxt << pos;
          CRI06_READ32(nxt, p)
        }
        else {
          buf <<= rem;
        }
      }
      *(uint *)((char *)arg1 + 0xc7c) = buf;
      *(uint *)((char *)arg1 + 0xc80) = nxt;
      *(int *)((char *)arg1 + 0xc78) = pos;
      *(cri_u1 **)((char *)arg1 + 0xc88) = p;
      i_v12 = parseMb(arg1);
      if (i_v12 == 0) {
        (**(cri_code **)((char *)arg1 + 0x1bc8))(arg1);
        M2VMC_MacroBlock(arg1);
      }
      buf = *(uint *)((char *)arg1 + 0xc7c);
      nxt = *(uint *)((char *)arg1 + 0xc80);
      pos = *(int *)((char *)arg1 + 0xc78);
      p = *(cri_u1 **)((char *)arg1 + 0xc88);
      if ((i_v12 != 0) || (*(int *)((char *)arg1 + 0x1bc0) != 0)) break;
      peek = buf >> 9;
      if (9 < pos) {
        peek = peek | nxt >> (0x29 - pos);
      }
    } while (peek != 0);
    u_v6 = 0;
    if (((*(int *)((char *)arg1 + 0x6cc) != 0) && (*(int *)((char *)arg1 + 0x6d0) != 0)) &&
       (u_v6 = 0,
       *(int *)((char *)arg1 + 0x6f0) != *(int *)((char *)arg1 + 0x6d0) * *(int *)((char *)arg1 + 0x6cc) + -1)) {
      u_v6 = 1;
    }
    *(cri_u4 *)((char *)arg1 + 0x708) = u_v6;
    *(cri_u4 *)((char *)arg1 + 0x70c) = 0;
  }
  else {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  SJ_SplitChunk((__int64 *)((char *)arg1 + 0xd30),
                (((int)(pos + 7) >> 3) - *(int *)((char *)arg1 + 0xd30)) + -8 + (int)p,
                (__int64 *)((char *)arg1 + 0xd30),(__int64 *)&loc_18);
  (**(cri_code **)(*arg2 + 0x40))(arg2,0,arg1 + 0xd30);
  (**(cri_code **)(*arg2 + 0x38))(arg2,1,&loc_18);
  if (*(int *)((char *)arg1 + 0xb80) != 0) {
    *(int *)((char *)arg1 + 0xd0c) = *(int *)((char *)arg1 + 0xd0c) + 1;
  }
  return;
}
#endif  // !MS2_GMS2


// @0x14005e5b0
void FUN_14005e5b0(longlong arg1, void *arg2)
{
  int i_v1;
  
  i_v1 = SelectM2vContext((Unk_M2vCtx *)arg1);  // the exe passes rcx through (the handle check returns -1 for 0)
  if (i_v1 != 0) {
    FUN_14005af30(0,0xff05020c);
    return;
  }
  memcpy(arg2,(void *)((char *)arg1 + 0x1aa8),0x80);
  return;
}

// @0x14005e600
void FUN_14005e600(longlong arg1, cri_u4 *arg2)
{
  int i_v1;
  
  i_v1 = SelectM2vContext((Unk_M2vCtx *)arg1);  // the exe passes rcx through (the handle check returns -1 for 0)
  if (i_v1 != 0) {
    FUN_14005af30(0,0xff05020d);
    return;
  }
  *arg2 = *(cri_u4 *)((char *)arg1 + 0x6d4);
  return;
}

// @0x14005e650
void FUN_14005e650(longlong arg1, int *arg2, cri_u4 *arg3, cri_u4 *arg4)
{
  int i_v1;
  
  i_v1 = SelectM2vContext((Unk_M2vCtx *)arg1);  // the exe passes rcx through (the handle check returns -1 for 0)
  if (i_v1 != 0) {
    FUN_14005af30(0,0xff05020f);
  }
  else {
    *arg2 = *(int *)((char *)arg1 + 0x6d8) << 0xb;
    *arg3 = *(cri_u4 *)((char *)arg1 + 0x2e4);
    *arg4 = 0xffffffff;
  }
  return;
}

// @0x14005e6c0
void FUN_14005e6c0(longlong arg1, cri_u4 *arg2, cri_u4 *arg3)
{
  int i_v1;
  
  i_v1 = SelectM2vContext((Unk_M2vCtx *)arg1);  // the exe passes rcx through (the handle check returns -1 for 0)
  if (i_v1 != 0) {
    FUN_14005af30(0,0xff05020e);
    return;
  }
  *arg2 = *(cri_u4 *)((char *)arg1 + 0x2d0);
  *arg3 = *(cri_u4 *)((char *)arg1 + 0x2d4);
  return;
}

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x14005e720
void CFT_Ycc420plnToArgb8888IntInit()
{
  longlong l_v1;
  short *ps_v2;
  short *ps_v3;
  int i_v4;
  longlong l_v5;
  int i_v6;
  int *pi_v7;
  cri_u1 *pu_v8;
  double d_v9;
  double d_v10;
  double d_v11;
  
  i_v4 = -0x80;
  ps_v2 = CRI_ADDR(DAT_143e44b00);
  do {
    i_v6 = -0x80;
    l_v5 = 0x100;
    ps_v3 = ps_v2;
    do {
      d_v9 = floor((double)i_v6 * 0.813 * 2.0 + (double)i_v4 * 0.392 * 2.0 + 0.5);
      ps_v2 = ps_v3 + 1;
      i_v6 = i_v6 + 1;
      l_v5 = l_v5 + -1;
      *ps_v3 = (short)(longlong)d_v9 + 0x134;
      ps_v3 = ps_v2;
    } while (l_v5 != 0);
    i_v4 = i_v4 + 1;
  } while ((longlong)ps_v2 < ((longlong)&DAT_143e64b00));
  i_v4 = -0x10;
  ps_v2 = CRI_ADDR(DAT_143dc4b02);
  pu_v8 = CRI_ADDR(DAT_143db4ac1);
  pi_v7 = CRI_ADDR(DAT_143d74a84);
  do {
    i_v6 = -0x7f;
    d_v9 = (double)i_v4 * 1.164;
    l_v5 = 0;
    do {
      d_v10 = (double)(i_v6 + -1) * 1.596 + d_v9;
      if (0.0 <= d_v10) {
        if (d_v10 <= 255.0) {
          d_v10 = d_v10 + 0.5;
        }
        else {
          d_v10 = 255.0;
        }
      }
      else {
        d_v10 = 0.0;
      }
      d_v11 = (double)(i_v6 + -1) * 2.017 + d_v9;
      pi_v7[-1] = ((uint)(longlong)d_v10 & 0xff) << 0x10;
      if (0.0 <= d_v11) {
        if (d_v11 <= 255.0) {
          d_v11 = d_v11 + 0.5;
        }
        else {
          d_v11 = 255.0;
        }
      }
      else {
        d_v11 = 0.0;
      }
      pu_v8[l_v5 + -1] = (char)(longlong)d_v11;
      d_v10 = (double)i_v6 * 1.596 + d_v9;
      if (0.0 <= d_v10) {
        if (d_v10 <= 255.0) {
          d_v10 = d_v10 + 0.5;
        }
        else {
          d_v10 = 255.0;
        }
      }
      else {
        d_v10 = 0.0;
      }
      d_v11 = (double)i_v6 * 2.017 + d_v9;
      *pi_v7 = ((uint)(longlong)d_v10 & 0xff) << 0x10;
      if (0.0 <= d_v11) {
        if (d_v11 <= 255.0) {
          d_v11 = d_v11 + 0.5;
        }
        else {
          d_v11 = 255.0;
        }
      }
      else {
        d_v11 = 0.0;
      }
      pu_v8[l_v5] = (char)(longlong)d_v11;
      d_v10 = (double)(i_v6 + 1) * 1.596 + d_v9;
      if (0.0 <= d_v10) {
        if (d_v10 <= 255.0) {
          d_v10 = d_v10 + 0.5;
        }
        else {
          d_v10 = 255.0;
        }
      }
      else {
        d_v10 = 0.0;
      }
      d_v11 = (double)(i_v6 + 1) * 2.017 + d_v9;
      pi_v7[1] = ((uint)(longlong)d_v10 & 0xff) << 0x10;
      if (0.0 <= d_v11) {
        if (d_v11 <= 255.0) {
          d_v11 = d_v11 + 0.5;
        }
        else {
          d_v11 = 255.0;
        }
      }
      else {
        d_v11 = 0.0;
      }
      pu_v8[l_v5 + 1] = (char)(longlong)d_v11;
      d_v10 = (double)(i_v6 + 2) * 1.596 + d_v9;
      if (0.0 <= d_v10) {
        if (d_v10 <= 255.0) {
          d_v10 = d_v10 + 0.5;
        }
        else {
          d_v10 = 255.0;
        }
      }
      else {
        d_v10 = 0.0;
      }
      d_v11 = (double)(i_v6 + 2) * 2.017 + d_v9;
      pi_v7[2] = ((uint)(longlong)d_v10 & 0xff) << 0x10;
      if (0.0 <= d_v11) {
        if (d_v11 <= 255.0) {
          d_v11 = d_v11 + 0.5;
        }
        else {
          d_v11 = 255.0;
        }
      }
      else {
        d_v11 = 0.0;
      }
      l_v1 = l_v5 + 4;
      pi_v7 = pi_v7 + 4;
      i_v6 = i_v6 + 4;
      pu_v8[l_v5 + 2] = (char)(longlong)d_v11;
      l_v5 = l_v1;
    } while (l_v1 < 0x100);
    d_v9 = d_v9 * 2.0;
    i_v6 = -0x133;
    l_v5 = 0x100;
    ps_v3 = ps_v2;
    do {
      d_v10 = (d_v9 - (double)(i_v6 + -1)) * 0.5;
      if (0.0 <= d_v10) {
        if (d_v10 <= 255.0) {
          d_v10 = d_v10 + 0.5;
        }
        else {
          d_v10 = 255.0;
        }
      }
      else {
        d_v10 = 0.0;
      }
      ps_v3[-1] = (short)(longlong)d_v10 << 8;
      d_v10 = (d_v9 - (double)i_v6) * 0.5;
      if (0.0 <= d_v10) {
        if (d_v10 <= 255.0) {
          d_v10 = d_v10 + 0.5;
        }
        else {
          d_v10 = 255.0;
        }
      }
      else {
        d_v10 = 0.0;
      }
      *ps_v3 = (short)(longlong)d_v10 << 8;
      d_v10 = (d_v9 - (double)(i_v6 + 1)) * 0.5;
      if (0.0 <= d_v10) {
        if (d_v10 <= 255.0) {
          d_v10 = d_v10 + 0.5;
        }
        else {
          d_v10 = 255.0;
        }
      }
      else {
        d_v10 = 0.0;
      }
      ps_v3[1] = (short)(longlong)d_v10 << 8;
      d_v10 = (d_v9 - (double)(i_v6 + 2)) * 0.5;
      if (0.0 <= d_v10) {
        if (d_v10 <= 255.0) {
          d_v10 = d_v10 + 0.5;
        }
        else {
          d_v10 = 255.0;
        }
      }
      else {
        d_v10 = 0.0;
      }
      ps_v2 = ps_v3 + 4;
      i_v6 = i_v6 + 4;
      l_v5 = l_v5 + -1;
      ps_v3[2] = (short)(longlong)d_v10 << 8;
      ps_v3 = ps_v2;
    } while (l_v5 != 0);
    i_v4 = i_v4 + 1;
    pu_v8 = pu_v8 + 0x100;
  } while ((longlong)pi_v7 < ((longlong)&DAT_143db4a84));
  return;
}

// @0x14005ebc0
void CFT_Ycc420plnToArgb8888PrgInit()
{
  _ReadWriteBarrier();   // emits nothing; keeps /O2 from dropping CFT_Init's call to this empty function, which the exe makes
  return;
}

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x14005ebd0
void cft_c_Ycc420plnToArgb8888Int2smp(cri_u8 *arg1, cri_u8 *arg2)
{
  byte *pb_v1;
  byte *pb_v2;
  byte b_v3;
  byte b_v4;
  byte b_v5;
  int i_v6;
  int i_v7;
  int i_v8;
  int i_v9;
  uint u_v10;
  uint u_v11;
  uint u_v12;
  byte *pb_v13;
  ulonglong u_v14;
  byte *pb_v15;
  ulonglong u_v16;
  int i_v17;
  uint u_v18;
  byte *pb_v19;
  byte *pb_v20;
  byte *pb_v21;
  uint *pu_v22;
  uint *pu_v23;
  byte *pb_v24;
  byte *pb_v25;
  byte *pb_v26;
  uint u_v27;
  int i_v28;
  longlong l_v29;
  longlong l_v30;
  longlong l_v31;
  uint u_v32;
  uint u_v33;
  byte *pb_v34;
  uint *pu_v35;
  uint *pu_v36;
  ulonglong u_v37;
  uint u_v38;
  byte *pb_v39;
  byte *loc_f8;
  byte *loc_f0;
  byte *loc_e8;
  byte *loc_e0;
  byte *loc_d0;
  byte *loc_c8;
  uint *loc_c0;
  byte *loc_b8;
  byte *loc_b0;
  uint *loc_a0;
  byte *loc_80;
  byte *loc_70;
  ulonglong loc_60;
  
  CFTCOM_SetCftFunctionName("cft_c_Ycc420plnToArgb8888Int2smp");
  u_v18 = *(uint *)(arg2 + 1);
  i_v6 = *(int *)((longlong)arg1 + 0x1c);
  pb_v24 = (byte *)*arg1;
  pb_v19 = (byte *)arg1[1];
  pb_v34 = (byte *)arg1[2];
  pu_v23 = (uint *)*arg2;
  u_v38 = u_v18 & 1;
  u_v10 = u_v38 + u_v18 >> 1;
  u_v11 = *(int *)(arg1 + 3) - u_v18;
  u_v27 = *(int *)(arg1 + 3) * 4 - u_v18;
  u_v12 = i_v6 - u_v10;
  i_v7 = *(int *)(arg2 + 2);
  u_v32 = i_v7 + u_v18 * -4;
  i_v17 = 0;
  while( true ) {
    i_v28 = *(int *)((longlong)arg2 + 0xc);
    if (2 < i_v28) {
      i_v28 = 2;
    }
    if (i_v28 <= i_v17) break;
    if (u_v10 - 1 != 0) {
      u_v37 = (ulonglong)(u_v10 - 1);
      pb_v25 = pb_v19;
      pu_v36 = pu_v23;
      pb_v13 = pb_v24;
      pb_v20 = pb_v34;
      do {
        b_v3 = *pb_v13;
        pu_v23 = pu_v36 + 2;
        pb_v24 = pb_v13 + 2;
        pb_v19 = pb_v25 + 1;
        pb_v34 = pb_v20 + 1;
        *pu_v36 = (uint)(ushort)(&DAT_143dc4b00)
                                 [(ulonglong)(ushort)(&DAT_143e44b00)[CONCAT11(*pb_v25,*pb_v20)] +
                                  (ulonglong)b_v3 * 0x400] |
                   (&DAT_143d74a80)[CONCAT11(b_v3,*pb_v20)] |
                   (uint)(byte)(&DAT_143db4ac0)[CONCAT11(b_v3,*pb_v25)] | 0xff000000;
        u_v16 = (ulonglong)(uint)((int)(*pb_v19 + 1 + (uint)*pb_v25) >> 1);
        l_v31 = (ulonglong)pb_v13[1] * 0x100;
        u_v14 = (ulonglong)(uint)((int)(*pb_v20 + 1 + (uint)*pb_v34) >> 1);
        u_v37 = u_v37 - 1;
        pu_v36[1] = (uint)(ushort)(&DAT_143dc4b00)
                                   [(ulonglong)(ushort)(&DAT_143e44b00)[u_v16 * 0x100 + u_v14] +
                                    (ulonglong)pb_v13[1] * 0x400] |
                     (&DAT_143d74a80)[l_v31 + u_v14] |
                     (uint)(byte)(&DAT_143db4ac0)[l_v31 + u_v16] | 0xff000000;
        pb_v25 = pb_v19;
        pu_v36 = pu_v23;
        pb_v13 = pb_v24;
        pb_v20 = pb_v34;
      } while (u_v37 != 0);
    }
    b_v3 = *pb_v24;
    b_v4 = *pb_v19;
    b_v5 = *pb_v34;
    pu_v36 = pu_v23 + 1;
    pb_v25 = pb_v24 + 1;
    *pu_v23 = (uint)(ushort)(&DAT_143dc4b00)
                             [(ulonglong)b_v3 * 0x400 +
                              (ulonglong)(ushort)(&DAT_143e44b00)[CONCAT11(b_v4,b_v5)]] |
               (&DAT_143d74a80)[CONCAT11(b_v3,b_v5)] |
               (uint)(byte)(&DAT_143db4ac0)[CONCAT11(b_v3,b_v4)] | 0xff000000;
    if (u_v38 == 0) {
      b_v3 = *pb_v25;
      pb_v25 = pb_v24 + 2;
      pu_v36 = pu_v23 + 2;
      pu_v23[1] = (uint)(ushort)(&DAT_143dc4b00)
                                 [(ulonglong)b_v3 * 0x400 +
                                  (ulonglong)(ushort)(&DAT_143e44b00)[CONCAT11(b_v4,b_v5)]] |
                   (&DAT_143d74a80)[CONCAT11(b_v3,b_v5)] |
                   (uint)(byte)(&DAT_143db4ac0)[CONCAT11(b_v3,b_v4)] | 0xff000000;
    }
    pb_v24 = pb_v25 + u_v11;
    l_v31 = (ulonglong)u_v12 + 1;
    pb_v19 = pb_v19 + l_v31;
    pb_v34 = pb_v34 + l_v31;
    i_v17 = i_v17 + 1;
    pu_v23 = pu_v36 + (u_v32 >> 2);
  }
  pb_v34 = (byte *)arg1[2];
  u_v37 = (ulonglong)(longlong)*(int *)(arg2 + 2) >> 2;
  loc_a0 = pu_v23 + u_v37 * 2;
  pu_v36 = pu_v23 + u_v37;
  loc_c0 = pu_v23 + u_v37 * 3;
  i_v28 = *(int *)(arg1 + 3);
  pb_v25 = (byte *)arg1[1];
  pb_v19 = pb_v24 + i_v28;
  i_v8 = *(int *)((longlong)arg1 + 0x1c);
  loc_d0 = pb_v25 + i_v8;
  loc_b8 = pb_v24 + i_v28 * 2;
  loc_b0 = pb_v24 + i_v28 * 3;
  i_v9 = *(int *)(arg1 + 4);
  loc_c8 = pb_v25 + i_v8 * 2;
  loc_e0 = pb_v25 + i_v8 * 3;
  loc_e8 = pb_v34 + i_v9;
  i_v28 = i_v17 + 3;
  loc_f0 = pb_v34 + i_v9 * 2;
  loc_f8 = pb_v34 + i_v9 * 3;
  if (i_v28 < *(int *)((longlong)arg2 + 0xc)) {
    u_v37 = (ulonglong)(i_v7 * 4 + u_v18 * -4);
    l_v31 = (ulonglong)(i_v6 * 2 - u_v10) + 1;
    do {
      if (u_v10 - 1 != 0) {
        loc_60 = (ulonglong)(u_v10 - 1);
        pb_v13 = pb_v19;
        pu_v22 = pu_v23;
        pb_v20 = pb_v24;
        loc_80 = pb_v25;
        loc_70 = pb_v34;
        do {
          pb_v24 = pb_v20 + 2;
          pu_v23 = pu_v22 + 2;
          u_v33 = (int)((uint)*loc_c8 + (uint)*loc_c8 * 2 + 4 +
                        (uint)*loc_80 + (uint)*loc_80 * 4) >> 3;
          l_v29 = (ulonglong)*pb_v20 * 0x100;
          u_v18 = (int)((uint)*loc_70 + (uint)*loc_70 * 4 + 4 +
                        (uint)*loc_f0 + (uint)*loc_f0 * 2) >> 3;
          pb_v15 = loc_c8 + 1;
          pb_v25 = loc_80 + 1;
          *pu_v22 = (uint)(ushort)(&DAT_143dc4b00)
                                   [(ulonglong)
                                    (ushort)(&DAT_143e44b00)
                                            [(ulonglong)u_v33 * 0x100 + (ulonglong)u_v18] +
                                    (ulonglong)*pb_v20 * 0x400] |
                     (&DAT_143d74a80)[l_v29 + (ulonglong)u_v18] |
                     (uint)(byte)(&DAT_143db4ac0)[l_v29 + (ulonglong)u_v33] | 0xff000000;
          u_v16 = (ulonglong)
                   (((int)((uint)*pb_v25 + (uint)*pb_v25 * 4 + 4 +
                          (uint)*pb_v15 + (uint)*pb_v15 * 2) >> 3) + 1 + u_v33 >> 1);
          pb_v39 = loc_f0 + 1;
          pb_v34 = loc_70 + 1;
          l_v29 = (ulonglong)pb_v20[1] * 0x100;
          u_v14 = (ulonglong)
                   (((int)((uint)loc_f0[1] + (uint)loc_f0[1] * 2 + 4 +
                          (uint)loc_70[1] + (uint)loc_70[1] * 4) >> 3) + 1 + u_v18 >> 1);
          pu_v22[1] = (uint)(ushort)(&DAT_143dc4b00)
                                     [(ulonglong)(ushort)(&DAT_143e44b00)[u_v16 * 0x100 + u_v14] +
                                      (ulonglong)pb_v20[1] * 0x400] |
                       (&DAT_143d74a80)[l_v29 + u_v14] |
                       (uint)(byte)(&DAT_143db4ac0)[l_v29 + u_v16] | 0xff000000;
          l_v29 = (ulonglong)*pb_v13 * 0x100;
          u_v33 = (int)((uint)*loc_d0 * 7 + 4 + (uint)*loc_e0) >> 3;
          pb_v19 = pb_v13 + 2;
          pu_v22 = pu_v36 + 1;
          u_v18 = (int)((uint)*loc_e8 * 7 + 4 + (uint)*loc_f8) >> 3;
          *pu_v36 = (uint)(ushort)(&DAT_143dc4b00)
                                   [(ulonglong)
                                    (ushort)(&DAT_143e44b00)
                                            [(ulonglong)u_v33 * 0x100 + (ulonglong)u_v18] +
                                    (ulonglong)*pb_v13 * 0x400] |
                     (&DAT_143d74a80)[l_v29 + (ulonglong)u_v18] |
                     (uint)(byte)(&DAT_143db4ac0)[l_v29 + (ulonglong)u_v33] | 0xff000000;
          pb_v1 = loc_d0 + 1;
          pb_v2 = loc_e0 + 1;
          pb_v26 = loc_e8 + 1;
          u_v16 = (ulonglong)
                   (((int)((uint)loc_d0[1] * 7 + 4 + (uint)loc_e0[1]) >> 3) + 1 + u_v33 >> 1);
          pb_v21 = loc_f8 + 1;
          l_v29 = (ulonglong)pb_v13[1] * 0x100;
          u_v14 = (ulonglong)
                   (((int)((uint)*pb_v26 * 7 + 4 + (uint)loc_f8[1]) >> 3) + 1 + u_v18 >> 1);
          pu_v36 = pu_v36 + 2;
          *pu_v22 = (uint)(ushort)(&DAT_143dc4b00)
                                   [(ulonglong)(ushort)(&DAT_143e44b00)[u_v16 * 0x100 + u_v14] +
                                    (ulonglong)pb_v13[1] * 0x400] |
                     (&DAT_143d74a80)[l_v29 + u_v14] |
                     (uint)(byte)(&DAT_143db4ac0)[l_v29 + u_v16] | 0xff000000;
          pb_v13 = loc_b8 + 1;
          l_v29 = (ulonglong)*loc_b8 * 0x100;
          u_v33 = (int)((uint)*loc_c8 * 7 + 4 + (uint)*loc_80) >> 3;
          u_v18 = (int)((uint)*loc_f0 * 7 + 4 + (uint)*loc_70) >> 3;
          pu_v22 = loc_a0 + 1;
          *loc_a0 = (uint)(ushort)(&DAT_143dc4b00)
                                    [(ulonglong)
                                     (ushort)(&DAT_143e44b00)
                                             [(ulonglong)u_v33 * 0x100 + (ulonglong)u_v18] +
                                     (ulonglong)*loc_b8 * 0x400] |
                      (&DAT_143d74a80)[l_v29 + (ulonglong)u_v18] |
                      (uint)(byte)(&DAT_143db4ac0)[l_v29 + (ulonglong)u_v33] | 0xff000000;
          loc_b8 = loc_b8 + 2;
          l_v29 = (ulonglong)*pb_v13 * 0x100;
          u_v16 = (ulonglong)
                   (((int)((uint)*pb_v15 * 7 + 4 + (uint)*pb_v25) >> 3) + 1 + u_v33 >> 1);
          u_v14 = (ulonglong)
                   (((int)((uint)*pb_v39 * 7 + 4 + (uint)*pb_v34) >> 3) + 1 + u_v18 >> 1);
          loc_a0 = loc_a0 + 2;
          *pu_v22 = (uint)(ushort)(&DAT_143dc4b00)
                                   [(ulonglong)(ushort)(&DAT_143e44b00)[u_v16 * 0x100 + u_v14] +
                                    (ulonglong)*pb_v13 * 0x400] | (&DAT_143d74a80)[l_v29 + u_v14]
                     | (uint)(byte)(&DAT_143db4ac0)[l_v29 + u_v16] | 0xff000000;
          pb_v13 = loc_b0 + 1;
          u_v33 = (int)((uint)*loc_e0 + (uint)*loc_e0 * 4 + 4 +
                        (uint)*loc_d0 + (uint)*loc_d0 * 2) >> 3;
          l_v29 = (ulonglong)*loc_b0 * 0x100;
          u_v18 = (int)((uint)*loc_e8 + (uint)*loc_e8 * 2 + 4 +
                        (uint)*loc_f8 + (uint)*loc_f8 * 4) >> 3;
          pu_v22 = loc_c0 + 1;
          *loc_c0 = (uint)(ushort)(&DAT_143dc4b00)
                                    [(ulonglong)
                                     (ushort)(&DAT_143e44b00)
                                             [(ulonglong)u_v33 * 0x100 + (ulonglong)u_v18] +
                                     (ulonglong)*loc_b0 * 0x400] |
                      (&DAT_143d74a80)[l_v29 + (ulonglong)u_v18] |
                      (uint)(byte)(&DAT_143db4ac0)[l_v29 + (ulonglong)u_v33] | 0xff000000;
          loc_b0 = loc_b0 + 2;
          u_v16 = (ulonglong)
                   (((int)((uint)*pb_v2 + (uint)*pb_v2 * 4 + 4 + (uint)*pb_v1 + (uint)*pb_v1 * 2
                          ) >> 3) + 1 + u_v33 >> 1);
          l_v29 = (ulonglong)*pb_v13 * 0x100;
          u_v14 = (ulonglong)
                   (((int)((uint)*pb_v21 + (uint)*pb_v21 * 4 + 4 +
                          (uint)*pb_v26 + (uint)*pb_v26 * 2) >> 3) + 1 + u_v18 >> 1);
          loc_c0 = loc_c0 + 2;
          *pu_v22 = (uint)(ushort)(&DAT_143dc4b00)
                                   [(ulonglong)(ushort)(&DAT_143e44b00)[u_v16 * 0x100 + u_v14] +
                                    (ulonglong)*pb_v13 * 0x400] | (&DAT_143d74a80)[l_v29 + u_v14]
                     | (uint)(byte)(&DAT_143db4ac0)[l_v29 + u_v16] | 0xff000000;
          loc_60 = loc_60 - 1;
          pb_v13 = pb_v19;
          pu_v22 = pu_v23;
          pb_v20 = pb_v24;
          loc_f8 = pb_v21;
          loc_f0 = pb_v39;
          loc_e8 = pb_v26;
          loc_e0 = pb_v2;
          loc_d0 = pb_v1;
          loc_c8 = pb_v15;
          loc_80 = pb_v25;
          loc_70 = pb_v34;
        } while (loc_60 != 0);
      }
      pu_v22 = pu_v23 + 1;
      pb_v13 = pb_v24 + 1;
      u_v18 = (int)((uint)*loc_c8 + (uint)*loc_c8 * 2 + 4 + (uint)*pb_v25 + (uint)*pb_v25 * 4
                    ) >> 3;
      u_v14 = (ulonglong)
               (uint)((int)((uint)*pb_v34 + (uint)*pb_v34 * 4 + 4 +
                           (uint)*loc_f0 + (uint)*loc_f0 * 2) >> 3);
      l_v29 = (ulonglong)u_v18 * 0x100 + u_v14;
      l_v30 = (ulonglong)*pb_v24 * 0x100;
      *pu_v23 = (uint)(ushort)(&DAT_143dc4b00)
                               [(ulonglong)*pb_v24 * 0x400 +
                                (ulonglong)(ushort)(&DAT_143e44b00)[l_v29]] |
                 (&DAT_143d74a80)[u_v14 + l_v30] |
                 (uint)(byte)(&DAT_143db4ac0)[l_v30 + (ulonglong)u_v18] | 0xff000000;
      if (u_v38 == 0) {
        b_v3 = *pb_v13;
        pb_v13 = pb_v24 + 2;
        l_v30 = (ulonglong)b_v3 * 0x100;
        pu_v22 = pu_v23 + 2;
        pu_v23[1] = (uint)(ushort)(&DAT_143dc4b00)
                                   [(ulonglong)b_v3 * 0x400 +
                                    (ulonglong)(ushort)(&DAT_143e44b00)[l_v29]] |
                     (&DAT_143d74a80)[u_v14 + l_v30] |
                     (uint)(byte)(&DAT_143db4ac0)[l_v30 + (ulonglong)u_v18] | 0xff000000;
      }
      pu_v35 = pu_v36 + 1;
      pb_v20 = pb_v19 + 1;
      u_v14 = (ulonglong)(uint)((int)((uint)*loc_d0 * 7 + 4 + (uint)*loc_e0) >> 3);
      u_v16 = (ulonglong)(uint)((int)((uint)*loc_e8 * 7 + 4 + (uint)*loc_f8) >> 3);
      l_v29 = u_v14 * 0x100 + u_v16;
      l_v30 = (ulonglong)*pb_v19 * 0x100;
      *pu_v36 = (uint)(ushort)(&DAT_143dc4b00)
                               [(ulonglong)*pb_v19 * 0x400 +
                                (ulonglong)(ushort)(&DAT_143e44b00)[l_v29]] |
                 (&DAT_143d74a80)[u_v16 + l_v30] | (uint)(byte)(&DAT_143db4ac0)[l_v30 + u_v14] |
                 0xff000000;
      if (u_v38 == 0) {
        b_v3 = *pb_v20;
        pb_v20 = pb_v19 + 2;
        l_v30 = (ulonglong)b_v3 * 0x100;
        pu_v35 = pu_v36 + 2;
        pu_v36[1] = (uint)(ushort)(&DAT_143dc4b00)
                                   [(ulonglong)b_v3 * 0x400 +
                                    (ulonglong)(ushort)(&DAT_143e44b00)[l_v29]] |
                     (&DAT_143d74a80)[u_v16 + l_v30] |
                     (uint)(byte)(&DAT_143db4ac0)[l_v30 + u_v14] | 0xff000000;
      }
      pu_v23 = loc_a0 + 1;
      pb_v24 = loc_b8 + 1;
      u_v14 = (ulonglong)(uint)((int)((uint)*loc_c8 * 7 + 4 + (uint)*pb_v25) >> 3);
      u_v16 = (ulonglong)(uint)((int)((uint)*loc_f0 * 7 + 4 + (uint)*pb_v34) >> 3);
      l_v29 = u_v14 * 0x100 + u_v16;
      l_v30 = (ulonglong)*loc_b8 * 0x100;
      *loc_a0 = (uint)(ushort)(&DAT_143dc4b00)
                                [(ulonglong)*loc_b8 * 0x400 +
                                 (ulonglong)(ushort)(&DAT_143e44b00)[l_v29]] |
                  (&DAT_143d74a80)[u_v16 + l_v30] | (uint)(byte)(&DAT_143db4ac0)[l_v30 + u_v14]
                  | 0xff000000;
      if (u_v38 == 0) {
        b_v3 = *pb_v24;
        pb_v24 = loc_b8 + 2;
        l_v30 = (ulonglong)b_v3 * 0x100;
        pu_v23 = loc_a0 + 2;
        loc_a0[1] = (uint)(ushort)(&DAT_143dc4b00)
                                    [(ulonglong)b_v3 * 0x400 +
                                     (ulonglong)(ushort)(&DAT_143e44b00)[l_v29]] |
                      (&DAT_143d74a80)[u_v16 + l_v30] |
                      (uint)(byte)(&DAT_143db4ac0)[l_v30 + u_v14] | 0xff000000;
      }
      pb_v19 = loc_b0 + 1;
      u_v18 = (int)((uint)*loc_e0 + (uint)*loc_e0 * 4 + 4 +
                    (uint)*loc_d0 + (uint)*loc_d0 * 2) >> 3;
      u_v14 = (ulonglong)
               (uint)((int)((uint)*loc_e8 + (uint)*loc_e8 * 2 + 4 +
                           (uint)*loc_f8 + (uint)*loc_f8 * 4) >> 3);
      l_v29 = (ulonglong)u_v18 * 0x100 + u_v14;
      l_v30 = (ulonglong)*loc_b0 * 0x100;
      pu_v36 = loc_c0 + 1;
      *loc_c0 = (uint)(ushort)(&DAT_143dc4b00)
                                [(ulonglong)*loc_b0 * 0x400 +
                                 (ulonglong)(ushort)(&DAT_143e44b00)[l_v29]] |
                  (&DAT_143d74a80)[u_v14 + l_v30] |
                  (uint)(byte)(&DAT_143db4ac0)[(ulonglong)u_v18 + l_v30] | 0xff000000;
      if (u_v38 == 0) {
        b_v3 = *pb_v19;
        pb_v19 = loc_b0 + 2;
        l_v30 = (ulonglong)b_v3 * 0x100;
        pu_v36 = loc_c0 + 2;
        loc_c0[1] = (uint)(ushort)(&DAT_143dc4b00)
                                    [(ulonglong)b_v3 * 0x400 +
                                     (ulonglong)(ushort)(&DAT_143e44b00)[l_v29]] |
                      (&DAT_143d74a80)[u_v14 + l_v30] |
                      (uint)(byte)(&DAT_143db4ac0)[(ulonglong)u_v18 + l_v30] | 0xff000000;
      }
      loc_b8 = pb_v24 + u_v27;
      loc_b0 = pb_v19 + u_v27;
      pb_v24 = pb_v13 + u_v27;
      pb_v19 = pb_v20 + u_v27;
      i_v28 = i_v28 + 4;
      loc_f0 = loc_f0 + l_v31;
      loc_d0 = loc_d0 + l_v31;
      loc_e0 = loc_e0 + l_v31;
      loc_e8 = loc_e8 + l_v31;
      loc_f8 = loc_f8 + l_v31;
      pb_v25 = pb_v25 + l_v31;
      loc_c8 = loc_c8 + l_v31;
      pb_v34 = pb_v34 + l_v31;
      loc_c0 = (uint *)((longlong)pu_v36 + u_v37);
      loc_a0 = (uint *)((longlong)pu_v23 + u_v37);
      pu_v23 = (uint *)((longlong)pu_v22 + u_v37);
      pu_v36 = (uint *)((longlong)pu_v35 + u_v37);
      i_v17 = i_v17 + 4;
    } while (i_v28 < *(int *)((longlong)arg2 + 0xc));
  }
  if (i_v17 < *(int *)((longlong)arg2 + 0xc)) {
    l_v31 = (ulonglong)u_v12 + 1;
    do {
      if (u_v10 - 1 != 0) {
        u_v37 = (ulonglong)(u_v10 - 1);
        pu_v36 = pu_v23;
        pb_v19 = pb_v24;
        pb_v13 = pb_v34;
        pb_v20 = pb_v25;
        do {
          b_v3 = *pb_v19;
          pu_v23 = pu_v36 + 2;
          pb_v24 = pb_v19 + 2;
          pb_v25 = pb_v20 + 1;
          pb_v34 = pb_v13 + 1;
          *pu_v36 = (uint)(ushort)(&DAT_143dc4b00)
                                   [(ulonglong)(ushort)(&DAT_143e44b00)[CONCAT11(*pb_v20,*pb_v13)]
                                    + (ulonglong)b_v3 * 0x400] |
                     (&DAT_143d74a80)[CONCAT11(b_v3,*pb_v13)] |
                     (uint)(byte)(&DAT_143db4ac0)[CONCAT11(b_v3,*pb_v20)] | 0xff000000;
          u_v16 = (ulonglong)(uint)((int)(*pb_v25 + 1 + (uint)*pb_v20) >> 1);
          l_v29 = (ulonglong)pb_v19[1] * 0x100;
          u_v14 = (ulonglong)(uint)((int)(*pb_v13 + 1 + (uint)*pb_v34) >> 1);
          u_v37 = u_v37 - 1;
          pu_v36[1] = (uint)(ushort)(&DAT_143dc4b00)
                                     [(ulonglong)(ushort)(&DAT_143e44b00)[u_v16 * 0x100 + u_v14] +
                                      (ulonglong)pb_v19[1] * 0x400] |
                       (&DAT_143d74a80)[l_v29 + u_v14] |
                       (uint)(byte)(&DAT_143db4ac0)[l_v29 + u_v16] | 0xff000000;
          pu_v36 = pu_v23;
          pb_v19 = pb_v24;
          pb_v13 = pb_v34;
          pb_v20 = pb_v25;
        } while (u_v37 != 0);
      }
      b_v3 = *pb_v24;
      b_v4 = *pb_v25;
      b_v5 = *pb_v34;
      pu_v36 = pu_v23 + 1;
      pb_v19 = pb_v24 + 1;
      *pu_v23 = (uint)(ushort)(&DAT_143dc4b00)
                               [(ulonglong)b_v3 * 0x400 +
                                (ulonglong)(ushort)(&DAT_143e44b00)[CONCAT11(b_v4,b_v5)]] |
                 (&DAT_143d74a80)[CONCAT11(b_v3,b_v5)] |
                 (uint)(byte)(&DAT_143db4ac0)[CONCAT11(b_v3,b_v4)] | 0xff000000;
      if (u_v38 == 0) {
        b_v3 = *pb_v19;
        pb_v19 = pb_v24 + 2;
        pu_v36 = pu_v23 + 2;
        pu_v23[1] = (uint)(ushort)(&DAT_143dc4b00)
                                   [(ulonglong)b_v3 * 0x400 +
                                    (ulonglong)(ushort)(&DAT_143e44b00)[CONCAT11(b_v4,b_v5)]] |
                     (&DAT_143d74a80)[CONCAT11(b_v3,b_v5)] |
                     (uint)(byte)(&DAT_143db4ac0)[CONCAT11(b_v3,b_v4)] | 0xff000000;
      }
      pu_v23 = (uint *)((longlong)pu_v36 + ((ulonglong)u_v32 & 0xfffffffffffffffc));
      i_v17 = i_v17 + 1;
      pb_v25 = pb_v25 + l_v31;
      pb_v34 = pb_v34 + l_v31;
      pb_v24 = pb_v19 + u_v11;
    } while (i_v17 < *(int *)((longlong)arg2 + 0xc));
  }
  return;
}

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x14005fe40
void cft_c_Ycc420plnToRgb888Int2smp(cri_u8 *arg1, cri_u8 *arg2)
{
  byte *pb_v1;
  byte b_v2;
  byte b_v3;
  byte b_v4;
  ushort u_v5;
  int i_v6;
  int i_v7;
  uint u_v8;
  uint u_v9;
  ulonglong u_v10;
  int i_v11;
  byte *pb_v12;
  cri_u1 *pu_v13;
  byte *pb_v14;
  byte *pb_v15;
  byte *pb_v16;
  byte *pb_v17;
  cri_u1 *pu_v18;
  cri_u1 *pu_v19;
  byte *pb_v20;
  cri_u1 *pu_v21;
  uint u_v22;
  uint u_v23;
  longlong l_v24;
  longlong l_v25;
  longlong l_v26;
  uint u_v27;
  cri_u1 *pu_v28;
  uint u_v29;
  uint u_v30;
  cri_u1 *pu_v31;
  byte *pb_v32;
  byte *pb_v33;
  ulonglong u_v34;
  byte *pb_v35;
  uint u_v36;
  byte *pb_v37;
  uint u_v38;
  byte *pb_v39;
  int local_res20;
  byte *loc_f0;
  byte *loc_e8;
  byte *loc_e0;
  byte *loc_d8;
  byte *loc_c8;
  cri_u1 *loc_c0;
  byte *loc_b8;
  byte *loc_b0;
  byte *loc_a0;
  byte *loc_98;
  byte *loc_90;
  cri_u1 *loc_88;
  ulonglong loc_60;
  
  CFTCOM_SetCftFunctionName("cft_c_Ycc420plnToRgb888Int2smp");
  u_v29 = *(uint *)(arg2 + 1);
  i_v6 = *(int *)((longlong)arg1 + 0x1c);
  pb_v15 = (byte *)*arg1;
  pb_v12 = (byte *)arg1[1];
  pb_v33 = (byte *)arg1[2];
  pu_v18 = (cri_u1 *)*arg2;
  u_v36 = u_v29 & 1;
  u_v38 = *(int *)(arg1 + 3) - u_v29;
  u_v22 = *(int *)(arg1 + 3) * 4 - u_v29;
  u_v27 = u_v36 + u_v29 >> 1;
  u_v8 = i_v6 - u_v27;
  u_v9 = *(int *)(arg2 + 2) * 4 + u_v29 * -3;
  u_v29 = *(int *)(arg2 + 2) + u_v29 * -3;
  local_res20 = 0;
  while( true ) {
    i_v11 = *(int *)((longlong)arg2 + 0xc);
    if (2 < i_v11) {
      i_v11 = 2;
    }
    if (i_v11 <= local_res20) break;
    if (u_v27 - 1 != 0) {
      u_v34 = (ulonglong)(u_v27 - 1);
      pb_v16 = pb_v12;
      pb_v14 = pb_v15;
      pu_v19 = pu_v18;
      pb_v32 = pb_v33;
      do {
        b_v2 = *pb_v32;
        b_v3 = *pb_v14;
        u_v5 = (&DAT_143e44b00)[CONCAT11(*pb_v16,b_v2)];
        pu_v18 = pu_v19 + 6;
        *pu_v19 = (&DAT_143db4ac0)[CONCAT11(b_v3,*pb_v16)];
        pb_v15 = pb_v14 + 2;
        pu_v19[1] = *(cri_u1 *)
                      ((longlong)&DAT_143dc4b00 +
                      ((ulonglong)b_v3 * 0x400 + (ulonglong)u_v5) * 2 + 1);
        pb_v12 = pb_v16 + 1;
        pb_v33 = pb_v32 + 1;
        pu_v19[2] = *(cri_u1 *)
                      ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v3,b_v2) * 4 + 2);
        b_v2 = pb_v14[1];
        u_v23 = (int)(*pb_v12 + 1 + (uint)*pb_v16) >> 1;
        u_v10 = (ulonglong)(uint)((int)(*pb_v32 + 1 + (uint)*pb_v33) >> 1);
        l_v25 = (ulonglong)b_v2 * 0x100;
        u_v5 = (&DAT_143e44b00)[(ulonglong)u_v23 * 0x100 + u_v10];
        u_v34 = u_v34 - 1;
        pu_v19[3] = (&DAT_143db4ac0)[l_v25 + (ulonglong)u_v23];
        pu_v19[4] = *(cri_u1 *)
                      ((longlong)&DAT_143dc4b00 +
                      ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
        pu_v19[5] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (l_v25 + u_v10) * 4 + 2);
        pb_v16 = pb_v12;
        pb_v14 = pb_v15;
        pu_v19 = pu_v18;
        pb_v32 = pb_v33;
      } while (u_v34 != 0);
    }
    b_v2 = *pb_v12;
    b_v3 = *pb_v15;
    b_v4 = *pb_v33;
    u_v5 = (&DAT_143e44b00)[CONCAT11(b_v2,b_v4)];
    *pu_v18 = (&DAT_143db4ac0)[CONCAT11(b_v3,b_v2)];
    pu_v19 = pu_v18 + 3;
    pb_v16 = pb_v15 + 1;
    pu_v18[1] = *(cri_u1 *)
                  ((longlong)&DAT_143dc4b00 + ((ulonglong)b_v3 * 0x400 + (ulonglong)u_v5) * 2 + 1)
    ;
    pu_v18[2] = *(cri_u1 *)
                  ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v3,b_v4) * 4 + 2);
    if (u_v36 == 0) {
      b_v3 = *pb_v16;
      u_v5 = (&DAT_143e44b00)[CONCAT11(b_v2,b_v4)];
      pb_v16 = pb_v15 + 2;
      pu_v19 = pu_v18 + 6;
      pu_v18[3] = (&DAT_143db4ac0)[CONCAT11(b_v3,b_v2)];
      pu_v18[4] = *(cri_u1 *)
                    ((longlong)&DAT_143dc4b00 +
                    ((ulonglong)b_v3 * 0x400 + (ulonglong)u_v5) * 2 + 1);
      pu_v18[5] = *(cri_u1 *)
                    ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v3,b_v4) * 4 + 2);
    }
    pb_v15 = pb_v16 + u_v38;
    l_v25 = (ulonglong)u_v8 + 1;
    pb_v12 = pb_v12 + l_v25;
    pb_v33 = pb_v33 + l_v25;
    pu_v18 = pu_v19 + u_v29;
    local_res20 = local_res20 + 1;
  }
  i_v11 = *(int *)(arg2 + 2);
  loc_98 = (byte *)arg1[1];
  loc_90 = (byte *)arg1[2];
  pu_v19 = pu_v18 + i_v11;
  i_v7 = *(int *)(arg1 + 3);
  pu_v28 = pu_v18 + i_v11 * 2;
  pb_v12 = pb_v15 + i_v7;
  pu_v31 = pu_v18 + i_v11 * 3;
  i_v11 = *(int *)((longlong)arg1 + 0x1c);
  loc_c8 = loc_98 + i_v11;
  loc_b8 = pb_v15 + i_v7 * 2;
  loc_b0 = pb_v15 + i_v7 * 3;
  i_v7 = *(int *)(arg1 + 4);
  loc_a0 = loc_98 + i_v11 * 2;
  loc_d8 = loc_98 + i_v11 * 3;
  loc_e8 = loc_90 + i_v7;
  loc_f0 = loc_90 + i_v7 * 2;
  i_v11 = local_res20 + 3;
  loc_e0 = loc_90 + i_v7 * 3;
  if (i_v11 < *(int *)((longlong)arg2 + 0xc)) {
    l_v25 = (ulonglong)(i_v6 * 2 - u_v27) + 1;
    do {
      if (u_v27 - 1 != 0) {
        loc_60 = (ulonglong)(u_v27 - 1);
        pu_v21 = pu_v19;
        pb_v33 = pb_v15;
        pu_v13 = pu_v18;
        pb_v16 = pb_v12;
        loc_c0 = pu_v28;
        loc_88 = pu_v31;
        do {
          b_v2 = *pb_v33;
          l_v26 = (ulonglong)b_v2 * 0x100;
          u_v30 = (int)((uint)*loc_98 + (uint)*loc_98 * 4 + 4 +
                        (uint)*loc_a0 + (uint)*loc_a0 * 2) >> 3;
          pb_v15 = pb_v33 + 2;
          u_v23 = (int)((uint)*loc_f0 + (uint)*loc_f0 * 2 + 4 +
                        (uint)*loc_90 + (uint)*loc_90 * 4) >> 3;
          u_v5 = (&DAT_143e44b00)[(ulonglong)u_v30 * 0x100 + (ulonglong)u_v23];
          pb_v39 = loc_98 + 1;
          *pu_v13 = (&DAT_143db4ac0)[l_v26 + (ulonglong)u_v30];
          pu_v13[1] = *(cri_u1 *)
                        ((longlong)&DAT_143dc4b00 +
                        ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
          pb_v14 = loc_a0 + 1;
          pu_v13[2] = *(cri_u1 *)
                        ((longlong)&DAT_143d74a80 + (l_v26 + (ulonglong)u_v23) * 4 + 2);
          b_v2 = pb_v33[1];
          pb_v37 = loc_f0 + 1;
          u_v30 = ((int)((uint)*pb_v39 + (uint)*pb_v39 * 4 + 4 +
                         (uint)*pb_v14 + (uint)*pb_v14 * 2) >> 3) + 1 + u_v30 >> 1;
          pb_v35 = loc_90 + 1;
          u_v34 = (ulonglong)
                   (((int)((uint)loc_90[1] + (uint)loc_90[1] * 4 + 4 +
                          (uint)*pb_v37 + (uint)*pb_v37 * 2) >> 3) + 1 + u_v23 >> 1);
          l_v26 = (ulonglong)b_v2 * 0x100;
          u_v5 = (&DAT_143e44b00)[(ulonglong)u_v30 * 0x100 + u_v34];
          pu_v18 = pu_v13 + 6;
          pu_v13[3] = (&DAT_143db4ac0)[l_v26 + (ulonglong)u_v30];
          pu_v13[4] = *(cri_u1 *)
                        ((longlong)&DAT_143dc4b00 +
                        ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
          pu_v13[5] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (l_v26 + u_v34) * 4 + 2);
          b_v2 = *pb_v16;
          l_v26 = (ulonglong)b_v2 * 0x100;
          pb_v12 = pb_v16 + 2;
          u_v23 = (int)((uint)*loc_c8 * 7 + 4 + (uint)*loc_d8) >> 3;
          u_v30 = (int)((uint)*loc_e8 * 7 + 4 + (uint)*loc_e0) >> 3;
          u_v5 = (&DAT_143e44b00)[(ulonglong)u_v23 * 0x100 + (ulonglong)u_v30];
          *pu_v21 = (&DAT_143db4ac0)[l_v26 + (ulonglong)u_v23];
          pu_v21[1] = *(cri_u1 *)
                        ((longlong)&DAT_143dc4b00 +
                        ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
          pu_v21[2] = *(cri_u1 *)
                        ((longlong)&DAT_143d74a80 + (l_v26 + (ulonglong)u_v30) * 4 + 2);
          b_v2 = pb_v16[1];
          pb_v32 = loc_c8 + 1;
          pb_v1 = loc_d8 + 1;
          u_v23 = ((int)((uint)loc_c8[1] * 7 + 4 + (uint)loc_d8[1]) >> 3) + 1 + u_v23 >> 1;
          pb_v20 = loc_e8 + 1;
          l_v26 = (ulonglong)b_v2 * 0x100;
          u_v34 = (ulonglong)
                   (((int)((uint)loc_e8[1] * 7 + 4 + (uint)loc_e0[1]) >> 3) + 1 + u_v30 >> 1);
          pb_v17 = loc_e0 + 1;
          u_v5 = (&DAT_143e44b00)[(ulonglong)u_v23 * 0x100 + u_v34];
          pu_v19 = pu_v21 + 6;
          pu_v21[3] = (&DAT_143db4ac0)[l_v26 + (ulonglong)u_v23];
          pu_v21[4] = *(cri_u1 *)
                        ((longlong)&DAT_143dc4b00 +
                        ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
          pu_v21[5] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (l_v26 + u_v34) * 4 + 2);
          b_v2 = *loc_b8;
          l_v26 = (ulonglong)b_v2 * 0x100;
          u_v23 = (int)((uint)*loc_a0 * 7 + 4 + (uint)*loc_98) >> 3;
          u_v30 = (int)((uint)*loc_f0 * 7 + 4 + (uint)*loc_90) >> 3;
          u_v5 = (&DAT_143e44b00)[(ulonglong)u_v23 * 0x100 + (ulonglong)u_v30];
          *loc_c0 = (&DAT_143db4ac0)[l_v26 + (ulonglong)u_v23];
          loc_c0[1] = *(cri_u1 *)
                         ((longlong)&DAT_143dc4b00 +
                         ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
          loc_c0[2] = *(cri_u1 *)
                         ((longlong)&DAT_143d74a80 + (l_v26 + (ulonglong)u_v30) * 4 + 2);
          b_v2 = loc_b8[1];
          loc_b8 = loc_b8 + 2;
          l_v26 = (ulonglong)b_v2 * 0x100;
          u_v23 = ((int)((uint)*pb_v14 * 7 + 4 + (uint)*pb_v39) >> 3) + 1 + u_v23 >> 1;
          u_v34 = (ulonglong)
                   (((int)((uint)*pb_v37 * 7 + 4 + (uint)*pb_v35) >> 3) + 1 + u_v30 >> 1);
          u_v5 = (&DAT_143e44b00)[(ulonglong)u_v23 * 0x100 + u_v34];
          pu_v28 = loc_c0 + 6;
          loc_c0[3] = (&DAT_143db4ac0)[l_v26 + (ulonglong)u_v23];
          loc_c0[4] = *(cri_u1 *)
                         ((longlong)&DAT_143dc4b00 +
                         ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
          loc_c0[5] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (l_v26 + u_v34) * 4 + 2);
          b_v2 = *loc_b0;
          l_v26 = (ulonglong)b_v2 * 0x100;
          u_v30 = (int)((uint)*loc_d8 + (uint)*loc_d8 * 4 + 4 +
                        (uint)*loc_c8 + (uint)*loc_c8 * 2) >> 3;
          u_v23 = (int)((uint)*loc_e8 + (uint)*loc_e8 * 2 + 4 +
                        (uint)*loc_e0 + (uint)*loc_e0 * 4) >> 3;
          u_v5 = (&DAT_143e44b00)[(ulonglong)u_v30 * 0x100 + (ulonglong)u_v23];
          *loc_88 = (&DAT_143db4ac0)[l_v26 + (ulonglong)u_v30];
          loc_88[1] = *(cri_u1 *)
                         ((longlong)&DAT_143dc4b00 +
                         ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
          loc_88[2] = *(cri_u1 *)
                         ((longlong)&DAT_143d74a80 + (l_v26 + (ulonglong)u_v23) * 4 + 2);
          b_v2 = loc_b0[1];
          loc_b0 = loc_b0 + 2;
          u_v30 = ((int)((uint)*pb_v32 + (uint)*pb_v32 * 2 + 4 +
                         (uint)*pb_v1 + (uint)*pb_v1 * 4) >> 3) + 1 + u_v30 >> 1;
          u_v34 = (ulonglong)
                   (((int)((uint)*pb_v17 + (uint)*pb_v17 * 4 + 4 +
                          (uint)*pb_v20 + (uint)*pb_v20 * 2) >> 3) + 1 + u_v23 >> 1);
          l_v26 = (ulonglong)b_v2 * 0x100;
          u_v5 = (&DAT_143e44b00)[(ulonglong)u_v30 * 0x100 + u_v34];
          pu_v31 = loc_88 + 6;
          loc_88[3] = (&DAT_143db4ac0)[l_v26 + (ulonglong)u_v30];
          loc_88[4] = *(cri_u1 *)
                         ((longlong)&DAT_143dc4b00 +
                         ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
          loc_88[5] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (l_v26 + u_v34) * 4 + 2);
          loc_60 = loc_60 - 1;
          pu_v21 = pu_v19;
          pb_v33 = pb_v15;
          pu_v13 = pu_v18;
          pb_v16 = pb_v12;
          loc_f0 = pb_v37;
          loc_e8 = pb_v20;
          loc_e0 = pb_v17;
          loc_d8 = pb_v1;
          loc_c8 = pb_v32;
          loc_c0 = pu_v28;
          loc_a0 = pb_v14;
          loc_98 = pb_v39;
          loc_90 = pb_v35;
          loc_88 = pu_v31;
        } while (loc_60 != 0);
      }
      b_v2 = *pb_v15;
      pu_v21 = pu_v18 + 3;
      pb_v33 = pb_v15 + 1;
      u_v23 = (int)((uint)*loc_98 + (uint)*loc_98 * 4 + 4 +
                    (uint)*loc_a0 + (uint)*loc_a0 * 2) >> 3;
      u_v34 = (ulonglong)
               (uint)((int)((uint)*loc_f0 + (uint)*loc_f0 * 2 + 4 +
                           (uint)*loc_90 + (uint)*loc_90 * 4) >> 3);
      l_v26 = (ulonglong)u_v23 * 0x100 + u_v34;
      l_v24 = (ulonglong)b_v2 * 0x100;
      u_v5 = (&DAT_143e44b00)[l_v26];
      *pu_v18 = (&DAT_143db4ac0)[l_v24 + (ulonglong)u_v23];
      pu_v18[1] = *(cri_u1 *)
                    ((longlong)&DAT_143dc4b00 +
                    ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
      pu_v18[2] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (u_v34 + l_v24) * 4 + 2);
      if (u_v36 == 0) {
        b_v2 = *pb_v33;
        u_v5 = (&DAT_143e44b00)[l_v26];
        l_v26 = (ulonglong)b_v2 * 0x100;
        pb_v33 = pb_v15 + 2;
        *pu_v21 = (&DAT_143db4ac0)[l_v26 + (ulonglong)u_v23];
        pu_v18[4] = *(cri_u1 *)
                      ((longlong)&DAT_143dc4b00 +
                      ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
        pu_v21 = pu_v18 + 6;
        pu_v18[5] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (u_v34 + l_v26) * 4 + 2);
      }
      b_v2 = *pb_v12;
      pu_v13 = pu_v19 + 3;
      pb_v16 = pb_v12 + 1;
      u_v34 = (ulonglong)(uint)((int)((uint)*loc_c8 * 7 + 4 + (uint)*loc_d8) >> 3);
      u_v10 = (ulonglong)(uint)((int)((uint)*loc_e8 * 7 + 4 + (uint)*loc_e0) >> 3);
      l_v26 = u_v34 * 0x100 + u_v10;
      l_v24 = (ulonglong)b_v2 * 0x100;
      u_v5 = (&DAT_143e44b00)[l_v26];
      *pu_v19 = (&DAT_143db4ac0)[l_v24 + u_v34];
      pu_v19[1] = *(cri_u1 *)
                    ((longlong)&DAT_143dc4b00 +
                    ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
      pu_v19[2] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (u_v10 + l_v24) * 4 + 2);
      if (u_v36 == 0) {
        b_v2 = *pb_v16;
        u_v5 = (&DAT_143e44b00)[l_v26];
        l_v26 = (ulonglong)b_v2 * 0x100;
        pb_v16 = pb_v12 + 2;
        *pu_v13 = (&DAT_143db4ac0)[l_v26 + u_v34];
        pu_v19[4] = *(cri_u1 *)
                      ((longlong)&DAT_143dc4b00 +
                      ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
        pu_v13 = pu_v19 + 6;
        pu_v19[5] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (u_v10 + l_v26) * 4 + 2);
      }
      b_v2 = *loc_b8;
      pu_v18 = pu_v28 + 3;
      pb_v15 = loc_b8 + 1;
      u_v34 = (ulonglong)(uint)((int)((uint)*loc_a0 * 7 + 4 + (uint)*loc_98) >> 3);
      u_v10 = (ulonglong)(uint)((int)((uint)*loc_f0 * 7 + 4 + (uint)*loc_90) >> 3);
      l_v26 = u_v34 * 0x100 + u_v10;
      l_v24 = (ulonglong)b_v2 * 0x100;
      u_v5 = (&DAT_143e44b00)[l_v26];
      *pu_v28 = (&DAT_143db4ac0)[l_v24 + u_v34];
      pu_v28[1] = *(cri_u1 *)
                    ((longlong)&DAT_143dc4b00 +
                    ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
      pu_v28[2] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (u_v10 + l_v24) * 4 + 2);
      if (u_v36 == 0) {
        b_v2 = *pb_v15;
        u_v5 = (&DAT_143e44b00)[l_v26];
        l_v26 = (ulonglong)b_v2 * 0x100;
        pb_v15 = loc_b8 + 2;
        *pu_v18 = (&DAT_143db4ac0)[l_v26 + u_v34];
        pu_v28[4] = *(cri_u1 *)
                      ((longlong)&DAT_143dc4b00 +
                      ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
        pu_v18 = pu_v28 + 6;
        pu_v28[5] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (u_v10 + l_v26) * 4 + 2);
      }
      b_v2 = *loc_b0;
      pu_v19 = pu_v31 + 3;
      pb_v12 = loc_b0 + 1;
      u_v23 = (int)((uint)*loc_d8 + (uint)*loc_d8 * 4 + 4 +
                    (uint)*loc_c8 + (uint)*loc_c8 * 2) >> 3;
      u_v34 = (ulonglong)
               (uint)((int)((uint)*loc_e8 + (uint)*loc_e8 * 2 + 4 +
                           (uint)*loc_e0 + (uint)*loc_e0 * 4) >> 3);
      l_v26 = (ulonglong)u_v23 * 0x100 + u_v34;
      l_v24 = (ulonglong)b_v2 * 0x100;
      u_v5 = (&DAT_143e44b00)[l_v26];
      *pu_v31 = (&DAT_143db4ac0)[l_v24 + (ulonglong)u_v23];
      pu_v31[1] = *(cri_u1 *)
                    ((longlong)&DAT_143dc4b00 +
                    ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
      pu_v31[2] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (u_v34 + l_v24) * 4 + 2);
      if (u_v36 == 0) {
        b_v2 = *pb_v12;
        u_v5 = (&DAT_143e44b00)[l_v26];
        l_v26 = (ulonglong)b_v2 * 0x100;
        pb_v12 = loc_b0 + 2;
        *pu_v19 = (&DAT_143db4ac0)[l_v26 + (ulonglong)u_v23];
        pu_v31[4] = *(cri_u1 *)
                      ((longlong)&DAT_143dc4b00 +
                      ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
        pu_v19 = pu_v31 + 6;
        pu_v31[5] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (u_v34 + l_v26) * 4 + 2);
      }
      loc_b8 = pb_v15 + u_v22;
      loc_b0 = pb_v12 + u_v22;
      pb_v15 = pb_v33 + u_v22;
      pb_v12 = pb_v16 + u_v22;
      loc_c8 = loc_c8 + l_v25;
      loc_d8 = loc_d8 + l_v25;
      loc_e8 = loc_e8 + l_v25;
      loc_f0 = loc_f0 + l_v25;
      loc_e0 = loc_e0 + l_v25;
      loc_98 = loc_98 + l_v25;
      loc_a0 = loc_a0 + l_v25;
      loc_90 = loc_90 + l_v25;
      pu_v28 = pu_v18 + u_v9;
      pu_v31 = pu_v19 + u_v9;
      i_v11 = i_v11 + 4;
      pu_v18 = pu_v21 + u_v9;
      pu_v19 = pu_v13 + u_v9;
      local_res20 = local_res20 + 4;
    } while (i_v11 < *(int *)((longlong)arg2 + 0xc));
  }
  if (local_res20 < *(int *)((longlong)arg2 + 0xc)) {
    l_v25 = (ulonglong)u_v8 + 1;
    do {
      if (u_v27 - 1 != 0) {
        u_v34 = (ulonglong)(u_v27 - 1);
        pb_v12 = pb_v15;
        pu_v19 = pu_v18;
        pb_v33 = loc_90;
        pb_v16 = loc_98;
        do {
          b_v2 = *pb_v33;
          b_v3 = *pb_v12;
          u_v5 = (&DAT_143e44b00)[CONCAT11(*pb_v16,b_v2)];
          pu_v18 = pu_v19 + 6;
          *pu_v19 = (&DAT_143db4ac0)[CONCAT11(b_v3,*pb_v16)];
          pb_v15 = pb_v12 + 2;
          pu_v19[1] = *(cri_u1 *)
                        ((longlong)&DAT_143dc4b00 +
                        ((ulonglong)b_v3 * 0x400 + (ulonglong)u_v5) * 2 + 1);
          loc_98 = pb_v16 + 1;
          loc_90 = pb_v33 + 1;
          pu_v19[2] = *(cri_u1 *)
                        ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v3,b_v2) * 4 + 2);
          b_v2 = pb_v12[1];
          u_v8 = (int)(*loc_98 + 1 + (uint)*pb_v16) >> 1;
          u_v10 = (ulonglong)(uint)((int)(*pb_v33 + 1 + (uint)*loc_90) >> 1);
          l_v26 = (ulonglong)b_v2 * 0x100;
          u_v5 = (&DAT_143e44b00)[(ulonglong)u_v8 * 0x100 + u_v10];
          u_v34 = u_v34 - 1;
          pu_v19[3] = (&DAT_143db4ac0)[l_v26 + (ulonglong)u_v8];
          pu_v19[4] = *(cri_u1 *)
                        ((longlong)&DAT_143dc4b00 +
                        ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v5) * 2 + 1);
          pu_v19[5] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (l_v26 + u_v10) * 4 + 2);
          pb_v12 = pb_v15;
          pu_v19 = pu_v18;
          pb_v33 = loc_90;
          pb_v16 = loc_98;
        } while (u_v34 != 0);
      }
      b_v2 = *loc_98;
      b_v3 = *pb_v15;
      b_v4 = *loc_90;
      u_v5 = (&DAT_143e44b00)[CONCAT11(b_v2,b_v4)];
      *pu_v18 = (&DAT_143db4ac0)[CONCAT11(b_v3,b_v2)];
      pu_v19 = pu_v18 + 3;
      pb_v12 = pb_v15 + 1;
      pu_v18[1] = *(cri_u1 *)
                    ((longlong)&DAT_143dc4b00 +
                    ((ulonglong)b_v3 * 0x400 + (ulonglong)u_v5) * 2 + 1);
      pu_v18[2] = *(cri_u1 *)
                    ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v3,b_v4) * 4 + 2);
      if (u_v36 == 0) {
        b_v3 = *pb_v12;
        u_v5 = (&DAT_143e44b00)[CONCAT11(b_v2,b_v4)];
        pb_v12 = pb_v15 + 2;
        pu_v19 = pu_v18 + 6;
        pu_v18[3] = (&DAT_143db4ac0)[CONCAT11(b_v3,b_v2)];
        pu_v18[4] = *(cri_u1 *)
                      ((longlong)&DAT_143dc4b00 +
                      ((ulonglong)b_v3 * 0x400 + (ulonglong)u_v5) * 2 + 1);
        pu_v18[5] = *(cri_u1 *)
                      ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v3,b_v4) * 4 + 2);
      }
      local_res20 = local_res20 + 1;
      loc_98 = loc_98 + l_v25;
      pb_v15 = pb_v12 + u_v38;
      loc_90 = loc_90 + l_v25;
      pu_v18 = pu_v19 + u_v29;
    } while (local_res20 < *(int *)((longlong)arg2 + 0xc));
  }
  return;
}

// MS2-FUNCTIONAL: CRI vendor cri_code (VS2008 build). 27 bytes short; the body is cft_c_Ycc420plnToArgb8888Prg1smp's
// (sfr_cri_07) with the odd pixel's chroma averaged with the next sample. Left is register choice and the exe's
// spills of the row strides.
// @0x140061080
void cft_c_Ycc420plnToArgb8888Prg(cri_u8 *arg1, longlong *arg2)
{
#define CFT06_ARGB(y, u, v) ((uint)(&DAT_143dc4b00)[(y) * 0x400 + (&DAT_143e44b00)[((u) << 8) + (v)]] | (&DAT_143d74a80)[(y) << 8 | (v)] | (uint)(&DAT_143db4ac0)[(y) << 8 | (u)] | 0xff000000)
  int pitch, row;
  uint w, odd, cw, n, yskip, dskip, i;
  longlong cskip;
  cri_u1 *py0, *py1, *pu, *pv;
  uint *pd0, *pd1;
  cri_u8 y, u, v;

  CFTCOM_SetCftFunctionName("cft_c_Ycc420plnToArgb8888Prg");
  pitch = (int)arg2[2];
  pd0 = (uint *)arg2[0];
  py0 = (cri_u1 *)arg1[0];
  pu = (cri_u1 *)arg1[1];
  pv = (cri_u1 *)arg1[2];
  py1 = py0 + *(int *)(arg1 + 3);
  w = *(uint *)(arg2 + 1);
  pd1 = pd0 + pitch / 4;
  odd = w & 1;
  yskip = *(int *)(arg1 + 3) * 2 - w;
  cw = (odd + w) >> 1;
  n = cw - 1;
  if (1 < *(int *)((char *)arg2 + 0xc)) {
    cskip = (longlong)(*(int *)((char *)arg1 + 0x1c) - cw) + 1;
    dskip = (pitch - w * 2) * 2;
    row = 1;
    do {
    for (i = n; i != 0; i--) {
      u = *pu;
      v = *pv;
      y = py0[0];
      pd0[0] = CFT06_ARGB(y, u, v);
      y = py1[0];
      pd1[0] = CFT06_ARGB(y, u, v);
      u = (pu[1] + 1 + pu[0]) >> 1;
      v = (pv[0] + 1 + pv[1]) >> 1;
      y = py0[1];
      pd0[1] = CFT06_ARGB(y, u, v);
      y = py1[1];
      pd1[1] = CFT06_ARGB(y, u, v);
      pu++;
      pv++;
      py0 += 2;
      py1 += 2;
      pd0 += 2;
      pd1 += 2;
    }
    u = *pu;
    v = *pv;
    y = *py0++;
    *pd0++ = CFT06_ARGB(y, u, v);
    y = *py1++;
    *pd1++ = CFT06_ARGB(y, u, v);
    if (odd == 0) {
      y = *py0++;
      *pd0++ = CFT06_ARGB(y, u, v);
      y = *py1++;
      *pd1++ = CFT06_ARGB(y, u, v);
    }
    py0 += yskip;
    py1 += yskip;
    row += 2;
    pu += cskip;
    pv += cskip;
    pd0 += dskip >> 2;
    pd1 += dskip >> 2;
    } while (row < *(int *)((char *)arg2 + 0xc));
  }
  if (*(cri_u1 *)((char *)arg2 + 0xc) & 1) {
    for (i = n; i != 0; i--) {
      y = py0[0];
      pd0[0] = CFT06_ARGB(y, *pu, *pv);
      u = (pu[1] + 1 + pu[0]) >> 1;
      v = (pv[0] + 1 + pv[1]) >> 1;
      y = py0[1];
      pd0[1] = CFT06_ARGB(y, u, v);
      pu++;
      pv++;
      py0 += 2;
      pd0 += 2;
    }
    u = *pu;
    v = *pv;
    y = *py0;
    pd0[0] = CFT06_ARGB(y, u, v);
    if (odd == 0) {
      y = py0[1];
      pd0[1] = CFT06_ARGB(y, u, v);
    }
  }
#undef CFT06_ARGB
}

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x1400616c0
void cft_c_Ycc420plnToRgb888Prg(cri_u8 *arg1, cri_u8 *arg2)
{
  byte b_v1;
  byte b_v2;
  byte b_v3;
  ushort u_v4;
  ushort u_v5;
  longlong l_v6;
  uint u_v7;
  uint u_v8;
  cri_u1 *pu_v9;
  cri_u1 *pu_v10;
  cri_u1 *pu_v11;
  cri_u1 *pu_v12;
  ulonglong u_v13;
  uint u_v14;
  longlong l_v15;
  uint u_v16;
  longlong l_v17;
  uint u_v18;
  ulonglong u_v19;
  byte *pb_v20;
  byte *pb_v21;
  byte *pb_v22;
  byte *pb_v23;
  byte *pb_v24;
  byte *pb_v25;
  byte *pb_v26;
  int local_res8;
  ulonglong loc_58;
  
  CFTCOM_SetCftFunctionName("cft_c_Ycc420plnToRgb888Prg");
  u_v8 = *(uint *)(arg2 + 1);
  pb_v21 = (byte *)*arg1;
  pu_v12 = (cri_u1 *)*arg2;
  pb_v24 = (byte *)arg1[1];
  pb_v26 = (byte *)arg1[2];
  pb_v23 = pb_v21 + *(int *)(arg1 + 3);
  pu_v10 = pu_v12 + *(int *)(arg2 + 2);
  u_v7 = u_v8 & 1;
  u_v18 = u_v7 + u_v8 >> 1;
  u_v16 = *(int *)(arg2 + 2) * 2 + u_v8 * -3;
  u_v8 = *(int *)(arg1 + 3) * 2 - u_v8;
  if (1 < *(int *)((longlong)arg2 + 0xc)) {
    l_v6 = (ulonglong)(*(int *)((longlong)arg1 + 0x1c) - u_v18) + 1;
    local_res8 = 1;
    do {
      loc_58 = (ulonglong)(u_v18 - 1);
      pu_v9 = pu_v10;
      pu_v11 = pu_v12;
      pb_v20 = pb_v21;
      pb_v22 = pb_v23;
      pb_v25 = pb_v24;
      if (u_v18 - 1 != 0) {
        do {
          b_v1 = *pb_v24;
          b_v2 = *pb_v21;
          b_v3 = *pb_v26;
          pb_v25 = pb_v24 + 1;
          u_v4 = (&DAT_143e44b00)[CONCAT11(b_v1,b_v3)];
          *pu_v12 = (&DAT_143db4ac0)[CONCAT11(b_v2,b_v1)];
          pb_v20 = pb_v21 + 2;
          pu_v11 = pu_v12 + 6;
          pb_v22 = pb_v23 + 2;
          pu_v12[1] = *(cri_u1 *)
                        ((longlong)&DAT_143dc4b00 +
                        ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v4) * 2 + 1);
          pu_v12[2] = *(cri_u1 *)
                        ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v2,b_v3) * 4 + 2);
          u_v4 = (&DAT_143e44b00)[CONCAT11(b_v1,b_v3)];
          b_v2 = *pb_v23;
          *pu_v10 = (&DAT_143db4ac0)[CONCAT11(b_v2,b_v1)];
          pu_v10[1] = *(cri_u1 *)
                        ((longlong)&DAT_143dc4b00 +
                        ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v4) * 2 + 1);
          pu_v10[2] = *(cri_u1 *)
                        ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v2,b_v3) * 4 + 2);
          b_v1 = pb_v21[1];
          u_v14 = (int)(*pb_v24 + 1 + (uint)*pb_v25) >> 1;
          l_v15 = (ulonglong)b_v1 * 0x100;
          u_v13 = (ulonglong)(uint)((int)(*pb_v26 + 1 + (uint)pb_v26[1]) >> 1);
          l_v17 = (ulonglong)u_v14 * 0x100 + u_v13;
          u_v4 = (&DAT_143e44b00)[l_v17];
          pu_v12[3] = (&DAT_143db4ac0)[l_v15 + (ulonglong)u_v14];
          pu_v12[4] = *(cri_u1 *)
                        ((longlong)&DAT_143dc4b00 +
                        ((ulonglong)b_v1 * 0x400 + (ulonglong)u_v4) * 2 + 1);
          pu_v12[5] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (l_v15 + u_v13) * 4 + 2);
          b_v1 = pb_v23[1];
          u_v4 = (&DAT_143e44b00)[l_v17];
          l_v15 = (ulonglong)b_v1 * 0x100;
          pu_v10[3] = (&DAT_143db4ac0)[l_v15 + (ulonglong)u_v14];
          pu_v10[4] = *(cri_u1 *)
                        ((longlong)&DAT_143dc4b00 +
                        ((ulonglong)b_v1 * 0x400 + (ulonglong)u_v4) * 2 + 1);
          pu_v9 = pu_v10 + 6;
          pb_v26 = pb_v26 + 1;
          loc_58 = loc_58 - 1;
          pu_v10[5] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (l_v15 + u_v13) * 4 + 2);
          pu_v10 = pu_v9;
          pu_v12 = pu_v11;
          pb_v21 = pb_v20;
          pb_v23 = pb_v22;
          pb_v24 = pb_v25;
        } while (loc_58 != 0);
      }
      b_v1 = *pb_v25;
      b_v2 = *pb_v26;
      b_v3 = *pb_v20;
      u_v5 = CONCAT11(b_v1,b_v2);
      u_v4 = (&DAT_143e44b00)[u_v5];
      *pu_v11 = (&DAT_143db4ac0)[CONCAT11(b_v3,b_v1)];
      pu_v11[1] = *(cri_u1 *)
                    ((longlong)&DAT_143dc4b00 +
                    ((ulonglong)b_v3 * 0x400 + (ulonglong)u_v4) * 2 + 1);
      pu_v10 = pu_v9 + 3;
      pb_v21 = pb_v20 + 1;
      pu_v12 = pu_v11 + 3;
      pu_v11[2] = *(cri_u1 *)
                    ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v3,b_v2) * 4 + 2);
      b_v3 = *pb_v22;
      u_v4 = (&DAT_143e44b00)[u_v5];
      pb_v23 = pb_v22 + 1;
      *pu_v9 = (&DAT_143db4ac0)[CONCAT11(b_v3,b_v1)];
      pu_v9[1] = *(cri_u1 *)
                   ((longlong)&DAT_143dc4b00 + ((ulonglong)b_v3 * 0x400 + (ulonglong)u_v4) * 2 + 1
                   );
      pu_v9[2] = *(cri_u1 *)
                   ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v3,b_v2) * 4 + 2);
      if (u_v7 == 0) {
        b_v3 = *pb_v21;
        u_v4 = (&DAT_143e44b00)[u_v5];
        pb_v21 = pb_v20 + 2;
        pu_v12 = pu_v11 + 6;
        pb_v23 = pb_v22 + 2;
        pu_v11[3] = (&DAT_143db4ac0)[CONCAT11(b_v3,b_v1)];
        pu_v11[4] = *(cri_u1 *)
                      ((longlong)&DAT_143dc4b00 +
                      ((ulonglong)b_v3 * 0x400 + (ulonglong)u_v4) * 2 + 1);
        pu_v11[5] = *(cri_u1 *)
                      ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v3,b_v2) * 4 + 2);
        b_v3 = pb_v22[1];
        u_v4 = (&DAT_143e44b00)[u_v5];
        pu_v10 = pu_v9 + 6;
        pu_v9[3] = (&DAT_143db4ac0)[CONCAT11(b_v3,b_v1)];
        pu_v9[4] = *(cri_u1 *)
                     ((longlong)&DAT_143dc4b00 +
                     ((ulonglong)b_v3 * 0x400 + (ulonglong)u_v4) * 2 + 1);
        pu_v9[5] = *(cri_u1 *)
                     ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v3,b_v2) * 4 + 2);
      }
      local_res8 = local_res8 + 2;
      pb_v21 = pb_v21 + u_v8;
      pb_v23 = pb_v23 + u_v8;
      pu_v12 = pu_v12 + u_v16;
      pu_v10 = pu_v10 + u_v16;
      pb_v24 = pb_v25 + l_v6;
      pb_v26 = pb_v26 + l_v6;
    } while (local_res8 < *(int *)((longlong)arg2 + 0xc));
  }
  if ((*(byte *)((longlong)arg2 + 0xc) & 1) != 0) {
    if (u_v18 - 1 != 0) {
      u_v13 = (ulonglong)(u_v18 - 1);
      pu_v10 = pu_v12;
      pb_v23 = pb_v21;
      pb_v25 = pb_v24;
      pb_v20 = pb_v26;
      do {
        b_v1 = *pb_v20;
        b_v2 = *pb_v23;
        u_v4 = (&DAT_143e44b00)[CONCAT11(*pb_v25,b_v1)];
        pu_v12 = pu_v10 + 6;
        *pu_v10 = (&DAT_143db4ac0)[CONCAT11(b_v2,*pb_v25)];
        pb_v21 = pb_v23 + 2;
        pu_v10[1] = *(cri_u1 *)
                      ((longlong)&DAT_143dc4b00 +
                      ((ulonglong)b_v2 * 0x400 + (ulonglong)u_v4) * 2 + 1);
        pb_v24 = pb_v25 + 1;
        pb_v26 = pb_v20 + 1;
        pu_v10[2] = *(cri_u1 *)
                      ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v2,b_v1) * 4 + 2);
        b_v1 = pb_v23[1];
        u_v8 = (int)(*pb_v25 + 1 + (uint)*pb_v24) >> 1;
        u_v19 = (ulonglong)(uint)((int)(*pb_v20 + 1 + (uint)*pb_v26) >> 1);
        l_v6 = (ulonglong)b_v1 * 0x100;
        u_v4 = (&DAT_143e44b00)[(ulonglong)u_v8 * 0x100 + u_v19];
        u_v13 = u_v13 - 1;
        pu_v10[3] = (&DAT_143db4ac0)[l_v6 + (ulonglong)u_v8];
        pu_v10[4] = *(cri_u1 *)
                      ((longlong)&DAT_143dc4b00 +
                      ((ulonglong)b_v1 * 0x400 + (ulonglong)u_v4) * 2 + 1);
        pu_v10[5] = *(cri_u1 *)((longlong)&DAT_143d74a80 + (l_v6 + u_v19) * 4 + 2);
        pu_v10 = pu_v12;
        pb_v23 = pb_v21;
        pb_v25 = pb_v24;
        pb_v20 = pb_v26;
      } while (u_v13 != 0);
    }
    b_v1 = *pb_v24;
    b_v2 = *pb_v26;
    b_v3 = *pb_v21;
    u_v4 = (&DAT_143e44b00)[CONCAT11(b_v1,b_v2)];
    *pu_v12 = (&DAT_143db4ac0)[CONCAT11(b_v3,b_v1)];
    pu_v12[1] = *(cri_u1 *)
                  ((longlong)&DAT_143dc4b00 + ((ulonglong)b_v3 * 0x400 + (ulonglong)u_v4) * 2 + 1)
    ;
    pu_v12[2] = *(cri_u1 *)
                  ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v3,b_v2) * 4 + 2);
    if (u_v7 == 0) {
      b_v3 = pb_v21[1];
      u_v4 = (&DAT_143e44b00)[CONCAT11(b_v1,b_v2)];
      pu_v12[3] = (&DAT_143db4ac0)[CONCAT11(b_v3,b_v1)];
      pu_v12[4] = *(cri_u1 *)
                    ((longlong)&DAT_143dc4b00 +
                    ((ulonglong)b_v3 * 0x400 + (ulonglong)u_v4) * 2 + 1);
      pu_v12[5] = *(cri_u1 *)
                    ((longlong)&DAT_143d74a80 + (ulonglong)CONCAT11(b_v3,b_v2) * 4 + 2);
    }
  }
  return;
}

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs). The 4-row loop is written as plain pointer steps with 5a+3b+4 and 7a+b+4 filters; left: our cl folds (x >> 3) << 16 of the non-negative sums into shl+and where the exe keeps sar+shl, and register choice.
// @0x140061ce0
void cft_c_Ycc420plnToYcc422pix2Int2smp(cri_u8 *arg1, longlong *arg2)
{
  byte b_v4;
  byte b_v5;
  byte b_v6;
  int i_v7;
  longlong l_v8;
  uint u_v9;
  uint u_v10;
  uint u_v11;
  int i_v12;
  uint *pu_v14;
  uint *pu_v16;
  uint u_v17;
  int i_v18;
  uint u_v20;
  byte *pb_v21;
  byte *pb_v22;
  uint *pu_v23;
  uint u_v24;
  ulonglong u_v25;
  byte *pb_v26;
  byte *pb_v27;
  byte *pb_v28;
  uint u_v30;
  uint u_v33;
  uint *pu_v35;
  byte *loc_d8;
  byte *loc_d0;
  byte *loc_c8;
  byte *loc_c0;
  byte *loc_b8;
  byte *loc_b0;
  byte *loc_80;
  ulonglong loc_78;
  
  CFTCOM_SetCftFunctionName("cft_c_Ycc420plnToYcc422pix2Int2smp");
  l_v8 = arg2[2];
  pb_v28 = (byte *)*arg1;
  pb_v26 = (byte *)arg1[1];
  pb_v22 = (byte *)arg1[2];
  pu_v16 = (uint *)*arg2;
  u_v20 = *(uint *)(arg2 + 1) & 1;
  u_v24 = (int)arg2[1] + u_v20;
  u_v33 = *(int *)(arg1 + 3) - u_v24;
  u_v30 = u_v24 >> 1;
  u_v9 = *(int *)((longlong)arg1 + 0x1c) - u_v30;
  u_v17 = (int)l_v8 + u_v24 * -2;
  u_v10 = *(int *)(arg1 + 3) * 4 - u_v24;
  u_v11 = *(int *)((longlong)arg1 + 0x1c) * 2 - u_v30;
  i_v18 = 0;
  while( true ) {
    i_v12 = *(int *)((longlong)arg2 + 0xc);
    if (2 < *(int *)((longlong)arg2 + 0xc)) {
      i_v12 = 2;
    }
    if (i_v12 <= i_v18) break;
    if (u_v24 >> 1 != 0) {
      u_v25 = (ulonglong)u_v30;
      pu_v35 = pu_v16;
      do {
        b_v4 = *pb_v22;
        b_v5 = *pb_v26;
        pb_v21 = pb_v28 + 1;
        b_v6 = *pb_v28;
        pu_v16 = pu_v35 + 1;
        pb_v26 = pb_v26 + 1;
        pb_v22 = pb_v22 + 1;
        pb_v28 = pb_v28 + 2;
        u_v25 = u_v25 - 1;
        *pu_v35 = ((uint)b_v4 << 0x10 | (uint)b_v5) << 8 | (uint)*pb_v21 << 0x10 | (uint)b_v6;
        pu_v35 = pu_v16;
      } while (u_v25 != 0);
    }
    if (u_v20 != 0) {
      *(char *)((longlong)pu_v16 + -2) = (char)pu_v16[-1];
    }
    pb_v26 = pb_v26 + u_v9;
    pb_v22 = pb_v22 + u_v9;
    pb_v28 = pb_v28 + u_v33;
    i_v18 = i_v18 + 1;
    pu_v16 = pu_v16 + (u_v17 >> 2);
  }
  pb_v22 = (byte *)arg1[1];
  pb_v21 = (byte *)arg1[2];
  i_v12 = (int)arg2[2] / 4;
  pu_v35 = pu_v16 + i_v12;
  pu_v23 = pu_v16 + i_v12 * 2;
  pu_v14 = pu_v16 + i_v12 * 3;
  i_v12 = *(int *)(arg1 + 3);
  pb_v26 = pb_v28 + i_v12;
  pb_v27 = pb_v28 + i_v12 * 2;
  loc_80 = pb_v28 + i_v12 * 3;
  i_v12 = *(int *)((longlong)arg1 + 0x1c);
  loc_b8 = pb_v22 + i_v12;
  loc_d0 = pb_v22 + i_v12 * 2;
  i_v7 = *(int *)(arg1 + 4);
  loc_d8 = pb_v22 + i_v12 * 3;
  loc_c0 = pb_v21 + i_v7;
  loc_b0 = pb_v21 + i_v7 * 2;
  loc_c8 = pb_v21 + i_v7 * 3;
  i_v12 = i_v18 + 3;
  if (i_v12 < *(int *)((longlong)arg2 + 0xc)) {
    u_v25 = (ulonglong)(((int)l_v8 * 2 - u_v24) * 2) & 0xfffffffffffffffc;
    do {
      if (u_v30 != 0) {
        loc_78 = (ulonglong)u_v30;
        do {
          *pu_v16 = (((*pb_v21 * 5 + *loc_b0 * 3 + 4) >> 3) << 0x10 |
                     (*loc_d0 * 3 + *pb_v22 * 5 + 4) >> 3) << 8 | (uint)pb_v28[1] << 0x10 |
                    (uint)*pb_v28;
          *pu_v35 = (((*loc_c0 * 7 + *loc_c8 + 4) >> 3) << 0x10 |
                     (*loc_b8 * 7 + *loc_d8 + 4) >> 3) << 8 | (uint)pb_v26[1] << 0x10 |
                    (uint)*pb_v26;
          *pu_v23 = (((*loc_b0 * 7 + *pb_v21 + 4) >> 3) << 0x10 |
                     (*loc_d0 * 7 + *pb_v22 + 4) >> 3) << 8 | (uint)pb_v27[1] << 0x10 |
                    (uint)*pb_v27;
          *pu_v14 = (((*loc_c8 * 5 + *loc_c0 * 3 + 4) >> 3) << 0x10 |
                     (*loc_d8 * 5 + *loc_b8 * 3 + 4) >> 3) << 8 | (uint)loc_80[1] << 0x10 |
                    (uint)*loc_80;
          pb_v28 = pb_v28 + 2;
          pb_v26 = pb_v26 + 2;
          pb_v27 = pb_v27 + 2;
          loc_80 = loc_80 + 2;
          pu_v16 = pu_v16 + 1;
          pu_v35 = pu_v35 + 1;
          pu_v23 = pu_v23 + 1;
          pu_v14 = pu_v14 + 1;
          pb_v21 = pb_v21 + 1;
          pb_v22 = pb_v22 + 1;
          loc_b0 = loc_b0 + 1;
          loc_d0 = loc_d0 + 1;
          loc_c0 = loc_c0 + 1;
          loc_c8 = loc_c8 + 1;
          loc_b8 = loc_b8 + 1;
          loc_d8 = loc_d8 + 1;
          loc_78 = loc_78 - 1;
        } while (loc_78 != 0);
      }
      if (u_v20 != 0) {
        *(char *)((longlong)pu_v16 + -2) = (char)pu_v16[-1];
        *(char *)((longlong)pu_v35 + -2) = (char)pu_v35[-1];
        *(char *)((longlong)pu_v23 + -2) = (char)pu_v23[-1];
        *(char *)((longlong)pu_v14 + -2) = (char)pu_v14[-1];
      }
      i_v12 = i_v12 + 4;
      loc_80 = loc_80 + u_v10;
      loc_b8 = loc_b8 + u_v11;
      loc_d0 = loc_d0 + u_v11;
      loc_d8 = loc_d8 + u_v11;
      loc_c0 = loc_c0 + u_v11;
      loc_b0 = loc_b0 + u_v11;
      loc_c8 = loc_c8 + u_v11;
      pb_v26 = pb_v26 + u_v10;
      pb_v27 = pb_v27 + u_v10;
      pu_v23 = (uint *)((longlong)pu_v23 + u_v25);
      pu_v14 = (uint *)((longlong)pu_v14 + u_v25);
      i_v18 = i_v18 + 4;
      pb_v28 = pb_v28 + u_v10;
      pb_v22 = pb_v22 + u_v11;
      pb_v21 = pb_v21 + u_v11;
      pu_v16 = (uint *)((longlong)pu_v16 + u_v25);
      pu_v35 = (uint *)((longlong)pu_v35 + u_v25);
    } while (i_v12 < *(int *)((longlong)arg2 + 0xc));
  }
  if (i_v18 < *(int *)((longlong)arg2 + 0xc)) {
    do {
      if (u_v30 != 0) {
        u_v25 = (ulonglong)u_v30;
        pu_v35 = pu_v16;
        do {
          b_v4 = *pb_v21;
          b_v5 = *pb_v22;
          pb_v26 = pb_v28 + 1;
          b_v6 = *pb_v28;
          pu_v16 = pu_v35 + 1;
          pb_v22 = pb_v22 + 1;
          pb_v21 = pb_v21 + 1;
          pb_v28 = pb_v28 + 2;
          u_v25 = u_v25 - 1;
          *pu_v35 = ((uint)b_v4 << 0x10 | (uint)b_v5) << 8 | (uint)*pb_v26 << 0x10 | (uint)b_v6
          ;
          pu_v35 = pu_v16;
        } while (u_v25 != 0);
      }
      if (u_v20 != 0) {
        *(char *)((longlong)pu_v16 + -2) = (char)pu_v16[-1];
      }
      i_v18 = i_v18 + 1;
      pb_v28 = pb_v28 + u_v33;
      pb_v22 = pb_v22 + u_v9;
      pb_v21 = pb_v21 + u_v9;
      pu_v16 = (uint *)((longlong)pu_v16 + ((ulonglong)u_v17 & 0xfffffffffffffffc));
    } while (i_v18 < *(int *)((longlong)arg2 + 0xc));
  }
  return;
}

// @0x1400622f0
void CFT_Ycc420plnToArgb8888Int(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  longlong arg1 = cri_p0;
  longlong arg2 = cri_p1;
  longlong arg3 = cri_p2;
  cri_u8 u_v1;
  int i_v2;
  // Two plane descriptors passed by address: dst at rsp+0x40, src at rsp+0x20 in the exe.
  cri06_plane1 src;
  __declspec(align(16)) cri06_plane3 dst;
  
  u_v1 = *(cri_u8 *)(arg3 + 8);
  dst.p0 = *(cri_u8 *)(arg1 + 8);
  dst.p1 = *(cri_u8 *)((char *)arg1 + 0x20);
  dst.p2 = *(cri_u8 *)((char *)arg1 + 0x38);
  dst.s0 = *(cri_u4 *)((char *)arg1 + 0x18);
  dst.s1 = *(cri_u4 *)((char *)arg1 + 0x30);
  dst.s2 = *(cri_u4 *)((char *)arg1 + 0x48);
  src.p = *(cri_u8 *)(arg2 + 8);
  src.w = *(uint *)((char *)arg2 + 0x10);
  src.f = *(uint *)((char *)arg2 + 0x14);
  src.h = *(uint *)((char *)arg2 + 0x18);
  i_v2 = CFTCOM_GetOptimizeSpeed();
  if (i_v2 != 0) {
    CFT_Ycc420plnToArgb8888Int1smp((unsigned char *)&dst,(unsigned char *)&src,(unsigned __int64)&DAT_143a488c0,u_v1);
    return;
  }
  i_v2 = UTY_SupportSse();
  if ((((i_v2 != 0) &&
       ((((byte)dst.p0 | (byte)dst.p1 | (byte)dst.p2 | (byte)src.p) & 0xf) == 0)) &&
      ((src.f & 3) == 0)) &&
     (((src.w & 0xf) == 0 &&
      abs((int)src.h) >= (int)((src.w + 0xf) & ~0xfu) * 4))) {
    FUN_14008d2a0((__int64 *)&dst,(__int64 *)&src,(__int64)&DAT_143a488c0,u_v1);
    return;
  }
  cft_c_Ycc420plnToArgb8888Int2smp((cri_u8 *)&dst,(cri_u8 *)&src);
  return;
}

// @0x1400623f0
void CFT_Ycc420plnToRgb888Int(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  longlong arg1 = cri_p0;
  longlong arg2 = cri_p1;
  longlong arg3 = cri_p2;
  cri_u8 u_v1;
  int i_v2;
  // Two plane descriptors passed by address: dst at rsp+0x40, src at rsp+0x20 in the exe.
  cri06_plane1 src;
  __declspec(align(16)) cri06_plane3 dst;
  
  u_v1 = *(cri_u8 *)(arg3 + 8);
  dst.p0 = *(cri_u8 *)(arg1 + 8);
  dst.p1 = *(cri_u8 *)((char *)arg1 + 0x20);
  dst.p2 = *(cri_u8 *)((char *)arg1 + 0x38);
  dst.s0 = *(cri_u4 *)((char *)arg1 + 0x18);
  dst.s1 = *(cri_u4 *)((char *)arg1 + 0x30);
  dst.s2 = *(cri_u4 *)((char *)arg1 + 0x48);
  src.p = *(cri_u8 *)(arg2 + 8);
  src.w = *(uint *)((char *)arg2 + 0x10);
  src.f = *(uint *)((char *)arg2 + 0x14);
  src.h = *(uint *)((char *)arg2 + 0x18);
  i_v2 = UTY_SupportSse();
  if ((((i_v2 != 0) &&
       ((((byte)dst.p0 | (byte)dst.p1 | (byte)dst.p2 | (byte)src.p) & 0xf) == 0)) &&
      ((src.f & 3) == 0)) &&
     (((src.w & 0xf) == 0 &&
      abs((int)src.h) >= (int)((src.w + 0xf) & ~0xfu) * 3))) {
    cft_sse_Ycc420plnToRgb888Int2smp((__int64 *)&dst,(__int64 *)&src,(__int64)&DAT_143a488c0,u_v1);
    return;
  }
  cft_c_Ycc420plnToRgb888Int2smp((cri_u8 *)&dst,(cri_u8 *)&src);
  return;
}

// @0x1400624c0
void CFT_Ycc420plnToArgb8888Prg(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  longlong arg1 = cri_p0;
  longlong arg2 = cri_p1;
  longlong arg3 = cri_p2;
  cri_u8 u_v1;
  int i_v2;
  // Two plane descriptors passed by address: dst at rsp+0x40, src at rsp+0x20 in the exe.
  cri06_plane1 src;
  __declspec(align(16)) cri06_plane3 dst;
  
  u_v1 = *(cri_u8 *)(arg3 + 8);
  dst.p0 = *(cri_u8 *)(arg1 + 8);
  dst.p1 = *(cri_u8 *)((char *)arg1 + 0x20);
  dst.p2 = *(cri_u8 *)((char *)arg1 + 0x38);
  dst.s0 = *(cri_u4 *)((char *)arg1 + 0x18);
  dst.s1 = *(cri_u4 *)((char *)arg1 + 0x30);
  dst.s2 = *(cri_u4 *)((char *)arg1 + 0x48);
  src.p = *(cri_u8 *)(arg2 + 8);
  src.w = *(uint *)((char *)arg2 + 0x10);
  src.f = *(uint *)((char *)arg2 + 0x14);
  src.h = *(uint *)((char *)arg2 + 0x18);
  i_v2 = CFTCOM_GetOptimizeSpeed();
  if (i_v2 != 0) {
    CFT_Ycc420plnToArgb8888Prg1smp((unsigned char *)&dst,(unsigned char *)&src,(unsigned __int64)&DAT_143a488c0,u_v1);
    return;
  }
  i_v2 = UTY_SupportSse();
  if ((((i_v2 != 0) &&
       ((((byte)dst.p0 | (byte)dst.p1 | (byte)dst.p2 | (byte)src.p) & 0xf) == 0)) &&
      ((src.f & 3) == 0)) &&
     (((src.w & 0xf) == 0 &&
      abs((int)src.h) >= (int)((src.w + 0xf) & ~0xfu) * 4))) {
    cft_sse_Ycc420plnToArgb8888Prg((__int64 *)&dst,(__int64 *)&src,(__int64)&DAT_143a488c0,u_v1);
    return;
  }
  cft_c_Ycc420plnToArgb8888Prg((cri_u8 *)&dst,(longlong *)&src);
  return;
}

// @0x1400625c0
void CFT_Ycc420plnToRgb888Prg(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  longlong arg1 = cri_p0;
  longlong arg2 = cri_p1;
  longlong arg3 = cri_p2;
  cri_u8 u_v1;
  int i_v2;
  // Two plane descriptors passed by address: dst at rsp+0x40, src at rsp+0x20 in the exe.
  cri06_plane1 src;
  __declspec(align(16)) cri06_plane3 dst;
  
  u_v1 = *(cri_u8 *)(arg3 + 8);
  dst.p0 = *(cri_u8 *)(arg1 + 8);
  dst.p1 = *(cri_u8 *)((char *)arg1 + 0x20);
  dst.p2 = *(cri_u8 *)((char *)arg1 + 0x38);
  dst.s0 = *(cri_u4 *)((char *)arg1 + 0x18);
  dst.s1 = *(cri_u4 *)((char *)arg1 + 0x30);
  dst.s2 = *(cri_u4 *)((char *)arg1 + 0x48);
  src.p = *(cri_u8 *)(arg2 + 8);
  src.w = *(uint *)((char *)arg2 + 0x10);
  src.f = *(uint *)((char *)arg2 + 0x14);
  src.h = *(uint *)((char *)arg2 + 0x18);
  i_v2 = UTY_SupportSse();
  if ((((i_v2 != 0) &&
       ((((byte)dst.p0 | (byte)dst.p1 | (byte)dst.p2 | (byte)src.p) & 0xf) == 0)) &&
      ((src.f & 3) == 0)) &&
     (((src.w & 0xf) == 0 &&
      abs((int)src.h) >= (int)((src.w + 0xf) & ~0xfu) * 3))) {
    cft_sse_Ycc420plnToRgb888Prg((__int64 *)&dst,(__int64 *)&src,(__int64)&DAT_143a488c0,u_v1);
    return;
  }
  cft_c_Ycc420plnToRgb888Prg((cri_u8 *)&dst,(cri_u8 *)&src);
  return;
}

// @0x140062690
void CFT_Ycc420plnToYcc422pix2Int(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  longlong arg1 = cri_p0;
  longlong arg2 = cri_p1;
  cri_u8 *arg3 = cri_p2;
  cri_u8 u_v1;
  cri_u8 u_v2;
  int i_v3;
  // Two plane descriptors passed by address: dst at rsp+0x40, src at rsp+0x20 in the exe.
  cri06_plane1 src;
  __declspec(align(16)) cri06_plane3 dst;
  
  u_v1 = *arg3;
  u_v2 = arg3[1];
  dst.p0 = *(cri_u8 *)(arg1 + 8);
  dst.p1 = *(cri_u8 *)((char *)arg1 + 0x20);
  dst.p2 = *(cri_u8 *)((char *)arg1 + 0x38);
  dst.s0 = *(cri_u4 *)((char *)arg1 + 0x18);
  dst.s1 = *(cri_u4 *)((char *)arg1 + 0x30);
  dst.s2 = *(cri_u4 *)((char *)arg1 + 0x48);
  src.p = *(cri_u8 *)(arg2 + 8);
  src.w = *(uint *)((char *)arg2 + 0x10);
  src.f = *(uint *)((char *)arg2 + 0x14);
  src.h = *(uint *)((char *)arg2 + 0x18);
  i_v3 = CFTCOM_GetOptimizeSpeed();
  if (i_v3 != 0) {
    CFT_Ycc420plnToYcc422pix2Int1smp((unsigned char *)&dst,(unsigned char *)&src,u_v1,u_v2);
    return;
  }
  i_v3 = UTY_SupportSse();
  if ((((i_v3 != 0) &&
       ((((byte)dst.p0 | (byte)dst.p1 | (byte)dst.p2 | (byte)src.p) & 0xf) == 0)) &&
      ((src.f & 3) == 0)) &&
     (((src.w & 0xf) == 0 &&
      abs((int)src.h) >= (int)((src.w + 0xf) & ~0xfu) * 2))) {
    FUN_140090730((unsigned __int64 *)&dst,(__int64 *)&src,u_v1,u_v2);
    return;
  }
  cft_c_Ycc420plnToYcc422pix2Int2smp((cri_u8 *)&dst,(longlong *)&src);
  return;
}

void CFT_Init();

void CFTCOM_SetCftFunctionName(cri_any cri_p0);

cri_u4 CFTCOM_GetOptimizeSpeed();

int UTY_SupportSse2();

int UTY_SupportSse();

int FUN_140062890();

cri_u4 thunk_FUN_14005b040();

void MPVM2V_Init();

void thunk_FUN_14005b0b0(cri_any cri_unused, ...);

ulonglong MPVM2V_Create(longlong arg1);

void MPVM2V_Destroy(longlong arg1);

void MPVM2V_SetCond(longlong arg1);

extern "C" void mpvm2v_CopyPicAtr(cri_any cri_p0);

cri_u8 MPVM2V_DecodeFrm(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2);

void MPVM2V_RequestStop(cri_any cri_p0);

int MPVM2V_DecodePicAtr(cri_any cri_p0, cri_any cri_p1);

int MPVDEC_CheckVersion(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2);

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs). The bit buffer and VLC index are 32-bit, shift counts plain int, refill arms pos >= 32 first; left: the init refills' schedule, register choice, and the closing call (the exe tail-jumps to FUN_140051d90, our cl does not once &loc_28 escapes).
// @0x140062c10
#ifndef MS2_GMS2
void MPVDEC_DecDpicMb(longlong arg1, longlong *arg2)
{
  short s_v4;
  int i_v5;
  uint u_v6;
  int i_v7;
  uint u_v8;
  cri_u1 *pu_v9;
  cri_u1 *pu_v10;
  uint u_v11;
  uint u_v12;
  uint u_v13;
  uint u_v15;
  cri06_chunk loc_28;
  uint u_v14;
  
  (**(cri_code **)(*arg2 + 0x30))(arg2,1,0x7fffffff,arg1 + 0x1800);
  pu_v9 = (cri_u1 *)(*(ulonglong *)((char *)arg1 + 0x1800) & 0xfffffffffffffffc);
  i_v7 = *(int *)((char *)arg1 + 0x1800) * 8 + (int)pu_v9 * -8;
  pu_v10 = pu_v9 + 8;
  u_v8 = i_v7 + *(int *)((char *)arg1 + 0x1810);
  u_v11 = CRI06_BE32(pu_v9[4],pu_v9[5],pu_v9[6],pu_v9[7]);
  if ((int)u_v8 >= 0x20) {
    u_v8 = u_v8 - 0x20;
    u_v12 = u_v11 << u_v8;
    u_v11 = CRI06_BE32(*pu_v10,pu_v9[9],pu_v9[10],pu_v9[0xb]);
    pu_v10 = pu_v9 + 0xc;
  }
  else {
    u_v12 = (CRI06_BE32(*pu_v9,pu_v9[1],pu_v9[2],pu_v9[3]) <<
             i_v7) << *(int *)((char *)arg1 + 0x1810);
  }
  u_v14 = (ulonglong)u_v12;
  while( true ) {
    u_v12 = (uint)(u_v14 >> 9);
    if (9 < (int)u_v8) {
      u_v12 = u_v12 | u_v11 >> (0x29 - u_v8);
    }
    if (u_v12 == 0) break;
    i_v7 = *(int *)((char *)arg1 + 0x1794);
    while( true ) {
      do {
        u_v15 = u_v14 >> 0x14;
        if (0x14 < (int)u_v8) {
          u_v15 = (ulonglong)((uint)u_v15 | u_v11 >> (0x34 - u_v8));
        }
        if ((u_v15 & 0xffffff00) == 0) {
          s_v4 = *(short *)(DAT_143d74a30 + u_v15 * 2);
        }
        else {
          s_v4 = *(short *)(DAT_143d749f0 + (u_v15 >> 6) * 2);
        }
        u_v12 = (uint)s_v4;
        u_v8 = u_v8 + (u_v12 & 0xf);
        if ((int)u_v8 >= 0x20) {
          u_v8 = u_v8 - 0x20;
          u_v13 = u_v11 << u_v8;
          u_v11 = CRI06_BE32(*pu_v10,pu_v10[1],pu_v10[2],pu_v10[3]);
          pu_v10 = pu_v10 + 4;
        }
        else {
          u_v13 = (int)u_v14 << (u_v12 & 0xf);
        }
        u_v14 = (ulonglong)u_v13;
        u_v6 = (u_v12 >> 2 & 0xff) >> 2;
      } while (u_v6 == 0x22);
      if (u_v6 != 0x23) break;
      *(int *)((char *)arg1 + 0x1794) = *(int *)((char *)arg1 + 0x1794) + 0x21;
    }
    if (u_v6 == 0x24) break;
    *(int *)((char *)arg1 + 0x1794) = *(int *)((char *)arg1 + 0x1794) + u_v6;
    *(uint *)((char *)arg1 + 0x17a4) = u_v12 >> 10;
    if (*(int *)((char *)arg1 + 0x1794) > *(int *)((char *)arg1 + 0x17a0)) break;
    i_v7 = *(int *)((char *)arg1 + 0x1794) - i_v7;
    *(int *)((char *)arg1 + 0x179c) = *(int *)((char *)arg1 + 0x179c) + i_v7;
    i_v5 = *(int *)((char *)arg1 + 0x179c);
    while (i_v5 >= *(int *)((char *)arg1 + 0x15a0)) {
      *(int *)((char *)arg1 + 0x179c) = *(int *)((char *)arg1 + 0x179c) - *(int *)((char *)arg1 + 0x15a0);
      *(int *)((char *)arg1 + 0x1798) = *(int *)((char *)arg1 + 0x1798) + 1;
      i_v5 = *(int *)((char *)arg1 + 0x179c);
    }
    if (i_v7 == -2) break;
    *(uint *)((char *)arg1 + 0x1280) = u_v13;
    *(uint *)((char *)arg1 + 0x1284) = u_v11;
    *(uint *)((char *)arg1 + 0x1288) = u_v8;
    *(cri_u1 **)((char *)arg1 + 0x1290) = pu_v10;
    (**(cri_code **)((char *)arg1 + 0x1700))(arg1);
    (**(cri_code **)((char *)arg1 + 0x1710))(arg1);
    if (*(int *)((char *)arg1 + 0x18f0) != 0) break;
    *(int *)((char *)arg1 + 0x1830) = *(int *)((char *)arg1 + 0x1830) + -1;
    if (*(int *)((char *)arg1 + 0x1830) <= 0) {
      *(cri_u4 *)((char *)arg1 + 0x1830) = *(cri_u4 *)((char *)arg1 + 0x1580);
      (**(cri_code **)((char *)arg1 + 0x1588))(*(cri_u8 *)((char *)arg1 + 0x1590));
    }
    u_v12 = *(uint *)((char *)arg1 + 0x1280);
    u_v8 = *(uint *)((char *)arg1 + 0x1288);
    u_v11 = *(uint *)((char *)arg1 + 0x1284);
    pu_v10 = *(cri_u1 **)((char *)arg1 + 0x1290);
    u_v6 = (int)u_v12 < 0;
    if (u_v8 == 0x1f) {
      u_v12 = u_v11;
      u_v11 = CRI06_BE32(*pu_v10,pu_v10[1],pu_v10[2],pu_v10[3]);
      u_v8 = 0;
      pu_v10 = pu_v10 + 4;
    }
    else {
      u_v8 = u_v8 + 1;
      u_v12 = u_v12 * 2;
    }
    u_v14 = (ulonglong)u_v12;
    if (u_v6 != 1) break;
    u_v12 = u_v8 & 7;
    i_v7 = (((int)((u_v8 - u_v12) + 7) >> 3) - *(int *)((char *)arg1 + 0x1800)) + -8 + (int)pu_v10;
    if (*(int *)((char *)arg1 + 0x1808) - i_v7 <= 0x800) {
      SJ_SplitChunk((__int64 *)((char *)arg1 + 0x1800),i_v7,(__int64 *)((char *)arg1 + 0x1800),(__int64 *)&loc_28);
      (**(cri_code **)(*arg2 + 0x40))(arg2,0,arg1 + 0x1800);
      (**(cri_code **)(*arg2 + 0x38))(arg2,1,&loc_28);
      (**(cri_code **)(*arg2 + 0x30))(arg2,1,0x7fffffff,arg1 + 0x1800);
      pu_v9 = (cri_u1 *)(*(ulonglong *)((char *)arg1 + 0x1800) & 0xfffffffffffffffc);
      i_v7 = *(int *)((char *)arg1 + 0x1800) * 8 + (int)pu_v9 * -8;
      u_v8 = i_v7 + u_v12;
      pu_v10 = pu_v9 + 8;
      u_v11 = CRI06_BE32(pu_v9[4],pu_v9[5],pu_v9[6],pu_v9[7]);
      if ((int)u_v8 >= 0x20) {
        u_v8 = u_v8 - 0x20;
        u_v14 = (ulonglong)(u_v11 << u_v8);
        u_v11 = CRI06_BE32(*pu_v10,pu_v9[9],pu_v9[10],pu_v9[0xb]);
        pu_v10 = pu_v9 + 0xc;
      }
      else {
        u_v14 = (ulonglong)
                 (uint)((CRI06_BE32(*pu_v9,pu_v9[1],pu_v9[2],pu_v9[3]) <<
                        i_v7) << u_v12);
      }
    }
  }
  SJ_SplitChunk((__int64 *)((char *)arg1 + 0x1800),
                (((int)(u_v8 + 7) >> 3) - *(int *)((char *)arg1 + 0x1800)) + -8 + (int)pu_v10,
                (__int64 *)((char *)arg1 + 0x1800),(__int64 *)&loc_28);
  (**(cri_code **)(*arg2 + 0x40))(arg2,0,arg1 + 0x1800);
  (**(cri_code **)(*arg2 + 0x38))(arg2,1,&loc_28);
  FUN_140051d90(arg2);
  return;
}
#else   // MS2_GMS2
// Takes n bits off the reader; the next word of the stream moves up when the current one is used.
#define CRI06_SKIPBITS(n) \
  { \
    pos += (n); \
    if (pos >= 32) { \
      pos -= 32; \
      word = next << pos; \
      CRI06_READ32(next, p) \
    } \
    else { \
      word <<= (n); \
    } \
  }
// Opens the reader at the chunk's data: from the aligned word in front of it, skip bits further.
#define CRI06_OPENBITS(skip) \
  { \
    p = (cri_u1 *)(*(ulonglong *)(arg1 + 0x1800) & ~(ulonglong)3); \
    pos = *(int *)(arg1 + 0x1800) << 3; \
    pos -= (int)p << 3; \
    CRI06_READ32(word, p) \
    CRI06_READ32(next, p) \
    word <<= pos; \
    CRI06_SKIPBITS(skip) \
  }
void MPVDEC_DecDpicMb(longlong arg1, longlong *arg2)
{
  cri_u1 *p;
  int pos;
  uint word;
  uint next;
  uint code;
  int vlc;
  int increment;
  int last;
  int run;
  int endOfMb;
  int bits;
  int size;

  (**(cri_code **)(*arg2 + 0x30))(arg2,1,0x7fffffff,arg1 + 0x1800);
  CRI06_OPENBITS(*(int *)(arg1 + 0x1810))
  for (;;) {
    // 23 zero bits: a start code follows
    code = word >> 9;
    if (pos > 9) {
      code |= next >> (41 - pos);
    }
    if (code == 0) break;
    last = *(int *)(arg1 + 0x1794);
    for (;;) {
      code = word >> 20;
      if (pos > 20) {
        code |= next >> (52 - pos);
      }
      if ((code & 0xffffff00) == 0) {
        vlc = ((short *)DAT_143d74a30)[code];
      }
      else {
        vlc = ((short *)DAT_143d749f0)[code >> 6];
      }
      CRI06_SKIPBITS(vlc & 0xf)
      increment = (cri_u1)((uint)vlc >> 2) >> 2;
      if (increment == 0x22) continue;    // stuffing
      if (increment != 0x23) break;
      *(int *)(arg1 + 0x1794) += 0x21;    // escape
    }
    if (increment == 0x24) break;
    *(int *)(arg1 + 0x1794) += increment;
    *(uint *)(arg1 + 0x17a4) = (uint)vlc >> 10;
    if (*(int *)(arg1 + 0x1794) > *(int *)(arg1 + 0x17a0)) break;
    run = *(int *)(arg1 + 0x1794) - last;
    *(int *)(arg1 + 0x179c) += run;
    while (*(int *)(arg1 + 0x179c) >= *(int *)(arg1 + 0x15a0)) {
      *(int *)(arg1 + 0x179c) -= *(int *)(arg1 + 0x15a0);
      *(int *)(arg1 + 0x1798) += 1;
    }
    if (run == -2) break;
    *(uint *)(arg1 + 0x1280) = word;
    *(uint *)(arg1 + 0x1284) = next;
    *(int *)(arg1 + 0x1288) = pos;
    *(cri_u1 **)(arg1 + 0x1290) = p;
    (**(cri_code **)(arg1 + 0x1700))(arg1);
    (**(cri_code **)(arg1 + 0x1710))(arg1);
    if (*(int *)(arg1 + 0x18f0) != 0) break;
    *(int *)(arg1 + 0x1830) -= 1;
    if (*(int *)(arg1 + 0x1830) <= 0) {
      *(int *)(arg1 + 0x1830) = *(int *)(arg1 + 0x1580);
      (**(cri_code **)(arg1 + 0x1588))(*(cri_u8 *)(arg1 + 0x1590));
    }
    word = *(uint *)(arg1 + 0x1280);
    pos = *(int *)(arg1 + 0x1288);
    next = *(uint *)(arg1 + 0x1284);
    p = *(cri_u1 **)(arg1 + 0x1290);
    endOfMb = (int)word < 0;
    if (pos == 31) {
      word = next;
      pos = 0;
      CRI06_READ32(next, p)
    }
    else {
      pos++;
      word <<= 1;
    }
    if (endOfMb != 1) break;
    bits = pos & 7;
    size = ((pos - bits + 7) >> 3) - *(int *)(arg1 + 0x1800) + (int)p - 8;
    if (*(int *)(arg1 + 0x1808) - size <= 0x800) {
      cri06_chunk used;
      SJ_SplitChunk((__int64 *)(arg1 + 0x1800),size,(__int64 *)(arg1 + 0x1800),(__int64 *)&used);
      (**(cri_code **)(*arg2 + 0x40))(arg2,0,arg1 + 0x1800);
      (**(cri_code **)(*arg2 + 0x38))(arg2,1,&used);
      (**(cri_code **)(*arg2 + 0x30))(arg2,1,0x7fffffff,arg1 + 0x1800);
      CRI06_OPENBITS(bits)
    }
  }
  {
    cri06_chunk used;
    SJ_SplitChunk((__int64 *)(arg1 + 0x1800),((pos + 7) >> 3) - *(int *)(arg1 + 0x1800) + (int)p - 8,
                  (__int64 *)(arg1 + 0x1800),(__int64 *)&used);
    (**(cri_code **)(*arg2 + 0x40))(arg2,0,arg1 + 0x1800);
    (**(cri_code **)(*arg2 + 0x38))(arg2,1,&used);
  }
  FUN_140051d90(arg2);
}
#endif  // !MS2_GMS2

// @0x1400630c0
cri_u8 MPVVLC_IsVlcSizErr()
{
  return 0;
}

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x1400630d0
void mpvvlc_InitMbaiIpic()
#ifndef MS2_GMS2
{
  short *p;
  short *q;
  int i;
  int k;

  q = (short *)CRI_FILL_ADDR(DAT_143d4a8e0);
  p = (short *)CRI_FILL_ADDR(DAT_143d4a880);
  for (k = 0; k < 0x10; k++) {
    *p++ = 0x240;
  }
  _DAT_143d4a8a0 = 0x23b;
  _DAT_143d4a8a2 = 0x23b;
  p = (short *)CRI_FILL_ADDR(DAT_143d4a8a4);
  for (k = 0; k < 0xc; k++) {
    *p++ = 0x240;
  }
  _DAT_143d4a8bc = 0x22b;
  _DAT_143d4a8be = 0x22b;
  p = (short *)CRI_FILL_ADDR(DAT_143d4a8c0);
  for (k = 0; k < 0x10; k++) {
    *p++ = 0x240;
  }
  for (i = 0x21; i >= 0x16; i--) {
    *q++ = (short)(i << 4 | 0x440d);
    *q++ = (short)(i << 4 | 0x40c);
  }
  for (i = 0x15; i >= 0x10; i--) {
    for (k = 0; k < 2; k++) *q++ = (short)(i << 4 | 0x440c);
    for (k = 0; k < 2; k++) *q++ = (short)(i << 4 | 0x40b);
  }
  for (i = 0xf; i >= 0xa; i--) {
    for (k = 0; k < 8; k++) *q++ = (short)(i << 4 | 0x440a);
    for (k = 0; k < 8; k++) *q++ = (short)(i << 4 | 0x409);
  }
  for (i = 9; i >= 8; i--) {
    for (k = 0; k < 0x10; k++) *q++ = (short)(i << 4 | 0x4409);
    for (k = 0; k < 0x10; k++) *q++ = (short)(i << 4 | 0x408);
  }
  *(unsigned short*)&DAT_143d4a240 = 0x240;
  _DAT_143d4a242 = 0x240;
  _DAT_143d4a244 = 0x240;
  _DAT_143d4a246 = 0x240;
  q = (short *)CRI_FILL_ADDR(DAT_143d4a248);
  for (i = 7; i >= 6; i--) {
    *q++ = (short)(i << 4 | 0x4407);
    *q++ = (short)(i << 4 | 0x406);
  }
  for (i = 5; i >= 4; i--) {
    for (k = 0; k < 2; k++) *q++ = (short)(i << 4 | 0x4406);
    for (k = 0; k < 2; k++) *q++ = (short)(i << 4 | 0x405);
  }
  for (i = 3; i >= 2; i--) {
    for (k = 0; k < 4; k++) *q++ = (short)(i << 4 | 0x4405);
    for (k = 0; k < 4; k++) *q++ = (short)(i << 4 | 0x404);
  }
  for (k = 0; k < 0x10; k++) {
    *q++ = 0x4413;
  }
  for (k = 0; k < 0x10; k++) {
    *q++ = 0x412;
  }
  return;
}
#else   // MS2_GMS2
{
  short *p;
  int i;
  int k;

  p = (short *)CRI_FILL_ADDR(DAT_143d4a880);
  for (k = 0; k < 16; k++) *p++ = 0x240;
  for (k = 0; k < 2; k++) *p++ = 0x23b;
  for (k = 0; k < 12; k++) *p++ = 0x240;
  for (k = 0; k < 2; k++) *p++ = 0x22b;
  for (k = 0; k < 16; k++) *p++ = 0x240;
  for (i = 0x21; i >= 0x16; i--) {
    *p++ = (short)(i << 4 | 0x440d);
    *p++ = (short)(i << 4 | 0x40c);
  }
  for (i = 0x15; i >= 0x10; i--) {
    short a = (short)(i << 4 | 0x440c);
    for (k = 0; k < 2; k++) *p++ = a;
    short b = (short)(i << 4 | 0x40b);
    for (k = 0; k < 2; k++) *p++ = b;
  }
  for (i = 0xf; i >= 0xa; i--) {
    short a = (short)(i << 4 | 0x440a);
    for (k = 0; k < 8; k++) *p++ = a;
    short b = (short)(i << 4 | 0x409);
    for (k = 0; k < 8; k++) *p++ = b;
  }
  for (i = 9; i >= 8; i--) {
    short a = (short)(i << 4 | 0x4409);
    for (k = 0; k < 0x10; k++) *p++ = a;
    short b = (short)(i << 4 | 0x408);
    for (k = 0; k < 0x10; k++) *p++ = b;
  }
  p = (short *)CRI_FILL_ADDR(DAT_143d4a240);
  for (k = 0; k < 4; k++) *p++ = 0x240;
  for (i = 7; i >= 6; i--) {
    *p++ = (short)(i << 4 | 0x4407);
    *p++ = (short)(i << 4 | 0x406);
  }
  for (i = 5; i >= 4; i--) {
    short a = (short)(i << 4 | 0x4406);
    for (k = 0; k < 2; k++) *p++ = a;
    short b = (short)(i << 4 | 0x405);
    for (k = 0; k < 2; k++) *p++ = b;
  }
  for (i = 3; i >= 2; i--) {
    short a = (short)(i << 4 | 0x4405);
    for (k = 0; k < 4; k++) *p++ = a;
    short b = (short)(i << 4 | 0x404);
    for (k = 0; k < 4; k++) *p++ = b;
  }
  for (k = 0; k < 16; k++) *p++ = 0x4413;
  for (k = 0; k < 16; k++) *p++ = 0x412;
  return;
}
#endif  // !MS2_GMS2
// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x1400633e0
void mpvvlc_InitMbaiPpic()
#ifndef MS2_GMS2
{
  short *p;
  int i;
  int k;
  
  _DAT_143d4aa90 = 0x23b;
  *(unsigned short*)&DAT_143d4aa80 = 0x240;
  _DAT_143d4aa82 = 0x240;
  _DAT_143d4aa84 = 0x240;
  _DAT_143d4aa86 = 0x240;
  _DAT_143d4aa9e = 0x22b;
  _DAT_143d4aa88 = 0x240;
  _DAT_143d4aa8a = 0x240;
  _DAT_143d4aa8c = 0x240;
  _DAT_143d4aa8e = 0x240;
  _DAT_143d4aa92 = 0x240;
  _DAT_143d4aa94 = 0x240;
  _DAT_143d4aa96 = 0x240;
  _DAT_143d4aa98 = 0x240;
  _DAT_143d4aa9a = 0x240;
  _DAT_143d4aa9c = 0x240;
  _DAT_143d4aaa0 = 0x240;
  _DAT_143d4aaa2 = 0x240;
  _DAT_143d4aaa4 = 0x240;
  _DAT_143d4aaa6 = 0x240;
  _DAT_143d4aaa8 = 0x240;
  _DAT_143d4aaaa = 0x240;
  _DAT_143d4aaac = 0x240;
  _DAT_143d4aaae = 0x240;
  p = (short *)CRI_FILL_ADDR(DAT_143d4aab0);
  for (i = 0x21; i >= 0x16; i--) {
    *p++ = (short)(i << 4 | 0xb);
  }
  for (i = 0x15; i >= 0x10; i--) {
    *p++ = (short)(i << 4 | 10);
    *p++ = (short)(i << 4 | 0xa80b);
  }
  for (i = 0xf; i >= 0xa; i--) {
    *p++ = (short)(i << 4 | 8);
    *p++ = (short)(i << 4 | 0xa00b);
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 0x880a);
    for (k = 0; k < 4; k++) *p++ = (short)(i << 4 | 0xa809);
  }
  for (i = 9; i >= 8; i--) {
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 7);
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 0xa00a);
    for (k = 0; k < 4; k++) *p++ = (short)(i << 4 | 0x8809);
    for (k = 0; k < 8; k++) *p++ = (short)(i << 4 | 0xa808);
  }
  *(unsigned short*)&DAT_143d4a200 = 0x240;
  _DAT_143d4a202 = 0x240;
  p = (short *)CRI_FILL_ADDR(DAT_143d4a204);
  for (i = 7; i >= 6; i--) {
    *p++ = (short)(i << 4 | 5);
  }
  for (i = 5; i >= 4; i--) {
    *p++ = (short)(i << 4 | 4);
    *p++ = (short)(i << 4 | 0xa805);
  }
  for (i = 3; i >= 2; i--) {
    *p++ = (short)(i << 4 | 3);
    *p++ = (short)(i << 4 | 0x8805);
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 0xa804);
  }
  for (k = 0; k < 2; k++) *p++ = 0x11;
  for (k = 0; k < 2; k++) *p++ = (short)0xa014;
  for (k = 0; k < 4; k++) *p++ = (short)0x8813;
  for (k = 0; k < 8; k++) *p++ = (short)0xa812;
  return;
}
#else   // MS2_GMS2
{
  short *p;
  int i;
  int k;
  
  p = (short *)CRI_FILL_ADDR(DAT_143d4aa80);
  for (k = 0; k < 8; k++) *p++ = 0x240;
  *p++ = 0x23b;
  for (k = 0; k < 6; k++) *p++ = 0x240;
  *p++ = 0x22b;
  for (k = 0; k < 8; k++) *p++ = 0x240;
  for (i = 0x21; i >= 0x16; i--) {
    *p++ = (short)(i << 4 | 0xb);
  }
  for (i = 0x15; i >= 0x10; i--) {
    *p++ = (short)(i << 4 | 10);
    *p++ = (short)(i << 4 | 0xa80b);
  }
  for (i = 0xf; i >= 0xa; i--) {
    *p++ = (short)(i << 4 | 8);
    *p++ = (short)(i << 4 | 0xa00b);
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 0x880a);
    for (k = 0; k < 4; k++) *p++ = (short)(i << 4 | 0xa809);
  }
  for (i = 9; i >= 8; i--) {
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 7);
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 0xa00a);
    for (k = 0; k < 4; k++) *p++ = (short)(i << 4 | 0x8809);
    for (k = 0; k < 8; k++) *p++ = (short)(i << 4 | 0xa808);
  }
  p = (short *)CRI_FILL_ADDR(DAT_143d4a200);
  for (k = 0; k < 2; k++) *p++ = 0x240;
  for (i = 7; i >= 6; i--) {
    *p++ = (short)(i << 4 | 5);
  }
  for (i = 5; i >= 4; i--) {
    *p++ = (short)(i << 4 | 4);
    *p++ = (short)(i << 4 | 0xa805);
  }
  for (i = 3; i >= 2; i--) {
    *p++ = (short)(i << 4 | 3);
    *p++ = (short)(i << 4 | 0x8805);
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 0xa804);
  }
  for (k = 0; k < 2; k++) *p++ = 0x11;
  for (k = 0; k < 2; k++) *p++ = (short)0xa014;
  for (k = 0; k < 4; k++) *p++ = (short)0x8813;
  for (k = 0; k < 8; k++) *p++ = (short)0xa812;
  return;
}
#endif  // !MS2_GMS2
// @0x140063730
void mpvvlc_InitMbaiBpic()
{
  short *p;
  int i;
  int k;
  
  _DAT_143d49f90 = 0x23b;
  *(unsigned short*)&DAT_143d49f80 = 0x240;
  _DAT_143d49f82 = 0x240;
  _DAT_143d49f84 = 0x240;
  _DAT_143d49f86 = 0x240;
  _DAT_143d49f9e = 0x22b;
  _DAT_143d49f88 = 0x240;
  _DAT_143d49f8a = 0x240;
  _DAT_143d49f8c = 0x240;
  _DAT_143d49f8e = 0x240;
  _DAT_143d49f92 = 0x240;
  _DAT_143d49f94 = 0x240;
  _DAT_143d49f96 = 0x240;
  _DAT_143d49f98 = 0x240;
  _DAT_143d49f9a = 0x240;
  _DAT_143d49f9c = 0x240;
  _DAT_143d49fa0 = 0x240;
  _DAT_143d49fa2 = 0x240;
  _DAT_143d49fa4 = 0x240;
  _DAT_143d49fa6 = 0x240;
  _DAT_143d49fa8 = 0x240;
  _DAT_143d49faa = 0x240;
  _DAT_143d49fac = 0x240;
  _DAT_143d49fae = 0x240;
  p = (short *)CRI_FILL_ADDR(DAT_143d49fb0);
  for (i = 0x21; i >= 0x16; i--) {
    *p++ = (short)(i << 4 | 0xb);
  }
  for (i = 0x15; i >= 0x10; i--) {
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 10);
  }
  for (i = 0xf; i >= 0xa; i--) {
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 8);
    *p++ = (short)(i << 4 | 0x900b);
    *p++ = (short)(i << 4 | 0x980b);
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 0xb00a);
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 0xb80a);
  }
  for (i = 9; i >= 8; i--) {
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 7);
    *p++ = (short)(i << 4 | 0xa00b);
    *p++ = (short)(i << 4 | 0xa80b);
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 0x900a);
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 0x980a);
    for (k = 0; k < 4; k++) *p++ = (short)(i << 4 | 0xb009);
    for (k = 0; k < 4; k++) *p++ = (short)(i << 4 | 0xb809);
  }
  *(unsigned short*)&DAT_143d4a3c0 = 0x240;
  _DAT_143d4a3c2 = 0x240;
  p = (short *)CRI_FILL_ADDR(DAT_143d4a3c4);
  for (i = 7; i >= 6; i--) {
    *p++ = (short)(i << 4 | 5);
  }
  for (i = 5; i >= 4; i--) {
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 4);
  }
  for (i = 3; i >= 2; i--) {
    for (k = 0; k < 2; k++) *p++ = (short)(i << 4 | 3);
    *p++ = (short)(i << 4 | 0xb005);
    *p++ = (short)(i << 4 | 0xb805);
  }
  for (k = 0; k < 2; k++) *p++ = 0x11;
  *p++ = (short)0xa015;
  *p++ = (short)0xa815;
  for (k = 0; k < 2; k++) *p++ = (short)0x9014;
  for (k = 0; k < 2; k++) *p++ = (short)0x9814;
  for (k = 0; k < 4; k++) *p++ = (short)0xb013;
  for (k = 0; k < 4; k++) *p++ = (short)0xb813;
  return;
}
// @0x140063aa0
void mpvvlc_InitMbTypePpic()
{
  longlong l_v1;
  short *pu_v2;
  
  *(unsigned short*)&DAT_143d4a300 = 0x1106;
  _DAT_143d4a302 = 0x1205;
  _DAT_143d4a304 = 0x1a05;
  _DAT_143d4a306 = 0x105;
  _DAT_143d4a308 = 0x803;
  _DAT_143d4a30a = 0x803;
  _DAT_143d4a30c = 0x803;
  _DAT_143d4a30e = 0x803;
  _DAT_143d4a310 = 0x202;
  _DAT_143d4a312 = 0x202;
  _DAT_143d4a314 = 0x202;
  _DAT_143d4a316 = 0x202;
  _DAT_143d4a318 = 0x202;
  _DAT_143d4a31a = 0x202;
  _DAT_143d4a31c = 0x202;
  _DAT_143d4a31e = 0x202;
  pu_v2 = (short *)CRI_FILL_ADDR(DAT_143d4a320);
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0xa01;
    pu_v2 = pu_v2 + 1;
  }
  return;
}

// @0x140063b60
void mpvvlc_InitMbTypeBpic()
{
  longlong l_v1;
  short *pu_v2;
  
  *(unsigned short*)&DAT_143d4a080 = 0x1f00;
  _DAT_143d4a082 = 0x1106;
  _DAT_143d4a084 = 0x1606;
  _DAT_143d4a086 = 0x1a06;
  _DAT_143d4a088 = 0x1e05;
  _DAT_143d4a08a = 0x1e05;
  _DAT_143d4a08c = 0x105;
  _DAT_143d4a08e = 0x105;
  _DAT_143d4a090 = 0x804;
  _DAT_143d4a092 = 0x804;
  _DAT_143d4a094 = 0x804;
  _DAT_143d4a096 = 0x804;
  _DAT_143d4a098 = 0xa04;
  _DAT_143d4a09a = 0xa04;
  _DAT_143d4a09c = 0xa04;
  _DAT_143d4a09e = 0xa04;
  _DAT_143d4a0a0 = 0x403;
  _DAT_143d4a0a2 = 0x403;
  _DAT_143d4a0a4 = 0x403;
  _DAT_143d4a0a6 = 0x403;
  _DAT_143d4a0a8 = 0x403;
  _DAT_143d4a0aa = 0x403;
  _DAT_143d4a0ac = 0x403;
  _DAT_143d4a0ae = 0x403;
  _DAT_143d4a0b0 = 0x603;
  _DAT_143d4a0b2 = 0x603;
  _DAT_143d4a0b4 = 0x603;
  _DAT_143d4a0b6 = 0x603;
  _DAT_143d4a0b8 = 0x603;
  _DAT_143d4a0ba = 0x603;
  _DAT_143d4a0bc = 0x603;
  _DAT_143d4a0be = 0x603;
  pu_v2 = (short *)CRI_FILL_ADDR(DAT_143d4a0c0);
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0xc02;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = (short *)CRI_FILL_ADDR(DAT_143d4a0e0);
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0xe02;
    pu_v2 = pu_v2 + 1;
  }
  return;
}

// @0x140063cb0
void mpvvlc_InitMotion()
{
  short *p;
  int i;
  int k;

  p = (short *)CRI_FILL_ADDR(DAT_143d4a100);
  for (k = 0; k < 0x18; k++) {
    *p++ = 0x7f;
  }
  p = (short *)CRI_FILL_ADDR(DAT_143d4a130);
  for (i = 16; i >= 11; i--) {
    *p++ = (short)(i & 0xff | 0xb00);
    *p++ = (short)(-i & 0xff | 0xb00);
  }
  for (i = 10; i >= 8; i--) {
    for (k = 0; k < 2; k++) *p++ = (short)(i & 0xff | 0xa00);
    for (k = 0; k < 2; k++) *p++ = (short)(-i & 0xff | 0xa00);
  }
  for (i = 7; i >= 5; i--) {
    for (k = 0; k < 8; k++) *p++ = (short)(i & 0xff | 0x800);
    for (k = 0; k < 8; k++) *p++ = (short)(-i & 0xff | 0x800);
  }
  *(unsigned short*)&DAT_143d4a2c0 = 0x7f;
  _DAT_143d4a2c2 = 0x7f;
  for (k = 0; k < 0x10; k++) {
    *p++ = 0x704;
  }
  for (k = 0; k < 0x10; k++) {
    *p++ = 0x7fc;
  }
  _DAT_143d4a2c4 = 0x503;
  _DAT_143d4a2c6 = 0x5fd;
  _DAT_143d4a2c8 = 0x402;
  _DAT_143d4a2ca = 0x402;
  _DAT_143d4a2cc = 0x4fe;
  _DAT_143d4a2ce = 0x4fe;
  _DAT_143d4a2d0 = 0x301;
  _DAT_143d4a2d2 = 0x301;
  _DAT_143d4a2d4 = 0x301;
  _DAT_143d4a2d6 = 0x301;
  _DAT_143d4a2d8 = 0x3ff;
  _DAT_143d4a2da = 0x3ff;
  _DAT_143d4a2dc = 0x3ff;
  _DAT_143d4a2de = 0x3ff;
  p = (short *)CRI_FILL_ADDR(DAT_143d4a2e0);
  for (k = 0; k < 0x10; k++) {
    *p++ = 0x100;
  }
  return;
}
// @0x140063eb0
cri_u8 mpvvlc_InitCbpSub1(cri_any cri_p0)
{
  short *arg1 = cri_p0;
  *arg1 = 0;
  arg1[1] = 0;
  arg1[2] = 0xe709;
  arg1[3] = 0xdb09;
  arg1[4] = 0xfb09;
  arg1[5] = 0xf709;
  arg1[6] = 0xef09;
  arg1[7] = 0xdf09;
  arg1[8] = 0xba08;
  arg1[9] = 0xba08;
  arg1[10] = 0xb608;
  arg1[0xb] = 0xb608;
  arg1[0xc] = 0xae08;
  arg1[0xd] = 0xae08;
  arg1[0xe] = 0x9e08;
  arg1[0xf] = 0x9e08;
  arg1[0x10] = 0x7908;
  arg1[0x11] = 0x7908;
  arg1[0x12] = 0x7508;
  arg1[0x13] = 0x7508;
  arg1[0x14] = 0x6d08;
  arg1[0x15] = 0x6d08;
  arg1[0x16] = 0x5d08;
  arg1[0x17] = 0x5d08;
  arg1[0x18] = 0xa608;
  arg1[0x19] = 0xa608;
  arg1[0x1a] = 0x9a08;
  arg1[0x1b] = 0x9a08;
  arg1[0x1c] = 0x6508;
  arg1[0x1d] = 0x6508;
  arg1[0x1e] = 0x5908;
  arg1[0x1f] = 0x5908;
  arg1[0x20] = 0xeb08;
  arg1[0x21] = 0xeb08;
  arg1[0x22] = 0xd708;
  arg1[0x23] = 0xd708;
  arg1[0x24] = 0xf308;
  arg1[0x25] = 0xf308;
  arg1[0x26] = 53000;
  arg1[0x27] = 53000;
  arg1[0x28] = 0xaa08;
  arg1[0x29] = 0xaa08;
  arg1[0x2a] = 0x9608;
  arg1[0x2b] = 0x9608;
  arg1[0x2c] = 0xb208;
  arg1[0x2d] = 0xb208;
  arg1[0x2e] = 0x8e08;
  arg1[0x2f] = 0x8e08;
  arg1[0x30] = 0x6908;
  arg1[0x31] = 0x6908;
  arg1[0x32] = 0x5508;
  arg1[0x33] = 0x5508;
  arg1[0x34] = 0x7108;
  arg1[0x35] = 0x7108;
  arg1[0x36] = 0x4d08;
  arg1[0x37] = 0x4d08;
  arg1[0x38] = 0xe308;
  arg1[0x39] = 0xe308;
  arg1[0x3a] = 0xd308;
  arg1[0x3b] = 0xd308;
  arg1[0x3c] = 0xcb08;
  arg1[0x3d] = 0xcb08;
  arg1[0x3e] = 0xc708;
  arg1[0x3f] = 0xc708;
  return (cri_u8)(arg1 + 0x40);
}

// @0x140064070
cri_u2 * mpvvlc_InitCbpSub2(cri_any cri_p0)
{
  short *arg1 = cri_p0;
  longlong l_v1;
  short *pu_v2;
  
  *arg1 = (short)0xa207;
  arg1[1] = (short)0xa207;
  arg1[2] = (short)0xa207;
  arg1[3] = (short)0xa207;
  arg1[4] = (short)0x9207;
  arg1[5] = (short)0x9207;
  arg1[6] = (short)0x9207;
  arg1[7] = (short)0x9207;
  arg1[8] = (short)0x8a07;
  arg1[9] = (short)0x8a07;
  arg1[10] = (short)0x8a07;
  arg1[0xb] = (short)0x8a07;
  arg1[0xc] = (short)0x8607;
  arg1[0xd] = (short)0x8607;
  arg1[0xe] = (short)0x8607;
  arg1[0xf] = (short)0x8607;
  arg1[0x10] = 0x6107;
  arg1[0x11] = 0x6107;
  arg1[0x12] = 0x6107;
  arg1[0x13] = 0x6107;
  arg1[0x14] = 0x5107;
  arg1[0x15] = 0x5107;
  arg1[0x16] = 0x5107;
  arg1[0x17] = 0x5107;
  arg1[0x18] = 0x4907;
  arg1[0x19] = 0x4907;
  arg1[0x1a] = 0x4907;
  arg1[0x1b] = 0x4907;
  arg1[0x1c] = 0x4507;
  arg1[0x1d] = 0x4507;
  arg1[0x1e] = 0x4507;
  arg1[0x1f] = 0x4507;
  arg1[0x20] = (short)0xff06;
  arg1[0x21] = (short)0xff06;
  arg1[0x22] = (short)0xff06;
  arg1[0x23] = (short)0xff06;
  arg1[0x24] = (short)0xff06;
  arg1[0x25] = (short)0xff06;
  arg1[0x26] = (short)0xff06;
  arg1[0x27] = (short)0xff06;
  arg1[0x28] = (short)0xc306;
  arg1[0x29] = (short)0xc306;
  arg1[0x2a] = (short)0xc306;
  arg1[0x2b] = (short)0xc306;
  arg1[0x2c] = (short)0xc306;
  arg1[0x2d] = (short)0xc306;
  arg1[0x2e] = (short)0xc306;
  arg1[0x2f] = (short)0xc306;
  arg1[0x30] = 0x2406;
  arg1[0x31] = 0x2406;
  arg1[0x32] = 0x2406;
  arg1[0x33] = 0x2406;
  arg1[0x34] = 0x2406;
  arg1[0x35] = 0x2406;
  arg1[0x36] = 0x2406;
  arg1[0x37] = 0x2406;
  arg1[0x38] = 0x1806;
  arg1[0x39] = 0x1806;
  arg1[0x3a] = 0x1806;
  arg1[0x3b] = 0x1806;
  arg1[0x3c] = 0x1806;
  arg1[0x3d] = 0x1806;
  arg1[0x3e] = 0x1806;
  arg1[0x3f] = 0x1806;
  pu_v2 = arg1 + 0x40;
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = (short)0xbe05;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0x50;
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = (short)0x8205;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0x60;
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x7d05;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0x70;
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x4105;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0x80;
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x3805;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0x90;
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x3405;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0xa0;
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x2c05;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0xb0;
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x1c05;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0xc0;
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x2805;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0xd0;
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x1405;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0xe0;
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x3005;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0xf0;
  for (l_v1 = 0x10; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0xc05;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0x100;
  for (l_v1 = 0x20; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x2004;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0x120;
  for (l_v1 = 0x20; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x1004;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0x140;
  for (l_v1 = 0x20; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x804;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0x160;
  for (l_v1 = 0x20; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x404;
    pu_v2 = pu_v2 + 1;
  }
  pu_v2 = arg1 + 0x180;
  for (l_v1 = 0x40; l_v1 != 0; l_v1 = l_v1 + -1) {
    *pu_v2 = 0x3c03;
    pu_v2 = pu_v2 + 1;
  }
  return (cri_u2 *)&arg1[0x1c0];
}

// @0x140064360
void mpvvlc_InitDcSizY()
{
  int i;
  cri_u1 *p = DAT_143d4a340;

  for (i = 0; i < 0x20; i++) {
    *p++ = 0x12;
  }
  for (i = 0; i < 0x20; i++) {
    *p++ = 0x22;
  }
  for (i = 0; i < 0x10; i++) {
    *p++ = 0x3;
  }
  for (i = 0; i < 0x10; i++) {
    *p++ = 0x33;
  }
  for (i = 0; i < 0x10; i++) {
    *p++ = 0x43;
  }
  for (i = 0; i < 0x8; i++) {
    *p++ = 0x54;
  }
  for (i = 0; i < 0x4; i++) {
    *p++ = 0x65;
  }
  *p++ = 0x76;
  *p++ = 0x76;
  *p++ = 0x87;
  *p++ = 0x87;
  return;
}

// @0x140064440
void mpvvlc_InitDcSizC()
{
  int i;
  cri_u1 *p = DAT_143d4a400;

  for (i = 0; i < 0x20; i++) {
    *p++ = 0x2;
  }
  for (i = 0; i < 0x20; i++) {
    *p++ = 0x12;
  }
  for (i = 0; i < 0x20; i++) {
    *p++ = 0x22;
  }
  for (i = 0; i < 0x10; i++) {
    *p++ = 0x33;
  }
  for (i = 0; i < 0x8; i++) {
    *p++ = 0x44;
  }
  for (i = 0; i < 0x4; i++) {
    *p++ = 0x55;
  }
  *p++ = 0x66;
  *p++ = 0x66;
  *p++ = 0x77;
  *p++ = 0x88;
  return;
}

// @0x140064510
void mpvvlc2_InitDcSizY()
{
  int i;
  cri_u1 *p = DAT_143d4a480;

  for (i = 0; i < 0x100; i++) {
    *p++ = 0x12;
  }
  for (i = 0; i < 0x100; i++) {
    *p++ = 0x22;
  }
  for (i = 0; i < 0x80; i++) {
    *p++ = 0x3;
  }
  for (i = 0; i < 0x80; i++) {
    *p++ = 0x33;
  }
  for (i = 0; i < 0x80; i++) {
    *p++ = 0x43;
  }
  for (i = 0; i < 0x40; i++) {
    *p++ = 0x54;
  }
  for (i = 0; i < 0x20; i++) {
    *p++ = 0x65;
  }
  for (i = 0; i < 0x10; i++) {
    *p++ = 0x76;
  }
  for (i = 0; i < 0x8; i++) {
    *p++ = 0x87;
  }
  for (i = 0; i < 0x4; i++) {
    *p++ = 0x98;
  }
  *p++ = 0xa9;
  *p++ = 0xa9;
  *p++ = 0xb9;
  *p++ = 0xb9;
  return;
}

// @0x140064640
void mpvvlc2_InitDcSizC()
{
  int i;
  cri_u1 *p = DAT_143d49580;

  for (i = 0; i < 0x100; i++) {
    *p++ = 0x2;
  }
  for (i = 0; i < 0x100; i++) {
    *p++ = 0x12;
  }
  for (i = 0; i < 0x100; i++) {
    *p++ = 0x22;
  }
  for (i = 0; i < 0x80; i++) {
    *p++ = 0x33;
  }
  for (i = 0; i < 0x40; i++) {
    *p++ = 0x44;
  }
  for (i = 0; i < 0x20; i++) {
    *p++ = 0x55;
  }
  for (i = 0; i < 0x10; i++) {
    *p++ = 0x66;
  }
  for (i = 0; i < 0x8; i++) {
    *p++ = 0x77;
  }
  for (i = 0; i < 0x4; i++) {
    *p++ = 0x88;
  }
  *p++ = 0x99;
  *p++ = 0x99;
  *p++ = 0xaa;
  *p++ = 0xba;
  return;
}

// @0x140064760
void mpvvlc_InitIntRunLevel()
{
  longlong *t8;
  cri_u4 *t4;
  cri_u4 *p;
  int k;

  // One table: the exe keeps the source order of the 8- and 4-byte stores.
  t8 = (longlong *)CRI_FILL_ADDR(DAT_143d49d80);
  t4 = (cri_u4 *)t8;
  t8[0] = 0;
  t8[1] = 0;
  t8[2] = 0x6404000064040;
  t8[3] = 0x6404000064040;
  t8[4] = 0x8020200080202;
  t4[0x20] = 0x9010d;
  t8[5] = 0x8010900080109;
  t4[0x21] = 0x90600;
  t8[6] = 0x8040000080400;
  t4[0x22] = 0x9010c;
  t8[7] = 0x8010800080108;
  t4[0x23] = 0x9010b;
  t8[8] = 0x7010700070107;
  t8[9] = 0x7010700070107;
  t8[10] = 0x7010600070106;
  t8[11] = 0x7010600070106;
  t8[12] = 0x7020100070201;
  t8[13] = 0x7020100070201;
  t8[14] = 0x7010500070105;
  t8[15] = 0x7010500070105;
  t8[20] = 0x6030000060300;
  t8[21] = 0x6030000060300;
  t8[22] = 0x6030000060300;
  t8[23] = 0x6030000060300;
  t4[0x24] = 0x90203;
  t8[24] = 0x6010400060104;
  t8[25] = 0x6010400060104;
  t8[26] = 0x6010400060104;
  t8[27] = 0x6010400060104;
  t4[0x25] = 0x90301;
  t8[28] = 0x6010300060103;
  t8[29] = 0x6010300060103;
  t8[30] = 0x6010300060103;
  t8[31] = 0x6010300060103;
  t4[0x26] = 0x90500;
  t8[32] = 0x5020000050200;
  t8[33] = 0x5020000050200;
  t8[34] = 0x5020000050200;
  t8[35] = 0x5020000050200;
  t8[36] = 0x5020000050200;
  t8[37] = 0x5020000050200;
  t8[38] = 0x5020000050200;
  t8[39] = 0x5020000050200;
  t8[40] = 0x5010200050102;
  t8[41] = 0x5010200050102;
  t8[42] = 0x5010200050102;
  t8[43] = 0x5010200050102;
  t8[44] = 0x5010200050102;
  t8[45] = 0x5010200050102;
  t8[46] = 0x5010200050102;
  t8[47] = 0x5010200050102;
  t4[0x27] = 0x9010a;
  p = t4 + 0x60;
  for (k = 0; k < 0x20; k++) {
    *p++ = 0x40101;
  }
  return;
}
// @0x140064990
void thunk_FUN_140064760()
{
  mpvvlc_InitIntRunLevel();   // the exe's thunk is a jmp to mpvvlc_InitIntRunLevel
}

// @0x1400649a0
void mpvvlc_SetDflPtr()
{
  DAT_143d74a30 = (longlong)CRI_FILL_ADDR(DAT_143d4a880);
  DAT_143d749f0 = (longlong)CRI_FILL_ADDR(DAT_143d4a240);
  DAT_143d74a00 = (longlong)CRI_FILL_ADDR(DAT_143d4aa80);
  DAT_143d749f8 = (longlong)CRI_FILL_ADDR(DAT_143d4a200);
  DAT_143d749e0 = (longlong)CRI_FILL_ADDR(DAT_143d49f80);
  DAT_143d749d8 = (longlong)CRI_FILL_ADDR(DAT_143d4a3c0);
  DAT_143d749d0 = (longlong)CRI_FILL_ADDR(DAT_143d4a300);
  DAT_143d74a08 = (longlong)CRI_FILL_ADDR(DAT_143d4a080);
  DAT_143d74a38 = (longlong)CRI_FILL_ADDR(DAT_143d4a100);
  DAT_143d749c8 = (longlong)CRI_FILL_ADDR(DAT_143d4a2c0);
  DAT_143d74a20 = (longlong)CRI_FILL_ADDR(DAT_143d49980);
  DAT_143d749e8 = (longlong)CRI_FILL_ADDR(DAT_143d4a340);
  DAT_143d74a28 = (longlong)CRI_FILL_ADDR(DAT_143d4a400);
  DAT_143d74a48 = (longlong)CRI_FILL_ADDR(DAT_143d4a480);
  DAT_143d74a18 = (longlong)CRI_FILL_ADDR(DAT_143d49580);
  DAT_143d74a50 = (longlong)CRI_FILL_ADDR(DAT_1431bbbd8);
  DAT_143d749c0 = (longlong)CRI_FILL_ADDR(DAT_1431bbbf8);
  DAT_143d749b8 = (longlong)CRI_FILL_ADDR(DAT_1431bbc18);
  DAT_143d74a58 = (longlong)CRI_FILL_ADDR(DAT_1431bbc38);
  DAT_143d74a10 = (longlong)CRI_FILL_ADDR(DAT_1431bbc58);
  DAT_143d74a40 = (longlong)CRI_FILL_ADDR(DAT_1431bbc78);
  DAT_143d74a60 = (longlong)CRI_FILL_ADDR(DAT_143d49d80);
  return;
}

// @0x140064ae0
longlong mpvvlc_SetVlcRunLevel(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  arg1 = arg1 + -0x200;
  DAT_143d74a60 = arg1;
  UTY_MemcpyDword((void *)arg1,&DAT_143d49d80,0x80);
  arg1 = arg1 + -0x10;
  DAT_143d74a40 = arg1;
  UTY_MemcpyDword((void *)arg1,&DAT_1431bbc78,4);
  arg1 = arg1 + -0x20;
  DAT_143d74a10 = arg1;
  UTY_MemcpyDword((void *)arg1,&DAT_1431bbc58,8);
  arg1 = arg1 + -0x20;
  DAT_143d74a58 = arg1;
  UTY_MemcpyDword((void *)arg1,&DAT_1431bbc38,8);
  arg1 = arg1 + -0x20;
  DAT_143d749b8 = arg1;
  UTY_MemcpyDword((void *)arg1,&DAT_1431bbc18,8);
  arg1 = arg1 + -0x20;
  DAT_143d749c0 = arg1;
  UTY_MemcpyDword((void *)arg1,&DAT_1431bbbf8,8);
  arg1 = arg1 + -0x20;
  DAT_143d74a50 = arg1;
  UTY_MemcpyDword((void *)arg1,&DAT_1431bbbd8,8);
  return arg1;
}

// @0x140064be0
longlong mpvvlc_SetVlcDcSiz(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  arg1 = arg1 + -0x80;
  DAT_143d749e8 = arg1;
  UTY_MemcpyDword((void *)arg1,&DAT_143d4a340,0x20);
  arg1 = arg1 + -0x80;
  DAT_143d74a28 = arg1;
  UTY_MemcpyDword((void *)arg1,&DAT_143d4a400,0x20);
  return arg1;
}

// @0x140064c30
longlong mpvvlc_SetVlcMotion(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  arg1 = arg1 + -0x100;
  DAT_143d74a38 = arg1;
  UTY_MemcpyDword((void *)arg1,&DAT_143d4a100,0x40);
  arg1 = arg1 + -0x40;
  DAT_143d749c8 = arg1;
  UTY_MemcpyDword((void *)arg1,&DAT_143d4a2c0,0x10);
  return arg1;
}

// @0x140064c90
longlong mpvvlc_SetVlcMbType(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  arg1 = arg1 + -0x40;
  DAT_143d749d0 = arg1;
  UTY_MemcpyDword((void *)arg1,&DAT_143d4a300,0x10);
  arg1 = arg1 + -0x80;
  DAT_143d74a08 = arg1;
  UTY_MemcpyDword((void *)arg1,&DAT_143d4a080,0x20);
  return arg1;
}

// @0x140064ce0
void mpvvlc_InitMbai()
{
  mpvvlc_InitMbaiIpic();
  mpvvlc_InitMbaiPpic();
  mpvvlc_InitMbaiBpic();
  return;
}

// @0x140064d00
void mpvvlc_InitMbType()
{
  mpvvlc_InitMbTypePpic();
  mpvvlc_InitMbTypeBpic();
  return;
}

// @0x140064d20
void mpvvlc_InitCbp()
{
  cri_u8 u_v1;
  
  u_v1 = mpvvlc_InitCbpSub1(&DAT_143d49980);
  mpvvlc_InitCbpSub2(u_v1);
  return;
}

// @0x140064d40
void mpvvlc_InitDcSiz()
{
  mpvvlc_InitDcSizY();
  mpvvlc_InitDcSizC();
  mpvvlc2_InitDcSizY();
  mpvvlc2_InitDcSizC();
  return;
}

// @0x140064d60
void mpvvlc_SetupVlc(longlong arg1)
{
  cri_u8 u_v1;
  
  u_v1 = mpvvlc_SetVlcRunLevel(arg1 + 0x5b0);
  u_v1 = mpvvlc_SetVlcDcSiz(u_v1);
  u_v1 = mpvvlc_SetVlcMotion(u_v1);
  mpvvlc_SetVlcMbType(u_v1);
  return;
}

// @0x140064d90
void MPVVLC_Init(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  mpvvlc_InitMbai();
  mpvvlc_InitMbType();
  mpvvlc_InitMotion();
  mpvvlc_InitCbp();
  mpvvlc_InitDcSiz();
  thunk_FUN_140064760();                // the exe calls the jmp thunk at 0x140064990
  mpvvlc_SetDflPtr();
  if (arg1 != 0) {
    mpvvlc_SetupVlc(arg1);
  }
  return;
}

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x140064dd0
void UTY_MemcpyDword(void *cri_p0, const void *cri_p1, ulonglong n)
{
  const cri_u4 *src = (const cri_u4 *)cri_p1;
  cri_u4 *dst = (cri_u4 *)cri_p0;
  ulonglong k;
  cri_u4 a;
  cri_u4 b;
  cri_u4 c;
  cri_u4 d;

  for (k = n & 0xf; k != 0; k--) {
    *dst++ = *src++;
  }
  for (k = n >> 4; k != 0; k--) {
    a = *src;
    b = src[1];
    c = src[2];
    d = src[3];
    *dst = a;
    dst[1] = b;
    dst[2] = c;
    dst[3] = d;
    a = src[4];
    b = src[5];
    c = src[6];
    d = src[7];
    dst[4] = a;
    dst[5] = b;
    dst[6] = c;
    dst[7] = d;
    a = src[8];
    b = src[9];
    c = src[10];
    d = src[11];
    dst[8] = a;
    dst[9] = b;
    dst[10] = c;
    dst[11] = d;
    a = src[12];
    b = src[13];
    c = src[14];
    d = src[15];
    dst[12] = a;
    dst[13] = b;
    dst[14] = c;
    dst[15] = d;
    dst = dst + 0x10;
    src = src + 0x10;
  }
  return;
}
// @0x140064eb0
void * MEM_Copy(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  void *arg1 = cri_p0;
  void *arg2 = cri_p1;
  size_t arg3 = cri_p2;
  memcpy(arg1,arg2,arg3);
  return arg1;
}

// @0x140064ed0
void * FUN_140064ed0(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  void *arg1 = cri_p0;
  void *arg2 = cri_p1;
  size_t arg3 = cri_p2;
  memcpy(arg1,arg2,arg3);
  return arg1;
}

// @0x140064ef0
void * FUN_140064ef0(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  void *arg1 = cri_p0;
  void *arg2 = cri_p1;
  size_t arg3 = cri_p2;
  memcpy(arg1,arg2,arg3);
  return arg1;
}

// @0x140064f10
void * FUN_140064f10(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  void *arg1 = cri_p0;
  void *arg2 = cri_p1;
  size_t arg3 = cri_p2;
  memcpy(arg1,arg2,arg3);
  return arg1;
}

// @0x140064f70
void UTY_MemsetDword(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  longlong arg1 = cri_p0;
  cri_u4 arg2 = cri_p1;
  ulonglong arg3 = cri_p2;
  ulonglong u_v1;
  cri_u4 *pu_v2;
  ulonglong u_v3;
  
  pu_v2 = (cri_u4 *)(arg1 + arg3 * 4);
  u_v3 = arg3 & 0xf;
  while (u_v3 != 0) {
    pu_v2 = pu_v2 + -1;
    *pu_v2 = arg2;
    u_v3 = u_v3 - 1;
  }
  for (arg3 = arg3 >> 4; arg3 != 0; arg3 = arg3 - 1) {
    pu_v2[-1] = arg2;
    pu_v2[-2] = arg2;
    pu_v2[-3] = arg2;
    pu_v2[-4] = arg2;
    pu_v2[-5] = arg2;
    pu_v2[-6] = arg2;
    pu_v2[-7] = arg2;
    pu_v2[-8] = arg2;
    pu_v2[-9] = arg2;
    pu_v2[-10] = arg2;
    pu_v2[-0xb] = arg2;
    pu_v2[-0xc] = arg2;
    pu_v2[-0xd] = arg2;
    pu_v2[-0xe] = arg2;
    pu_v2[-0xf] = arg2;
    pu_v2 = pu_v2 + -0x10;
    *pu_v2 = arg2;
  }
  return;
}

// @0x140064fe0
void thunk_FUN_140050520()
{
  MPVMULTI_Init();   // the exe's thunk is a jmp to MPVMULTI_Init (sfr_cri_05b)
}

// @0x140064ff0
void thunk_FUN_140050670()
{
  MPVMULTI_Finish();   // the exe's thunk is a jmp to MPVMULTI_Finish (sfr_cri_05b)
}

// @0x140065000
void MPVSL_Create(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  longlong l_v1;
  
  l_v1 = MPVMULTI_Create();
  *(longlong *)((char *)arg1 + 0x18f8) = l_v1;
  if (l_v1 != 0) {
    MPVMULTI_SetProcessorMask(l_v1,*(cri_u4 *)((char *)arg1 + 0x1574));
  }
  return;
}

// @0x140065030
void MPVSL_Destroy(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  if (*(longlong *)((char *)arg1 + 0x18f8) != 0) {
    MPVMULTI_Destroy((unsigned int *)(*(longlong *)((char *)arg1 + 0x18f8)));  // the exe passes the 0x18f8 field (0x140065039)
    *(cri_u8 *)((char *)arg1 + 0x18f8) = 0;
  }
  return;
}

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x140065060
void MPVSL_DecSliceOne(longlong arg1, longlong *arg2, int *arg3)
#ifndef MS2_GMS2
{
  int mbx;
  int mby;
  int row;
  int pos;
  uint hdr;
  uint low;
  uint next;
  cri_u1 *cur;
  struct Chunk { void *Data; int Size; } loc_48;
  
  arg3[3] = -1;
  *arg3 = 0;
  arg3[1] = 0;
  arg3[2] = 0;
  arg3[5] = 0;
  arg3[4] = -1;
  mbx = *(int *)((char *)arg1 + 0x162c);
  mby = *(int *)((char *)arg1 + 0x1630);
  *(cri_u4 *)((char *)arg1 + 0x18ec) = 0;
  *(cri_u4 *)((char *)arg1 + 0x1830) = *(cri_u4 *)((char *)arg1 + 0x1580);
  (**(cri_code **)(*arg2 + 0x30))(arg2,1,0x7fffffff,arg1 + 0x1800);
  // The slice start code (00 00 01 xx) sits in the first word; low/next are the bit window after it.
  cur = (cri_u1 *)(*(ulonglong *)((char *)arg1 + 0x1800) & 0xfffffffffffffffc);
  pos = (int)((uint)*(ulonglong *)((char *)arg1 + 0x1800) << 3);
  pos -= (int)((uint)(ulonglong)cur << 3);
  next = CRI06_BE32(cur[0],cur[1],cur[2],cur[3]) << pos;
  low = CRI06_BE32(cur[4],cur[5],cur[6],cur[7]);
  if (pos != 0) {
    hdr = low >> (0x20 - pos) | next;
    low <<= pos;
  }
  else {
    hdr = next;
  }
  row = (hdr & 0xff) - 1;
  next = CRI06_BE32(cur[8],cur[9],cur[10],cur[11]);
  cur += 0xc;
  *(int *)((char *)arg1 + 0x1798) = row;
  *(cri_u4 *)((char *)arg1 + 0x179c) = 0xffffffff;
  *(int *)((char *)arg1 + 0x1794) = *(int *)((char *)arg1 + 0x15a0) * row - 1;
  // quantiser_scale_code (5 bits)
  if (pos >= 0x1b) {
    pos -= 0x1b;
    if (pos != 0) {
      *(uint *)((char *)arg1 + 0x1748) = (next >> (5 - pos) | low) >> 0x1b;
      low = next << pos;
    }
    else {
      *(uint *)((char *)arg1 + 0x1748) = low >> 0x1b;
      low = next;
    }
    next = CRI06_BE32(cur[0],cur[1],cur[2],cur[3]);
    cur += 4;
  }
  else {
    pos += 5;
    *(uint *)((char *)arg1 + 0x1748) = low >> 0x1b;
    low <<= 5;
  }
  MPVDEC_ResetMv((CriMpvDecoderState *)((char *)arg1 + 0x174c));
  MPVDEC_ResetMv((CriMpvDecoderState *)((char *)arg1 + 6000));
  MPVDEC_ResetDc((CriMpvDecoderState *)arg1);
  // extra_bit_slice + extra_information_slice (9 bits each)
  while ((int)low < 0) {
    pos += 9;
    if (pos >= 0x20) {
      low = next;
      next = CRI06_BE32(cur[0],cur[1],cur[2],cur[3]);
      pos -= 0x20;
      low <<= pos;
      cur += 4;
    }
    else {
      low <<= 9;
    }
    if (*(int *)((char *)arg1 + 0x1808) <= ((pos + 7) >> 3) - *(int *)((char *)arg1 + 0x1800) - 8 + (int)(ulonglong)cur) {
      return;
    }
  }
  pos += 1;
  if (pos >= 0x20) {
    pos -= 0x20;
    cur += 4;
  }
  *(uint *)((char *)arg1 + 0x1810) = pos & 7;
  SJ_SplitChunk((__int64 *)((char *)arg1 + 0x1800),
                (((pos - (pos & 7)) + 7) >> 3) - *(int *)((char *)arg1 + 0x1800) - 8 + (int)(ulonglong)cur,
                (__int64 *)((char *)arg1 + 0x1800),(__int64 *)&loc_48);
  (**(cri_code **)(*arg2 + 0x40))(arg2,0,arg1 + 0x1800);
  (**(cri_code **)(*arg2 + 0x38))(arg2,1,&loc_48);
  (**(cri_code **)((char *)arg1 + 0x16f0))(arg1,arg2);
  if (*(int *)((char *)arg1 + 0x1794) >= *(int *)((char *)arg1 + 0x17a0)) {
    arg3[5] = 1;
  }
  *arg3 = *(int *)((char *)arg1 + 0x162c) - mbx;
  arg3[1] = *(int *)((char *)arg1 + 0x1630) - mby;
  arg3[2] = *(int *)((char *)arg1 + 0x18ec);
  MPVCONCEAL_GetMbaInfo(arg1,(unsigned int *)(arg3 + 3),(unsigned int *)(arg3 + 4));
  return;
}
#else   // MS2_GMS2
{
  int mbx;
  int mby;
  int row;
  int pos;
  uint hdr;
  uint buf;
  uint nxt;
  cri_u1 *p;
  struct Chunk { void *Data; int Size; } loc_48;
  
  arg3[3] = -1;
  *arg3 = 0;
  arg3[1] = 0;
  arg3[2] = 0;
  arg3[5] = 0;
  arg3[4] = -1;
  mbx = *(int *)((char *)arg1 + 0x162c);
  mby = *(int *)((char *)arg1 + 0x1630);
  *(cri_u4 *)((char *)arg1 + 0x18ec) = 0;
  *(cri_u4 *)((char *)arg1 + 0x1830) = *(cri_u4 *)((char *)arg1 + 0x1580);
  (**(cri_code **)(*arg2 + 0x30))(arg2,1,0x7fffffff,arg1 + 0x1800);
  // The slice start code (00 00 01 xx) sits in the first word; buf/nxt are the bit window after it.
  p = (cri_u1 *)(*(ulonglong *)((char *)arg1 + 0x1800) & 0xfffffffffffffffc);
  pos = (int)((uint)*(ulonglong *)((char *)arg1 + 0x1800) << 3);
  pos -= (int)((uint)(ulonglong)p << 3);
  CRI06_READ32(buf, p)
  CRI06_READ32(nxt, p)
  buf <<= pos;
  if (pos != 0) {
    hdr = buf | nxt >> (32 - pos);
    buf = nxt << pos;
  }
  else {
    hdr = buf;
    buf = nxt;
  }
  CRI06_READ32(nxt, p)
  row = (hdr & 0xff) - 1;
  *(int *)((char *)arg1 + 0x1798) = row;
  *(cri_u4 *)((char *)arg1 + 0x179c) = 0xffffffff;
  *(int *)((char *)arg1 + 0x1794) = *(int *)((char *)arg1 + 0x15a0) * row - 1;
  // quantiser_scale_code (5 bits)
  CRI06_GETBITS(*(uint *)((char *)arg1 + 0x1748), 5)
  MPVDEC_ResetMv((CriMpvDecoderState *)((char *)arg1 + 0x174c));
  MPVDEC_ResetMv((CriMpvDecoderState *)((char *)arg1 + 6000));
  MPVDEC_ResetDc((CriMpvDecoderState *)arg1);
  // extra_bit_slice + extra_information_slice (9 bits each)
  while ((int)buf < 0) {
    pos += 9;
    if (pos >= 0x20) {
      pos -= 0x20;
      buf = nxt << pos;
      CRI06_READ32(nxt, p)
    }
    else {
      buf <<= 9;
    }
    if (*(int *)((char *)arg1 + 0x1808) <= ((pos + 7) >> 3) - *(int *)((char *)arg1 + 0x1800) - 8 + (int)(ulonglong)p) {
      return;
    }
  }
  pos += 1;
  if (pos >= 0x20) {
    pos -= 0x20;
    buf = nxt << pos;
    CRI06_READ32(nxt, p)
  }
  else {
    buf <<= 1;
  }
  *(uint *)((char *)arg1 + 0x1810) = pos & 7;
  SJ_SplitChunk((__int64 *)((char *)arg1 + 0x1800),
                (((pos - (pos & 7)) + 7) >> 3) - *(int *)((char *)arg1 + 0x1800) - 8 + (int)(ulonglong)p,
                (__int64 *)((char *)arg1 + 0x1800),(__int64 *)&loc_48);
  (**(cri_code **)(*arg2 + 0x40))(arg2,0,arg1 + 0x1800);
  (**(cri_code **)(*arg2 + 0x38))(arg2,1,&loc_48);
  (**(cri_code **)((char *)arg1 + 0x16f0))(arg1,arg2);
  if (*(int *)((char *)arg1 + 0x1794) >= *(int *)((char *)arg1 + 0x17a0)) {
    arg3[5] = 1;
  }
  *arg3 = *(int *)((char *)arg1 + 0x162c) - mbx;
  arg3[1] = *(int *)((char *)arg1 + 0x1630) - mby;
  arg3[2] = *(int *)((char *)arg1 + 0x18ec);
  MPVCONCEAL_GetMbaInfo(arg1,(unsigned int *)(arg3 + 3),(unsigned int *)(arg3 + 4));
  return;
}
#endif  // !MS2_GMS2

// @0x1400653b0
void * mpvsl_DuplicateObj(cri_any cri_p0, cri_any cri_p1)
{
  void *arg1 = cri_p0;
  int arg2 = cri_p1;
  void *_Dst;
  
  _Dst = (void *)((longlong)arg2 * 0x1980 + (longlong)arg1);
  memcpy(_Dst,arg1,0x1900);
  FUN_14004de60((__int64)_Dst);
  FUN_14004dfc0((__int64)_Dst);
  return _Dst;
}

// @0x1400653f0
void FUN_1400653f0(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  if (arg1 != 0) {
    *(int *)((char *)arg1 + 0x18f0) = 1;
  }
  return;
}

// @0x140065410
void FUN_140065410(cri_any cri_p0, cri_any cri_p1, cri_any cri_p2)
{
  longlong arg1 = cri_p0;
  cri_u4 arg2 = cri_p1;
  int arg3 = cri_p2;
  if (arg1 != 0) {
    *(cri_u4 *)((char *)arg1 + 0x18dc) = arg2;
    *(int *)((char *)arg1 + 0x1794) = arg3;
    *(int *)((char *)arg1 + 0x1798) = arg3 / *(int *)((char *)arg1 + 0x15a0);
    *(int *)((char *)arg1 + 0x179c) = arg3 % *(int *)((char *)arg1 + 0x15a0);
    (**(cri_code **)((char *)arg1 + 0x18d0))(arg1,arg3 % *(int *)((char *)arg1 + 0x15a0),arg3);  // the exe leaves rcx = arg1, edx = the idiv remainder, r8d = arg3
  }
  return;
}


#ifdef MS2_GMS2
// What MPVSL_DecPicture keeps on its frame: the chunk read, the result of one slice, and the task of the threaded way.
struct cri06_slres { int f0; int f4; int Count; int fc; int f10; int Last; };
struct cri06_sltask { longlong Handle; cri_u1 **Func; int f10; cri_u4 f14; cri_u4 f18; int Done; int MbCount; int SkipCount; cri_u2 SliceCount; };
#endif  // MS2_GMS2
// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x140065450
#ifndef MS2_GMS2
cri_u8 MPVSL_DecPicture(longlong arg1, longlong *arg2)
{
  uint u_v1;
  int i_v2;
  cri_u8 u_v3;
  ulonglong u_v4;
  uint u_v5;
  int i_v6;
  // one frame (exe rsp+0x20..0x72): &loc_68 and loc_58 are out-structs, &loc_40 is the MPVMULTI_DecPicture context
  __declspec(align(16)) cri_u8 frameq_[11];
  longlong &loc_68 = *(longlong *)(((cri_u1 *)frameq_) + 0);
  int &loc_60 = *(int *)(((cri_u1 *)frameq_) + 8);
  cri_u1 (&loc_58)[8] = *(cri_u1 (*)[8])(((cri_u1 *)frameq_) + 16);
  int &loc_50 = *(int *)(((cri_u1 *)frameq_) + 24);
  int &loc_44 = *(int *)(((cri_u1 *)frameq_) + 36);
  longlong &loc_40 = *(longlong *)(((cri_u1 *)frameq_) + 40);
  cri_u1 **&loc_38 = *(cri_u1 ** *)(((cri_u1 *)frameq_) + 48);
  cri_u4 &loc_30 = *(cri_u4 *)(((cri_u1 *)frameq_) + 56);
  cri_u4 &loc_2c = *(cri_u4 *)(((cri_u1 *)frameq_) + 60);
  cri_u4 &loc_28 = *(cri_u4 *)(((cri_u1 *)frameq_) + 64);
  int &loc_24 = *(int *)(((cri_u1 *)frameq_) + 68);
  int &loc_20 = *(int *)(((cri_u1 *)frameq_) + 72);
  int &loc_1c = *(int *)(((cri_u1 *)frameq_) + 76);
  cri_u2 &loc_18 = *(cri_u2 *)(((cri_u1 *)frameq_) + 80);
  
  MPVCONCEAL_StartFrame(arg1);  // the exe passes rcx through
  if (*(longlong *)((char *)arg1 + 0x18f8) != 0) {
    MPVMULTI_SetProcessorMask(*(longlong *)((char *)arg1 + 0x18f8),*(cri_u4 *)((char *)arg1 + 0x1574));
    loc_38 = &PTR_FUN_143a4a0d8;
    loc_2c = *(cri_u4 *)((char *)arg1 + 0x17a0);
    loc_28 = *(cri_u4 *)((char *)arg1 + 0x159c);
    loc_30 = 1;
    loc_40 = arg1;
    u_v3 = MPVMULTI_DecPicture(*(cri_u8 *)((char *)arg1 + 0x18f8),(unsigned __int64)arg2,arg1 + 0x1638,(unsigned __int64 *)&loc_40);
    if (loc_24 != 0) {
      *(int *)((char *)arg1 + 0x162c) = *(int *)((char *)arg1 + 0x162c) + loc_20;
      *(int *)((char *)arg1 + 0x1630) = *(int *)((char *)arg1 + 0x1630) + loc_1c;
      *(cri_u2 *)((char *)arg1 + 0x16a8) = loc_18;
      return u_v3;
    }
  }
  i_v6 = 0;
  *(cri_u2 *)((char *)arg1 + 0x16a8) = 0;
  i_v2 = *(int *)((char *)arg1 + 0x18f0);
  u_v1 = 0x101;
  while( true ) {
    if (i_v2 != 0) {
      return 0;
    }
    i_v2 = FUN_140052950(arg1,0xffffffff,(unsigned __int64)arg2);
    if (i_v2 != 0) {
      u_v3 = FUN_14004ff50(arg1,i_v2);
      return u_v3;
    }
    (**(cri_code **)(*arg2 + 0x30))(arg2,1,0x7fffffff,&loc_68);
    (**(cri_code **)(*arg2 + 0x38))(arg2,1,&loc_68);
    if ((loc_60 < 4) || (u_v4 = FUN_140053000((unsigned char *)loc_68), (u_v4 & 1) == 0)) break;
    u_v5 = *(byte *)(loc_68 + 3) | 0x100;
    if (u_v5 < u_v1) {
      *(int *)((char *)arg1 + 0x162c) = *(int *)((char *)arg1 + 0x162c) + 1;
      break;
    }
    *(short *)((char *)arg1 + 0x16a8) = *(short *)((char *)arg1 + 0x16a8) + 1;
    MPVSL_DecSliceOne(arg1,arg2,(int *)loc_58);
    i_v6 = i_v6 + loc_50;
    if (loc_44 != 0) break;
    i_v2 = *(int *)((char *)arg1 + 0x18f0);
    loc_44 = 0;
    u_v1 = u_v5;
  }
  if (*(int *)((char *)arg1 + 0x1794) != *(int *)((char *)arg1 + 0x17a0)) {
    *(int *)((char *)arg1 + 0x162c) = *(int *)((char *)arg1 + 0x162c) + 1;
    *(int *)((char *)arg1 + 0x1794) = *(int *)((char *)arg1 + 0x17a0) + 1;
    *(cri_u4 *)((char *)arg1 + 0x179c) = 0;
    *(cri_u4 *)((char *)arg1 + 0x1798) = *(cri_u4 *)((char *)arg1 + 0x15a4);
    (**(cri_code **)((char *)arg1 + 0x18d0))(arg1);
  }
  if (i_v6 == 0) {
    return 0;
  }
  *(int *)((char *)arg1 + 0x162c) = *(int *)((char *)arg1 + 0x162c) + i_v6;
  return 0;
}
#else   // MS2_GMS2
uint MPVSL_DecPicture(longlong arg1, longlong *arg2)
{
  cri06_chunk chunk;
  cri06_slres res;
  cri06_sltask task;
  uint code;
  uint last;
  int n;
  int err;
  cri_u8 ret;

  MPVCONCEAL_StartFrame(arg1);  // the exe passes rcx through
  if (*(longlong *)((char *)arg1 + 0x18f8) != 0) {
    MPVMULTI_SetProcessorMask(*(longlong *)((char *)arg1 + 0x18f8),*(cri_u4 *)((char *)arg1 + 0x1574));
    task.Handle = arg1;
    task.f10 = 1;
    task.Func = &PTR_FUN_143a4a0d8;
    task.f14 = *(cri_u4 *)((char *)arg1 + 0x17a0);
    task.f18 = *(cri_u4 *)((char *)arg1 + 0x159c);
    ret = MPVMULTI_DecPicture(*(cri_u8 *)((char *)arg1 + 0x18f8),(unsigned __int64)arg2,arg1 + 0x1638,(unsigned __int64 *)&task);
    if (task.Done != 0) {
      *(int *)((char *)arg1 + 0x162c) += task.MbCount;
      *(int *)((char *)arg1 + 0x1630) += task.SkipCount;
      *(cri_u2 *)((char *)arg1 + 0x16a8) = task.SliceCount;
      return ret;
    }
  }
  n = 0;
  *(cri_u2 *)((char *)arg1 + 0x16a8) = 0;
  last = 0x101;
  while (*(int *)((char *)arg1 + 0x18f0) == 0) {
    err = FUN_140052950(arg1,0xffffffff,(unsigned __int64)arg2);
    if (err != 0) {
      return FUN_14004ff50(arg1,err);
    }
    (**(cri_code **)(*arg2 + 0x30))(arg2,1,0x7fffffff,&chunk);
    (**(cri_code **)(*arg2 + 0x38))(arg2,1,&chunk);
    if (chunk.size < 4 || (FUN_140053000((unsigned char *)chunk.data) & 1) == 0) goto done;
    code = chunk.data[3] | 0x100;
    if (last > code) {
      *(int *)((char *)arg1 + 0x162c) += 1;
      goto done;
    }
    *(short *)((char *)arg1 + 0x16a8) += 1;
    last = code;
    MPVSL_DecSliceOne(arg1,arg2,(int *)&res);
    n += res.Count;
    if (res.Last != 0) goto done;
  }
  return 0;
done:
  if (*(int *)((char *)arg1 + 0x1794) != *(int *)((char *)arg1 + 0x17a0)) {
    *(int *)((char *)arg1 + 0x162c) += 1;
    *(int *)((char *)arg1 + 0x1794) = *(int *)((char *)arg1 + 0x17a0) + 1;
    *(cri_u4 *)((char *)arg1 + 0x179c) = 0;
    *(cri_u4 *)((char *)arg1 + 0x1798) = *(cri_u4 *)((char *)arg1 + 0x15a4);
    (**(cri_code **)((char *)arg1 + 0x18d0))(arg1);
  }
  if (n != 0) {
    *(int *)((char *)arg1 + 0x162c) += n;
  }
  return 0;
}
#endif  // !MS2_GMS2


#ifdef MS2_GMS2
// What the slices of one task found: errors by kind, the first and the last position, and the error of the last slice.
struct cri06_result { int Errors; int Unknown4; int Lost; int First; int Last; int Error; };
// The part of a decoder the slice task uses.
struct cri06_ply {
  char Unknown0[0x1544];
  int Conceal;           // 0x1544
  char Unknown1548[0x162c - 0x1548];
  int ErrorCount;        // 0x162c
  int ConcealCount;      // 0x1630
  char Unknown1634[0x18f0 - 0x1634];
  int Stop;              // 0x18f0
};
#endif  // MS2_GMS2
// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x140065660
void mpvsl_DecTaskOne(longlong arg1, cri_u8 arg2, int *arg3)
#ifndef MS2_GMS2
{
  int i_v1;
  ulonglong u_v2;
  int local_res8 [2];
  int local_res18 [2];
  // MPVSL_DecSliceOne fills one 6-int struct at rsp+0x20 in the exe.
  struct Slice { int W0, W1, W2, W3, W4, W5; } frame_;
  int &loc_28 = frame_.W0;
  int &loc_24 = frame_.W1;
  int &loc_20 = frame_.W2;
  int &loc_1c = frame_.W3;
  int &loc_18 = frame_.W4;
  int &loc_14 = frame_.W5;
  
  *arg3 = 0;
  arg3[1] = 0;
  arg3[2] = 0;
  arg3[3] = -1;
  arg3[4] = -1;
  arg3[5] = 0;
  u_v2 = FUN_140051ec0((__int64 *)arg2,(unsigned int *)local_res18);
  if ((u_v2 & 1) == 0) {
    return;
  }
  MPVCONCEAL_StartTask(arg1);
  do {
    MPVSL_DecSliceOne(arg1,(longlong *)arg2,&loc_28);
    arg3[1] = arg3[1] + loc_24;
    *arg3 = *arg3 + loc_28;
    arg3[2] = arg3[2] + loc_20;
    i_v1 = loc_20 + loc_28;
    if (i_v1 != 0) {
      *(int *)((char *)arg1 + 0x162c) = *(int *)((char *)arg1 + 0x162c) + i_v1;
      if (*(int *)((char *)arg1 + 0x1544) == 0) {
LAB_140065742:
        arg3[5] = loc_14;
        arg3[3] = loc_1c;
        arg3[4] = loc_18;
        return;
      }
      *(int *)((char *)arg1 + 0x1630) = *(int *)((char *)arg1 + 0x1630) + i_v1;
    }
    if ((((loc_14 != 0) || (*(int *)((char *)arg1 + 0x18f0) != 0)) ||
        (i_v1 = FUN_140052950(arg1,0xffffffff,arg2), i_v1 != 0)) ||
       (FUN_140051ec0((__int64 *)arg2,(unsigned int *)local_res8), local_res18[0] != local_res8[0])) goto LAB_140065742;
  } while( true );
}
#else   // MS2_GMS2
{
  cri06_ply* ply = (cri06_ply*)arg1;
  cri06_result* r = (cri06_result*)arg3;
  uint code, next;
  cri06_result slice;
  int errors;
  r->Errors = 0;
  r->Unknown4 = 0;
  r->Lost = 0;
  r->First = -1;
  r->Last = -1;
  r->Error = 0;
  if ((FUN_140051ec0((longlong*)arg2, &code) & 1) == 0) return;
  MPVCONCEAL_StartTask((longlong)ply);
  do {
    MPVSL_DecSliceOne((longlong)ply, (longlong*)arg2, (int*)&slice);
    r->Errors += slice.Errors;
    r->Unknown4 += slice.Unknown4;
    r->Lost += slice.Lost;
    errors = slice.Lost + slice.Errors;
    if (errors != 0) {
      ply->ErrorCount += errors;
      if (ply->Conceal == 0) break;
      ply->ConcealCount += errors;
    }
    if (slice.Error != 0 || ply->Stop != 0) break;
    if (FUN_140052950((longlong)ply, 0xffffffff, arg2) != 0) break;
    FUN_140051ec0((longlong*)arg2, &next);
  } while (code == next);
  r->First = slice.First;
  r->Last = slice.Last;
  r->Error = slice.Error;
}
#endif  // !MS2_GMS2

// @0x140065770
void MPVUMC_Init()
{
  M2VAMC_Init();
  M2VAPRD_Init();
  return;
}

// @0x140065790
void MPVUMC_Finish()
{
  return;
}

// @0x1400657a0
void MPVUMC_InitOutRfb(cri_any cri_p0)
{
  longlong arg1 = cri_p0;
  *(cri_u8 *)((char *)arg1 + 0x16b0) = *(cri_u8 *)((char *)arg1 + 0x1678);
  *(cri_u8 *)((char *)arg1 + 0x16b8) = *(cri_u8 *)((char *)arg1 + 0x1680);
  *(cri_u8 *)((char *)arg1 + 0x16c0) = *(cri_u8 *)((char *)arg1 + 0x1688);
  *(cri_u8 *)((char *)arg1 + 0x16c8) = *(cri_u8 *)((char *)arg1 + 0x1690);
  return;
}

// @0x1400657e0
void MPVUMC_EndOfFrame()
{
  return;
}

// MS2-FUNCTIONAL: transcribed from the decompile of the CRI vendor cri_code (VS2008 build, our toolset differs).
// @0x140065800
void FUN_140065800()
{
#ifndef MS2_GMS2
  static const double c[8] = {0.3535533905932738, 0.4903926402016152, 0.46193976625564337, 0.4157348061512726,
                              0.3535533905932738, 0.2777851165098011, 0.1913417161825449, 0.09754516100806414};
  double d_v1;
  double *pd_v2;
  double *pd_v3;
  double *pd_v4;
  
  pd_v4 = (double *)&DAT_1431bbc90;
  pd_v2 = (double *)&DAT_143d4abf8;
  do {
    d_v1 = *pd_v4;
    pd_v3 = pd_v2 + 8;
    pd_v4 = pd_v4 + 1;
    pd_v3[-9] = d_v1 * c[0];
    pd_v3[-8] = d_v1 * c[1];
    pd_v3[-7] = d_v1 * c[2];
    pd_v3[-6] = d_v1 * c[3];
    pd_v3[-5] = d_v1 * c[4];
    pd_v3[-4] = d_v1 * c[5];
    pd_v3[-3] = d_v1 * c[6];
    pd_v3[-2] = d_v1 * c[7];
    pd_v2 = pd_v3;
  } while ((longlong)pd_v3 < ((longlong)&DAT_143d4adf8));
  return;
#else   // MS2_GMS2
  static const double scale[8] = {0.3535533905932738, 0.4903926402016152, 0.46193976625564337, 0.4157348061512726,
                                  0.3535533905932738, 0.2777851165098011, 0.1913417161825449, 0.09754516100806414};
  int i;
  int j;

  for (i = 0; i < 8; i++) {
    for (j = 0; j < 8; j++) {
      DAT_143d4abf0[i][j] = scale[i] * scale[j];
    }
  }
#endif  // !MS2_GMS2
}

// @0x140065900
void DCT_FsriInitPa(void *arg1)
{
  memset(arg1,0,0x78);
  return;
}

// @0x140065940
int seq2dctfsir(int arg1)
{
  int i_v1;
  int i_v2;
  
  i_v2 = arg1 / 8;
  i_v1 = ((arg1 % 8) + (i_v2 / 4) * 8) * 4 + i_v2 % 4;
  if ((i_v1 < 0) || (i_v1 >= 0x100)) {
    DCTVER_Error(0xff040003);
  }
  return i_v1;
}

// @0x1400659a0
void DCT_FsriInitScanTbl(const cri_u1 *arg1, cri_u1 *arg2)
{
  cri_u1 u_v1;
  cri_u1 *pu_v2;
  longlong l_v3;
  
  l_v3 = 0x40;
  pu_v2 = arg2;
  do {
    u_v1 = seq2dctfsir((char)pu_v2[arg1 - arg2]);
    l_v3 = l_v3 + -1;
    *pu_v2 = u_v1;
    pu_v2 = pu_v2 + 1;
  } while (l_v3 != 0);
  return;
}

// @0x1400659f0
void initB0Tbl()
{
  DAT_143d4ab80 = (float *)((cri_u8)((char *)&DAT_143d4ab90 + 0xf) & ~(cri_u8)0xf);  // 16-aligned buffer (the piece is already aligned)
  memcpy(DAT_143d4ab80,&DAT_1431bbcd0,0x50);
  return;
}

// MS2-FUNCTIONAL: SSE rewrite of the decompiled scalar butterfly; the exe spills one vector to a 16-aligned stack buffer (volatile pointer keeps the spill; left: regalloc, frame).
// @0x140065a20
void DCT_FsriTrans(longlong arg1, longlong arg2, longlong arg3)
{
  cri_u1 wbuf[0x20];
  __m128 * volatile spill;
  float *tbl;
  float *src;
  float *dst;
  float *col;
  cri_u1 *out;
  longlong n;
  __m128 x0, x1, x2, x3, x4, x5, x6, x7;
  __m128 s26, d04, s04, a, f43, f35, f47, f9, f28, f48, f27;
  __m128 y0, y1, y2, y3, y4, y5, y6, y7;
  __m128 e;
  __m128i p;

  tbl = DAT_143d4ab80;
  spill = (__m128 *)(((cri_u8)wbuf + 0xf) & ~(cri_u8)0xf);
  src = (float *)((char *)arg1 + 0x40);
  dst = (float *)((char *)arg3 + 0x60);
  n = 2;
  do {
    x0 = _mm_load_ps(src - 0x10);
    x1 = _mm_load_ps(src - 0xc);
    x2 = _mm_load_ps(src - 8);
    x3 = _mm_load_ps(src - 4);
    x4 = _mm_load_ps(src);
    x5 = _mm_load_ps(src + 4);
    x6 = _mm_load_ps(src + 8);
    x7 = _mm_load_ps(src + 0xc);
    s26 = _mm_add_ps(x6, x2);
    d04 = _mm_sub_ps(x0, x4);
    s04 = _mm_add_ps(x4, x0);
    a = _mm_sub_ps(_mm_mul_ps(_mm_load_ps(tbl), _mm_sub_ps(x2, x6)), s26);
    *spill = _mm_sub_ps(d04, a);
    a = _mm_add_ps(a, d04);
    f43 = _mm_sub_ps(s04, s26);
    s26 = _mm_add_ps(s26, s04);
    f35 = _mm_sub_ps(x5, x3);
    f47 = _mm_add_ps(x3, x5);
    f9 = _mm_sub_ps(x1, x7);
    f28 = _mm_add_ps(x7, x1);
    f48 = _mm_add_ps(f47, f28);
    f27 = _mm_mul_ps(_mm_sub_ps(f35, f9), _mm_load_ps(tbl + 0x10));
    f9 = _mm_sub_ps(_mm_sub_ps(_mm_mul_ps(_mm_load_ps(tbl + 0xc), f9), f27), f48);
    f28 = _mm_sub_ps(_mm_mul_ps(_mm_load_ps(tbl), _mm_sub_ps(f28, f47)), f9);
    f35 = _mm_sub_ps(_mm_sub_ps(_mm_mul_ps(_mm_load_ps(tbl + 4), f35), f27), f28);
    y0 = _mm_add_ps(f48, s26);
    y1 = _mm_add_ps(f9, a);
    e = *spill;
    y2 = _mm_add_ps(f28, e);
    y3 = _mm_add_ps(f35, f43);
    y4 = _mm_sub_ps(f43, f35);
    y5 = _mm_sub_ps(e, f28);
    y6 = _mm_sub_ps(a, f9);
    y7 = _mm_sub_ps(s26, f48);
#define CRI06_COL(y, k) \
    _mm_store_ss(dst + (k) - 0x18, y); \
    _mm_store_ss(dst + (k) - 0x10, _mm_shuffle_ps(y, y, 0xe5)); \
    _mm_store_ss(dst + (k) - 8, _mm_shuffle_ps(y, y, 0xe6)); \
    _mm_store_ss(dst + (k), _mm_shuffle_ps(y, y, 0xe7))
    CRI06_COL(y0, 0);
    CRI06_COL(y1, 1);
    CRI06_COL(y2, 2);
    CRI06_COL(y3, 3);
    CRI06_COL(y4, 4);
    CRI06_COL(y5, 5);
    CRI06_COL(y6, 6);
    CRI06_COL(y7, 7);
#undef CRI06_COL
    src = src + 0x20;
    dst = dst + 0x20;
    n = n - 1;
  } while (n != 0);
  col = (float *)((char *)arg3 + 0x80);
  out = (cri_u1 *)((char *)arg2 + 0x20);
  n = 2;
  do {
    x0 = _mm_load_ps(col - 0x20);
    x1 = _mm_load_ps(col - 0x18);
    x2 = _mm_load_ps(col - 0x10);
    x3 = _mm_load_ps(col - 8);
    x4 = _mm_load_ps(col);
    x5 = _mm_load_ps(col + 8);
    x6 = _mm_load_ps(col + 0x10);
    x7 = _mm_load_ps(col + 0x18);
    s26 = _mm_add_ps(x6, x2);
    d04 = _mm_sub_ps(x0, x4);
    s04 = _mm_add_ps(x4, x0);
    a = _mm_sub_ps(_mm_mul_ps(_mm_load_ps(tbl), _mm_sub_ps(x2, x6)), s26);
    *spill = _mm_sub_ps(d04, a);
    a = _mm_add_ps(a, d04);
    f43 = _mm_sub_ps(s04, s26);
    s26 = _mm_add_ps(s26, s04);
    f35 = _mm_sub_ps(x5, x3);
    f47 = _mm_add_ps(x3, x5);
    f9 = _mm_sub_ps(x1, x7);
    f28 = _mm_add_ps(x7, x1);
    f48 = _mm_add_ps(f47, f28);
    f27 = _mm_mul_ps(_mm_sub_ps(f35, f9), _mm_load_ps(tbl + 0x10));
    f9 = _mm_sub_ps(_mm_sub_ps(_mm_mul_ps(_mm_load_ps(tbl + 0xc), f9), f27), f48);
    f28 = _mm_sub_ps(_mm_mul_ps(_mm_load_ps(tbl), _mm_sub_ps(f28, f47)), f9);
    f35 = _mm_sub_ps(_mm_sub_ps(_mm_mul_ps(_mm_load_ps(tbl + 4), f35), f27), f28);
    p = _mm_packs_epi32(_mm_cvtps_epi32(_mm_add_ps(f48, s26)), _mm_cvtps_epi32(_mm_add_ps(f9, a)));
    _mm_storel_epi64((__m128i *)((char *)out - 0x20), p);
    _mm_storel_epi64((__m128i *)((char *)out - 0x10), _mm_srli_si128(p, 8));
    e = *spill;
    p = _mm_packs_epi32(_mm_cvtps_epi32(_mm_add_ps(f28, e)), _mm_cvtps_epi32(_mm_add_ps(f35, f43)));
    _mm_storel_epi64((__m128i *)out, p);
    _mm_storel_epi64((__m128i *)((char *)out + 0x10), _mm_srli_si128(p, 8));
    p = _mm_packs_epi32(_mm_cvtps_epi32(_mm_sub_ps(f43, f35)), _mm_cvtps_epi32(_mm_sub_ps(e, f28)));
    _mm_storel_epi64((__m128i *)((char *)out + 0x20), p);
    _mm_storel_epi64((__m128i *)((char *)out + 0x30), _mm_srli_si128(p, 8));
    p = _mm_packs_epi32(_mm_cvtps_epi32(_mm_sub_ps(a, f9)), _mm_cvtps_epi32(_mm_sub_ps(s26, f48)));
    _mm_storel_epi64((__m128i *)((char *)out + 0x40), p);
    _mm_storel_epi64((__m128i *)((char *)out + 0x50), _mm_srli_si128(p, 8));
    col = col + 4;
    out = out + 8;
    n = n - 1;
  } while (n != 0);
}

// MS2-FUNCTIONAL: typed params, rounding inside the cast; left: VC9 regalloc (rbx/rdi/rsi rotation).
// @0x140065e70
void DCT_FsriTransCore(char *arg1, int arg2)
{
  cri_u8 u_v1;
  uint *pu_v2;
  uint u_v3;
  float *pf_v4;
  longlong *pl_v5;
  longlong l_v6;
  float f_v7;
  int i_s;
  
  u_v1 = *(cri_u8 *)((char *)arg1 + 0x68);
  pf_v4 = *(float **)((char *)arg1 + 0x38);
  pl_v5 = *(longlong **)((char *)arg1 + 0x40);
  l_v6 = 6;
  do {
    if (arg2 < 0) {
      if (*arg1 == '\0') {
        f_v7 = *pf_v4;
        pu_v2 = (uint *)*pl_v5;
        i_s = (short)(int)(0.0f > f_v7 ? f_v7 - 0.5f : f_v7 + 0.5f);
        u_v3 = i_s << 0x10 | (ushort)i_s;
        pu_v2[0x1f] = u_v3;
        pu_v2[0x1e] = u_v3;
        pu_v2[0x1d] = u_v3;
        pu_v2[0x1c] = u_v3;
        pu_v2[0x1b] = u_v3;
        pu_v2[0x1a] = u_v3;
        pu_v2[0x19] = u_v3;
        pu_v2[0x18] = u_v3;
        pu_v2[0x17] = u_v3;
        pu_v2[0x16] = u_v3;
        pu_v2[0x15] = u_v3;
        pu_v2[0x14] = u_v3;
        pu_v2[0x13] = u_v3;
        pu_v2[0x12] = u_v3;
        pu_v2[0x11] = u_v3;
        pu_v2[0x10] = u_v3;
        pu_v2[0xf] = u_v3;
        pu_v2[0xe] = u_v3;
        pu_v2[0xd] = u_v3;
        pu_v2[0xc] = u_v3;
        pu_v2[0xb] = u_v3;
        pu_v2[10] = u_v3;
        pu_v2[9] = u_v3;
        pu_v2[8] = u_v3;
        pu_v2[7] = u_v3;
        pu_v2[6] = u_v3;
        pu_v2[5] = u_v3;
        pu_v2[4] = u_v3;
        pu_v2[3] = u_v3;
        pu_v2[2] = u_v3;
        pu_v2[1] = u_v3;
        *pu_v2 = u_v3;
      }
      else {
        DCT_FsriTrans((longlong)pf_v4,*pl_v5,u_v1);
      }
    }
    arg2 = arg2 * 2;
    pf_v4 = pf_v4 + 0x40;
    pl_v5 = pl_v5 + 1;
    arg1 = arg1 + 1;
    l_v6 = l_v6 + -1;
  } while (l_v6 != 0);
  return;
}

// The float-to-short sibling of DCT_FsriTransCore (reached from sfr_cri_07's LAB_140066300/LAB_140066310; no .pdata): for
// each of the 6 blocks whose bit is set in mask (bit 31 first), the block's first sample is rounded half away from 0
// into the block's output.
// cl 15 unrolls the loop; the sign test of the shifted mask gives the exe's test/jns + add edx,edx chain.
// @0x140065fc0
void FUN_140065fc0(char *ctx, int mask)
{
  float *src = *(float **)((char *)ctx + 0x38);
  short **dst = *(short ***)((char *)ctx + 0x40);
  for (int i = 0; i < 6; i++) {
    if (mask < 0) {
      float v = src[i * 0x40];
      if (v > 0.0f) {
        *dst[i] = (short)(int)((double)v + 0.5);
      }
      else if (v < 0.0f) {
        *dst[i] = (short)(int)((double)v - 0.5);
      }
      else {
        *dst[i] = 0;
      }
    }
    mask <<= 1;
  }
}


// ---- MPEG IDCT-store / motion-compensation leaves (no .pdata) of the tables at DAT_1431bab50 / DAT_1431bab60 ----
// The MC leaves share (src, dst, off, stride, h): src and dst rows are `stride` apart, `off` selects the second
// reference row; pavgb rounding is (a + b + 1) >> 1.

static inline cri_u1 cri06_avg(int a, int b) { return (cri_u1)((a + b + 1) >> 1); }


// SSE2 store of each 8x8 coefficient block: packuswb saturates two rows of shorts into one register, the low half
// goes to the even row and the swapped (pshufd 0x4e) half to the odd row; the list ends at a NULL coefficient pointer.
// MS2-FUNCTIONAL: same 163 B and instructions as the exe; cl 15 schedules the stride load after the xmm loads and keeps
// stride and 2*stride in other registers (source order of the loads/stores does not move them).
// @0x1400590c0
void FUN_1400590c0(const cri06_block* rec)
{
  const __m128i* c = (const __m128i*)rec->coef;
  do {
    int stride = rec->stride;
    __m128i r0 = _mm_load_si128(c + 0);
    __m128i r1 = _mm_load_si128(c + 2);
    cri_u1* d = rec->dst;
    ++rec;
    __m128i r2 = _mm_load_si128(c + 4);
    __m128i r3 = _mm_load_si128(c + 6);
    r0 = _mm_packus_epi16(r0, c[1]);
    r1 = _mm_packus_epi16(r1, c[3]);
    r2 = _mm_packus_epi16(r2, c[5]);
    r3 = _mm_packus_epi16(r3, c[7]);
    _mm_storel_epi64((__m128i*)d, r0);
    _mm_storel_epi64((__m128i*)(d + stride), _mm_shuffle_epi32(r0, 0x4e));
    d += stride * 2;
    _mm_storel_epi64((__m128i*)d, r1);
    _mm_storel_epi64((__m128i*)(d + stride), _mm_shuffle_epi32(r1, 0x4e));
    d += stride * 2;
    _mm_storel_epi64((__m128i*)d, r2);
    _mm_storel_epi64((__m128i*)(d + stride), _mm_shuffle_epi32(r2, 0x4e));
    d += stride * 2;
    _mm_storel_epi64((__m128i*)d, r3);
    _mm_storel_epi64((__m128i*)(d + stride), _mm_shuffle_epi32(r3, 0x4e));
    c = (const __m128i*)rec->coef;
  } while (c);
}

// MS2-FUNCTIONAL: 8-wide block copy (8 rows when h == 8, else 4).
// @0x1400592c0
void FUN_1400592c0(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  (void)off;
  int rows = h == 8 ? 8 : 4;
  for (int i = 0; i < rows; ++i)
    for (int j = 0; j < 8; ++j) dst[i * stride + j] = src[i * stride + j];
}

// SSE2 8-wide vertical half-pel average of src and src + off. When off == stride the previous row stays in a register.
// In the else branch src is indexed by row (src + i * stride) and src + off at its distance from dst; that gives the
// exe's sub r,dst order and [rcx+rdx] (d + (src - dst) puts the src - dst setup first and indexes [rdx+rcx]).
// @0x140059340
void FUN_140059340(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  const cri_u1* s2 = src + off;
  if (off == stride) {
    __m128i a = _mm_loadl_epi64((const __m128i*)(src));
    for (int i = 0; i < h; ++i) {
      __m128i c = _mm_loadl_epi64((const __m128i*)(s2 + i * stride));
      _mm_storel_epi64((__m128i*)(dst + i * stride), _mm_avg_epu8(a, c));
      a = c;
    }
  } else {
    const cri_u1* r = src + off;
    for (int i = 0; i < h; ++i) {
      cri_u1* d = dst + i * stride;
      _mm_storel_epi64((__m128i*)d, _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src + i * stride)), _mm_loadl_epi64((const __m128i*)(d + (r - dst)))));
    }
  }
}

// SSE2 8-wide horizontal half-pel average of src and src + 1, with dst as the only induction variable as in the exe:
// src indexed by row, src + 1 at its distance from dst (as in FUN_140059340).
// @0x1400593b0
void FUN_1400593b0(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  (void)off;
  const cri_u1* r = src + 1;
  for (int i = 0; i < h; ++i) {
    cri_u1* d = dst + i * stride;
    _mm_storel_epi64((__m128i*)d, _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src + i * stride)), _mm_loadl_epi64((const __m128i*)(d + (r - dst)))));
  }
}

// 16-wide block copy (16 rows when h == 16, else 8): SSE2 8-byte halves, rows unrolled as in the exe.
// @0x140059570
void FUN_140059570(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  __int64 s = stride;
  __m128i x0, x1;
  (void)off;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  if (h == 16) {
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
  }
  src += s; dst += s;
  x0 = _mm_loadl_epi64((const __m128i*)(src)); x1 = _mm_loadl_epi64((const __m128i*)(src + 8));
  _mm_storel_epi64((__m128i*)dst, x0); _mm_storel_epi64((__m128i*)(dst + 8), x1);
}

// MS2-FUNCTIONAL: the for-index loops give the exe's 64-bit trip count (mov rcx,rax). The exe reads h once at entry
// and folds the source pointers into a distance from dst ([r10 + rdx]); VC9 keeps our walked source pointers apart.
// The dst-relative do/while form folded the distance but counted h in 32 bits (47 diff lines vs 30 here).
// SSE2 16-wide vertical half-pel average of src and src + off (two pavgb per row). When off == stride the exe
// carries the previous row in registers, so each row loads only src + off.
// @0x140059700
void FUN_140059700(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  const cri_u1* s2 = src + off;
  if (off == stride) {
    __m128i a = _mm_loadl_epi64((const __m128i*)(src));
    __m128i b = _mm_loadl_epi64((const __m128i*)(src + 8));
    for (int i = 0; i < h; ++i) {
      __m128i c = _mm_loadl_epi64((const __m128i*)(s2));
      __m128i d = _mm_loadl_epi64((const __m128i*)(s2 + 8));
      _mm_storel_epi64((__m128i*)(dst), _mm_avg_epu8(a, c));
      _mm_storel_epi64((__m128i*)(dst + 8), _mm_avg_epu8(b, d));
      s2 += stride;
      dst += stride;
      a = c;
      b = d;
    }
  } else {
    for (int i = 0; i < h; ++i) {
      __m128i hi = _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src + 8)), _mm_loadl_epi64((const __m128i*)(s2 + 8)));
      __m128i lo = _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src)), _mm_loadl_epi64((const __m128i*)(s2)));
      _mm_storel_epi64((__m128i*)(dst), lo);
      _mm_storel_epi64((__m128i*)(dst + 8), hi);
      src += stride;
      s2 += stride;
      dst += stride;
    }
  }
}

// MS2-FUNCTIONAL: the for-index form gives the exe's 64-bit trip count, but VC9 folds (src + 1) - dst into a +1
// displacement on the src - dst register, where the exe keeps a second register (lea rax,[rcx+1]; sub rax,rdx).
// Integer-cast, unsigned and walked-pointer forms did not keep it apart.
// SSE2 16-wide horizontal half-pel average. The exe walks dst only.
// @0x1400597b0
void FUN_1400597b0(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  (void)off;
  const cri_u1* s1 = src + 1;
  __int64 d1 = s1 - dst;
  __int64 d0 = src - dst;
  for (int i = 0; i < h; ++i) {
    __m128i hi = _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(dst + d0 + 8)), _mm_loadl_epi64((const __m128i*)(dst + d1 + 8)));
    __m128i lo = _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(dst + d0)), _mm_loadl_epi64((const __m128i*)(dst + d1)));
    _mm_storel_epi64((__m128i*)(dst), lo);
    _mm_storel_epi64((__m128i*)(dst + 8), hi);
    dst += stride;
  }
}

// SSE2 8-wide average of src into dst (8 rows when h == 8, else 4): one pavgb per row, unrolled as in the exe.
// The exe keeps src in rax throughout (mov rax,rcx at entry), so the leaf returns the advanced src. The table callers
// ignore it. The last row sits in each branch and reads src + stride, which gives the exe's [s + src] address order.
// @0x140059ac0
const cri_u1* FUN_140059ac0(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  (void)off;
  _mm_storel_epi64((__m128i*)(dst), _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src)), _mm_loadl_epi64((const __m128i*)(dst))));
  __int64 s = stride;
  src += s;
  dst += s;
  _mm_storel_epi64((__m128i*)(dst), _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src)), _mm_loadl_epi64((const __m128i*)(dst))));
  src += s;
  dst += s;
  _mm_storel_epi64((__m128i*)(dst), _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src)), _mm_loadl_epi64((const __m128i*)(dst))));
  if (h == 8) {
    src += s;
    dst += s;
    _mm_storel_epi64((__m128i*)(dst), _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src)), _mm_loadl_epi64((const __m128i*)(dst))));
    src += s;
    dst += s;
    _mm_storel_epi64((__m128i*)(dst), _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src)), _mm_loadl_epi64((const __m128i*)(dst))));
    src += s;
    dst += s;
    _mm_storel_epi64((__m128i*)(dst), _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src)), _mm_loadl_epi64((const __m128i*)(dst))));
    src += s;
    dst += s;
    _mm_storel_epi64((__m128i*)(dst), _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src)), _mm_loadl_epi64((const __m128i*)(dst))));
    _mm_storel_epi64((__m128i*)(dst + s), _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src + stride)), _mm_loadl_epi64((const __m128i*)(dst + s))));
  } else {
    _mm_storel_epi64((__m128i*)(dst + s), _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src + stride)), _mm_loadl_epi64((const __m128i*)(dst + s))));
  }
  return src;
}

// SSE2 8-wide vertical half-pel average of src and src + off, then averaged into dst. When off == stride the exe
// carries the previous row in a register. The exe walks dst only; src is indexed by row (as in FUN_140059340).
// @0x140059b80
void FUN_140059b80(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  const cri_u1* s2 = src + off;
  if (off == stride) {
    __m128i a = _mm_loadl_epi64((const __m128i*)(src));
    for (int i = 0; i < h; ++i) {
      __m128i c = _mm_loadl_epi64((const __m128i*)(s2 + i * stride));
      _mm_storel_epi64((__m128i*)(dst + i * stride), _mm_avg_epu8(_mm_avg_epu8(a, c), _mm_loadl_epi64((const __m128i*)(dst + i * stride))));
      a = c;
    }
  } else {
    const cri_u1* r = src + off;
    for (int i = 0; i < h; ++i) {
      cri_u1* d = dst + i * stride;
      __m128i v = _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src + i * stride)), _mm_loadl_epi64((const __m128i*)(d + (r - dst))));
      _mm_storel_epi64((__m128i*)d, _mm_avg_epu8(v, _mm_loadl_epi64((const __m128i*)d)));
    }
  }
}

// SSE2 8-wide average of src + 1 into dst (the exe reads only the right-hand sample).
// @0x140059c10
void FUN_140059c10(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  (void)off;
  src += 1;
  for (int i = 0; i < h; ++i) {
    _mm_storel_epi64((__m128i*)(dst + i * stride), _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src + i * stride)), _mm_loadl_epi64((const __m128i*)(dst + i * stride))));
  }
}

// SSE2 16-wide average of src into dst (16 rows when h == 16, else 8): two pavgb halves per row, unrolled as in the exe.
// @0x140059dd0
void FUN_140059dd0(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  __int64 s = stride;
  (void)off;
  {
    __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
    __m128i lo = _mm_loadl_epi64((const __m128i*)src);
    hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
    lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
    _mm_storel_epi64((__m128i*)dst, lo);
    _mm_storel_epi64((__m128i*)(dst + 8), hi);
  }
  src += s;
  dst += s;
  {
    __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
    __m128i lo = _mm_loadl_epi64((const __m128i*)src);
    hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
    lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
    _mm_storel_epi64((__m128i*)dst, lo);
    _mm_storel_epi64((__m128i*)(dst + 8), hi);
  }
  src += s;
  dst += s;
  {
    __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
    __m128i lo = _mm_loadl_epi64((const __m128i*)src);
    hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
    lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
    _mm_storel_epi64((__m128i*)dst, lo);
    _mm_storel_epi64((__m128i*)(dst + 8), hi);
  }
  src += s;
  dst += s;
  {
    __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
    __m128i lo = _mm_loadl_epi64((const __m128i*)src);
    hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
    lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
    _mm_storel_epi64((__m128i*)dst, lo);
    _mm_storel_epi64((__m128i*)(dst + 8), hi);
  }
  src += s;
  dst += s;
  {
    __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
    __m128i lo = _mm_loadl_epi64((const __m128i*)src);
    hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
    lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
    _mm_storel_epi64((__m128i*)dst, lo);
    _mm_storel_epi64((__m128i*)(dst + 8), hi);
  }
  src += s;
  dst += s;
  {
    __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
    __m128i lo = _mm_loadl_epi64((const __m128i*)src);
    hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
    lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
    _mm_storel_epi64((__m128i*)dst, lo);
    _mm_storel_epi64((__m128i*)(dst + 8), hi);
  }
  src += s;
  dst += s;
  {
    __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
    __m128i lo = _mm_loadl_epi64((const __m128i*)src);
    hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
    lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
    _mm_storel_epi64((__m128i*)dst, lo);
    _mm_storel_epi64((__m128i*)(dst + 8), hi);
  }
  dst += s;
  if (h == 16) {
    src += s;
    {
      __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
      __m128i lo = _mm_loadl_epi64((const __m128i*)src);
      hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
      lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
      _mm_storel_epi64((__m128i*)dst, lo);
      _mm_storel_epi64((__m128i*)(dst + 8), hi);
    }
    dst += s;
    src += s;
    {
      __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
      __m128i lo = _mm_loadl_epi64((const __m128i*)src);
      hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
      lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
      _mm_storel_epi64((__m128i*)dst, lo);
      _mm_storel_epi64((__m128i*)(dst + 8), hi);
    }
    dst += s;
    src += s;
    {
      __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
      __m128i lo = _mm_loadl_epi64((const __m128i*)src);
      hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
      lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
      _mm_storel_epi64((__m128i*)dst, lo);
      _mm_storel_epi64((__m128i*)(dst + 8), hi);
    }
    dst += s;
    src += s;
    {
      __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
      __m128i lo = _mm_loadl_epi64((const __m128i*)src);
      hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
      lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
      _mm_storel_epi64((__m128i*)dst, lo);
      _mm_storel_epi64((__m128i*)(dst + 8), hi);
    }
    dst += s;
    src += s;
    {
      __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
      __m128i lo = _mm_loadl_epi64((const __m128i*)src);
      hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
      lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
      _mm_storel_epi64((__m128i*)dst, lo);
      _mm_storel_epi64((__m128i*)(dst + 8), hi);
    }
    dst += s;
    src += s;
    {
      __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
      __m128i lo = _mm_loadl_epi64((const __m128i*)src);
      hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
      lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
      _mm_storel_epi64((__m128i*)dst, lo);
      _mm_storel_epi64((__m128i*)(dst + 8), hi);
    }
    dst += s;
    src += s;
    {
      __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
      __m128i lo = _mm_loadl_epi64((const __m128i*)src);
      hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
      lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
      _mm_storel_epi64((__m128i*)dst, lo);
      _mm_storel_epi64((__m128i*)(dst + 8), hi);
    }
    dst += s;
    src += s;
    {
      __m128i hi = _mm_loadl_epi64((const __m128i*)(src + 8));
      __m128i lo = _mm_loadl_epi64((const __m128i*)src);
      hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
      lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
      _mm_storel_epi64((__m128i*)dst, lo);
      _mm_storel_epi64((__m128i*)(dst + 8), hi);
    }
    dst += s;
    {
      __m128i hi = _mm_loadl_epi64((const __m128i*)(src + s + 8));
      __m128i lo = _mm_loadl_epi64((const __m128i*)(src + s));
      hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
      lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
      _mm_storel_epi64((__m128i*)dst, lo);
      _mm_storel_epi64((__m128i*)(dst + 8), hi);
    }
  } else {
    {
      __m128i hi = _mm_loadl_epi64((const __m128i*)(src + s + 8));
      __m128i lo = _mm_loadl_epi64((const __m128i*)(src + s));
      hi = _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(dst + 8)));
      lo = _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)dst));
      _mm_storel_epi64((__m128i*)dst, lo);
      _mm_storel_epi64((__m128i*)(dst + 8), hi);
    }
  }
}

// MS2-FUNCTIONAL: same length as the exe; the off == stride branch and the else-branch setup match. Only the load and
// pavgb order inside the else loop differs (the exe loads s2, src, src + 8, dst + 8 before the first pavgb). Store,
// temp and operand orders did not move it.
// SSE2 16-wide vertical half-pel average of src and src + off, then averaged into dst. When off == stride the exe
// carries the previous row in registers. The exe walks dst only and reads the sources at a fixed distance from it.
// @0x14005a070
void FUN_14005a070(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  const cri_u1* s2 = src + off;
  if (off == stride) {
    __m128i a = _mm_loadl_epi64((const __m128i*)(src));
    __m128i b = _mm_loadl_epi64((const __m128i*)(src + 8));
    for (int i = 0; i < h; ++i) {
      cri_u1* d = dst + i * stride;
      __m128i c = _mm_loadl_epi64((const __m128i*)(d + (s2 - dst)));
      __m128i e = _mm_loadl_epi64((const __m128i*)(d + (s2 - dst) + 8));
      __m128i x = _mm_loadl_epi64((const __m128i*)d);
      __m128i y = _mm_loadl_epi64((const __m128i*)(d + 8));
      _mm_storel_epi64((__m128i*)d, _mm_avg_epu8(_mm_avg_epu8(a, c), x));
      _mm_storel_epi64((__m128i*)(d + 8), _mm_avg_epu8(_mm_avg_epu8(b, e), y));
      a = c;
      b = e;
    }
  } else {
    const cri_u1* r = src + off;
    for (int i = 0; i < h; ++i) {
      cri_u1* d = dst + i * stride;
      const cri_u1* sp = d + (src - dst);
      const cri_u1* rp = d + (r - dst);
      __m128i lo = _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)sp), _mm_loadl_epi64((const __m128i*)rp));
      __m128i hi = _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(sp + 8)), _mm_loadl_epi64((const __m128i*)(rp + 8)));
      _mm_storel_epi64((__m128i*)d, _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)d)));
      _mm_storel_epi64((__m128i*)(d + 8), _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(d + 8))));
    }
  }
}

// MS2-FUNCTIONAL: load scheduling only. With src read by row and src + 1 kept at its distance from dst
// (d + (r - dst)), the prologue and length match the exe (lea rax,[rcx+1]; sub rax,rdx; sub rcx,rdx), but the
// exe loads both rows and dst + 8 before the first pavgb and stores lo and hi last. Statement order and avg
// operand order do not move VC9's schedule.
// SSE2 16-wide horizontal half-pel average, then averaged into dst. The exe walks dst only.
// @0x14005a140
void FUN_14005a140(const cri_u1* src, cri_u1* dst, int off, int stride, int h)
{
  (void)off;
  const cri_u1* r = src + 1;
  for (int i = 0; i < h; ++i) {
    cri_u1* d = dst + i * stride;
    __m128i lo = _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src + i * stride)), _mm_loadl_epi64((const __m128i*)(d + (r - dst))));
    __m128i hi = _mm_avg_epu8(_mm_loadl_epi64((const __m128i*)(src + i * stride + 8)), _mm_loadl_epi64((const __m128i*)(d + (r - dst) + 8)));
    _mm_storel_epi64((__m128i*)d, _mm_avg_epu8(lo, _mm_loadl_epi64((const __m128i*)d)));
    _mm_storel_epi64((__m128i*)(d + 8), _mm_avg_epu8(hi, _mm_loadl_epi64((const __m128i*)(d + 8))));
  }
}
