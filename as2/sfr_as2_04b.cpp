// Recovered from MapleStory2.exe KMS2_DEV x64 (2022-04-13): Scaleform GFx 4.1.18 AS2 scalar deleting destructors of
// classes whose destructor bodies only chain to member/base destructors (gap recovery of sfr_as2_04).
// MS2-UNIT: sfr_as2_04b
// MS2-FLAGS: scaleform
// MS2-RANGE: 0x1429297a0-0x14292980e .text$mn
// MS2-RANGE: 0x142929810-0x14292988f .text$mn
// MS2-RANGE: 0x142929890-0x1429298e9 .text$mn
// MS2-RANGE: 0x1429298f0-0x14292997d .text$mn
// MS2-RANGE: 0x142929980-0x1429299ee .text$mn
// MS2-RANGE: 0x1429299f0-0x142929a49 .text$mn
// MS2-RANGE: 0x142929a50-0x142929abe .text$mn
// MS2-RANGE: 0x142929ac0-0x142929b3f .text$mn
// MS2-RANGE: 0x142929b40-0x142929b99 .text$mn
// MS2-RANGE: 0x142929ba0-0x142929c0e .text$mn
// MS2-RANGE: 0x142929c10-0x142929c8f .text$mn
// MS2-RANGE: 0x142929c90-0x142929ce9 .text$mn
// MS2-RANGE: 0x142929cf0-0x142929d5e .text$mn
// MS2-RANGE: 0x142929d60-0x142929db9 .text$mn
// MS2-RANGE: 0x142929dc0-0x142929e44 .text$mn
// MS2-RANGE: 0x142929e50-0x142929ebe .text$mn
// MS2-RANGE: 0x142929fe0-0x14292a04e .text$mn
// MS2-RANGE: 0x14292a1d0-0x14292a23e .text$mn
// MS2-RANGE: 0x14292a240-0x14292a2ae .text$mn
// MS2-RANGE: 0x14292a2b0-0x14292a31e .text$mn
// MS2-RANGE: 0x14292a320-0x14292a39f .text$mn
// MS2-RANGE: 0x14292a3a0-0x14292a3f9 .text$mn
// MS2-RANGE: 0x14292a520-0x14292a58e .text$mn
// MS2-RANGE: 0x14292a590-0x14292a5e9 .text$mn
// MS2-RANGE: 0x14292a5f0-0x14292a677 .text$mn
// MS2-RANGE: 0x14292a700-0x14292a76e .text$mn
// MS2-RANGE: 0x14292a770-0x14292a7c9 .text$mn
// MS2-RANGE: 0x14292a7d0-0x14292a857 .text$mn
// MS2-RANGE: 0x14292a860-0x14292a8ce .text$mn
// MS2-RANGE: 0x14292a8d0-0x14292a94f .text$mn
// MS2-RANGE: 0x14292a950-0x14292a9a9 .text$mn
// MS2-RANGE: 0x14292a9e0-0x14292aa39 .text$mn
// MS2-RANGE: 0x14292aa40-0x14292aa99 .text$mn
// MS2-RANGE: 0x14292aaa0-0x14292ab0e .text$mn
// MS2-RANGE: 0x14292ab10-0x14292ab94 .text$mn
// MS2-RANGE: 0x14292abd0-0x14292ac3e .text$mn
// MS2-RANGE: 0x14292ac40-0x14292acae .text$mn
// MS2-RANGE: 0x14292acb0-0x14292ad34 .text$mn
// MS2-RANGE: 0x14292ade0-0x14292ae4e .text$mn
// MS2-RANGE: 0x14292ae50-0x14292aebe .text$mn
// MS2-RANGE: 0x14292aec0-0x14292af2e .text$mn
// MS2-RANGE: 0x14292b1e0-0x14292b262 .text$mn
// MS2-RANGE: 0x14292b270-0x14292b300 .text$mn
// MS2-RANGE: 0x14292b300-0x14292b382 .text$mn
// MS2-RANGE: 0x14292b470-0x14292b4da .text$mn
// MS2-RANGE: 0x14292b590-0x14292b5fe .text$mn
// MS2-RANGE: 0x14292b600-0x14292b67f .text$mn
// MS2-RANGE: 0x14292b680-0x14292b6d9 .text$mn
// MS2-RANGE: 0x14292b710-0x14292b769 .text$mn
// MS2-RANGE: 0x14292b7a0-0x14292b819 .text$mn

