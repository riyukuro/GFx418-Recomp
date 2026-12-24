#pragma once
// Tables that follow from a formula are written as one: f is a macro or constexpr function of the index.
#define SF_TABLE_4(f, i)   f(i), f((i) + 1), f((i) + 2), f((i) + 3)
#define SF_TABLE_16(f, i)  SF_TABLE_4(f, i), SF_TABLE_4(f, (i) + 4), SF_TABLE_4(f, (i) + 8), SF_TABLE_4(f, (i) + 12)
#define SF_TABLE_32(f, i)  SF_TABLE_16(f, i), SF_TABLE_16(f, (i) + 16)
#define SF_TABLE_64(f, i)  SF_TABLE_32(f, i), SF_TABLE_32(f, (i) + 32)
#define SF_TABLE_128(f, i) SF_TABLE_64(f, i), SF_TABLE_64(f, (i) + 64)
#define SF_TABLE_256(f)    SF_TABLE_128(f, 0), SF_TABLE_128(f, 128)
