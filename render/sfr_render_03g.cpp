// Recovered from MapleStory2.exe KMS2_DEV x64 (2022-04-13): Scaleform GFx 4.1.18 COMDAT leftovers inside the queue
// ranges of sfr_render_03: three deleting destructors (a bare ref-counted object, a socket buffer, an array of
// counted pointers), the Array Reserve instances for 0x18- and 8-byte elements and the out-of-line copy of
// Matrix2x4::SetRectToParl. Raw-layout free functions under the exe's own FUN_<va> names.
// Sub-unit of queue unit sfr_render_03 (see sfr_render_03d for the TU these sit between).
// MS2-UNIT: sfr_render_03g
// MS2-FLAGS: scaleform
// MS2-RANGE: 0x142620160-0x1426202f0 .text$mn
// MS2-RANGE: 0x142623d00-0x142624020 .text$mn
// MS2-RANGE: 0x14262ce60-0x14262cfb0 .text$mn
// MS2-FUNCTIONAL: raw-layout transcriptions of the exe's template instances; the algorithms and effects match.

#include "../gfx/sfr_gfx_07raw.h"
#include "ms2/scaleform/include/render/render_matrix2x4.h"
#include "ms2/scaleform/kernel/sf_allocator.h"

struct Sd_14318efe8; extern Sd_14318efe8 DAT_14318efe8;   // vtable image (data_rdata_sf_b)

namespace Scaleform { namespace GFx {


#ifndef MS2_GMS2
}} void __empty_global_delete(void*, unsigned __int64) noexcept; namespace Scaleform { namespace GFx {   // 0x14015b310 (was FUN_14015b310)
#else   // MS2_GMS2
// by its link name: cl takes a function declared as __empty_global_delete for its own and leaves out the calls
#pragma warning(disable: 4483)   // __identifier with a string
}} extern "C" void __identifier("?__empty_global_delete@@YAXPEAX_K@Z")(void*, unsigned long long); namespace Scaleform { namespace GFx {
#define __empty_global_delete __identifier("?__empty_global_delete@@YAXPEAX_K@Z")
#endif  // !MS2_GMS2

// The Matrix2F inverse the exe keeps out of line (exe 0x142446cb0, defined by sfr_as2_01).
namespace AS2 { void Matrix2F_SetInverse(Render::Matrix2F* m, const Render::Matrix2F& src); }

static inline void RawDeleteBranch(void* self, unsigned flags, UPInt size)
{
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(self);
        else
            ::__empty_global_delete(self, size);
    }
}

// @0x142620160
void* FUN_142620160(void* self, unsigned flags)
{
    RawField<void*>(self, 0) = &::DAT_14318efe8;
    RawRefCountCoreDtor(self);
    RawDeleteBranch(self, flags, 0x10);
    return self;
}

// A buffer pointer at +0x10 that is freed with the object.
// @0x1426201d0
void* FUN_1426201d0(void* self, unsigned flags)
{
    Memory::Free(RawField<void*>(self, 0x10));
    RawRefCountCoreDtor(self);
    RawDeleteBranch(self, flags, 0x28);
    return self;
}

// An array of counted pointers (data at +0x30, size at +0x38).
// @0x142620240
void* FUN_142620240(void* self, unsigned flags)
{
    U size = RawField<U>(self, 0x38);
    void** p = (void**)RawField<U>(self, 0x30) + (size - 1);
    for (; size != 0; p--, size--)
    {
        if (*p)
            FUN_14257dcb0(*p);
    }
    Memory::Free(RawField<void*>(self, 0x30));
    RawRefCountCoreDtor(self);
    RawDeleteBranch(self, flags, 0x48);
    return self;
}

// ArrayDefaultPolicy: shrinks, no minimum capacity. The SDK Reserve tests both first; that test is what puts the
// AllocInfo in the fourth home slot.
static inline bool RawNeverShrinking() { return false; }
static inline U    RawMinCapacity() { return 0; }

// Array::Reserve for POD-like elements: capacity rounded up to four, freed at zero. The exe keeps one full copy per
// instance.
#define RAW_RESERVE(name, Elem)                                                              \
    void name(U* array, void* heapOwner, U n)                                                \
    {                                                                                        \
        if (RawNeverShrinking() && n < array[2])                                             \
            return;                                                                          \
        if (n < RawMinCapacity())                                                            \
            n = RawMinCapacity();                                                            \
        if (n == 0)                                                                          \
        {                                                                                    \
            if (array[0])                                                                    \
            {                                                                                \
                AllocatorBaseLH<2>::Free((void*)array[0]);                                   \
                array[0] = 0;                                                                \
            }                                                                                \
            array[2] = 0;                                                                    \
        }                                                                                    \
        else                                                                                 \
        {                                                                                    \
            U gran = 4;                                                                      \
            n = (n + gran - 1) / gran * gran;                                                \
            if (array[0])                                                                    \
                array[0] = (U)AllocatorBaseLH<2>::Realloc((void*)array[0], Elem * n, __FILE__, __LINE__); \
            else                                                                             \
                array[0] = (U)AllocatorBaseLH<2>::Alloc(heapOwner, Elem * n, __FILE__, __LINE__); \
            array[2] = n;                                                                    \
        }                                                                                    \
    }

// @0x142623d00
RAW_RESERVE(FUN_142623d00, 0x18)
// @0x142623da0
RAW_RESERVE(FUN_142623da0, 8)
// @0x142623e40
RAW_RESERVE(FUN_142623e40, 8)
// @0x142623ee0
RAW_RESERVE(FUN_142623ee0, 8)
// @0x142623f80
RAW_RESERVE(FUN_142623f80, 8)

// The out-of-line expansion of Matrix2x4<float>::SetRectToParl.
// @0x14262ce60
Render::Matrix2x4<float>* FUN_14262ce60(Render::Matrix2x4<float>* m, float x1, float y1, float x2, float y2, const float* parl)
{
    // SetRectToParl with SetParlToParl expanded in it.
    float src[6] = { x1, y1, x2, y1, x2, y2 };
    m->SetMatrix(src[2] - src[0], src[4] - src[0], src[0], src[3] - src[1], src[5] - src[1], src[1]);
    Render::Matrix2x4<float> d(parl[2] - parl[0], parl[4] - parl[0], parl[0], parl[3] - parl[1], parl[5] - parl[1],
                               parl[1]);
    // m->Invert(), with the inverse the exe keeps out of line
    Render::Matrix2x4<float> copy(*m);
    AS2::Matrix2F_SetInverse(m, copy);
    m->Append(d);
    return m;
}

}} // namespace Scaleform::GFx