namespace Scaleform { class Range; } // gfx_textfield.h (WIP header) names Range before declaring it
#define MS2_AS2_TEXTSNAPSHOT_CTOR_INLINE // MovieClip.getTextSnapshot inlines the TextSnapshotObject ctor
#include "../include/gfx/as2/as2_action.h"
#include "../include/gfx/as2/as2_arrayobject.h"
#include "../include/gfx/as2/as2_avmcharacter.h"
#include "../include/gfx/as2/as2_avmsprite.h"
#include "../include/gfx/as2/as2_avmtextfield.h"
#include "../include/gfx/as2/as2_bitmapfilter.h"
#include "../include/gfx/as2/as2_builtinobjects.h"
#include "../include/gfx/as2/as2_colortransform.h"
#include "../include/gfx/as2/as2_date.h"
#include "../include/gfx/as2/as2_keyobject.h"
#include "../include/gfx/as2/as2_matrixobject.h"
#include "../include/gfx/as2/as2_movieroot.h"
#include "../include/gfx/as2/as2_objectproto.h"
#include "../include/gfx/as2/as2_pointobject.h"
#include "../include/gfx/as2/as2_rectangleobject.h"
#include "../include/gfx/as2/as2_refcountcollector.h"
#include "../include/gfx/as2/as2_stringobject.h"
#include "../include/gfx/gfx_asstringhash.h"
#include "../include/gfx/gfx_event.h"
#include "../include/gfx/gfx_textfield.h"
#include "../include/gfx/gfx_imageresource.h"
#include "../include/gfx/gfx_moviedef.h"
#include "../include/gfx/gfx_placeobject.h"
#include "../include/gfx/gfx_playertasks.h"
#include "../include/video/video_statebag.h"
#include "../include/kernel/sf_alg.h"
#include "../include/kernel/sf_msgformat.h"
#include "../include/kernel/sf_stringhash.h"
#include "../include/render/render_twips.h"
#include "../include/render/render_screentoworld.h"
#include "../include/kernel/sf_std.h"
#include "../include/render/text_core.h"
#include "../include/render/text_fontmanager.h"
#include "../include/render/render_font.h"
#include "../include/gfx/as2/as2_intervaltimer.h"

#ifdef MS2_GMS2
#include "ms2/placeholder/global_delete_gms2.h"
#endif  // MS2_GMS2

void FUN_14257dcb0(void* p);  // global in the exe
void FUN_14257dcd0(void* p);  // global in the exe

namespace Scaleform { namespace GFx { namespace AS3 { extern const void* DAT_14317afe8[]; } } } // the AS3 base vftable, shared with AS2
namespace Scaleform { namespace GFx { namespace AS2 {

// The prototype destructors stay out of line.
template<> SF_NOINLINE Prototype<BevelFilterObject, Environment>::~Prototype();  // 0x142924d20
template<> SF_NOINLINE Prototype<BitmapData, Environment>::~Prototype();  // 0x142924d90
template<> SF_NOINLINE Prototype<BitmapFilterObject, Environment>::~Prototype();  // 0x142924e00
template<> SF_NOINLINE Prototype<BlurFilterObject, Environment>::~Prototype();  // 0x142924e70
template<> SF_NOINLINE Prototype<ColorMatrixFilterObject, Environment>::~Prototype();  // 0x142924ee0
template<> SF_NOINLINE Prototype<DropShadowFilterObject, Environment>::~Prototype();  // 0x142924f50
template<> SF_NOINLINE Prototype<GlowFilterObject, Environment>::~Prototype();  // 0x142924fc0

// The deleting dtors below inline these destructors (the vftable stores and member releases).
// Out of line at 0x142925560 in sfr_as2_03 (`inline` there under cl, so both copies are COMDAT-any).
inline BitmapFilterObject::~BitmapFilterObject()
{
}
// The dtor is protected: a derived view runs it.
struct Sfr04b_BitmapFilterObjectDtor : BitmapFilterObject
{
    static void Destroy(void* p)
    {
        static_cast<Sfr04b_BitmapFilterObjectDtor*>(p)->BitmapFilterObject::~BitmapFilterObject();
    }
};

// Out of line at 0x1429255a0 in sfr_as2_03 (`inline` there under cl, so both copies are COMDAT-any). The deleting
// dtors below inline it (the two FunctionObject vftable stores).
inline FunctionObject::~FunctionObject()
{
}

// Inlined in the exe (no out-of-line copy), as in sfr_as2_03 and sfr_as2_03s.
inline BitmapData::~BitmapData()
{
}

// The _global object (sfr_as2_03g, 0x70 bytes); same virtuals as there, so the same vftable.
class GASGlobalObject : public Object
{
public:
    GlobalContext* pContext; // +0x68
    GASGlobalObject(GlobalContext* pcontext); // exe 0x14291c160

