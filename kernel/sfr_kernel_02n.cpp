// Recovered from MapleStory2.exe KMS2_DEV x64 (2022-04-13): Scaleform GFx 4.1.18, Render Text_WWHelper (Asian word
// wrapping: the line-break prohibition table, Japanese/Chinese/Korean break rules). It sits in the Kernel address range
// of queue unit sfr_kernel_02. The class lives in include/render/text_wwhelper.h.
// Our own source, written from the exe.
// MS2-UNIT: sfr_kernel_02n
// MS2-FLAGS: scaleform
// MS2-RANGE: 0x14264dec0-0x14264e2b0 .text$mn
#include "ms2/scaleform/include/render/text_wwhelper.h"
#include "ms2/scaleform/kernel/sf_linebreak.h"

namespace Scaleform { namespace Render { namespace Text {

// sorted by character except for U+2122, as in the exe (exe 0x143a2f490, 111 entries)
enum { NonStart = WordWrapHelper::CBI_NonStartingChar, NonTerm = WordWrapHelper::CBI_NonTerminatingChar };
WordWrapHelper::CharBreakInfo WordWrapHelper::CharBreakInfoArray[] =
{
#define SF_LB_S(c) {c, NonStart},
#define SF_LB_E(c) {c, NonTerm},
#define SF_LB_B(c) {c, NonStart | NonTerm},
    SF_LINE_BREAK_CHARS(SF_LB_S, SF_LB_E, SF_LB_B)
#undef SF_LB_S
#undef SF_LB_E
#undef SF_LB_B
};

// binary search of the prohibition table
bool WordWrapHelper::FindCharWithFlags(unsigned wwMode, wchar_t c, unsigned charBreakFlags)
{
    if (!(wwMode & WWT_Prohibition))
        return false;

    SPInt left   = 0;
    SPInt right  = sizeof(CharBreakInfoArray) / sizeof(CharBreakInfoArray[0]);
    SPInt middle = 0;
    while (left <= right)
    {
        middle = ((right - left) / 2) + left;
        if (c == CharBreakInfoArray[middle].Char)
            return (CharBreakInfoArray[middle].Flags & charBreakFlags) != 0;
        if (c < CharBreakInfoArray[middle].Char)
            right = middle - 1;
        else
            left = middle + 1;
    }
    return false;
}

// walk back from the line end to the last allowed break; blanks before it stay on the line
UPInt WordWrapHelper::FindWordWrapPos(unsigned wwMode, UPInt wordWrapPos, const wchar_t* pparaText, UPInt paraLen,
                                      UPInt lineStartPos, UPInt lineLen)
{
    if ((wwMode & (WWT_Asian | WWT_NoHangulWrap | WWT_Prohibition)) && lineLen > 0)
    {
        const wchar_t* pstr = pparaText + lineStartPos;
        UPInt remaining = paraLen - lineStartPos;
        UPInt pos = lineLen - 1;
        for (; pos > 0; --pos)
        {
            if (IsWhiteSpaceChar(pstr[pos]))
            {
                UPInt eolPos = FindPrevNonWhiteSpace(pstr, pos);
                if (eolPos == SF_MAX_UPINT)
                {
                    pos = FindNextNonWhiteSpace(pstr, pos + 1, remaining - 1);
                    break;
                }
                pos = eolPos + 1;
            }
            if (IsLineBreakOpportunityAt(wwMode, pstr, pos))
                break;
        }
        if (pos == 0)
        {
            wordWrapPos = lineLen - 1;
        }
        else
        {
            wordWrapPos = FindNextNonWhiteSpace(pstr, pos, remaining - 1);
            if (wordWrapPos == SF_MAX_UPINT)
                wordWrapPos = lineLen - 1;
        }
        return wordWrapPos;
    }
    return SF_MAX_UPINT;
}

}}}  // namespace Scaleform::Render::Text
// ---- pins (work/sfr/repin.sh) ----
// MS2-PIN: ?FindCharWithFlags@WordWrapHelper@Text@Render@Scaleform@@SA_NI_WI@Z 0x14264dec0
// MS2-PIN: ?FindWordWrapPos@WordWrapHelper@Text@Render@Scaleform@@SA_KI_KPEB_W000@Z 0x14264df30
// MS2-PIN: ?IsAsianChar@WordWrapHelper@Text@Render@Scaleform@@SA_NI_W@Z 0x14264e220