    // Empty but user-declared: the deleting dtor 0x14292ade0 (sfr_as2_04b) stores the vftables.
    virtual ~GASGlobalObject() {}
    virtual bool GetMemberRaw(ASStringContext* psc, const ASString& name, Value* val); // exe 0x142953210
    virtual bool SetMember(Environment* penv, const ASString& name, const Value& val, const PropFlags& flags =
                                                                                          PropFlags()); // exe 0x142985ef0
};


// The base vftables the inlined destructors store.
#ifdef MS2_HOOK_DLL
extern const void* DAT_143215f60[];
#else
#pragma warning(disable : 4483)   // __identifier("<mangled name>")
extern "C" const void* __identifier("??_7?$Prototype@VObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6B?$ASRefCountBase@VObject@AS2@GFx@Scaleform@@@123@@")[];
#define DAT_143215f60 __identifier("??_7?$Prototype@VObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6B?$ASRefCountBase@VObject@AS2@GFx@Scaleform@@@123@@")
#endif
using Scaleform::GFx::AS3::DAT_14317afe8;
#ifdef MS2_HOOK_DLL
extern const void* DAT_143215fa8[];
#else
#pragma warning(disable : 4483)   // __identifier("<mangled name>")
extern "C" const void* __identifier("??_7?$Prototype@VObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6BObjectInterface@123@@")[];
#define DAT_143215fa8 __identifier("??_7?$Prototype@VObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6BObjectInterface@123@@")
#endif
#ifdef MS2_HOOK_DLL
extern const void* DAT_143216050[];
#else
#pragma warning(disable : 4483)   // __identifier("<mangled name>")
extern "C" const void* __identifier("??_7?$Prototype@VObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6B@")[];
#define DAT_143216050 __identifier("??_7?$Prototype@VObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6B@")
#endif
#ifdef MS2_HOOK_DLL
extern const void* DAT_143217750[];
#else
#pragma warning(disable : 4483)   // __identifier("<mangled name>")
extern "C" const void* __identifier("??_7GFxAS2LoadQueueEntryMT_LoadMovie@AS2@GFx@Scaleform@@6B@")[];
#define DAT_143217750 __identifier("??_7GFxAS2LoadQueueEntryMT_LoadMovie@AS2@GFx@Scaleform@@6B@")
#endif
#ifdef MS2_HOOK_DLL
extern const void* DAT_143217780[];
#else
#pragma warning(disable : 4483)   // __identifier("<mangled name>")
extern "C" const void* __identifier("??_7GFxAS2LoadQueueEntryMT_LoadXML@AS2@GFx@Scaleform@@6B@")[];
#define DAT_143217780 __identifier("??_7GFxAS2LoadQueueEntryMT_LoadXML@AS2@GFx@Scaleform@@6B@")
#endif
#ifdef MS2_HOOK_DLL
extern const void* DAT_1432177b0[];
#else
#pragma warning(disable : 4483)   // __identifier("<mangled name>")
extern "C" const void* __identifier("??_7GFxAS2LoadQueueEntryMT_LoadCSS@AS2@GFx@Scaleform@@6B@")[];
#define DAT_1432177b0 __identifier("??_7GFxAS2LoadQueueEntryMT_LoadCSS@AS2@GFx@Scaleform@@6B@")
#endif

// The Prototype<X> destructors called by name emit these vftables here as well.
// MS2-PIN: ??_7?$Prototype@VBooleanObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6B@ 0x14321b730
// MS2-PIN: ??_7?$Prototype@VBooleanObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6B?$ASRefCountBase@VObject@AS2@GFx@Scaleform@@@123@@ 0x14321b640
// MS2-PIN: ??_7?$Prototype@VBooleanObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6BObjectInterface@123@@ 0x14321b688
// MS2-PIN: ??_7?$Prototype@VColorTransformObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6B@ 0x1432192a0
// MS2-PIN: ??_7?$Prototype@VColorTransformObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6B?$ASRefCountBase@VObject@AS2@GFx@Scaleform@@@123@@ 0x1432191b0
// MS2-PIN: ??_7?$Prototype@VColorTransformObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6BObjectInterface@123@@ 0x1432191f8
// MS2-PIN: ??_7?$Prototype@VDateObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6B@ 0x14321c3b8
// MS2-PIN: ??_7?$Prototype@VDateObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6B?$ASRefCountBase@VObject@AS2@GFx@Scaleform@@@123@@ 0x14321c2c8
// MS2-PIN: ??_7?$Prototype@VDateObject@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6BObjectInterface@123@@ 0x14321c310
// MS2-PIN: ??_7?$Prototype@VExternalInterface@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6B@ 0x14321d048
// MS2-PIN: ??_7?$Prototype@VExternalInterface@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6B?$ASRefCountBase@VObject@AS2@GFx@Scaleform@@@123@@ 0x14321cf58
// MS2-PIN: ??_7?$Prototype@VExternalInterface@AS2@GFx@Scaleform@@VEnvironment@234@@AS2@GFx@Scaleform@@6BObjectInterface@123@@ 0x14321cfa0

// @0x1429297a0
void* DeleteAs2_1429297a0(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x142929810
void* DeleteAs2_142929810(void* p, unsigned flags)
{
    Sfr04b_BitmapFilterObjectDtor::Destroy(p);
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x142929890
void* DeleteAs2_142929890(void* p, unsigned flags)
{
    static_cast<Prototype<BevelFilterObject, Environment>*>(p)->Prototype<BevelFilterObject, Environment>::~Prototype();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0xb0);
    }
    return p;
}

// @0x1429298f0
void* DeleteAs2_1429298f0(void* p, unsigned flags)
{
    static_cast<BitmapData*>(p)->BitmapData::~BitmapData();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x78);
    }
    return p;
}

// @0x142929980
void* DeleteAs2_142929980(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x1429299f0
void* DeleteAs2_1429299f0(void* p, unsigned flags)
{
    static_cast<Prototype<BitmapData, Environment>*>(p)->Prototype<BitmapData, Environment>::~Prototype();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0xb8);
    }
    return p;
}

// @0x142929a50
void* DeleteAs2_142929a50(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x142929ac0
void* DeleteAs2_142929ac0(void* p, unsigned flags)
{
    Sfr04b_BitmapFilterObjectDtor::Destroy(p);
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x142929b40
void* DeleteAs2_142929b40(void* p, unsigned flags)
{
    static_cast<Prototype<BitmapFilterObject, Environment>*>(p)->Prototype<BitmapFilterObject, Environment>::~Prototype();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0xb0);
    }
    return p;
}

// @0x142929ba0
void* DeleteAs2_142929ba0(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x142929c10
void* DeleteAs2_142929c10(void* p, unsigned flags)
{
    Sfr04b_BitmapFilterObjectDtor::Destroy(p);
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x142929c90
void* DeleteAs2_142929c90(void* p, unsigned flags)
{
    static_cast<Prototype<BlurFilterObject, Environment>*>(p)->Prototype<BlurFilterObject, Environment>::~Prototype();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0xb0);
    }
    return p;
}

// @0x142929cf0
void* DeleteAs2_142929cf0(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x142929d60
void* DeleteAs2_142929d60(void* p, unsigned flags)
{
    static_cast<Object*>(p)->Object::~Object();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x142929dc0
void* DeleteAs2_142929dc0(void* p, unsigned flags)
{
    static_cast<Prototype<BooleanObject, Environment>*>(p)->Prototype<BooleanObject, Environment>::~Prototype();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0xb0);
    }
    return p;
}

// @0x142929e50
void* DeleteAs2_142929e50(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x142929fe0
void* DeleteAs2_142929fe0(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292a1d0
void* DeleteAs2_14292a1d0(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292a240
void* DeleteAs2_14292a240(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292a2b0
void* DeleteAs2_14292a2b0(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292a320
void* DeleteAs2_14292a320(void* p, unsigned flags)
{
    Sfr04b_BitmapFilterObjectDtor::Destroy(p);
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292a3a0
void* DeleteAs2_14292a3a0(void* p, unsigned flags)
{
    static_cast<Prototype<ColorMatrixFilterObject, Environment>*>(p)->Prototype<ColorMatrixFilterObject, Environment>::~Prototype();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0xb0);
    }
    return p;
}

// @0x14292a520
void* DeleteAs2_14292a520(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292a590
void* DeleteAs2_14292a590(void* p, unsigned flags)
{
    static_cast<Object*>(p)->Object::~Object();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x90);
    }
    return p;
}

// @0x14292a5f0
void* DeleteAs2_14292a5f0(void* p, unsigned flags)
{
    static_cast<Prototype<ColorTransformObject, Environment>*>(p)->Prototype<ColorTransformObject, Environment>::~Prototype();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0xd0);
    }
    return p;
}

// @0x14292a700
void* DeleteAs2_14292a700(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292a770
void* DeleteAs2_14292a770(void* p, unsigned flags)
{
    static_cast<Object*>(p)->Object::~Object();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x98);
    }
    return p;
}

// @0x14292a7d0
void* DeleteAs2_14292a7d0(void* p, unsigned flags)
{
    static_cast<Prototype<DateObject, Environment>*>(p)->Prototype<DateObject, Environment>::~Prototype();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0xd8);
    }
    return p;
}

// @0x14292a860
void* DeleteAs2_14292a860(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292a8d0
void* DeleteAs2_14292a8d0(void* p, unsigned flags)
{
    Sfr04b_BitmapFilterObjectDtor::Destroy(p);
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292a950
void* DeleteAs2_14292a950(void* p, unsigned flags)
{
    static_cast<Prototype<DropShadowFilterObject, Environment>*>(p)->Prototype<DropShadowFilterObject, Environment>::~Prototype();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0xb0);
    }
    return p;
}

// @0x14292a9e0
void* DeleteAs2_14292a9e0(void* p, unsigned flags)
{
    static_cast<Environment*>(p)->Environment::~Environment();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x198);
    }
    return p;
}

// @0x14292aa40
void* DeleteAs2_14292aa40(void* p, unsigned flags)
{
    static_cast<Object*>(p)->Object::~Object();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x68);
    }
    return p;
}

// @0x14292aaa0
void* DeleteAs2_14292aaa0(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292ab10
void* DeleteAs2_14292ab10(void* p, unsigned flags)
{
    static_cast<Prototype<ExternalInterface, Environment>*>(p)->Prototype<ExternalInterface, Environment>::~Prototype();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0xa8);
    }
    return p;
}

// @0x14292abd0
void* DeleteAs2_14292abd0(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292ac40
void* DeleteAs2_14292ac40(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x68);
    }
    return p;
}

// @0x14292acb0
void* DeleteAs2_14292acb0(void* p, unsigned flags)
{
    void* pmember = (char*)p + 0x68;
    *(const void**)p = DAT_143215f60;
    *(const void**)((char*)p+0x20) = DAT_143215fa8;
    *(const void**)pmember = DAT_143216050;
    static_cast<GASPrototypeBase*>(pmember)->GASPrototypeBase::~GASPrototypeBase();
    static_cast<Object*>(p)->Object::~Object();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0xa8);
    }
    return p;
}

// @0x14292ade0
void* DeleteAs2_14292ade0(void* p, unsigned flags)
{
    static_cast<GASGlobalObject*>(p)->GASGlobalObject::~GASGlobalObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292ae50
void* DeleteAs2_14292ae50(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292aec0
void* DeleteAs2_14292aec0(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292b1e0
void* DeleteAs2_14292b1e0(void* p, unsigned flags)
{
    *(const void**)p = DAT_1432177b0;
    if (*(void**)((char*)p+0x30)) FUN_14257dcb0(*(void**)((char*)p+0x30));
    if (*(void**)((char*)p+0x28)) FUN_14257dcb0(*(void**)((char*)p+0x28));
    static_cast<LoadQueueEntryMT*>(p)->LoadQueueEntryMT::~LoadQueueEntryMT();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x38);
    }
    return p;
}

// @0x14292b270
void* DeleteAs2_14292b270(void* p, unsigned flags)
{
    *(const void**)p = DAT_143217750;
    if (*(void**)((char*)p+0x40)) FUN_14257dcd0(*(void**)((char*)p+0x40));
    if (*(void**)((char*)p+0x30)) FUN_14257dcd0(*(void**)((char*)p+0x30));
    if (*(void**)((char*)p+0x28)) FUN_14257dcb0(*(void**)((char*)p+0x28));
    static_cast<LoadQueueEntryMT*>(p)->LoadQueueEntryMT::~LoadQueueEntryMT();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x58);
    }
    return p;
}

// @0x14292b300
void* DeleteAs2_14292b300(void* p, unsigned flags)
{
    *(const void**)p = DAT_143217780;
    if (*(void**)((char*)p+0x30)) FUN_14257dcb0(*(void**)((char*)p+0x30));
    if (*(void**)((char*)p+0x28)) FUN_14257dcb0(*(void**)((char*)p+0x28));
    static_cast<LoadQueueEntryMT*>(p)->LoadQueueEntryMT::~LoadQueueEntryMT();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x40);
    }
    return p;
}

// @0x14292b470
void* DeleteAs2_14292b470(void* p, unsigned flags)
{
    if (*(void**)((char*)p+0x70)) static_cast<Resource*>(*(void**)((char*)p+0x70))->Release();
    static_cast<DisplayObjectBase*>(p)->DisplayObjectBase::~DisplayObjectBase();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x78);
    }
    return p;
}

// @0x14292b590
void* DeleteAs2_14292b590(void* p, unsigned flags)
{
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292b600
void* DeleteAs2_14292b600(void* p, unsigned flags)
{
    Sfr04b_BitmapFilterObjectDtor::Destroy(p);
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x70);
    }
    return p;
}

// @0x14292b680
void* DeleteAs2_14292b680(void* p, unsigned flags)
{
    static_cast<Prototype<GlowFilterObject, Environment>*>(p)->Prototype<GlowFilterObject, Environment>::~Prototype();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0xb0);
    }
    return p;
}

// @0x14292b710
void* DeleteAs2_14292b710(void* p, unsigned flags)
{
    static_cast<IntervalTimer*>(p)->IntervalTimer::~IntervalTimer();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x80);
    }
    return p;
}

// @0x14292b7a0
void* DeleteAs2_14292b7a0(void* p, unsigned flags)
{
    *(const void**)((char*)p+0x70) = DAT_14317afe8;
    static_cast<FunctionObject*>(p)->FunctionObject::~FunctionObject();
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(p);
        else
            ::operator /*GMS2 */ delete /*GMS2 __global_delete*/(p, 0x140);
    }
    return p;
}

}}} // namespace Scaleform::GFx::AS2

// The implicit ~IntervalTimer inlined above stores ASIntervalTimerIntf's table; see sfr_as2_03r.
// MS2-PIN: ??_7ASIntervalTimerIntf@GFx@Scaleform@@6B@ 0x14317c9f8
// The inlined BitmapFilterObject, BitmapData and GASGlobalObject destructors emit these vftables here as well.
// MS2-PIN: ??_7BitmapFilterObject@AS2@GFx@Scaleform@@6B?$ASRefCountBase@VObject@AS2@GFx@Scaleform@@@123@@ 0x14321e808
// MS2-PIN: ??_7BitmapFilterObject@AS2@GFx@Scaleform@@6BObjectInterface@123@@ 0x14321e850
// MS2-PIN: ??_7BitmapData@AS2@GFx@Scaleform@@6B?$ASRefCountBase@VObject@AS2@GFx@Scaleform@@@123@@ 0x143219cf0
// MS2-PIN: ??_7BitmapData@AS2@GFx@Scaleform@@6BObjectInterface@123@@ 0x143219d38
// MS2-PIN: ??_7GASGlobalObject@AS2@GFx@Scaleform@@6B?$ASRefCountBase@VObject@AS2@GFx@Scaleform@@@123@@ 0x143220278
// MS2-PIN: ??_7GASGlobalObject@AS2@GFx@Scaleform@@6BObjectInterface@123@@ 0x1432202c0
// MS2-PIN: ??_7FunctionObject@AS2@GFx@Scaleform@@6B?$ASRefCountBase@VObject@AS2@GFx@Scaleform@@@123@@ 0x1432155c0
// MS2-PIN: ??_7FunctionObject@AS2@GFx@Scaleform@@6BObjectInterface@123@@ 0x143215648

