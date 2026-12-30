// Recovered from MapleStory2.exe KMS2_DEV x64 (2022-04-13): Scaleform GFx 4.1.18 AS2 builtin class natives
// (Boolean prototype methods, the Math object functions, Date prototype getters/setters).
// MS2-UNIT: sfr_as2_01
// MS2-FLAGS: scaleform
// MS2-RANGE: 0x142444c40-0x142445480 .text$mn
// MS2-RANGE: 0x1423df8a0-0x1423dfef0 .text$mn
// MS2-RANGE: 0x1423e0090-0x1423e0260 .text$mn
// MS2-RANGE: 0x1424447c0-0x142444a00 .text$mn
// MS2-RANGE: 0x142444a00-0x142444bc0 .text$mn
// MS2-RANGE: 0x142444be0-0x142444c35 .text$mn
// MS2-RANGE: 0x142446cb0-0x142446d90 .text$mn
// MS2-RANGE: 0x1424eb700-0x1424eb7b0 .text$mn
// MS2-RANGE: 0x1424ed770-0x1424ed7b0 .text$mn
// MS2-RANGE: 0x142447090-0x142447310 .text$mn
// MS2-RANGE: 0x14252b580-0x14252b5a0 .text$mn
// MS2-RANGE: 0x1424ad030-0x1424ad0b0 .text$mn
// MS2-RANGE: 0x1424ad0b0-0x1424ad4d0 .text$mn
// MS2-RANGE: 0x1424c9270-0x1424c9630 .text$mn
// MS2-RANGE: 0x1424c91f0-0x1424c9270 .text$mn
// MS2-RANGE: 0x1424c9630-0x1424c96a0 .text$mn
// MS2-RANGE: 0x1423dbde0-0x1423dbea0 .text$mn
// MS2-RANGE: 0x1423dbea0-0x1423dc0b0 .text$mn
// MS2-RANGE: 0x1428eb050-0x1428ebd60 .text$mn
// MS2-RANGE: 0x1428ec0b0-0x1428ec780 .text$mn
// MS2-RANGE: 0x14292bdc0-0x14292bdf0 .text$mn
// MS2-RANGE: 0x142993ff0-0x142994160 .text$mn
// MS2-RANGE: 0x1428ec780-0x1428ed580 .text$mn
// MS2-RANGE: 0x1428ed580-0x1428ef8d0 .text$mn
// MS2-RANGE: 0x1428ef8d0-0x1428f1e30 .text$mn
// MS2-RANGE: 0x1428f1e30-0x1428f1e70 .text$mn
// MS2-RANGE: 0x1428f2040-0x1428f37a0 .text$mn
// MS2-RANGE: 0x1428f37a0-0x1428f40d0 .text$mn
// MS2-RANGE: 0x1428f40d0-0x1428f4610 .text$mn
// MS2-RANGE: 0x1428f4610-0x1428f4cd0 .text$mn
// MS2-RANGE: 0x1428f4cd0-0x1428f4e60 .text$mn
// MS2-RANGE: 0x1428f4e60-0x1428f5740 .text$mn
// MS2-RANGE: 0x1428f65c0-0x1428f6de0 .text$mn
// MS2-RANGE: 0x1428f7290-0x1428f73b0 .text$mn
// MS2-RANGE: 0x1428f7c10-0x1428f7d30 .text$mn
// MS2-RANGE: 0x1428f82d0-0x1428f83d0 .text$mn
// MS2-RANGE: 0x1428faed0-0x1428fafd0 .text$mn
// MS2-RANGE: 0x1428fbd10-0x1428fbdc0 .text$mn
// MS2-RANGE: 0x1428fbdc0-0x1428fbea0 .text$mn
// MS2-RANGE: 0x1428fbea0-0x1428fc080 .text$mn
// MS2-RANGE: 0x1428fc080-0x1428fc160 .text$mn
// MS2-RANGE: 0x1428f1e70-0x1428f2040 .text$mn
// MS2-RANGE: 0x1428f86b0-0x1428f8720 .text$mn
// MS2-RANGE: 0x1428f9ba0-0x1428f9cf0 .text$mn
// MS2-RANGE: 0x1428f5740-0x1428f65c0 .text$mn
// MS2-RANGE: 0x1428f6de0-0x1428f7290 .text$mn
// MS2-RANGE: 0x1428f8540-0x1428f86b0 .text$mn
// MS2-RANGE: 0x1428fafd0-0x1428fb110 .text$mn
// MS2-RANGE: 0x1428f74a0-0x1428f7580 .text$mn
// MS2-RANGE: 0x1428f7740-0x1428f7c10 .text$mn
// MS2-RANGE: 0x1428f9f50-0x1428fa620 .text$mn
// MS2-RANGE: 0x1428fa7a0-0x1428faed0 .text$mn
// MS2-RANGE: 0x1428f7d30-0x1428f7ed0 .text$mn
// MS2-RANGE: 0x1428f7ed0-0x1428f8540 .text$mn
// MS2-RANGE: 0x1428f73b0-0x1428f74a0 .text$mn
// MS2-RANGE: 0x1428f7580-0x1428f7740 .text$mn
// MS2-RANGE: 0x1428fb110-0x1428fbb70 .text$mn
// MS2-RANGE: 0x1428fbb80-0x1428fbc40 .text$mn
// MS2-RANGE: 0x1428fbb70-0x1428fbb80 .text$mn
// MS2-RANGE: 0x1428fbc40-0x1428fbc50 .text$mn
// MS2-RANGE: 0x1428fbc50-0x1428fbd10 .text$mn
// MS2-RANGE: 0x1428fc160-0x1428fdc00 .text$mn
// MS2-RANGE: 0x142965db0-0x142965e50 .text$mn

#include <math.h>

#ifdef MS2_GMS2
#include "../include/gfx/as2/as2_arraysort_gms2.h"
#endif  // MS2_GMS2

#define MS2_AS2_OWN_STYLEMANAGER // as3_obj_text.h gives Text::StyleManager (as2_builtinobjects.h)
#include "../include/gfx/as2/as2_action.h"
#include "../include/gfx/gfx_imageresource.h"
#include "../include/gfx/gfx_moviedef.h"
#include "../include/gfx/as2/as2_avmsprite.h"
#include "../include/gfx/as2/as2_avmtextfield.h"
#include "../include/gfx/as2/as2_keyobject.h"
#include "../include/gfx/as2/as2_date.h"
#include "../include/gfx/as2/as2_arrayobject.h"
#include "../include/gfx/as2/as2_bitmapfilter.h"
#include "../include/gfx/as2/as2_builtinobjects.h"
#include "../include/gfx/as2/as2_matrixobject.h"
#include "../include/gfx/as2/as2_colortransform.h"
#include "../include/gfx/as2/as2_movieroot.h"
#include "../include/gfx/as2/as2_pointobject.h"
#include "../include/gfx/as2/as2_rectangleobject.h"
#include "../include/gfx/as2/as2_stringobject.h"
#include "../include/gfx/gfx_displayobject.h"
#include "../include/gfx/gfx_movieimpl.h"
#include "../include/gfx/gfx_asutils.h"
#include "../include/kernel/sf_std.h"
#include "../include/kernel/sf_utf8util.h"
#include "../include/gfx/gfx_loadproc.h"
#include "../include/gfx/gfx_placeobject.h"
#include "../include/gfx/as3/as3_support.h"
#include "../include/gfx/as3/obj/as3_obj_natives.h"
#include "../include/gfx/as3/as3_avm.h"
#include "../include/gfx/gfx_imemanager.h"
#include "../include/render/text_highlight.h"
#include "../include/gfx/gfx_imecandidateliststyle.h"
#include "../include/gfx/text_editorkit.h"
#include "../include/gfx/gfx_button.h"

#ifdef MS2_GMS2
#include "../include/gfx/as2/as2_funcref_gms2.h"
#include "../include/gfx/as2/as2_stringmanager_gms2.h"

// The array growth and the end of the comparer list are calls here, but their bodies are known: the compiler keeps
// the sort object's fields in registers across them.
namespace Scaleform {
template<class Data>
SF_FORCEINLINE void ArrayResizeNoConstruct(Data& data, const void* pheapAddr, UPInt newSize)
{
    const UPInt oldSize = data.Size;
    if (newSize < oldSize)
    {
        Data::AllocatorType::DestructArray(data.Data + newSize, oldSize - newSize);
        if (newSize < (data.Policy.GetCapacity() >> 1))
            data.Reserve(pheapAddr, newSize);
    }
    else if (newSize >= data.Policy.GetCapacity())
    {
        data.Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    data.Size = newSize;
}
template<> inline SF_NOINLINE void ArrayDataBase<GFx::AS2::ArraySortFunctor, AllocatorGH<GFx::AS2::ArraySortFunctor, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    ArrayResizeNoConstruct(*this, pheapAddr, newSize);
}
template<> inline SF_NOINLINE void ArrayDataBase<GFx::ASString, AllocatorLH<GFx::ASString, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    ArrayResizeNoConstruct(*this, pheapAddr, newSize);
}
template<> inline SF_NOINLINE ArrayDataBase<GFx::AS2::ArraySortFunctor, AllocatorGH<GFx::AS2::ArraySortFunctor, 2>, ArrayDefaultPolicy>::~ArrayDataBase()
{
    AllocatorType::DestructArray(Data, Size);
    AllocatorType::Free(Data);
}
}
#endif  // MS2_GMS2

// The progress table's lookup (exe 0x142917500, folded with another table's): the exe calls it out of line from
// the inlined Get in MovieClipLoaderProto::GetProgress. This unit defines it (the SDK body) for sfr_as2_05 and
// sfr_as2_06s2, which declare it too.
// @0x142917500
typedef decltype(Scaleform::StringHashLH<Scaleform::GFx::AS2::MovieClipLoader::ProgressDesc>::mHash) Sfr01ProgressSet;
template<> template<> __declspec(noinline) Scaleform::SPInt
Sfr01ProgressSet::BaseType::findIndexAlt<Scaleform::String>(const Scaleform::String& key) const
{
    if (pTable == 0)
        return -1;
    Scaleform::UPInt h = Scaleform::StringLH_HashNode<Scaleform::GFx::AS2::MovieClipLoader::ProgressDesc,
                                                    Scaleform::String::NoCaseHashFunctor>::NodeAltHashF()(key) & pTable->SizeMask;
    return findIndexCore(key, h);
}

namespace Scaleform { namespace GFx { namespace AS2 {

// Boolean.prototype.toString(): "true" / "false" of the wrapped value.
// @0x1428f4cd0
void GAS_BooleanToString(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Boolean);
    BooleanObject* pthis = (BooleanObject*)(Object*)fn.ThisPtr;
    fn.Result->SetString(pthis->GetValue().ToString(fn.Env));
}

// Boolean.prototype.valueOf()
// @0x1428f4da0
void GAS_BooleanValueOf(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Boolean);
    BooleanObject* pthis = (BooleanObject*)(Object*)fn.ThisPtr;
    fn.Result->SetBool(pthis->GetValue().ToBool(fn.Env));
}

// @0x1428fb110
void MathCtorFunction::Abs(const FnCall& fn)
{
    fn.Result->SetNumber(fabs(fn.Arg(0).ToNumber(fn.Env)));
}

// @0x1428fb1a0
void MathCtorFunction::Acos(const FnCall& fn)
{
    fn.Result->SetNumber(acos(fn.Arg(0).ToNumber(fn.Env)));
}

// @0x1428fb220
void MathCtorFunction::Asin(const FnCall& fn)
{
    fn.Result->SetNumber(asin(fn.Arg(0).ToNumber(fn.Env)));
}

// @0x1428fb2a0
void MathCtorFunction::Atan(const FnCall& fn)
{
    fn.Result->SetNumber(atan(fn.Arg(0).ToNumber(fn.Env)));
}

// @0x1428fb320
void MathCtorFunction::Ceil(const FnCall& fn)
{
    fn.Result->SetNumber(ceil(fn.Arg(0).ToNumber(fn.Env)));
}

// @0x1428fb3a0
void MathCtorFunction::Cos(const FnCall& fn)
{
    fn.Result->SetNumber(cos(fn.Arg(0).ToNumber(fn.Env)));
}

// @0x1428fb420
void MathCtorFunction::Exp(const FnCall& fn)
{
    fn.Result->SetNumber(exp(fn.Arg(0).ToNumber(fn.Env)));
}

// @0x1428fb4a0
void MathCtorFunction::Floor(const FnCall& fn)
{
    fn.Result->SetNumber(floor(fn.Arg(0).ToNumber(fn.Env)));
}

// @0x1428fb520
void MathCtorFunction::Log(const FnCall& fn)
{
    fn.Result->SetNumber(log(fn.Arg(0).ToNumber(fn.Env)));
}

// @0x1428fb5a0
void MathCtorFunction::Sin(const FnCall& fn)
{
    fn.Result->SetNumber(sin(fn.Arg(0).ToNumber(fn.Env)));
}

// @0x1428fb620
void MathCtorFunction::Sqrt(const FnCall& fn)
{
    fn.Result->SetNumber(sqrt(fn.Arg(0).ToNumber(fn.Env)));
}

// @0x1428fb6a0
void MathCtorFunction::Tan(const FnCall& fn)
{
    fn.Result->SetNumber(tan(fn.Arg(0).ToNumber(fn.Env)));
}

// @0x1428fb720
void MathCtorFunction::Atan2(const FnCall& fn)
{
    Number y = fn.Arg(0).ToNumber(fn.Env);
    Number x = fn.Arg(1).ToNumber(fn.Env);
    fn.Result->SetNumber(atan2(y, x));
}

// @0x1428fb800
void MathCtorFunction::Max(const FnCall& fn)
{
    Number a = fn.Arg(0).ToNumber(fn.Env);
    Number b = fn.Arg(1).ToNumber(fn.Env);
    fn.Result->SetNumber(a > b ? a : b);
}

// @0x1428fb8d0
void MathCtorFunction::Min(const FnCall& fn)
{
    Number a = fn.Arg(0).ToNumber(fn.Env);
    Number b = fn.Arg(1).ToNumber(fn.Env);
    fn.Result->SetNumber(a < b ? a : b);
}

// @0x1428fb9a0
void MathCtorFunction::Pow(const FnCall& fn)
{
    Number base     = fn.Arg(0).ToNumber(fn.Env);
    Number exponent = fn.Arg(1).ToNumber(fn.Env);
    fn.Result->SetNumber(pow(base, exponent));
}

// Uniform in [0, 1].
// @0x1428fba80
void MathCtorFunction::Random(const FnCall& fn)
{
    MovieImpl* proot = ((DisplayObjectBase*)fn.Env->Target)->GetMovieImpl();
    fn.Result->SetNumber(Number(Math::GetNextRandom(proot)) / Number(0xFFFFFFFFu));
}

// @0x1428fbae0
void MathCtorFunction::Round(const FnCall& fn)
{
    fn.Result->SetNumber(floor(fn.Arg(0).ToNumber(fn.Env) + 0.5));
}

// ---- Array ----

// A new array holding this array's elements followed by the arguments (arrays are flattened one level).
// MS2-FUNCTIONAL register allocation only: the exe takes the string context in r9 and zeroes r9 (nargs) after it; the body is the SDK's (OperatorNew/GetBuiltin, 4-arg OperatorNew, name and env locals tried)
// @0x1428f4e60
void ArrayObject::ArrayConcat(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Array);
    ArrayObject* pthis = (ArrayObject*)fn.ThisPtr;

    pthis->LengthValueOverriden = false;
#ifndef MS2_GMS2
    Ptr<ArrayObject> ao = *static_cast<ArrayObject*>(fn.Env->OperatorNew(fn.Env->GetBuiltin(ASBuiltin_Array)));
#else   // MS2_GMS2
    Ptr<ArrayObject> ao = *static_cast<ArrayObject*>(fn.Env->OperatorNew(
        GlobalContext_GetStringManager(fn.Env->StringContext.pContext)->GetBuiltin(ASBuiltin_Array)));
#endif  // !MS2_GMS2
    if (ao)
    {
        ao->Concat(fn.Env, pthis);
        for (int i = 0; i < fn.NArgs; i++)
            ao->Concat(fn.Env, fn.Arg(i));
    }
    fn.Result->SetAsObject(ao.GetPtr());
}

// The elements as strings joined by the argument (default ",").
// @0x1428f4fd0
void ArrayObject::ArrayJoin(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Array);
    ArrayObject* pthis = (ArrayObject*)fn.ThisPtr;

    pthis->LengthValueOverriden = false;
    StringBuffer sbuffer(fn.Env->GetHeap());
    if (fn.NArgs == 0)
    {
        pthis->JoinToString(fn.Env, &sbuffer, ",");
    }
    else
    {
        ASString sa0(fn.Arg(0).ToString(fn.Env));
        pthis->JoinToString(fn.Env, &sbuffer, sa0.ToCStr());
    }
    fn.Result->SetString(fn.Env->CreateString(sbuffer.ToCStr(), sbuffer.GetSize()));
}

// Removes and returns the last element.
// @0x1428f5170
void ArrayObject::ArrayPop(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Array);
    ArrayObject* pthis = (ArrayObject*)fn.ThisPtr;

    pthis->LengthValueOverriden = false;
    if (pthis->GetSize())
    {
        Value* pval = pthis->GetElementPtr(pthis->GetSize() - 1);
        if (pval)
            *fn.Result = *pval;
        else
            fn.Result->SetUndefined();
        pthis->PopBack();
    }
    else
    {
        fn.Result->SetUndefined();
    }
}

// Appends the arguments; returns the new length.
// @0x1428f5240
void ArrayObject::ArrayPush(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Array);
    ArrayObject* pthis = (ArrayObject*)fn.ThisPtr;

    pthis->LengthValueOverriden = false;
    for (int i = 0; i < fn.NArgs; i++)
        pthis->PushBack(fn.Arg(i));
    fn.Result->SetInt(pthis->GetSize());
}

// Reverses in place and returns this (Flash 8 behaviour; documented as Void).
// @0x1428f5340
void ArrayObject::ArrayReverse(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Array);
    ArrayObject* pthis = (ArrayObject*)fn.ThisPtr;

    pthis->LengthValueOverriden = false;
    pthis->Reverse();
    fn.Result->SetAsObject(pthis);
}

// Removes and returns the first element.
// @0x1428f53e0
void ArrayObject::ArrayShift(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Array);
    ArrayObject* pthis = (ArrayObject*)fn.ThisPtr;

    if (pthis->GetSize() == 0)
    {
        fn.Result->SetUndefined();
        return;
    }
    pthis->LengthValueOverriden = false;
    Value* pval = pthis->GetElementPtr(0);
    if (pval)
        *fn.Result = *pval;
    else
        fn.Result->SetUndefined();
    pthis->PopFront();
}

// A new array of the elements [start, end); negative indexes count from the end.
// @0x1428f5530
void ArrayObject::ArraySlice(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Array);
    ArrayObject* pthis = (ArrayObject*)fn.ThisPtr;

    pthis->LengthValueOverriden = false;
    int start = 0;
    int end   = pthis->GetSize();
    if (fn.NArgs >= 1)
    {
        start = fn.Arg(0).ToInt32(fn.Env);
        if (start < 0)
            start += pthis->GetSize();
        if (start < 0)
            start = 0;
        if (start > pthis->GetSize())
            start = pthis->GetSize();
    }
    if (fn.NArgs >= 2)
    {
        end = fn.Arg(1).ToInt32(fn.Env);
        if (end < 0)
            end += pthis->GetSize();
        if (end < 0)
            end = 0;
        if (end > pthis->GetSize())
            end = pthis->GetSize();
    }

    Ptr<ArrayObject> ao = *static_cast<ArrayObject*>(fn.Env->OperatorNew(fn.Env->GetBuiltin(ASBuiltin_Array)));
    if (ao)
    {
        for (int i = start; i < end; i++)
        {
            if (pthis->GetElementPtr(i) != 0)
                ao->PushBack(*pthis->GetElementPtr(i));
            else
                ao->PushBack();
        }
    }
    fn.Result->SetAsObject(ao.GetPtr());
}

// splice(start, [deleteCount], [items...]): returns the removed elements as a new array.
// @0x1428f65c0
// MS2-FUNCTIONAL same code with rsi/rdi swapped and the r14/r15 saves placed before the loop test (register allocation)
void ArrayObject::ArraySplice(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Array);
    ArrayObject* pthis = (ArrayObject*)fn.ThisPtr;

    if (fn.NArgs == 0)
    {
        fn.Result->SetUndefined();
        return;
    }

    pthis->LengthValueOverriden = false;
    int start = fn.Arg(0).ToInt32(fn.Env);
    if (start < 0)
        start += pthis->GetSize();
    if (start < 0)
        start = 0;
    if (start > pthis->GetSize())
        start = pthis->GetSize();

    int count = pthis->GetSize() - start;
    if (fn.NArgs >= 2)
    {
        count = fn.Arg(1).ToInt32(fn.Env);
        if (count < 0)
            count = 0;
        if (start + count >= pthis->GetSize())
            count = pthis->GetSize() - start;
    }

    int              i;
#ifndef MS2_GMS2
    Ptr<ArrayObject> ao = *static_cast<ArrayObject*>(fn.Env->OperatorNew(fn.Env->GetBuiltin(ASBuiltin_Array)));
#else   // MS2_GMS2
    Ptr<ArrayObject> ao = *static_cast<ArrayObject*>(fn.Env->OperatorNew(
        GlobalContext_GetStringManager(fn.Env->StringContext.pContext)->GetBuiltin(ASBuiltin_Array)));
#endif  // !MS2_GMS2
    if (ao)
    {
        for (i = 0; i < count; i++)
        {
            if (pthis->GetElementPtr(start + i) != 0)
                ao->PushBack(*pthis->GetElementPtr(start + i));
            else
                ao->PushBack();
        }
        fn.Result->SetAsObject(ao.GetPtr());

        if (count)
            pthis->RemoveElements(start, count);

        if (fn.NArgs >= 3)
        {
            pthis->InsertEmpty(start, fn.NArgs - 2);
            for (i = 2; i < fn.NArgs; i++)
                pthis->SetElement(start + i - 2, fn.Arg(i));
        }
    }
}

// valueOf is the same as toString.
// @0x1428f6880
void ArrayObject::ArrayValueOf(const FnCall& fn)
{
    ArrayToString(fn);
}

// Inserts the arguments at the front; returns the new length.
// @0x1428f6a10
void ArrayObject::ArrayUnshift(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Array);
    ArrayObject* pthis = (ArrayObject*)fn.ThisPtr;

    pthis->LengthValueOverriden = false;
    if (fn.NArgs > 0)
    {
        pthis->InsertEmpty(0, fn.NArgs);
        for (int i = 0; i < fn.NArgs; i++)
            pthis->SetElement(i, fn.Arg(i));
    }
    fn.Result->SetInt(pthis->GetSize());
}

// The elements joined by ","; an array nested 256 deep in itself gives "".
// @0x1428f6b30
void ArrayObject::ArrayToString(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Array);
    ArrayObject* pthis = (ArrayObject*)fn.ThisPtr;

    RecursionGuard rg(pthis);
    if (pthis->RecursionLimitReached())
    {
#ifndef MS2_GMS2
        fn.Result->SetString(fn.Env->GetBuiltin(ASBuiltin_empty_));
#else   // MS2_GMS2
        fn.Result->SetString(GlobalContext_GetStringManager(fn.Env->StringContext.pContext)->GetBuiltin(ASBuiltin_empty_));
#endif  // !MS2_GMS2
    }
    else
    {
        StringBuffer sbuffer(fn.Env->GetHeap());
        pthis->JoinToString(fn.Env, &sbuffer, ",");
        fn.Result->SetString(fn.Env->CreateString(sbuffer.ToCStr(), sbuffer.GetSize()));
    }
}

// ---- Filters ----

// A new DropShadowFilter holding a copy of this one's filter.
// @0x1428f6cc0
void DropShadowFilterProto::Clone(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, DropShadowFilter);
    BitmapFilterObject* pthis = (BitmapFilterObject*)fn.ThisPtr;
    if (!pthis)
        return;

    Ptr<Object> pfilter =
        *fn.Env->OperatorNew(fn.Env->GetSC()->pContext->FlashFiltersPackage, fn.Env->GetBuiltin(ASBuiltin_DropShadowFilter), 0);
    BitmapFilterObject* pnew = static_cast<BitmapFilterObject*>(pfilter.GetPtr());
    pnew->SetFilter(pthis->GetFilter()->Clone(Memory::GetHeapByAddress(pthis)));
    fn.Result->SetAsObject(pfilter);
}

// A new GlowFilter holding a copy of this one's filter.
// @0x1428f7290
void GlowFilterProto::Clone(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, GlowFilter);
    BitmapFilterObject* pthis = (BitmapFilterObject*)fn.ThisPtr;
    if (!pthis)
        return;

    Ptr<Object> pfilter =
        *fn.Env->OperatorNew(fn.Env->GetSC()->pContext->FlashFiltersPackage, fn.Env->GetBuiltin(ASBuiltin_GlowFilter), 0);
    BitmapFilterObject* pnew = static_cast<BitmapFilterObject*>(pfilter.GetPtr());
    pnew->SetFilter(pthis->GetFilter()->Clone(Memory::GetHeapByAddress(pthis)));
    fn.Result->SetAsObject(pfilter);
}

// A new BlurFilter holding a copy of this one's filter.
// @0x1428f7c10
void BlurFilterProto::Clone(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, BlurFilter);
    BitmapFilterObject* pthis = (BitmapFilterObject*)fn.ThisPtr;
    if (!pthis)
        return;

    Ptr<Object> pfilter =
        *fn.Env->OperatorNew(fn.Env->GetSC()->pContext->FlashFiltersPackage, fn.Env->GetBuiltin(ASBuiltin_BlurFilter), 0);
    BitmapFilterObject* pnew = static_cast<BitmapFilterObject*>(pfilter.GetPtr());
    pnew->SetFilter(pthis->GetFilter()->Clone(Memory::GetHeapByAddress(pthis)));
    fn.Result->SetAsObject(pfilter);
}

// A new BevelFilter sharing this one's render filter.
// @0x1428f82d0
void BevelFilterProto::Clone(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, BevelFilter);
    BitmapFilterObject* pthis = (BitmapFilterObject*)fn.ThisPtr;
    if (!pthis)
        return;

    Ptr<Object> pfilter =
        *fn.Env->OperatorNew(fn.Env->GetSC()->pContext->FlashFiltersPackage, fn.Env->GetBuiltin(ASBuiltin_BevelFilter), 0);
    BitmapFilterObject* pnew = static_cast<BitmapFilterObject*>(pfilter.GetPtr());
    pnew->SetFilter(pthis->GetFilter());
    fn.Result->SetAsObject(pfilter);
}

// A new ColorMatrixFilter sharing this one's render filter.
// @0x1428faed0
void ColorMatrixFilterProto::Clone(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, ColorMatrixFilter);
    BitmapFilterObject* pthis = (BitmapFilterObject*)fn.ThisPtr;
    if (!pthis)
        return;

    Ptr<Object> pfilter = *fn.Env->OperatorNew(fn.Env->GetSC()->pContext->FlashFiltersPackage,
                                               fn.Env->GetBuiltin(ASBuiltin_ColorMatrixFilter), 0);
    BitmapFilterObject* pnew = static_cast<BitmapFilterObject*>(pfilter.GetPtr());
    pnew->SetFilter(pthis->GetFilter());
    fn.Result->SetAsObject(pfilter);
}

// ---- AsBroadcaster ----

// @0x1428fbd10
void AsBroadcasterProto::AddListener(const FnCall& fn)
{
    if (fn.NArgs < 1)
        return;
    ObjectInterface* plistener = fn.Arg(0).ToObjectInterface(fn.Env);
    AsBroadcaster::AddListener(fn.Env, fn.ThisPtr, plistener);
    fn.Result->SetBool(true);
}

// @0x1428fbdc0
void AsBroadcasterProto::BroadcastMessage(const FnCall& fn)
{
    if (fn.NArgs < 1)
        return;
    ASString eventName = fn.Arg(0).ToString(fn.Env);
    // AsBroadcaster::BroadcastMessage, inlined: its arguments are evaluated before the body.
    Environment*     penv  = fn.Env;
    ObjectInterface* pthis = fn.ThisPtr;
    int firstArgBottomIndex = fn.Env->GetTopIndex() - 4;
    int nargs               = fn.NArgs - 1;
    if (pthis)
    {
        class LocalInvokeCallback : public AsBroadcaster::InvokeCallback
        {
        public:
            int NArgs;
            int FirstArgBottomIndex;

            LocalInvokeCallback(int nargs, int firstArg) : NArgs(nargs), FirstArgBottomIndex(firstArg) {}

            virtual void Invoke(Environment* penv, ObjectInterface* pthis, const FunctionRef& method)
            {
                Value result;
                method.Invoke(FnCall(&result, pthis, penv, NArgs, FirstArgBottomIndex));
            }
        } callback(nargs, firstArgBottomIndex);
        AsBroadcaster::BroadcastMessageWithCallback(penv, pthis, eventName, &callback);
    }
    fn.Result->SetUndefined();
}

// AsBroadcaster::RemoveListener, inlined into the native: it returns true from inside the loop.
static __forceinline bool AsBroadcasterRemoveListenerInline(Environment* penv, ObjectInterface* pthis, ObjectInterface* plistener)
{
    if (!pthis || !plistener)
        return false;
    Value listeners;
    if (pthis->GetMemberRaw(penv->GetSC(), penv->GetBuiltin(ASBuiltin__listeners), &listeners))
    {
        Object* pobj = listeners.ToObject(penv);
        if (pobj && pobj->GetObjectType() == ObjectInterface::Object_Array)
        {
            Ptr<ArrayObject> parray = static_cast<ArrayObject*>(pobj);
            for (int i = (int)parray->GetSize() - 1; i >= 0; --i)
            {
                Value* pelem = parray->GetElementPtr(i);
                if (pelem && pelem->ToObjectInterface_Call(penv) == plistener)
                {
                    parray->RemoveElements(i, 1);
                    return true;
                }
            }
        }
    }
    return false;
}

// @0x1428fbea0
void AsBroadcasterProto::RemoveListener(const FnCall& fn)
{
    if (fn.NArgs < 1)
        return;
    ObjectInterface* plistener = fn.Arg(0).ToObjectInterface(fn.Env);
    Environment*     penv = fn.Env;
    fn.Result->SetBool(AsBroadcasterRemoveListenerInline(penv, fn.ThisPtr, plistener));
}

// @0x1428fc080
void AsBroadcasterCtorFunction::Initialize(const FnCall& fn)
{
    if (fn.NArgs < 1)
        return;
    ObjectInterface* pobj = fn.Arg(0).ToObjectInterface(fn.Env);
    fn.Result->SetUndefined();
    ASStringContext* psc = fn.Env->GetSC();
    if (pobj)
        NameFunction::AddConstMembers(pobj, psc, AsBroadcasterProto::FunctionTable, PropFlags::PropFlag_DontEnum);
    AsBroadcaster::InitializeInstance(psc, pobj);
}

// cl's /GS heuristic guards the address-taken Matrix2F locals and temporaries of these natives; the exe frames carry
// no cookie (only the ones passing the matrix to an out-of-line member do).
#define MS2_AS2_NOGS __declspec(safebuffers)

// ---- Color ----

// Color.getRGB(): the add row of the target's transform as 0xRRGGBB.
// @0x1428ed450
void ColorProto::GetRGB(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Color);
    ColorObject* pthis = (ColorObject*)fn.ThisPtr;
    if (!pthis)
        return;

    Ptr<InteractiveObject>    pc = pthis->pCharacter;
    if (!pc)
        return;

    Render::Cxform c = pc->GetCxform();
    UInt32  colorVal =
        (((unsigned)c.M[1][2]*255) & 0xFF)         |
        ((((unsigned)c.M[1][1]*255) & 0xFF) << 8)  |
        ((((unsigned)c.M[1][0]*255) & 0xFF) << 16);

    fn.Result->SetUInt((unsigned)colorVal);
}

// Color.setRGB(rgb): zeroes the multipliers and sets the add row.
// @0x1428ed2a0
void ColorProto::SetRGB(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Color);
    ColorObject* pthis = (ColorObject*)fn.ThisPtr;
    if (!pthis)
        return;

    Ptr<InteractiveObject> pchar = pthis->pCharacter;
    if (fn.NArgs < 1 || !pchar)
        return;
    UInt32 rgb = (UInt32)(SInt64)fn.Arg(0).ToNumber(fn.Env);
    Render::Cxform cx = pchar->GetCxform();
    cx.M[0][0] = cx.M[0][1] = cx.M[0][2] = 0;
    cx.M[1][0] = (float)((rgb >> 16) & 0xff);
    cx.M[1][1] = (float)((rgb >> 8) & 0xff);
    cx.M[1][2] = (float)(rgb & 0xff);
    cx.Normalize();
    pchar->SetCxform(cx);
    pchar->SetAcceptAnimMoves(false);
}

// SetConstMemberRaw through the ObjectInterface reference, as in getIMECandidateListStyle below.
static __forceinline bool Sfr01PutOI(ObjectInterface& obj, ASStringContext* psc, const char* name, const Value& val)
{
    return obj.SetMemberRaw(psc, psc->CreateConstString(name), val, PropFlags());
}

// Color.getTransform(): an object with the ra/ga/ba/aa multipliers in percent and rb/gb/bb/ab adds in 0..255.
// @0x1428eccf0
// The members are set through the ObjectInterface reference, which keeps the null test of the release at the end.
MS2_AS2_NOGS void ColorProto::GetTransform(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Color);
    ColorObject* pthis = (ColorObject*)fn.ThisPtr;
    if (!pthis)
        return;

    Ptr<InteractiveObject> pchar = pthis->pCharacter;
    if (!pchar)
        return;
    Render::Cxform cx = pchar->GetCxform();
    Ptr<Object>    pobj = *SF_HEAP_NEW(fn.Env->GetHeap()) Object(fn.Env);
    ASStringContext* psc = fn.Env->GetSC();
#define MS2_AS2_PUT(name, expr) Sfr01PutOI(*pobj, psc, name, Value(Number(expr)))
    MS2_AS2_PUT("ba", cx.M[0][2] * 100.0f);
    MS2_AS2_PUT("ga", cx.M[0][1] * 100.0f);
    MS2_AS2_PUT("ra", cx.M[0][0] * 100.0f);
    MS2_AS2_PUT("aa", cx.M[0][3] * 100.0f);
    MS2_AS2_PUT("bb", cx.M[1][2] * 255.0f);
    MS2_AS2_PUT("gb", cx.M[1][1] * 255.0f);
    MS2_AS2_PUT("rb", cx.M[1][0] * 255.0f);
    MS2_AS2_PUT("ab", cx.M[1][3] * 255.0f);
#undef MS2_AS2_PUT
    fn.Result->SetAsObject(pobj);
}

// Color.setTransform(obj): reads the same members back; absent ones keep the current value.
// @0x1428ec780
void ColorProto::SetTransform(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Color);
    ColorObject* pthis = (ColorObject*)fn.ThisPtr;
    if (!pthis)
        return;

    Ptr<InteractiveObject> pchar = pthis->pCharacter;
    if (fn.NArgs < 1 || !pchar)
        return;
    ObjectInterface* pobj = fn.Arg(0).ToObjectInterface(fn.Env);
    if (!pobj)
        return;

    Render::Cxform   cx = pchar->GetCxform();
    Value            val;
    ASStringContext* psc = fn.Env->GetSC();
#define MS2_AS2_GET(name, dst, div)                                                    if (pobj->GetMemberRaw(psc, psc->CreateConstString(name), &val))                    dst = (float)val.ToNumber(fn.Env) / div
    MS2_AS2_GET("ba", cx.M[0][2], 100.0f);
    MS2_AS2_GET("ga", cx.M[0][1], 100.0f);
    MS2_AS2_GET("ra", cx.M[0][0], 100.0f);
    MS2_AS2_GET("aa", cx.M[0][3], 100.0f);
    MS2_AS2_GET("bb", cx.M[1][2], 255.0f);
    MS2_AS2_GET("gb", cx.M[1][1], 255.0f);
    MS2_AS2_GET("rb", cx.M[1][0], 255.0f);
    MS2_AS2_GET("ab", cx.M[1][3], 255.0f);
#undef MS2_AS2_GET
    pchar->SetCxform(cx);
    pchar->SetAcceptAnimMoves(false);
}

// ---- LoadVars ----

// Environment::GetAS2Root (0x142949080), which the exe inlines in some callers.
static SF_FORCEINLINE MovieRoot* Sfr01GetAS2Root(const Environment* penv)
{
    return static_cast<MovieRoot*>(penv->Target->GetMovieImpl()->pASMovieRoot);
}

// SDK FnCall::CheckThisPtr form (if / return false / return true), which the exe inlines as a bool.
static inline bool Sfr01CheckThisPtr(const FnCall& fn, unsigned type)
{
    if (!fn.ThisPtr || fn.ThisPtr->GetObjectType() != (int)type)
        return false;
    return true;
}

// @0x1428ec0b0
void LoadVarsProto::AddRequestHeader(const FnCall& fn)
{
    if (!Sfr01CheckThisPtr(fn, ObjectInterface::Object_LoadVars))
    {
        fn.ThisPtrError("LoadVars");
        return;
    }
    Log* plog = fn.Env->GetTarget()->GetLog();
    if (plog)
        plog->LogMessageById(LogChannel_Script | LogMessage_Error, "LoadVars.addRequestHeader is not implemented.");
}

// LoadVars.decode(string): unescapes the string and loads its name=value pairs into the object.
// @0x1428ec130
void LoadVarsProto::Decode(const FnCall& fn)
{
    if (fn.NArgs <= 0)
        return;
    MS2_AS2_CHECK_THIS(fn, LoadVars);
    LoadVarsObject* pthis = (LoadVarsObject*)fn.ThisPtr;
    ASString src = fn.Arg(0).ToString(fn.Env);
    String   data;
    ASUtils::Unescape(src.ToCStr(), src.GetLength(), &data);
    LoadVariables(fn.Env, pthis, data);
}

// @0x1428ec290
void LoadVarsProto::GetBytesLoaded(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, LoadVars);
    LoadVarsObject* pthis = (LoadVarsObject*)fn.ThisPtr;
    Number          loaded = pthis->BytesLoaded;
    if (loaded < 0)
        fn.Result->SetUndefined();
    else
        fn.Result->SetNumber(loaded);
}

// @0x1428ec330
void LoadVarsProto::GetBytesTotal(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, LoadVars);
    LoadVarsObject* pthis = (LoadVarsObject*)fn.ThisPtr;
    Number          total = pthis->BytesTotal;
    if (total < 0)
        fn.Result->SetUndefined();
    else
        fn.Result->SetNumber(total);
}

// LoadVars.load(url): queues the load, false without an url.
// @0x1428ec3d0
void LoadVarsProto::Load(const FnCall& fn)
{
    if (fn.NArgs == 0)
    {
        fn.Result->SetBool(false);
        return;
    }
    MS2_AS2_CHECK_THIS(fn, LoadVars);
    LoadVarsObject* pthis = (LoadVarsObject*)fn.ThisPtr;
    ASString        url = fn.Arg(0).ToString(fn.Env);
    pthis->BytesLoaded = 0;
    Sfr01GetAS2Root(fn.Env)->AddVarLoadQueueEntry(pthis, url.ToCStr(), LoadQueueEntry::LM_None);
    fn.Result->SetBool(true);
}

// @0x1428ec510
void LoadVarsProto::Send(const FnCall& fn)
{
    if (!Sfr01CheckThisPtr(fn, ObjectInterface::Object_LoadVars))
    {
        fn.ThisPtrError("LoadVars");
        return;
    }
    Log* plog = fn.Env->GetTarget()->GetLog();
    if (plog)
        plog->LogMessageById(LogChannel_Script | LogMessage_Error, "LoadVars.send is not implemented.");
}

// @0x1428ec590
void LoadVarsProto::SendAndLoad(const FnCall& fn)
{
    if (!Sfr01CheckThisPtr(fn, ObjectInterface::Object_LoadVars))
    {
        fn.ThisPtrError("LoadVars");
        return;
    }
    Log* plog = fn.Env->GetTarget()->GetLog();
    if (plog)
        plog->LogMessageById(LogChannel_Script | LogMessage_Error, "LoadVars.sendAndLoad is not implemented.");
}

// LoadVars.toString's member visitor (namespace scope so the exe's vftable slot can name its Visit).
class LoadVarsStringVisitor : public ObjectInterface::MemberVisitor
{
public:
    Environment* pEnv;
    String*      pString;

    // @0x142993ff0
    virtual void Visit(const ASString& name, const Value& val, UByte flags)
    {
        StringBuffer buf(Memory::GetGlobalHeap());
        String       escaped;
        ASUtils::Escape(name.ToCStr(), name.GetSize(), &escaped);
        buf.AppendString(escaped.ToCStr(), escaped.GetSize());
        buf.AppendString("=");
        escaped.Clear();
        ASString valStr = val.ToString(pEnv);
        ASUtils::Escape(valStr.ToCStr(), valStr.GetSize(), &escaped);
        buf.AppendString(escaped.ToCStr(), escaped.GetSize());
        buf.AppendString("&");
        *pString = buf;
    }
};

// LoadVars.toString(): the members as url-encoded name=value pairs joined by &.
// @0x1428ec610
void LoadVarsProto::ToString(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, LoadVars);

    Object* pthis = (Object*)fn.ThisPtr;
    String  result;
    LoadVarsStringVisitor visitor;
    visitor.pEnv = fn.Env;
    visitor.pString = &result;
    pthis->VisitMembers(fn.Env->GetSC(), &visitor, 0);
    result.Remove(result.GetLength() - 1, 1);
    fn.Result->SetString(fn.Env->CreateString(result));
}

// ---- MovieClipLoader ----

// Value::ToCharacter, expanded in place where the exe has it inline.
static SF_FORCEINLINE InteractiveObject* MovieClipLoader_CharacterOf(const Value& v, const Environment* penv)
{
    if (v.IsCharacter() && penv && v.V.pCharHandle)
    {
        DisplayObject* pdisp = v.V.pCharHandle->ResolveCharacter(penv->GetTarget()->GetMovieImpl());
        return pdisp ? (pdisp->IsInteractiveObject() ? static_cast<InteractiveObject*>(pdisp) : 0) : 0;
    }
    return 0;
}

// ParseLevelName with a throwaway tail pointer.
static __forceinline int Sfr01ParseLevel(const char* name, bool caseSensitive)
{
    const char* ptail;
    return MovieRoot::ParseLevelName(name, &ptail, caseSensitive);
}

// @0x1428eb340
// MS2-FUNCTIONAL 0x1428eb340: stack-slot floor: the else-branch ToString temps reuse the dead url slot (rsp+0x68), the exe the path temp slot (rsp+0x60); frame, calls and stores are the same
void MovieClipLoaderProto::LoadClip(const FnCall& fn)
{
    fn.Result->SetBool(false);
    if (fn.NArgs < 2)
        return;
    MovieClipLoader* pmcl = 0;
    if (fn.ThisPtr->GetObjectType() == ObjectInterface::Object_MovieClipLoader)
        pmcl = (MovieClipLoader*)fn.ThisPtr;
    ASString               url = fn.Arg(0).ToString(fn.Env);
    Ptr<InteractiveObject> ptarget;
    if (fn.Arg(1).IsCharacter())
        ptarget = MovieClipLoader_CharacterOf(fn.Arg(1), fn.Env);
    else
    {
        ASString path = fn.Arg(1).ToString(fn.Env);
        ptarget = fn.Env->FindTarget(path, 0);
    }
    if (ptarget)
        Sfr01GetAS2Root(fn.Env)->AddLoadQueueEntry(ptarget, url.ToCStr(), LoadQueueEntry::LM_None, pmcl);
    else
    {
        bool         caseSensitive = fn.Env->GetTarget()->GetVersion() > 6;
        int          level = Sfr01ParseLevel(fn.Arg(1).ToString(fn.Env).ToCStr(), caseSensitive);
        if (level == -1)
            return;
        Sfr01GetAS2Root(fn.Env)->AddLoadQueueEntry(fn.Arg(1).ToString(fn.Env).ToCStr(), url.ToCStr(), fn.Env,
                                                   LoadQueueEntry::LM_None, pmcl);
    }
    fn.Result->SetBool(true);
}

// @0x1428eb6d0
void MovieClipLoaderProto::UnloadClip(const FnCall& fn)
{
    fn.Result->SetBool(false);
    if (fn.NArgs < 1)
        return;
    Ptr<InteractiveObject> ptarget;
    if (fn.Arg(0).IsCharacter())
        ptarget = MovieClipLoader_CharacterOf(fn.Arg(0), fn.Env);
    else if (fn.Arg(0).IsNumber())
        ptarget = Sfr01GetAS2Root(fn.Env)->GetLevelMovie(fn.Arg(0).ToInt32(fn.Env));
    else
    {
        ASString path = fn.Arg(0).ToString(fn.Env);
        ptarget = fn.Env->FindTarget(path, 0);
    }
    if (!ptarget)
        return;
    Sfr01GetAS2Root(fn.Env)->AddLoadQueueEntry(ptarget, "", LoadQueueEntry::LM_None, 0);
    fn.Result->SetBool(true);
}

// ObjectInterface::SetConstMemberRaw (0x1400054b0), which the exe inlines into GetProgress and getIMECandidateListStyle.
static __forceinline void Sfr01SetConstMember(Object* pobj, ASStringContext* psc, const char* name, const Value& val)
{
    pobj->SetMemberRaw(psc, psc->CreateConstString(name), val, PropFlags());
}

// The same, called as the ObjectInterface member the exe inlines (this = &obj->ObjectInterface, no null test).
static __forceinline bool Sfr01SetConstMemberOI(ObjectInterface& obj, ASStringContext* psc, const char* name, const Value& val)
{
    return obj.SetMemberRaw(psc, psc->CreateConstString(name), val, PropFlags());
}

// @0x1428eb050
void MovieClipLoaderProto::GetProgress(const FnCall& fn)
{
    if (fn.NArgs < 1)
        return;
    fn.Result->SetUndefined();
    // A wrong this returns silently, with no ThisPtrError (0x1428eb08d cmp eax,0x19; jne ret).
    if (fn.ThisPtr->GetObjectType() != Object::Object_MovieClipLoader)
        return;
    MovieClipLoader* pthis = (MovieClipLoader*)fn.ThisPtr;
    Ptr<Object>      pobj = Pickable<Object>(SF_HEAP_NEW(fn.Env->GetHeap()) Object(fn.Env));
    ASString         target = fn.Arg(0).ToString(fn.Env);
    MovieClipLoader::ProgressDesc* pdesc;
    {
        String key(target.ToCStr());
        pdesc = pthis->ProgressInfo.Get(key);
    }
    if (pdesc)
    {
        Sfr01SetConstMember(pobj, fn.Env->GetSC(), "bytesLoaded", Value(pdesc->LoadedBytes));
        Sfr01SetConstMember(pobj, fn.Env->GetSC(), "bytesTotal", Value(pdesc->TotalBytes));
    }
    fn.Result->SetAsObject(pobj);
}

// Global trace(): logs the argument; an object with a toString function is converted by it. Text is cut at 2000
// bytes and carriage returns become line feeds.
// @0x1428f6de0
void GAS_GlobalTrace(const FnCall& fn)
{
    ObjectInterface* pobj = fn.Arg(0).ToObjectInterface(fn.Env);
    if (pobj)
    {
        Value method;
        if (pobj->GetMemberRaw(fn.Env->GetSC(), fn.Env->GetBuiltin(ASBuiltin_toString), &method) && method.IsFunction())
        {
            Value result;
            GAS_Invoke(method, &result, pobj, fn.Env, 0, fn.Env->GetTopIndex() + 1, 0);
            fn.LogScriptMessage("%s\n", result.ToString(fn.Env).ToCStr());
            return;
        }
    }
    ASString text = fn.Arg(0).ToString(fn.Env);
    char     buf[2000];
    unsigned size = text.GetSize();
    UPInt    len;
    if (size < 2000)
        len = size;
    else
        len = 1999;
    strncpy_s(buf, 2000, text.ToCStr(), len);
    buf[len] = 0;
    for (char* p = buf; *p; ++p)
        if (*p == '\r')
            *p = '\n';
    fn.LogScriptMessage(text.GetSize() >= 2000 ? "%s ...<truncated>\n" : "%s\n", buf);
}

// BitmapData.loadBitmap(linkageId): a bitmap holding the image resource exported with the id, null without one.
// @0x1428f1e70
// The movie def is read again from the environment's target, and a missing one ends the call without a bitmap.
void BitmapDataCtorFunction::LoadBitmapA(const FnCall& fn)
{
    fn.Result->SetNull();
    if (fn.NArgs < 1)
        return;
    ASString        id = fn.Arg(0).ToString(fn.Env);
    Environment*    penv = fn.Env;
    Ptr<BitmapData> pbitmap;
    {
        InteractiveObject* ptarget = penv->GetTarget();
        Ptr<ImageResource> pimg = ptarget->GetMovieImpl()->GetImageResourceByLinkageId(ptarget->GetResourceMovieDef(), id.ToCStr());
        if (!pimg)
        {
            penv->LogScriptWarning("BitmapData::LoadBitmap: LoadMovieImageCallback failed to load image \"%s\"", id.ToCStr());
            return;
        }
        Ptr<MovieDefImpl> pdef = penv->GetTarget()->GetResourceMovieDef();
        if (!pdef) // the exe returns with a null result here (0x1428f1fa7)
            return;
        pbitmap = *SF_HEAP_NEW(penv->GetHeap()) BitmapData(penv);
        pbitmap->SetImage(penv, pimg, pdef);
    }
    if (pbitmap)
        fn.Result->SetAsObject(pbitmap);
}

// Global parseInt(string, radix): the radix is 8 or 16 for a 0 / 0x prefix when not given, NaN for a radix outside 2..36
// or text without digits.
// @0x1428f70b0
void GAS_GlobalParseInt(const FnCall& fn)
{
    if (fn.NArgs < 1)
        return;
    int      radix = 10;
    ASString str(fn.Arg(0).ToString(fn.Env));
    unsigned len = str.GetSize();
    unsigned offset = 0;
    if (fn.NArgs >= 2)
    {
        radix = fn.Arg(1).ToInt32(fn.Env);
        if ((radix < 2) || (radix > 36))
        {
            fn.Result->SetNumber(NumberUtil::NaN());
            return;
        }
    }
    else
    {
        if (len > 1)
        {
            if (str[offset] == '0')
            {
                offset++;
                radix = 8;
                if (len > offset)
                {
                    if ((str[offset] == 'x') || (str[offset] == 'X'))
                    {
                        radix = 16;
                        offset++;
                    }
                }
            }
        }
    }
    const char* pstart = str.ToCStr() + offset;
    char*       pstop  = 0;
    long        result = strtol(str.ToCStr() + offset, &pstop, radix);
    if (pstart != pstop || radix == 8)
        fn.Result->SetInt(result);
    else
        fn.Result->SetNumber(NumberUtil::NaN());
}

// Global ifFrameLoaded(frame): true when the frame has been loaded in this (or the target) clip.
// @0x1428f74a0
void GAS_GlobalIfFrameLoaded(const FnCall& fn)
{
    if (fn.NArgs < 1)
        return;
    fn.Result->SetBool(false);
    Sprite* psprite;
    if (!fn.ThisPtr)
        psprite = (Sprite*)fn.Env->GetTarget();
    else
    {
        if (fn.ThisPtr->GetObjectType() != ObjectInterface::Object_Sprite)
            return;
        psprite = (Sprite*)fn.ThisPtr;
    }
    if (!psprite)
        return;
    int frame = fn.Arg(0).ToInt32(fn.Env);
    if (frame < (int)psprite->GetLoadingFrame())
        fn.Result->SetBool(true);
}

// ---- Global IME functions ----

// Global imecommand(command, parameter): forwards to the movie's IME manager.
// @0x1428f8540
void GAS_GlobalIMECommand(const FnCall& fn)
{
    if (fn.NArgs < 2)
        return;
    MovieImpl*          pmovie = fn.Env->GetTarget()->GetMovieImpl();
    Ptr<IMEManagerBase> pime = pmovie->GetIMEManager();
    if (pime)
    {
        ASString    param = fn.Arg(1).ToString(fn.Env);
        const char* pparam = param.ToCStr();
        ASString    command = fn.Arg(0).ToString(fn.Env);
        pime->IMECommand(reinterpret_cast<Movie*>(pmovie), command.ToCStr(), pparam);
    }
}

// The exe's ASString assignment from a String: a node from the target's own manager.
static inline void GlobalAssignString(ASString& dst, const String& src)
{
    dst.AssignNode(dst.GetManager()->CreateStringNode(src.ToCStr(), src.GetSize()));
}

// Global getInputLanguage(): the IME's input language, "UNKNOWN" without an IME.
// @0x1428fafd0
void GAS_GlobalGetInputLanguage(const FnCall& fn)
{
    if (!fn.Env)
        return;
    Ptr<IMEManagerBase> pime = fn.Env->GetTarget()->GetMovieImpl()->GetIMEManager();
    ASString            lang = fn.Env->CreateConstString("UNKNOWN");
    if (pime)
        GlobalAssignString(lang, pime->GetInputLanguage());
    fn.Result->SetString(lang);
}

// Global ASnative(800, 2): the native mouse button state test (sfr_as2_05), undefined for any other pair.
void GAS_ASnativeMouseButtonStates(const FnCall& fn);

// @0x1428f7d30
void GAS_GlobalASnative(const FnCall& fn)
{
    fn.Result->SetUndefined();
    if (fn.NArgs < 2)
        return;
    unsigned a = fn.Arg(0).ToUInt32(fn.Env);
    unsigned b = fn.Arg(1).ToUInt32(fn.Env);
    if (a != 800 || b != 2)
        return;
    Ptr<CFunctionObject> pfunc =
        *SF_HEAP_NEW(fn.Env->GetHeap()) CFunctionObject(fn.Env->GetSC(), GAS_ASnativeMouseButtonStates);
    FunctionRef func(pfunc);
    // Value::SetAsFunction (0x14297fc40), which the exe inlines here.
    Value*      presult = fn.Result;
    if (presult->T.Type != Value::FUNCTION || presult->V.FunctionValue.Function != func.Function)
    {
        presult->DropRefs();
        presult->T.Type = Value::FUNCTION;
        presult->V.FunctionValue.Init(func);
    }
}

// ASSetPropFlags's member visitor (namespace scope so the exe's vftable slot can name its Visit).
class ASSetPropFlagsVisitor : public ObjectInterface::MemberVisitor
{
public:
    ObjectInterface* pObj;
    ASStringContext* pSC;
    UByte            SetTrue;
    UByte            SetFalse;

    // @0x1428f7bb0
    virtual void Visit(const ASString& name, const Value& val, UByte flags)
    {
        pObj->SetMemberFlags(pSC, name, (UByte)((~SetFalse & flags) | SetTrue));
    }
};

// Global ASSetPropFlags(object, names, setTrue[, setFalse]): sets / clears the DontEnum/DontDelete/ReadOnly bits of the
// named members (a comma separated string or an array), of all members for null names.
// @0x1428f7740
// MS2-FUNCTIONAL SDK body; the exe gives the two StringSplit Ptr temps their own home slots (ours share one with key), so its frame is 0x10 larger
void GAS_GlobalASSetPropFlags(const FnCall& fn)
{
    unsigned version = fn.Env->GetVersion();

    ObjectInterface* const pobj = fn.Arg(0).ToObjectInterface(fn.Env);
    if (!pobj)
        return;

    const Value&     arg1 = fn.Arg(1);
    Ptr<ArrayObject> props;
    if (arg1.IsString())
    {
        props = StringProto::StringSplit(fn.Env, arg1.ToString(fn.Env), ",", 0x3fffffff);
    }
    else if (arg1.IsObject())
    {
        Object* _props = fn.Arg(1).ToObject(fn.Env);
        if (_props == NULL)
        {
            // null names: all members (SDK asserts the type is null)
        }
        else if (_props->GetObjectType() == ObjectInterface::Object_Array)
            props = static_cast<ArrayObject*>(_props);
        else if (_props->GetObjectType() == ObjectInterface::Object_String)
            props = StringProto::StringSplit(fn.Env, arg1.ToString(fn.Env), ",", 0x3fffffff);
        else
            return;
    }
    else if (!arg1.IsNull())
        return;

    UByte setTrue = (UByte)(fn.Arg(2).ToInt32(fn.Env) & 7);
    UByte setFalse = (UByte)((fn.NArgs == 3 ?
        (version == 5 ? ~0 : 0) : fn.Arg(3).ToUInt32(fn.Env))
        & 7);

    ASStringContext* psc = fn.Env->GetSC();
    if (!props)
    {
        ASSetPropFlagsVisitor visitor;
        visitor.pObj = pobj;
        visitor.pSC = psc;
        visitor.SetTrue = setTrue;
        visitor.SetFalse = setFalse;
        pobj->VisitMembers(psc, &visitor, 0xc, 0);
    }
    else
    {
        for (int i = 0, n = props->GetSize(); i < n; ++i)
        {
            const Value* elem = props->GetElementPtr(i);
            if (elem == 0)
                continue;
            ASString key = elem->ToString(fn.Env);
            Member   member;
            if (pobj->FindMember(psc, key, &member))
                pobj->SetMemberFlags(psc, key, (UByte)((~setFalse & member.mValue.T.PropFlags) | setTrue));
        }
    }
}

// ---- Global IME candidate list style ----
}}} // namespace Scaleform::GFx::AS2
// Bodies of the exe called here, by their addresses.
namespace Scaleform { namespace GFx { namespace AS2 {

// Global getIMECandidateListStyle(): an object with the style members that are set (SDK GAS_GetIMECandidateListStyle).
// SetConstMemberRaw is inlined through the ObjectInterface reference (exe loads the vptr from [pobj+0x20]).
// @0x1428fa7a0
void GAS_GlobalGetIMECandidateListStyle(const FnCall& fn)
{
    InteractiveObject* const poriginalTarget = fn.Env->GetTarget();
    MovieImpl*               proot           = poriginalTarget->GetMovieImpl();
    Ptr<IMEManagerBase>      pimeMgr         = proot->GetIMEManager();
    if (pimeMgr)
    {
        IMECandidateListStyle st;
        if (pimeMgr->GetCandidateListStyle(&st))
        {
            Ptr<Object> pobj = *SF_HEAP_NEW(fn.Env->GetHeap()) Object(fn.Env);
            if (st.HasTextColor())
            {
                Number c = (Number)(st.GetTextColor() & 0xFFFFFFu);
                Sfr01SetConstMemberOI(*pobj, fn.Env->GetSC(), "textColor", Value(c));
            }
            if (st.HasBackgroundColor())
            {
                Number c = (Number)(st.GetBackgroundColor() & 0xFFFFFFu);
                Sfr01SetConstMemberOI(*pobj, fn.Env->GetSC(), "backgroundColor", Value(c));
            }
            if (st.HasIndexBackgroundColor())
            {
                Number c = (Number)(st.GetIndexBackgroundColor() & 0xFFFFFFu);
                Sfr01SetConstMemberOI(*pobj, fn.Env->GetSC(), "indexBackgroundColor", Value(c));
            }
            if (st.HasSelectedTextColor())
            {
                Number c = (Number)(st.GetSelectedTextColor() & 0xFFFFFFu);
                Sfr01SetConstMemberOI(*pobj, fn.Env->GetSC(), "selectedTextColor", Value(c));
            }
            if (st.HasSelectedBackgroundColor())
            {
                Number c = (Number)(st.GetSelectedBackgroundColor() & 0xFFFFFFu);
                Sfr01SetConstMemberOI(*pobj, fn.Env->GetSC(), "selectedTextBackgroundColor", Value(c));
            }
            if (st.HasSelectedIndexBackgroundColor())
            {
                Number c = (Number)(st.GetSelectedIndexBackgroundColor() & 0xFFFFFFu);
                Sfr01SetConstMemberOI(*pobj, fn.Env->GetSC(), "selectedIndexBackgroundColor", Value(c));
            }
            if (st.HasFontSize())
            {
                Number c = (Number)st.GetFontSize();
                Sfr01SetConstMemberOI(*pobj, fn.Env->GetSC(), "fontSize", Value(c));
            }
            if (st.HasReadingWindowTextColor())
            {
                Number c = (Number)st.GetReadingWindowTextColor();
                Sfr01SetConstMemberOI(*pobj, fn.Env->GetSC(), "readingWindowTextColor", Value(c));
            }
            if (st.HasReadingWindowBackgroundColor())
            {
                Number c = (Number)st.GetReadingWindowBackgroundColor();
                Sfr01SetConstMemberOI(*pobj, fn.Env->GetSC(), "readingWindowBackgroundColor", Value(c));
            }
            if (st.HasReadingWindowFontSize())
            {
                Number c = (Number)st.GetReadingWindowFontSize();
                Sfr01SetConstMemberOI(*pobj, fn.Env->GetSC(), "readingWindowFontSize", Value(c));
            }
            fn.Result->SetAsObject(pobj);
        }
    }
}

// Global setIMECandidateListStyle(object): the numeric members of the object become the style.
// The exe sets each reading-window flag before storing the value.
// @0x1428f9f50
void GAS_GlobalSetIMECandidateListStyle(const FnCall& fn)
{
    if (fn.NArgs < 1)
        return;
    Ptr<IMEManagerBase> pime = fn.Env->GetTarget()->GetMovieImpl()->GetIMEManager();
    if (!pime)
        return;
    Ptr<Object> pobj = fn.Arg(0).ToObject(fn.Env);
    if (pobj)
    {
        IMECandidateListStyle style;
        Value                 val;
        if (pobj->GetMember(fn.Env, fn.Env->GetSC()->CreateConstString("textColor"), &val))
        {
            Number n = val.ToNumber(fn.Env);
            if (!NumberUtil::IsNaNOrInfinity(n))
                style.SetTextColor((UInt32)(SInt64)n);
        }
        if (pobj->GetMember(fn.Env, fn.Env->GetSC()->CreateConstString("backgroundColor"), &val))
        {
            Number n = val.ToNumber(fn.Env);
            if (!NumberUtil::IsNaNOrInfinity(n))
                style.SetBackgroundColor((UInt32)(SInt64)n);
        }
        if (pobj->GetMember(fn.Env, fn.Env->GetSC()->CreateConstString("indexBackgroundColor"), &val))
        {
            Number n = val.ToNumber(fn.Env);
            if (!NumberUtil::IsNaNOrInfinity(n))
                style.SetIndexBackgroundColor((UInt32)(SInt64)n);
        }
        if (pobj->GetMember(fn.Env, fn.Env->GetSC()->CreateConstString("selectedTextColor"), &val))
        {
            Number n = val.ToNumber(fn.Env);
            if (!NumberUtil::IsNaNOrInfinity(n))
                style.SetSelectedTextColor((UInt32)(SInt64)n);
        }
        if (pobj->GetMember(fn.Env, fn.Env->GetSC()->CreateConstString("selectedTextBackgroundColor"), &val))
        {
            Number n = val.ToNumber(fn.Env);
            if (!NumberUtil::IsNaNOrInfinity(n))
                style.SetSelectedBackgroundColor((UInt32)(SInt64)n);
        }
        if (pobj->GetMember(fn.Env, fn.Env->GetSC()->CreateConstString("selectedIndexBackgroundColor"), &val))
        {
            Number n = val.ToNumber(fn.Env);
            if (!NumberUtil::IsNaNOrInfinity(n))
                style.SetSelectedIndexBackgroundColor((UInt32)(SInt64)n);
        }
        if (pobj->GetMember(fn.Env, fn.Env->GetSC()->CreateConstString("fontSize"), &val))
        {
            Number n = val.ToNumber(fn.Env);
            if (!NumberUtil::IsNaNOrInfinity(n))
                style.SetFontSize((UInt32)(SInt64)n);
        }
        if (pobj->GetMember(fn.Env, fn.Env->GetSC()->CreateConstString("readingWindowTextColor"), &val))
        {
            Number n = val.ToNumber(fn.Env);
            if (!NumberUtil::IsNaNOrInfinity(n))
                { style.Flags |= IMECandidateListStyle::Flag_ReadingWindowTextColor; style.ReadingWindowTextColor = (UInt32)(SInt64)n; }
        }
        if (pobj->GetMember(fn.Env, fn.Env->GetSC()->CreateConstString("readingWindowBackgroundColor"), &val))
        {
            Number n = val.ToNumber(fn.Env);
            if (!NumberUtil::IsNaNOrInfinity(n))
                { style.Flags |= IMECandidateListStyle::Flag_ReadingWindowBackgroundColor; style.ReadingWindowBackgroundColor = (UInt32)(SInt64)n; }
        }
        if (pobj->GetMember(fn.Env, fn.Env->GetSC()->CreateConstString("readingWindowFontSize"), &val))
        {
            Number n = val.ToNumber(fn.Env);
            if (!NumberUtil::IsNaNOrInfinity(n))
                { style.Flags |= IMECandidateListStyle::Flag_ReadingWindowFontSize; style.ReadingWindowFontSize = (UInt32)(SInt64)n; }
        }
        pime->SetCandidateListStyle(style);
    }
}

// ---- TextField IME composition string styles ----

// The category of an IME style name (exe 0x1429487e0).
int GFx_StringToIMEStyleCategory(const ASString& name);

// The IME styles as the text field object stores them (Text::IMEStyle, 0x54 bytes): a highlight look per category.
struct IMEStyleData
{
    enum { SC_MaxNum = 5 };
    Render::Text::HighlightInfo HighlightStyles[SC_MaxNum];
    UByte                       PresenceMask;
    IMEStyleData() : PresenceMask(0) {}
    bool HasElement(UPInt n) const { return (PresenceMask & (1 << n)) != 0; }
};

// The text field object of this (a text field or its AS object), referenced.
static SF_INLINE Ptr<TextFieldObject> GetThisTextFieldObject(const FnCall& fn)
{
    if (!fn.ThisPtr)
        return 0;
    if (fn.ThisPtr->GetObjectType() == ObjectInterface::Object_TextField)
        return ((AvmTextField*)fn.ThisPtr)->GetTextFieldASObject();
    if (fn.ThisPtr->GetObjectType() == ObjectInterface::Object_TextFieldASObject)
        return (TextFieldObject*)fn.ThisPtr;
    return 0;
}

// IMEStyle::SetElement with the mask the caller holds and the element it already addressed.
static SF_FORCEINLINE void Sfr01SetIMEElement(Text::IMEStyle& st, UInt8 mask, UPInt n,
                                              Render::Text::HighlightInfo& elem, const Render::Text::HighlightInfo& info)
{
    st.PresenceMask = mask | UInt8(1 << n);
    elem            = info;
}

// TextField.setIMECompositionStringStyle(category, style)
// @0x1428eb900
// MS2-FUNCTIONAL SDK body with SetElement inlined by hand: the exe (LTCG) keeps PresenceMask in r15b across ParseStyle, so the
// mask is a local here. What remains is two loads the exe schedules earlier: the mask byte at the start of the style copy,
// and the Flags byte of the element copy before its third dword store.
void TextFieldProto::SetIMECompositionStringStyle(const FnCall& fn)
{
    if (fn.ThisPtr)
    {
        Ptr<TextFieldObject> pasTextObj;
        if (fn.ThisPtr->GetObjectType() == ObjectInterface::Object_TextField)
        {
            AvmTextField* pthis = static_cast<AvmTextField*>(fn.ThisPtr);
            pasTextObj = pthis->GetTextFieldASObject();
        }
        else if (fn.ThisPtr->GetObjectType() == ObjectInterface::Object_TextFieldASObject)
        {
            pasTextObj = static_cast<TextFieldObject*>(fn.ThisPtr);
        }
        if (pasTextObj)
        {
            if (fn.NArgs >= 1)
            {
                ASString categoryStr(fn.Arg(0).ToString(fn.Env));
                Text::IMEStyle::Category cat = (Text::IMEStyle::Category)GFx_StringToIMEStyleCategory(categoryStr);
                if (cat >= Text::IMEStyle::SC_MaxNum)
                    return;

                Text::IMEStyle* pimeStyles = pasTextObj->GetIMECompositionStringStyles();
                Text::IMEStyle  imeStyles;
                UInt8           mask = 0;
                if (pimeStyles)
                {
                    imeStyles = *pimeStyles;
                    mask      = imeStyles.PresenceMask;
                }
                Render::Text::HighlightInfo& elem = imeStyles.HighlightStyles[cat];
                Sfr01SetIMEElement(imeStyles, mask, cat, elem, ParseStyle(fn, 1, elem));
                pasTextObj->SetIMECompositionStringStyles(imeStyles);
            }
        }
    }
}

// The field's IME styles, else those of a text field prototype: TextFieldObject::GetIMECompositionStringStyles with
// its first level inlined, as the exe has it here.
static SF_INLINE IMEStyleData* GetIMEStyles(TextFieldObject* ptf)
{
    if (ptf->pIMECompositionStringStyles)
        return (IMEStyleData*)ptf->pIMECompositionStringStyles;
    Object* pproto = ptf->pProto;
    if (pproto && pproto->GetObjectType() == ObjectInterface::Object_TextFieldASObject)
        return (IMEStyleData*)static_cast<TextFieldObject*>(pproto)->GetIMECompositionStringStyles();
    return 0;
}

// TextField.getIMECompositionStringStyle(category)
// @0x1428ebbd0
void TextFieldProto::GetIMECompositionStringStyle(const FnCall& fn)
{
    fn.Result->SetUndefined();
    if (fn.ThisPtr)
    {
        Ptr<TextFieldObject> ptf;
        if (fn.ThisPtr->GetObjectType() == ObjectInterface::Object_TextField)
            ptf = ((AvmTextField*)fn.ThisPtr)->GetTextFieldASObject();
        else if (fn.ThisPtr->GetObjectType() == ObjectInterface::Object_TextFieldASObject)
            ptf = (TextFieldObject*)fn.ThisPtr;
        if (ptf)
        {
            IMEStyleData* pstyles = GetIMEStyles(ptf);
            if (pstyles)
            {
                ASString name(fn.Arg(0).ToString(fn.Env));
                int      cat = GFx_StringToIMEStyleCategory(name);
                if (cat >= IMEStyleData::SC_MaxNum)
                    return;
                MakeStyle(fn, pstyles->HighlightStyles[cat]);
            }
        }
    }
}

// ---- Global escape functions ----

// @0x1428f7ed0
void GAS_GlobalEscape(const FnCall& fn)
{
    fn.Result->SetUndefined();
    if (fn.NArgs == 1)
    {
        ASString src = fn.Arg(0).ToString(fn.Env);
        String   result;
        ASUtils::Escape(src.ToCStr(), src.GetSize(), &result);
        fn.Result->SetString(fn.Env->CreateString(result));
    }
}

// @0x1428f8020
void GAS_GlobalUnescape(const FnCall& fn)
{
    fn.Result->SetUndefined();
    if (fn.NArgs == 1)
    {
        ASString src = fn.Arg(0).ToString(fn.Env);
        String   result;
        ASUtils::Unescape(src.ToCStr(), src.GetSize(), &result);
        fn.Result->SetString(fn.Env->CreateString(result));
    }
}

// @0x1428f8170
void GAS_GlobalEscapeSpecialHTML(const FnCall& fn)
{
    fn.Result->SetUndefined();
    if (fn.NArgs == 1)
    {
        ASString src = fn.Arg(0).ToString(fn.Env);
        String   result;
        String::EscapeSpecialHTML(src.ToCStr(), src.GetLength(), &result);
        fn.Result->SetString(fn.Env->CreateString(result));
    }
}

// @0x1428f83d0
void GAS_GlobalUnescapeSpecialHTML(const FnCall& fn)
{
    fn.Result->SetUndefined();
    if (fn.NArgs == 1)
    {
        ASString src = fn.Arg(0).ToString(fn.Env);
        String   result;
        String::UnescapeSpecialHTML(src.ToCStr(), src.GetLength(), &result);
        fn.Result->SetString(fn.Env->CreateString(result));
    }
}

// ---- StyleSheet ----
// Bodies of the exe called here (not recovered yet), by their addresses; the style manager is opaque.
}}} // namespace Scaleform::GFx::AS2

namespace Scaleform { namespace GFx { namespace AS2 {

// StyleSheet.clear()
// @0x1428f86b0
void StyleSheetProto::Clear(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, StyleSheet);
    StyleSheetObject* pthis = (StyleSheetObject*)fn.ThisPtr;
    if (pthis)
        reinterpret_cast<Text::StyleManager*>(pthis->CSS.Data)->ClearStyles();
}

// StyleSheet.parseCSS(text): false without a text or a parse error.
// @0x1428f9ba0
void StyleSheetProto::ParseCSS(const FnCall& fn)
{
    if (fn.CheckThisPtr(ObjectInterface::Object_StyleSheet))
    {
        StyleSheetObject* pthis = (StyleSheetObject*)fn.ThisPtr;
        if (!pthis)
            return;
        if (fn.NArgs < 1)
        {
            fn.Result->SetBool(false);
            return;
        }
        Value    arg(fn.Arg(0));
        ASString css = arg.ToString(fn.Env);
        fn.Result->SetBool(reinterpret_cast<Text::StyleManager*>(pthis->CSS.Data)->ParseCSS(css.ToCStr(), css.GetSize()));
    }
    else
        fn.ThisPtrError("StyleSheet");
}


#ifdef MS2_GMS2
// The copy and the end of the comparer, known here.
inline ArraySortFunctor::ArraySortFunctor(const ArraySortFunctor& src)
    : This(src.This), Flags(src.Flags), Func(src.Func), Env(src.Env), LogPtr(src.LogPtr)
{
}

inline ArraySortFunctor::~ArraySortFunctor()
{
}
#endif  // MS2_GMS2
// Array.sort([compareFunction], [options]): sorts a copy and swaps it in, or returns a copy / 0 for a duplicate.
// @0x1428f5740
// MS2-FUNCTIONAL same sequence; the exe keeps the argument/functor temporaries in different registers
void ArrayObject::ArraySort(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Array);
    ArrayObject* pthis = (ArrayObject*)fn.ThisPtr;
    pthis->LengthValueOverriden = false;

    FunctionRef sortFunc;
    int         flags = 0;
    if (fn.NArgs >= 1)
    {
        if (fn.Arg(0).IsFunction())
#ifndef MS2_GMS2
            sortFunc = fn.Arg(0).ToFunction(fn.Env);
#else   // MS2_GMS2
        {
            const FunctionRef& f = ValueToFunctionInline(fn.Arg(0), fn.Env);
            sortFunc = f;
        }
#endif  // !MS2_GMS2
        else
            flags = fn.Arg(0).ToInt32(fn.Env);
    }
    // The options argument only counts when the compare function resolved (0x1428f5b5f test r12).
    if (!sortFunc.IsNull() && fn.NArgs >= 2)
        flags = fn.Arg(1).ToInt32(fn.Env);

    Ptr<ArrayObject> pnew = *static_cast<ArrayObject*>(fn.Env->OperatorNew(fn.Env->GetBuiltin(ASBuiltin_Array)));
    if (!pnew)
        return;
    pnew->ShallowCopyFrom(*pthis);

    // The compare function is called with the sorted copy as this (0x1428f58b2 lea r8,[rbx+0x20]).
    ArraySortFunctor sf(pnew.GetPtr(), flags, sortFunc, fn.Env, pthis->LogPtr);
    if (pnew->Elements.GetSize() != 0)
    {
#ifndef MS2_GMS2
        Alg::ArrayAdaptor<Value*> adaptor(pnew->Elements.GetDataPtr(), pnew->Elements.GetSize());
        if (!Alg::QuickSortSlicedSafe(adaptor, 0, pnew->Elements.GetSize(), sf))
#else   // MS2_GMS2
        Alg::ArrayAdaptor<Value*> adaptor(pnew->Elements.GetDataPtr(), (unsigned)pnew->Elements.GetSize());
        if (!Alg::QuickSortSafe(adaptor, sf))
#endif  // !MS2_GMS2
            fn.Env->LogScriptError("Array.sort - sorting failed, check your sort functor");
    }

    bool duplicate = false;
    if (flags & SortFlags_UniqueSort)
    {
        for (int i = 1; i < pnew->GetSize(); i++)
            if (sf.Compare(pnew->Elements[i - 1], pnew->Elements[i]) == 0)
            {
                duplicate = true;
                break;
            }
    }
    if (duplicate)
    {
        fn.Result->SetInt(0);
        (reinterpret_cast<ArrayObjectElementsData*>(&pnew->Elements)->*&ArrayObjectElementsData::Resize)(0);
    }
    else if (flags & SortFlags_ReturnIndexedArray)
    {
        pnew->MakeDeepCopy(fn.Env->GetHeap());
        fn.Result->SetAsObject(pnew);
    }
    else
    {
        pthis->ShallowCopyFrom(*pnew);
        (reinterpret_cast<ArrayObjectElementsData*>(&pnew->Elements)->*&ArrayObjectElementsData::Resize)(0);
        fn.Result->SetAsObject(pthis);
    }
}

// SF_AutoPtr.h's ScopePtr (deletes the held object at scope exit).
template<class T> class Sfr01ScopePtr
{
public:
    Sfr01ScopePtr(T* p = 0) : pObject(p) {}
    ~Sfr01ScopePtr(void) { delete pObject; }
    T& operator* () const { return *pObject; }
    T* operator->() const { return  pObject; }
private:
    Sfr01ScopePtr(const Sfr01ScopePtr<T>&);
    const Sfr01ScopePtr<T>& operator=(const Sfr01ScopePtr<T>&);
    T* pObject;
};


#ifdef MS2_GMS2
SF_FORCEINLINE ArraySortOnFunctor::ArraySortOnFunctor(ObjectInterface* pthis, const ArrayCC<ASString>* fields,
                                                 const Array<int>& flags, Environment* penv, const Log* plog)
    : This(pthis), FieldArray(fields), Env(penv), LogPtr(plog)
{
    FunctorArray.Resize(flags.GetSize());
    for (unsigned i = 0; i < FunctorArray.GetSize(); i++)
        FunctorArray[i] = ArraySortFunctor(pthis, flags[i], FunctionRef(), penv, plog);
}
#endif  // MS2_GMS2
// Array.sortOn(fieldNames, [options]): sorts by the named members of the elements, one option word per field.
// @0x1428f5d60
// MS2-FUNCTIONAL SDK body (AS2_ArrayObject.cpp); rest = the exe inlines ArrayCC::PushBack and its frame slots sit 8 bytes higher (regalloc/frame layout)
void ArrayObject::ArraySortOn(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Array);
    ArrayObject* pThis = (ArrayObject*)fn.ThisPtr;

#ifndef MS2_GMS2
    Sfr01ScopePtr<ArrayCC<ASString> > pfieldNames(SF_HEAP_NEW(fn.Env->GetHeap()) ArrayCC<ASString>(fn.Env->GetBuiltin(ASBuiltin_empty_)));
#else   // MS2_GMS2
    Sfr01ScopePtr<ArrayCC<ASString> > pfieldNames(SF_HEAP_NEW(fn.Env->GetHeap()) ArrayCC<ASString>(
        GlobalContext_GetStringManager(fn.Env->StringContext.pContext)->GetBuiltin(ASBuiltin_empty_)));
#endif  // !MS2_GMS2
    ArrayCC<ASString>& fieldNames(*pfieldNames);
    Array<int>         fieldFlags;
    int                commonFlags = 0;

    if (fn.NArgs == 0)
    {
        fn.Result->SetUndefined();
        return;
    }

    pThis->LengthValueOverriden = false;
    int i;
    ASString dummyName(fn.Env->GetBuiltin(static_cast<ASBuiltinType>(48)));

    if (fn.NArgs >= 1)
    {
        Object* fields = fn.Arg(0).ToObject(fn.Env);
        if (fields && fields->GetObjectType() == Object_Array)
        {
            ArrayObject* pFieldArray = (ArrayObject*)fields;
            for (i = 0; i < pFieldArray->GetSize(); i++)
            {
                const Value* pName = pFieldArray->GetElementPtr(i);
                if (pName)
                    fieldNames.PushBack(pName->ToString(fn.Env));
                else
                    fieldNames.PushBack(dummyName);
            }
        }
        else
        {
            fieldNames.PushBack(fn.Arg(0).ToString(fn.Env));
        }
    }

    for (i = 0; i < (int)fieldNames.GetSize(); i++)
    {
        fieldFlags.PushBack(0);
    }

    if (fn.NArgs >= 2)
    {
        Object* flags = fn.Arg(1).ToObject(fn.Env);
        if (flags && flags->GetObjectType() == Object_Array)
        {
            ArrayObject* pFlagsArray = (ArrayObject*)flags;
            for (i = 0; i < pFlagsArray->GetSize() && i < (int)fieldNames.GetSize(); i++)
            {
                const Value* pFlags = pFlagsArray->GetElementPtr(i);
                if (pFlags)
                {
                    fieldFlags[i] = pFlags->ToInt32(fn.Env);
                }
            }
        }
        else
        {
            commonFlags = fn.Arg(1).ToInt32(fn.Env);
            for (i = 0; i < (int)fieldNames.GetSize(); i++)
            {
                fieldFlags[i] = commonFlags;
            }
        }
    }

    Ptr<ArrayObject> retArray = *static_cast<ArrayObject*>(fn.Env->OperatorNew(fn.Env->GetBuiltin(ASBuiltin_Array)));
    if (retArray)
    {
        // ShallowCopyFrom, inline.
        (reinterpret_cast<ArrayObjectElementsData*>(&retArray->Elements)->*&ArrayObjectElementsData::Resize)(pThis->Elements.GetSize());
        for (UPInt k = 0, n = retArray->Elements.GetSize(); k < n; k++)
            retArray->Elements[k] = pThis->Elements[k];

        // The ArraySortOnFunctor(fields, flags) ctor, inline.
#ifndef MS2_GMS2
        ArraySortOnFunctor sortFunctor(retArray, &fieldNames, fn.Env, pThis->LogPtr);
        sortFunctor.GetFunctorArray().Resize(fieldFlags.GetSize());
        for (unsigned k = 0; k < sortFunctor.GetFunctorArray().GetSize(); k++)
            sortFunctor.GetFunctorArray()[k] = ArraySortFunctor(retArray, fieldFlags[k], FunctionRef(), fn.Env, pThis->LogPtr);
#else   // MS2_GMS2
        ArraySortOnFunctor sortFunctor(retArray, &fieldNames, fieldFlags, fn.Env, pThis->LogPtr);
#endif  // !MS2_GMS2
        // Sort, inline.
        if (retArray->Elements.GetSize() > 0)
        {
            Alg::ArrayAdaptor<Value*> a(&retArray->Elements[0], (unsigned)retArray->Elements.GetSize());
            Alg::QuickSortSafe(a, sortFunctor);
        }

        bool uniqueSortFailed = false;
        if (commonFlags & ArrayObject::SortFlags_UniqueSort)
        {
            int i;
            for (i = 1; i < retArray->GetSize(); i++)
            {
                if (sortFunctor.Compare(retArray->GetElementPtr(i - 1), retArray->GetElementPtr(i)) == 0)
                {
                    uniqueSortFailed = true;
                    break;
                }
            }
        }

        if (uniqueSortFailed)
        {
            fn.Result->SetInt(0);
            return;
        }

        if (commonFlags & ArrayObject::SortFlags_ReturnIndexedArray)
        {
            retArray->MakeDeepCopy(fn.Env->GetHeap());
            fn.Result->SetAsObject(retArray);
        }
        else
        {
            (reinterpret_cast<ArrayObjectElementsData*>(&pThis->Elements)->*&ArrayObjectElementsData::Resize)(retArray->Elements.GetSize());
            for (UPInt k = 0, n = pThis->Elements.GetSize(); k < n; k++)
                pThis->Elements[k] = retArray->Elements[k];
            (reinterpret_cast<ArrayObjectElementsData*>(&retArray->Elements)->*&ArrayObjectElementsData::Resize)(0);
            fn.Result->SetAsObject(pThis);
        }
    }
}

// ---- Matrix ----

// "(a=.., b=.., c=.., d=.., tx=.., ty=..)" with six significant digits.
// @0x1428ed580
void MatrixProto::ToString(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Matrix);
    MatrixObject* pthis = (MatrixObject*)fn.ThisPtr;
    if (!pthis)
        return;
    MatrixObject::GASMatrixArray matrix;
    pthis->GetMatrixAsValuesArray(fn.Env->GetSC(), &matrix);
    // The primitives are temporaries, so keep their strings referenced while the text is built.
    ASString mxs[6] = {matrix[0].ToPrimitive(fn.Env).ToString(fn.Env, 6), matrix[1].ToPrimitive(fn.Env).ToString(fn.Env, 6),
                       matrix[2].ToPrimitive(fn.Env).ToString(fn.Env, 6), matrix[3].ToPrimitive(fn.Env).ToString(fn.Env, 6),
                       matrix[4].ToPrimitive(fn.Env).ToString(fn.Env, 6), matrix[5].ToPrimitive(fn.Env).ToString(fn.Env, 6)};
    String str;
    str += "(a=";
    str += mxs[0].ToCStr();
    str += ", b=";
    str += mxs[1].ToCStr();
    str += ", c=";
    str += mxs[2].ToCStr();
    str += ", d=";
    str += mxs[3].ToCStr();
    str += ", tx=";
    str += mxs[4].ToCStr();
    str += ", ty=";
    str += mxs[5].ToCStr();
    str += ")";
    fn.Result->SetString(fn.Env->GetSC()->CreateString(str));
}

// @0x1428ed9e0
MS2_AS2_NOGS void MatrixProto::Clone(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Matrix);
    MatrixObject* pthis = (MatrixObject*)fn.ThisPtr;
    if (!pthis)
    {
        fn.Result->SetUndefined();
        return;
    }
    Ptr<MatrixObject> m = *SF_HEAP_NEW(fn.Env->GetHeap()) MatrixObject(fn.Env);
    m->SetMatrix(fn.Env, pthis->GetMatrix(fn.Env));
    fn.Result->SetAsObject(m.GetPtr());
}

// this = this followed by the argument matrix.
// @0x1428edaf0
void MatrixProto::Concat(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Matrix);
    MatrixObject* pthis = (MatrixObject*)fn.ThisPtr;
    if (!pthis)
        return;
    if (fn.NArgs > 0)
    {
        Object* arg = fn.Arg(0).ToObject(fn.Env);
        if (arg->GetObjectType() == ObjectInterface::Object_Matrix)
        {
            Render::Matrix2F m = pthis->GetMatrix(fn.Env);
            m.Append(((MatrixObject*)arg)->GetMatrix(fn.Env));
            pthis->SetMatrix(fn.Env, m);
        }
    }
}

// createBox(scaleX, scaleY, [rotation], [tx], [ty])
// @0x1428edc40
void MatrixProto::CreateBox(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Matrix);
    MatrixObject* pthis = (MatrixObject*)fn.ThisPtr;
    if (!pthis)
        return;
    if (fn.NArgs > 1)
    {
        Render::Matrix2F m;
        float sx = (float)fn.Arg(0).ToNumber(fn.Env);
        float sy = (float)fn.Arg(1).ToNumber(fn.Env);
        float r  = 0;
        float tx = 0;
        float ty = 0;
        if (fn.NArgs > 2)
        {
            r = (float)fn.Arg(2).ToNumber(fn.Env);
            if (fn.NArgs > 3)
            {
                tx = (float)fn.Arg(3).ToNumber(fn.Env);
                if (fn.NArgs > 4)
                    ty = (float)fn.Arg(4).ToNumber(fn.Env);
            }
        }
        (m.*&Render::Matrix2F::AppendRotation)(r);
        m.AppendScaling(sx, sy);
        Matrix2F_AppendTranslation(m, tx, ty);
        pthis->SetMatrix(fn.Env, m);
    }
}

// createGradientBox(width, height, [rotation], [tx], [ty]): the box is centred on (tx, ty) + size / 2.
// @0x1428edfc0
void MatrixProto::CreateGradientBox(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Matrix);
    MatrixObject* pthis = (MatrixObject*)fn.ThisPtr;
    if (!pthis)
        return;
    if (fn.NArgs > 1)
    {
        Render::Matrix2F m;
        float w  = (float)fn.Arg(0).ToNumber(fn.Env);
        float h  = (float)fn.Arg(1).ToNumber(fn.Env);
        float r  = 0;
        float tx = w / 2;
        float ty = h / 2;
        if (fn.NArgs > 2)
        {
            r = (float)fn.Arg(2).ToNumber(fn.Env);
            if (fn.NArgs > 3)
            {
                tx += (float)fn.Arg(3).ToNumber(fn.Env);
                if (fn.NArgs > 4)
                    ty += (float)fn.Arg(4).ToNumber(fn.Env);
            }
        }
        w *= GASGradientBoxMagicNumber;
        h *= GASGradientBoxMagicNumber;
        (m.*&Render::Matrix2F::AppendRotation)(r);
        m.AppendScaling(w, h);
        Matrix2F_AppendTranslation(m, tx, ty);
        pthis->SetMatrix(fn.Env, m);
    }
}

// The argument point mapped without the translation.
// @0x1428ee370
// MS2-FUNCTIONAL the exe keeps both inlined Mul operands live in xmm6/xmm7 across the temp release (unity-build register allocation, as Point.distance)
MS2_AS2_NOGS void MatrixProto::DeltaTransformPoint(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Matrix);
    MatrixObject* pthis = (MatrixObject*)fn.ThisPtr;
    if (!pthis)
        return;
    Object* arg = 0;
    if (fn.NArgs > 0 && (arg = fn.Arg(0).ToObject(fn.Env)) != 0 &&
        arg->GetObjectType() == ObjectInterface::Object_Point)
    {
        Render::Matrix2F m = pthis->GetMatrix(fn.Env);
        Value            ptprop[Point_NumProperties];
        ((PointObject*)arg)->GetProperties(fn.Env->GetSC(), ptprop);
        Ptr<PointObject> ppt = *SF_HEAP_NEW(fn.Env->GetHeap()) PointObject(fn.Env);
        Value            nptprop[Point_NumProperties];
        Value            x1 = Value(Number(m.Sx()));
        x1.Mul(fn.Env, ptprop[Point_X]);
        nptprop[Point_X] = Value(Number(m.Shx()));
        nptprop[Point_X].Mul_Call(fn.Env, ptprop[Point_Y]);
        nptprop[Point_X].Add(fn.Env, x1);
        x1 = Value(Number(m.Shy()));
        x1.Mul(fn.Env, ptprop[Point_X]);
        nptprop[Point_Y] = Value(Number(m.Sy()));
        nptprop[Point_Y].Mul_Call(fn.Env, ptprop[Point_Y]);
        nptprop[Point_Y].Add(fn.Env, x1);
        ppt->SetProperties_Call(fn.Env->GetSC(), nptprop);
        fn.Result->SetAsObject(ppt.GetPtr());
    }
}

// @0x1428ee770
MS2_AS2_NOGS void MatrixProto::Identity(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Matrix);
    MatrixObject* pthis = (MatrixObject*)fn.ThisPtr;
    if (!pthis)
        return;
    pthis->SetMatrix(fn.Env, Render::Matrix2F());
}

// @0x1428ee800
MS2_AS2_NOGS void MatrixProto::Invert(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Matrix);
    MatrixObject* pthis = (MatrixObject*)fn.ThisPtr;
    if (!pthis)
        return;
    pthis->SetMatrix(fn.Env, Matrix2F_Invert(pthis->GetMatrix(fn.Env)));
}

// @0x1428ee8b0
void MatrixProto::Rotate(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Matrix);
    MatrixObject* pthis = (MatrixObject*)fn.ThisPtr;
    if (!pthis)
        return;
    if (fn.NArgs > 0)
    {
        float            r = (float)fn.Arg(0).ToNumber(fn.Env);
        Render::Matrix2F m(pthis->GetMatrix(fn.Env));
        (m.*&Render::Matrix2F::AppendRotation)(r);
        pthis->SetMatrix(fn.Env, m);
    }
}

// @0x1428ee9e0
MS2_AS2_NOGS void MatrixProto::Scale(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Matrix);
    MatrixObject* pthis = (MatrixObject*)fn.ThisPtr;
    if (!pthis)
        return;
    if (fn.NArgs > 1)
    {
        float            sx = (float)fn.Arg(0).ToNumber(fn.Env);
        float            sy = (float)fn.Arg(1).ToNumber(fn.Env);
        Render::Matrix2F m(pthis->GetMatrix(fn.Env));
        m.AppendScaling(sx, sy);
        pthis->SetMatrix(fn.Env, m);
    }
}

// The argument point mapped by the matrix.
// @0x1428eeb50
// MS2-FUNCTIONAL the exe keeps both inlined Mul operands live in xmm6/xmm7 across the temp release (unity-build register allocation, as Point.distance)
MS2_AS2_NOGS void MatrixProto::TransformPoint(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Matrix);
    MatrixObject* pthis = (MatrixObject*)fn.ThisPtr;
    if (!pthis)
        return;
    Object* arg = 0;
    if (fn.NArgs > 0 && (arg = fn.Arg(0).ToObject(fn.Env)) != 0 &&
        arg->GetObjectType() == ObjectInterface::Object_Point)
    {
        Render::Matrix2F m = pthis->GetMatrix(fn.Env);
        Value            ptprop[Point_NumProperties];
        ((PointObject*)arg)->GetProperties(fn.Env->GetSC(), ptprop);
        Ptr<PointObject> ppt = *SF_HEAP_NEW(fn.Env->GetHeap()) PointObject(fn.Env);
        Value            nptprop[Point_NumProperties];
        Value            x1 = Value(Number(m.Sx()));
        x1.Mul(fn.Env, ptprop[Point_X]);
        Value x2 = Value(Number(m.Shx()));
        x2.Mul(fn.Env, ptprop[Point_Y]);
        nptprop[Point_X] = Value(Number(m.Tx()));
        nptprop[Point_X].Add(fn.Env, x1);
        nptprop[Point_X].Add(fn.Env, x2);
        x1 = Value(Number(m.Shy()));
        x1.Mul(fn.Env, ptprop[Point_X]);
        x2 = Value(Number(m.Sy()));
        x2.Mul(fn.Env, ptprop[Point_Y]);
        nptprop[Point_Y] = Value(Number(m.Ty()));
        nptprop[Point_Y].Add(fn.Env, x1);
        nptprop[Point_Y].Add(fn.Env, x2);
        ppt->SetProperties_Call(fn.Env->GetSC(), nptprop);
        fn.Result->SetAsObject(ppt.GetPtr());
    }
}

// @0x1428ef010
MS2_AS2_NOGS void MatrixProto::Translate(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Matrix);
    MatrixObject* pthis = (MatrixObject*)fn.ThisPtr;
    if (!pthis)
        return;
    if (fn.NArgs > 1)
    {
        float            tx = (float)fn.Arg(0).ToNumber(fn.Env);
        float            ty = (float)fn.Arg(1).ToNumber(fn.Env);
        Render::Matrix2F m(pthis->GetMatrix(fn.Env));
        Matrix2F_AppendTranslation(m, tx, ty);
        pthis->SetMatrix(fn.Env, m);
    }
}

// ---- ColorTransform ----

// this = argument transform applied first, then this one. Plain objects are read through their members.
// @0x1428ef180
void ColorTransformProto::Concat(const FnCall& fn)
{
    if (fn.NArgs > 0)
    {
        Object* p = fn.Arg(0).ToObject(fn.Env);
        if (p != 0)
        {
            MS2_AS2_CHECK_THIS(fn, ColorTransform);
            ColorTransformObject* pthis = (ColorTransformObject*)fn.ThisPtr;
            if (p->GetObjectType() == ObjectInterface::Object_ColorTransform)
            {
                ColorTransformObject* pparam = (ColorTransformObject*)p;
                pthis->mColorTransform.Prepend(pparam->mColorTransform);
            }
            else
            {
                Value c[GFxColorTransform_NumProperties];
                GFxObject_GetColorTransformProperties(fn.Env, p, c);
                Render::Cxform ct;
                ct.M[0][0] = (float)c[GFxColorTransform_RedMultiplier].ToNumber(fn.Env);
                ct.M[0][1] = (float)c[GFxColorTransform_GreenMultiplier].ToNumber(fn.Env);
                ct.M[0][2] = (float)c[GFxColorTransform_BlueMultiplier].ToNumber(fn.Env);
                ct.M[0][3] = (float)c[GFxColorTransform_AlphaMultiplier].ToNumber(fn.Env);
                ct.M[1][0] = (float)c[GFxColorTransform_RedOffset].ToNumber(fn.Env);
                ct.M[1][1] = (float)c[GFxColorTransform_GreenOffset].ToNumber(fn.Env);
                ct.M[1][2] = (float)c[GFxColorTransform_BlueOffset].ToNumber(fn.Env);
                ct.M[1][3] = (float)c[GFxColorTransform_AlphaOffset].ToNumber(fn.Env);
                pthis->mColorTransform.Prepend(ct);
            }
        }
    }
}

// "(redMultiplier=.., ..., alphaOffset=..)" with six significant digits.
// @0x1428ef400
void ColorTransformProto::ToString(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, ColorTransform);
    ColorTransformObject*  pthis = (ColorTransformObject*)fn.ThisPtr;
    const Render::Cxform& ct    = pthis->mColorTransform;

    ASString ps[8] = {Value(Number(ct.M[0][0])).ToString(fn.Env, 6), Value(Number(ct.M[0][1])).ToString(fn.Env, 6),
                      Value(Number(ct.M[0][2])).ToString(fn.Env, 6), Value(Number(ct.M[0][3])).ToString(fn.Env, 6),
                      Value(Number(ct.M[1][0])).ToString(fn.Env, 6), Value(Number(ct.M[1][1])).ToString(fn.Env, 6),
                      Value(Number(ct.M[1][2])).ToString(fn.Env, 6), Value(Number(ct.M[1][3])).ToString(fn.Env, 6)};

    StringBuffer str;
    str.AppendString("(redMultiplier=");
    str.AppendString(ps[0].ToCStr());
    str.AppendString(", greenMultiplier=");
    str.AppendString(ps[1].ToCStr());
    str.AppendString(", blueMultiplier=");
    str.AppendString(ps[2].ToCStr());
    str.AppendString(", alphaMultiplier=");
    str.AppendString(ps[3].ToCStr());
    str.AppendString(", redOffset=");
    str.AppendString(ps[4].ToCStr());
    str.AppendString(", greenOffset=");
    str.AppendString(ps[5].ToCStr());
    str.AppendString(", blueOffset=");
    str.AppendString(ps[6].ToCStr());
    str.AppendString(", alphaOffset=");
    str.AppendString(ps[7].ToCStr());
    str.AppendString(")");

    fn.Result->SetString(fn.Env->GetSC()->CreateString(str.ToCStr(), str.GetSize()));
}

// ---- Rectangle ----

// @0x1428ef8d0
void RectangleProto::Clone(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Rectangle);
    RectangleObject*     pthis = (RectangleObject*)fn.ThisPtr;
    Ptr<RectangleObject> pr    = *SF_HEAP_NEW(fn.Env->GetHeap()) RectangleObject(fn.Env);
    Value                params[Rectangle_NumProperties];
    pthis->GetProperties(fn.Env->GetSC(), params);
    pr.GetPtr()->SetProperties(fn.Env->GetSC(), params);
    fn.Result->SetAsObject(pr.GetPtr());
}

// Whether (x, y) lies inside; the right and bottom edges are open, as in the Flash player.
// @0x1428efa40
void RectangleProto::Contains(const FnCall& fn)
{
    if (fn.NArgs > 1)
    {
        Value px = fn.Arg(0);
        Value py = fn.Arg(1);
        MS2_AS2_CHECK_THIS(fn, Rectangle);
        RectangleObject* pthis = (RectangleObject*)fn.ThisPtr;
        ASRect           r;
        pthis->GetProperties(fn.Env, r);
        Number x = px.ToNumber(fn.Env);
        Number y = py.ToNumber(fn.Env);
        if (NumberUtil::IsNaN(x) || NumberUtil::IsNaN(y))
        {
            fn.Result->SetBool(false);
            return;
        }
        if (x == r.x2)
            x += 1.0;
        if (y == r.y2)
            y += 1.0;
        fn.Result->SetBool(r.Contains(x, y));
    }
    else
    {
        fn.Result->SetBool(false);
    }
}

// Like Contains with a point; undefined when the argument is neither a Point nor has x and y.
// @0x1428efc90
void RectangleProto::ContainsPoint(const FnCall& fn)
{
    if (fn.NArgs > 0)
    {
        Object* p = fn.Arg(0).ToObject(fn.Env);
        if (p)
        {
            MS2_AS2_CHECK_THIS(fn, Rectangle);
            RectangleObject* pthis = (RectangleObject*)fn.ThisPtr;
            ASRect           r;
            Value            ptv[Point_NumProperties];
            pthis->GetProperties(fn.Env, r);
            GFxObject_GetPointProperties(fn.Env, p, ptv);
            if (p->GetObjectType() != ObjectInterface::Object_Point &&
                (ptv[Point_X].IsUndefined() || ptv[Point_Y].IsUndefined()))
                return;
            GASPoint pt(GASPoint::NoInit);
            ((PointObject*)p)->GetProperties(fn.Env, pt);
            Number x = pt.x, y;
            if (NumberUtil_IsNaN(x) || NumberUtil_IsNaN(y = pt.y))
            {
                fn.Result->SetBool(false);
                return;
            }
            if (x == r.x2)
                x += 1.0;
            if (y == r.y2)
                y += 1.0;
            fn.Result->SetBool(r.Contains(x, y));
        }
    }
}

// @0x1428eff60
void RectangleProto::ContainsRectangle(const FnCall& fn)
{
    if (fn.NArgs > 0)
    {
        Object* p = fn.Arg(0).ToObject(fn.Env);
        if (p)
        {
            MS2_AS2_CHECK_THIS(fn, Rectangle);
            RectangleObject* pthis = (RectangleObject*)fn.ThisPtr;
            ASRect           r1;
            Value            r2v[Rectangle_NumProperties];
            pthis->GetProperties(fn.Env, r1);
            GFxObject_GetRectangleProperties(fn.Env, p, r2v);
            if (r2v[Rectangle_X].IsUndefined() || r2v[Rectangle_Y].IsUndefined() ||
                r2v[Rectangle_Width].IsUndefined() || r2v[Rectangle_Height].IsUndefined())
                return;
            ASRect r2(r2v[Rectangle_X].ToNumber(fn.Env), r2v[Rectangle_Y].ToNumber(fn.Env),
                      Render::Size<Number>(r2v[Rectangle_Width].ToNumber(fn.Env), r2v[Rectangle_Height].ToNumber(fn.Env)));
            fn.Result->SetBool(r1.Contains(r2));
        }
    }
}

// @0x142965db0
// External, defined with its Rectangle callers as in the SDK's AS2_RectangleObject.cpp: Intersection and Intersects
// see the body and keep the argument rect in volatile registers across the call (a file-static copy would get its own
// register convention instead).
bool IsRectValid(const ASRect& r)
{
    return !NumberUtil::IsNaN(r.x1) && !NumberUtil::IsNaN(r.y1) && !NumberUtil::IsNaN(r.x2) &&
           !NumberUtil::IsNaN(r.y2);
}

// @0x1428f0220
void RectangleProto::Equals(const FnCall& fn)
{
    bool ret = false;
    if (fn.NArgs > 0)
    {
        Object* p = fn.Arg(0).ToObject(fn.Env);
        if (p && p->GetObjectType() == ObjectInterface::Object_Rectangle)
        {
            MS2_AS2_CHECK_THIS(fn, Rectangle);
            RectangleObject*     pthis = (RectangleObject*)fn.ThisPtr;
            Ptr<RectangleObject> pr    = (RectangleObject*)p;
            ASRect               r1, r2;
            pthis->GetProperties(fn.Env, r1);
            pr->GetProperties(fn.Env, r2);
            // Edge order x1, x2, y1, y2 (the shared Rect::operator== compares y1 second).
            if (IsRectValid(r1) && IsRectValid(r2))
                ret = (r1.x1 == r2.x1 && r1.x2 == r2.x2 && r1.y1 == r2.y1 && r1.y2 == r2.y2);
        }
    }
    fn.Result->SetBool(ret);
}

// Grows every edge outward by (dx, dy).
// @0x1428f03e0
void RectangleProto::Inflate(const FnCall& fn)
{
    Value dw, dh;
    if (fn.NArgs > 0)
    {
        dw = fn.Arg(0);
        if (fn.NArgs > 1)
            dh = fn.Arg(1);
    }
    MS2_AS2_CHECK_THIS(fn, Rectangle);
    RectangleObject* pthis = (RectangleObject*)fn.ThisPtr;
    ASRect           r;
    pthis->GetProperties(fn.Env, r);
    r.Expand(dw.ToNumber(fn.Env), dh.ToNumber(fn.Env));
    pthis->SetProperties(fn.Env, r);
}

// @0x1428f05f0
void RectangleProto::InflatePoint(const FnCall& fn)
{
    if (fn.NArgs > 0)
    {
        if (!fn.CheckThisPtr(ObjectInterface::Object_Rectangle))
            fn.ThisPtrError("Rectangle");
        else
        {
            RectangleObject* pthis = (RectangleObject*)fn.ThisPtr;
            Object*          p     = fn.Arg(0).ToObject(fn.Env);
            if (!p)
            {
                pthis->SetProperties(fn.Env->GetSC(), Rectangle_NaNParams);
                return;
            }
            ASRect   r;
            GASPoint pt(GASPoint::NoInit);
            pthis->GetProperties(fn.Env, r);
            GFxObject_GetPointProperties(fn.Env, p, pt);
            r.Expand(pt.x, pt.y);
            pthis->SetProperties(fn.Env, r);
        }
    }
}

// New rectangle of the overlap; all zero when there is none or it has no area.
// @0x1428f0760
void RectangleProto::Intersection(const FnCall& fn)
{
    ASRect ret(0, 0, 0, 0);
    MS2_AS2_CHECK_THIS(fn, Rectangle);
    RectangleObject* pthis = (RectangleObject*)fn.ThisPtr;
    if (fn.NArgs > 0)
    {
        Object* p = fn.Arg(0).ToObject(fn.Env);
        if (p)
        {
            ASRect r1;
            Value  r2v[Rectangle_NumProperties];
            pthis->GetProperties(fn.Env, r1);
            GFxObject_GetRectangleProperties(fn.Env, p, r2v);
            ASRect r2(r2v[Rectangle_X].ToNumber(fn.Env), r2v[Rectangle_Y].ToNumber(fn.Env),
                      Render::Size<Number>(r2v[Rectangle_Width].ToNumber(fn.Env), r2v[Rectangle_Height].ToNumber(fn.Env)));
            if (!IsRectValid(r2))
            {
                ret.SetRect(0, 0, 0, 0);
            }
            else
            {
                r1.IntersectRect(&ret, r2);
                if (!IsRectValid(ret) || ret.Width() == 0 || ret.Height() == 0)
                    ret.SetRect(0, 0, 0, 0);
            }
        }
    }
    Ptr<RectangleObject> pr = *SF_HEAP_NEW(fn.Env->GetHeap()) RectangleObject(fn.Env);
    pr.GetPtr()->SetProperties(fn.Env, ret);
    fn.Result->SetAsObject(pr.GetPtr());
}

// @0x1428f0b20
void RectangleProto::Intersects(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Rectangle);
    bool             ret   = false;
    RectangleObject* pthis = (RectangleObject*)fn.ThisPtr;
    if (fn.NArgs > 0)
    {
        Object* p = fn.Arg(0).ToObject(fn.Env);
        if (p)
        {
            ASRect r1;
            Value  r2v[Rectangle_NumProperties];
            pthis->GetProperties(fn.Env, r1);
            GFxObject_GetRectangleProperties(fn.Env, p, r2v);
            ASRect r2(r2v[Rectangle_X].ToNumber(fn.Env), r2v[Rectangle_Y].ToNumber(fn.Env),
                      Render::Size<Number>(r2v[Rectangle_Width].ToNumber(fn.Env), r2v[Rectangle_Height].ToNumber(fn.Env)));
            ASRect r(0, 0, 0, 0);
            if (!IsRectValid(r1) || !IsRectValid(r2))
            {
                ret = false;
            }
            else
            {
                r1.IntersectRect(&r, r2);
                ret = true;
                if (!IsRectValid(r) || r.Width() == 0 || r.Height() == 0)
                    ret = false;
            }
        }
    }
    fn.Result->SetBool(ret);
}

// True when width or height is NaN or zero.
// @0x1428f0e60
void RectangleProto::IsEmpty(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Rectangle);
    bool             ret   = false;
    RectangleObject* pthis = (RectangleObject*)fn.ThisPtr;
    Value            params[Rectangle_NumProperties];
    pthis->GetProperties(fn.Env->GetSC(), params);
    if (NumberUtil::IsNaN(params[Rectangle_Width].ToNumber(fn.Env)) ||
        NumberUtil::IsNaN(params[Rectangle_Height].ToNumber(fn.Env)))
    {
        ret = true;
    }
    else
    {
        // The exe reads x and y as well but builds the rect from the size alone (origin 0, 0).
        params[Rectangle_X].ToNumber(fn.Env);
        params[Rectangle_Y].ToNumber(fn.Env);
        ASRect r(Render::Size<Number>(params[Rectangle_Width].ToNumber(fn.Env), params[Rectangle_Height].ToNumber(fn.Env)));
        // No area: edges crossed or touching (the shared Rect::IsEmpty only tests equality).
        ret = r.x1 >= r.x2 || r.y1 >= r.y2;
    }
    fn.Result->SetBool(ret);
}

// Moves x and y; width and height stay.
// MS2-FUNCTIONAL the exe keeps dy's type byte in a register and sets the temp's type before the ToNumber calls
// (unity-build alias knowledge)
// @0x1428f1040
void RectangleProto::Offset(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Rectangle);
    Value dx, dy;
    if (fn.NArgs > 0)
    {
        dx = fn.Arg(0);
        if (fn.NArgs > 1)
            dy = fn.Arg(1);
    }
    RectangleObject* pthis = (RectangleObject*)fn.ThisPtr;
    Value            params[Rectangle_NumProperties];
    pthis->GetProperties(fn.Env->GetSC(), params);
    params[Rectangle_X] = params[Rectangle_X].ToNumber(fn.Env) + dx.ToNumber(fn.Env);
    params[Rectangle_Y] = params[Rectangle_Y].ToNumber(fn.Env) + dy.ToNumber(fn.Env);
    pthis->SetProperties(fn.Env->GetSC(), params);
}

// Offset by a point; x and y become NaN when the argument is not point-like.
// @0x1428f12e0
void RectangleProto::OffsetPoint(const FnCall& fn)
{
    if (fn.NArgs > 0)
    {
        MS2_AS2_CHECK_THIS(fn, Rectangle);
        RectangleObject* pthis = (RectangleObject*)fn.ThisPtr;
        Object*          p     = fn.Arg(0).ToObject(fn.Env);
        Value            params[Rectangle_NumProperties];
        if (!p)
        {
            pthis->GetProperties(fn.Env->GetSC(), params);
            Number nx = NumberUtil::NaN();
            params[Rectangle_X] = nx;
            Number ny = NumberUtil::NaN();
            params[Rectangle_Y] = ny;
            pthis->SetProperties(fn.Env->GetSC(), params);
            return;
        }
        Value ptv[Point_NumProperties];
        GFxObject_GetPointProperties(fn.Env, p, ptv);
        if (p->GetObjectType() != ObjectInterface::Object_Point &&
            (ptv[Point_X].IsUndefined() || ptv[Point_Y].IsUndefined()))
        {
            pthis->GetProperties(fn.Env->GetSC(), params);
            Number nx = NumberUtil::NaN();
            params[Rectangle_X] = nx;
            Number ny = NumberUtil::NaN();
            params[Rectangle_Y] = ny;
            pthis->SetProperties(fn.Env->GetSC(), params);
            return;
        }
        pthis->GetProperties(fn.Env->GetSC(), params);
        Number x = params[Rectangle_X].ToNumber(fn.Env) + ptv[Point_X].ToNumber(fn.Env);
        params[Rectangle_X] = x;
        Number y = params[Rectangle_Y].ToNumber(fn.Env) + ptv[Point_Y].ToNumber(fn.Env);
        params[Rectangle_Y] = y;
        pthis->SetProperties(fn.Env->GetSC(), params);
    }
}

// @0x1428f1710
void RectangleProto::SetEmpty(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Rectangle);
    RectangleObject* pthis = (RectangleObject*)fn.ThisPtr;
    pthis->SetProperties(fn.Env, ASRect(0, 0, 0, 0));
}

// "(x=.., y=.., width=.., height=..)" with six significant digits.
// @0x1428f1780
void RectangleProto::ToString(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Rectangle);
    RectangleObject* pthis = (RectangleObject*)fn.ThisPtr;
    if (!pthis)
        return;
    Value params[Rectangle_NumProperties];
    pthis->GetProperties(fn.Env->GetSC(), params);
    ASString ps[4] = {params[Rectangle_X].ToString(fn.Env, 6), params[Rectangle_Y].ToString(fn.Env, 6),
                      params[Rectangle_Width].ToString(fn.Env, 6), params[Rectangle_Height].ToString(fn.Env, 6)};
    String   str;
    str += "(x=";
    str += ps[0].ToCStr();
    str += ", y=";
    str += ps[1].ToCStr();
    str += ", width=";
    str += ps[2].ToCStr();
    str += ", height=";
    str += ps[3].ToCStr();
    str += ")";
    fn.Result->SetString(fn.Env->GetSC()->CreateString(str));
}

// New rectangle enclosing both (NaN edges count as 0); NaN without an argument.
// MS2-FUNCTIONAL: LTCG schedule sinks the ret.x2/y2 NaN stores past the inlined fn.Arg(0) index math (ctor, named-local, SetRect and Arg-ref variants all identical)
// @0x1428f1a60
void RectangleProto::Union(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Rectangle);
    RectangleObject*     pthis = (RectangleObject*)fn.ThisPtr;
    Ptr<RectangleObject> pr    = *SF_HEAP_NEW(fn.Env->GetHeap()) RectangleObject(fn.Env);
    fn.Result->SetAsObject(pr.GetPtr());
    if (fn.NArgs > 0)
    {
        ASRect  ret(NumberUtil::NaN(), NumberUtil::NaN(), NumberUtil::NaN(), NumberUtil::NaN());
        Object* p = fn.Arg(0).ToObject(fn.Env);
        if (p)
        {
            ASRect r1;
            Value  r2v[Rectangle_NumProperties];
            pthis->GetProperties(fn.Env, r1);
            GFxObject_GetRectangleProperties(fn.Env, p, r2v);
#ifndef MS2_GMS2
            ASRect r2(r2v[Rectangle_X].ToNumber(fn.Env), r2v[Rectangle_Y].ToNumber(fn.Env),
                      Render::Size<Number>(r2v[Rectangle_Width].ToNumber(fn.Env), r2v[Rectangle_Height].ToNumber(fn.Env)));
#else   // MS2_GMS2
            const Number h = r2v[Rectangle_Height].ToNumber(fn.Env);
            const Number w = r2v[Rectangle_Width].ToNumber(fn.Env);
            const Number y = r2v[Rectangle_Y].ToNumber(fn.Env);
            const Number x = r2v[Rectangle_X].ToNumber(fn.Env);
            ASRect r2(x, y, Render::Size<Number>(w, h));
#endif  // !MS2_GMS2
            ValidateRect(&r1);
            ValidateRect(&r2);
            r1.UnionRect(&ret, r2);
            if (NumberUtil::IsNaN(r2v[Rectangle_X].ToNumber(fn.Env)))
                ret.x1 = NumberUtil::NaN();
            if (NumberUtil::IsNaN(r2v[Rectangle_Y].ToNumber(fn.Env)))
                ret.y1 = NumberUtil::NaN();
        }
        pr.GetPtr()->SetProperties(fn.Env, ret);
    }
    else
    {
        pr.GetPtr()->SetProperties(fn.Env->GetSC(), Rectangle_NaNParams);
    }
}

// ---- Point ----

// Sum of this and another point (any object with x and y); NaN, NaN without an argument.
// @0x1428f2040
void PointProto::Add(const FnCall& fn)
{
    Ptr<PointObject> retpt = *SF_HEAP_NEW(fn.Env->GetHeap()) PointObject(fn.Env);
    bool             set   = false;
    if (fn.NArgs > 0)
    {
        Object* p = fn.Arg(0).ToObject(fn.Env);
        if (p)
        {
            MS2_AS2_CHECK_THIS(fn, Point);
            PointObject* pthis = (PointObject*)fn.ThisPtr;
            GASPoint     pt1(GASPoint::NoInit), pt2(GASPoint::NoInit);
            pthis->GetProperties(fn.Env, pt1);
            GFxObject_GetPointProperties(fn.Env, p, pt2);
            pt1.x += pt2.x;
            pt1.y += pt2.y;
            retpt->SetProperties(fn.Env, pt1);
            set = true;
        }
    }
    if (!set)
        retpt->SetProperties(fn.Env->GetSC(), Point_NanParams);
    fn.Result->SetAsObject(retpt.GetPtr());
}

// @0x1428f2250
void PointProto::Clone(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Point);
    PointObject*     pthis = (PointObject*)fn.ThisPtr;
    Ptr<PointObject> ppt   = *SF_HEAP_NEW(fn.Env->GetHeap()) PointObject(fn.Env);
    ASStringContext* psc   = fn.Env->GetSC();
    Value            params[Point_NumProperties];
    pthis->GetProperties(psc, params);
    ppt.GetPtr()->SetProperties(psc, params);
    fn.Result->SetAsObject(ppt.GetPtr());
}

// @0x1428f2430
void PointProto::Equals(const FnCall& fn)
{
    bool ret = false;
    if (fn.NArgs > 0)
    {
        Object* p = fn.Arg(0).ToObject(fn.Env);
        if (p && p->GetObjectType() == ObjectInterface::Object_Point)
        {
            MS2_AS2_CHECK_THIS(fn, Point);
            PointObject* pthis = (PointObject*)fn.ThisPtr;
            GASPoint     pt1(GASPoint::NoInit), pt2(GASPoint::NoInit);
            pthis->GetProperties(fn.Env, pt1);
            GFxObject_GetPointProperties(fn.Env, p, pt2);
            ret = (pt1 == pt2);
        }
    }
    fn.Result->SetBool(ret);
}

// Scales this point to the given length.
// @0x1428f2570
void PointProto::Normalize(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Point);
    PointObject* pthis = (PointObject*)fn.ThisPtr;
    if (fn.NArgs > 0)
    {
        Value    p = fn.Arg(0);
        GASPoint pt1(GASPoint::NoInit);
        pthis->GetProperties(fn.Env, pt1);
        Number m = p.ToNumber(fn.Env) / sqrt(pt1.x * pt1.x + pt1.y * pt1.y);
        pt1.x *= m;
        pt1.y *= m;
        pthis->SetProperties(fn.Env, pt1);
    }
    else
    {
        pthis->SetProperties(fn.Env->GetSC(), Point_NanParams);
    }
}

// @0x1428f2790
// MS2-FUNCTIONAL the exe keeps dy's type byte in a register across the calls (unity-build alias knowledge)
void PointProto::Offset(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Point);
    PointObject* pthis = (PointObject*)fn.ThisPtr;
    Value        dx, dy;
    if (fn.NArgs > 0)
    {
        dx = fn.Arg(0);
        if (fn.NArgs > 1)
            dy = fn.Arg(1);
    }
    GASPoint pt1(GASPoint::NoInit);
    pthis->GetProperties(fn.Env, pt1);
    Number offy = dy.ToNumber(fn.Env); // Point::Offset(dx, dy) arguments, evaluated right to left
    Number offx = dx.ToNumber(fn.Env);
    pt1.x += offx;
    pt1.y += offy;
    pthis->SetProperties(fn.Env, pt1);
}

// @0x1428f2970
void PointProto::Subtract(const FnCall& fn)
{
    Ptr<PointObject> retpt = *SF_HEAP_NEW(fn.Env->GetHeap()) PointObject(fn.Env);
    bool             set   = false;
    if (fn.NArgs > 0)
    {
        Object* p = fn.Arg(0).ToObject(fn.Env);
        if (p)
        {
            MS2_AS2_CHECK_THIS(fn, Point);
            PointObject* pthis = (PointObject*)fn.ThisPtr;
            GASPoint     pt1(GASPoint::NoInit), pt2(GASPoint::NoInit);
            pthis->GetProperties(fn.Env, pt1);
            GFxObject_GetPointProperties(fn.Env, p, pt2);
            // SDK Point::operator-= is Offset(-pt.x, -pt.y): both negations come first.
            Number dx = -pt2.x, dy = -pt2.y;
            pt1.x += dx;
            pt1.y += dy;
            retpt->SetProperties(fn.Env, pt1);
            set = true;
        }
    }
    if (!set)
        retpt->SetProperties(fn.Env->GetSC(), Point_NanParams);
    fn.Result->SetAsObject(retpt.GetPtr());
}

// "(x=.., y=..)" with six significant digits.
// @0x1428f2b90
void PointProto::ToString(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Point);
    PointObject* pthis = (PointObject*)fn.ThisPtr;
    if (!pthis)
        return;
    Value params[Point_NumProperties];
    pthis->GetProperties(fn.Env->GetSC(), params);
    ASString ps[2] = {params[Point_X].ToString(fn.Env, 6), params[Point_Y].ToString(fn.Env, 6)};
    String   str;
    str += "(x=";
    str += ps[Point_X].ToCStr();
    str += ", y=";
    str += ps[Point_Y].ToCStr();
    str += ")";
    fn.Result->SetString(fn.Env->GetSC()->CreateString(str));
}

// Distance between two points; undefined when neither argument is a Point.
// @0x1428f2e40
// MS2-FUNCTIONAL the exe keeps both Sub operands live across the temp release and saves xmm7 (unity-build register allocation)
void PointCtorFunction::Distance(const FnCall& fn)
{
    fn.Result->SetNumber(NumberUtil::NaN());
    if (fn.NArgs > 1)
    {
        Object* p1 = fn.Arg(0).ToObject(fn.Env);
        Object* p2 = fn.Arg(1).ToObject(fn.Env);
        if (p1 && p2)
        {
            if (p1->GetObjectType() != ObjectInterface::Object_Point &&
                p2->GetObjectType() != ObjectInterface::Object_Point)
            {
                fn.Result->SetUndefined();
            }
            else
            {
                Value o1[Point_NumProperties], o2[Point_NumProperties];
                GFxObject_GetPointProperties(fn.Env, p1, o1);
                GFxObject_GetPointProperties(fn.Env, p2, o2);
                Value xd = o2[Point_X];
                xd.Sub(fn.Env, o1[Point_X]);
                xd.Mul(fn.Env, xd);
                Value yd = o2[Point_Y];
                yd.Sub(fn.Env, o1[Point_Y]);
                yd.Mul(fn.Env, yd);
                xd.Add(fn.Env, yd);
                Number d = Value(Number(sqrt(xd.ToNumber(fn.Env)))).ToNumber(fn.Env);
                fn.Result->SetNumber(d);
            }
        }
    }
}

// The point at the given length and angle (radians) from the origin.
// @0x1428f3530
void PointCtorFunction::Polar(const FnCall& fn)
{
    Ptr<PointObject> ppt = *SF_HEAP_NEW(fn.Env->GetHeap()) PointObject(fn.Env);
    bool             set = false;
    if (fn.NArgs > 1)
    {
        Value  length = fn.Arg(0);
        Value  angle  = fn.Arg(1);
        Number l      = length.ToNumber(fn.Env);
        Number a      = angle.ToNumber(fn.Env);
        Double sa     = sin(a);
        Double ca     = cos(a);
        ppt->SetProperties(fn.Env, GASPoint(l * ca, l * sa));
        set = true;
    }
    if (!set)
        ppt->SetProperties(fn.Env->GetSC(), Point_NanParams);
    fn.Result->SetAsObject(ppt.GetPtr());
}

// The point f of the way from the second point to the first.
// @0x1428f3240
void PointCtorFunction::Interpolate(const FnCall& fn)
{
    Ptr<PointObject> ppt = *SF_HEAP_NEW(fn.Env->GetHeap()) PointObject(fn.Env);
    bool             set = false;
    if (fn.NArgs > 2)
    {
        Object* p1 = fn.Arg(0).ToObject(fn.Env);
        Object* p2 = fn.Arg(1).ToObject(fn.Env);
        Value   f  = fn.Arg(2);
        if (p1 && p2)
        {
            GASPoint pt1(GASPoint::NoInit), pt2(GASPoint::NoInit);
            GFxObject_GetPointProperties(fn.Env, p1, pt1);
            GFxObject_GetPointProperties(fn.Env, p2, pt2);
            Number   ptf = f.ToNumber(fn.Env);
            GASPoint ip((pt1.x - pt2.x) * ptf + pt2.x, (pt1.y - pt2.y) * ptf + pt2.y);
            ppt->SetProperties(fn.Env, ip);
            set = true;
        }
    }
    if (!set)
        ppt->SetProperties(fn.Env->GetSC(), Point_NanParams);
    fn.Result->SetAsObject(ppt.GetPtr());
}

// The character at an index as a one character string; "" when out of range.
// @0x1428f37a0
void StringProto::StringCharAt(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, String);
    const ASString& str    = ((StringObject*)fn.ThisPtr)->sValue;
    ASString        result = fn.Env->GetSC()->GetBuiltin(ASBuiltin_empty_);
    int             index  = (int)fn.Arg(0).ToNumber(fn.Env);
    if (index >= 0 && index < (int)str.GetLength())
        result = ASString(result.AppendCharNode(str.GetCharAt(index)));
    fn.Result->SetString(result);
}

// The character code at an index; NaN when out of range or without an argument.
// @0x1428f3910
void StringProto::StringCharCodeAt(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, String);
    const ASString& str = ((StringObject*)fn.ThisPtr)->sValue;
    if (fn.NArgs >= 1)
    {
        int index = (int)fn.Arg(0).ToNumber(fn.Env);
        if (index >= 0 && index < (int)str.GetLength())
        {
            fn.Result->SetNumber(Number(str.GetCharAt(index)));
            return;
        }
    }
    fn.Result->SetNumber(NumberUtil::NaN());
}

// The string followed by every argument converted to a string.
// @0x1428f3a40
void StringProto::StringConcat(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, String);
    StringObject* pthis = (StringObject*)fn.ThisPtr;
    StringBuffer  buf(pthis->sValue.ToCStr(), pthis->sValue.GetSize(), Memory::pGlobalHeap);
    for (int i = 0; i < fn.NArgs; i++)
    {
        ASString arg = fn.Arg(i).ToString(fn.Env);
        buf.AppendString(arg.ToCStr());
    }
    fn.Result->SetString(fn.Env->GetSC()->CreateString(buf.ToCStr(), buf.GetSize()));
}

// indexOf(text, start): character index of the first match at or after start, -1 when there is none.
// @0x1428f3be0
void StringProto::StringIndexOf(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, String);
    StringObject* pthis = (StringObject*)fn.ThisPtr;
    if (fn.NArgs < 1)
    {
        fn.Result->SetNumber(-1);
        return;
    }
    ASString text = fn.Arg(0).ToString(fn.Env);
    if (text.GetLength() == 0)
    {
        fn.Result->SetNumber(0);
        return;
    }
    const char* ptext = text.ToCStr();
    const char* pstr  = pthis->sValue.ToCStr();
    int         start = 0;
    if (fn.NArgs > 1)
        start = (int)fn.Arg(1).ToNumber(fn.Env);
    UInt32 first = UTF8Util::DecodeNextChar(&ptext);
    for (int i = 0;; i++)
    {
        UInt32 c = UTF8Util::DecodeNextChar(&pstr);
        if (c == 0)
        {
            fn.Result->SetNumber(-1);
            return;
        }
        if (i >= start && c == first)
        {
            const char* p = pstr;
            const char* q = ptext;
            UInt32      a, b;
            do
            {
                a = UTF8Util::DecodeNextChar(&p);
                b = UTF8Util::DecodeNextChar(&q);
            } while (a && b && a == b);
            if (b == 0)
            {
                Value* presult = fn.Result;
                if (presult->T.Type >= Value::STRING)
                    presult->DropRefs();
                presult->T.Type        = Value::INTEGER;
                presult->NV.Int32Value = i;
                return;
            }
            if (a == 0)
            {
                Value* presult = fn.Result;
                if (presult->T.Type >= Value::STRING)
                    presult->DropRefs();
                presult->T.Type        = Value::INTEGER;
                presult->NV.Int32Value = -1;
                return;
            }
        }
    }
}

// lastIndexOf(text, start): character index of the last match at or before start, -1 when there is none.
// @0x1428f3e70
void StringProto::StringLastIndexOf(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, String);
    StringObject* pthis = (StringObject*)fn.ThisPtr;
    if (fn.NArgs < 1)
    {
        fn.Result->SetNumber(-1);
        return;
    }
    ASString str  = pthis->sValue;
    ASString text = fn.Arg(0).ToString(fn.Env);
    if (text.GetLength() == 0)
    {
        fn.Result->SetNumber(str.GetLength());
        return;
    }
    const char* pstr  = str.ToCStr();
    const char* ptext = text.ToCStr();
    int         start = 0x7ffffff;
    if (fn.NArgs > 1)
        start = (int)fn.Arg(1).ToNumber(fn.Env);
    int    last  = -1;
    UInt32 first = UTF8Util::DecodeNextChar(&ptext);
    for (int i = 0;; i++)
    {
        UInt32 c = UTF8Util::DecodeNextChar(&pstr);
        if (c == 0)
            break;
        if (i <= start && c == first)
        {
            const char* p = pstr;
            const char* q = ptext;
            UInt32      a, b;
            do
            {
                a = UTF8Util::DecodeNextChar(&p);
                b = UTF8Util::DecodeNextChar(&q);
            } while (a && b && a == b);
            if (b == 0)
                last = i;
            if (a == 0)
                break;
        }
    }
    fn.Result->SetInt(last);
}

// split(delimiter, limit): the pieces as an Array.
// @0x1428f4420
void StringProto::StringSplit(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, String);
    StringObject* pthis = (StringObject*)fn.ThisPtr;
    ASString      search(fn.Env->GetSC()->GetBuiltin(ASBuiltin_empty_));
    const char*   psearch = 0;
    if (fn.NArgs >= 1)
    {
        search  = fn.Arg(0).ToString(fn.Env);
        psearch = search.ToCStr();
    }
    int limit = 0x3fffffff;
    if (fn.NArgs >= 2)
    {
        limit = (int)fn.Arg(1).ToNumber(fn.Env);
        if (limit < 0)
            limit = 0;
    }
    Ptr<ArrayObject> parr = StringSplit(fn.Env, pthis->sValue, psearch, limit);
    fn.Result->SetAsObject(parr.GetPtr());
}

// localeCompare(text, ignoreCase): a Scaleform extension, undefined unless the movie enabled them.
// @0x1428f40d0
void StringProto::StringLocaleCompare(const FnCall& fn)
{
    fn.Result->SetUndefined();
    if (!fn.Env->CheckExtensions())
        return;
    MS2_AS2_CHECK_THIS(fn, String);
    StringObject* pthis = (StringObject*)fn.ThisPtr;
    if (fn.NArgs < 1)
        return;
    ASString text          = fn.Arg(0).ToString(fn.Env);
    bool     caseSensitive = true;
    if (fn.NArgs >= 2)
        caseSensitive = !fn.Arg(1).ToBool(fn.Env);
    fn.Result->SetNumber(
        Number(pthis->sValue.LocaleCompare_CaseCheck(text.ToCStr(), text.GetLength(), caseSensitive)));
}

// slice(start, end): negative bounds count from the end; "" when end comes before start.
// @0x1428f4240
void StringProto::StringSlice(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, String);
    StringObject* pthis  = (StringObject*)fn.ThisPtr;
    int           start  = 0;
    int           length = -1;
    if (fn.NArgs >= 1)
    {
        start = (int)fn.Arg(0).ToNumber(fn.Env);
        if (start < 0)
            start += pthis->sValue.GetLength();
    }
    if (fn.NArgs >= 2)
    {
        int end = (int)fn.Arg(1).ToNumber(fn.Env);
        if (end < 0)
            end += pthis->sValue.GetLength();
        if (end < start)
        {
            fn.Result->SetString(fn.Env->GetSC()->GetBuiltin(ASBuiltin_empty_));
            return;
        }
        length = end - start;
    }
    fn.Result->SetString(StringSubstring(pthis->sValue, start, length));
}

// substr(start, length): a negative start counts from the end, a negative length gives "".
// @0x1428f4610
void StringProto::StringSubstr(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, String);
    StringObject* pthis = (StringObject*)fn.ThisPtr;
    int start  = 0;
    int length = -1;
    if (fn.NArgs >= 1)
    {
        start = (int)fn.Arg(0).ToNumber(fn.Env);
        if (start < 0)
            start += pthis->sValue.GetLength();
    }
    if (fn.NArgs >= 2)
    {
        length = (int)fn.Arg(1).ToNumber(fn.Env);
        if (length < 0)
            length = 0;
    }
    fn.Result->SetString(StringSubstring(pthis->sValue, start, length));
}

// substring(start, end): the bounds are swapped when end < start, negative ones count as 0.
// @0x1428f47b0
void StringProto::StringSubstring(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, String);
    StringObject* pthis = (StringObject*)fn.ThisPtr;
    int start  = 0;
    int length = -1;
    if (fn.NArgs >= 1)
        start = (int)fn.Arg(0).ToNumber(fn.Env);
    if (fn.NArgs >= 2)
    {
        int end = (int)fn.Arg(1).ToNumber(fn.Env);
        if (end < start)
        {
            if (start >= (int)pthis->sValue.GetLength())
            {
                fn.Result->SetString(fn.Env->GetSC()->GetBuiltin(ASBuiltin_empty_));
                return;
            }
            int t = start;
            start = end;
            end   = t;
        }
        if (start < 0)
            start = 0;
        length = end - start;
    }
    fn.Result->SetString(StringSubstring(pthis->sValue, start, length));
}

// @0x1428f4980
void StringProto::StringToLowerCase(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, String);
    StringObject* pthis = (StringObject*)fn.ThisPtr;
    ASString      result(pthis->sValue.ToLowerNode());
    fn.Result->SetString(result);
}

// @0x1428f4a20
void StringProto::StringToString(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, String);
    StringObject* pthis = (StringObject*)fn.ThisPtr;
    fn.Result->SetString(pthis->sValue);
}

// @0x1428f4aa0
void StringProto::StringToUpperCase(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, String);
    StringObject* pthis = (StringObject*)fn.ThisPtr;
    ASString      result(pthis->sValue.ToUpperNode());
    fn.Result->SetString(result);
}

// @0x1428f4b40
void StringProto::StringValueOf(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, String);
    StringObject* pthis = (StringObject*)fn.ThisPtr;
    fn.Result->SetString(pthis->sValue);
}

// String.fromCharCode(c0, c1, ...).
// @0x1428f4bc0
void StringCtorFunction::StringFromCharCode(const FnCall& fn)
{
    StringBuffer buf(Memory::pGlobalHeap);
    for (int i = 0; i < fn.NArgs; i++)
        buf.AppendChar((UInt32)fn.Arg(i).ToNumber(fn.Env));
    fn.Result->SetString(fn.Env->GetSC()->CreateString(buf.ToCStr(), buf.GetSize()));
}

// Placeholder natives of classes whose methods are not supported: they return undefined.
// @0x1428ef8b0
void GFx_KeyFuncStub(const FnCall& fn)
{
    fn.Result->SetUndefined();
}

// @0x1428f1e30
void GFx_BitmapDataFuncStub(const FnCall& fn)
{
    fn.Result->SetUndefined();
}

// @0x1428f1e50
void GFx_FuncStub(const FnCall& fn)
{
    fn.Result->SetUndefined();
}

// @0x1428f4e40
void GFx_MouseFuncStub(const FnCall& fn)
{
    fn.Result->SetUndefined();
}

// Global parseFloat(): NaN when the string does not start with a number.
// @0x1428f73b0
void GAS_GlobalParseFloat(const FnCall& fn)
{
    if (fn.NArgs < 1)
        return;
    ASString    text  = fn.Arg(0).ToString(fn.Env);
    const char* pstr  = text.ToCStr();
    char*       pend  = 0;
    Number      val   = SFstrtod(text.ToCStr(), &pend);
    if (pstr == pend)
        val = NumberUtil::NaN();
    fn.Result->SetNumber(val);
}

// Global isNaN(); true without an argument.
// @0x1428f7580
void GAS_GlobalIsNaN(const FnCall& fn)
{
    if (fn.NArgs < 1)
    {
        fn.Result->SetBool(true);
        return;
    }
    fn.Result->SetBool(NumberUtil::IsNaN(fn.Arg(0).ToNumber(fn.Env)));
}

// Global isFinite(); false without an argument.
// @0x1428f7650
void GAS_GlobalIsFinite(const FnCall& fn)
{
    if (fn.NArgs < 1)
    {
        fn.Result->SetBool(false);
        return;
    }
    Number val = fn.Arg(0).ToNumber(fn.Env);
    if (NumberUtil::IsNaN(val) || NumberUtil::IsNEGATIVE_INFINITY(val) || NumberUtil::IsPOSITIVE_INFINITY(val))
        fn.Result->SetBool(false);
    else
        fn.Result->SetBool(true);
}

// ASSetPropFlagsVisitor's scalar deleting destructor (vtable slot 0 of GAS_GlobalASSetPropFlags' visitor, no .pdata).
// free-function form of the local class's compiler-generated destructor.
// @0x1428f7be0
void* FUN_1428f7be0(void* self, unsigned flags)
{
    ((ObjectInterface::MemberVisitor*)self)->ObjectInterface::MemberVisitor::~MemberVisitor();
    if (flags & 1)
        ::operator delete(self, (size_t)0x20);
    return self;
}

// LoadVarsStringVisitor scalar deleting destructor (vtable slot 0, no .pdata), 0x18 bytes.
// free-function form of the local class's compiler-generated destructor.
// @0x14292bdc0
void* FUN_14292bdc0(void* self, unsigned flags)
{
    ((ObjectInterface::MemberVisitor*)self)->ObjectInterface::MemberVisitor::~MemberVisitor();
    if (flags & 1)
        ::operator delete(self, (size_t)0x18);
    return self;
}

// The global updateAfterEvent() does nothing.
// @0x1428f8530
void FUN_1428f8530(const FnCall&) {}

// The global clearInterval()/clearTimeout() functions.
class IntervalTimer
{
public:
    static void ClearInterval(const FnCall& fn);
    static void ClearTimeout(const FnCall& fn);

private:
    // Defined with the timer object (sfr_as2_07n); setInterval / setTimeout below forward to it.
    static void Set(const FnCall& fn, bool isTimeout);
    friend void FUN_1428fbb70(const FnCall& fn);
    friend void FUN_1428fbc40(const FnCall& fn);
};

// The global setInterval(): an interval timer.
// @0x1428fbb70
void FUN_1428fbb70(const FnCall& fn)
{
    IntervalTimer::Set(fn, false);
}

// The global setTimeout(): a one-shot timer.
// @0x1428fbc40
void FUN_1428fbc40(const FnCall& fn)
{
    IntervalTimer::Set(fn, true);
}

// @0x1428fbb80
void IntervalTimer::ClearInterval(const FnCall& fn)
{
    if (fn.NArgs < 1)
        return;
    MovieImpl* pmovie = ((DisplayObjectBase*)fn.Env->Target)->GetMovieImpl();
    Number     id     = fn.Arg(0).ToNumber(fn.Env);
    if (!NumberUtil::IsNaN(id))
        pmovie->ClearIntervalTimer(int(id));
}

// @0x1428fbc50
void IntervalTimer::ClearTimeout(const FnCall& fn)
{
    if (fn.NArgs < 1)
        return;
    MovieImpl* pmovie = ((DisplayObjectBase*)fn.Env->Target)->GetMovieImpl();
    Number     id     = fn.Arg(0).ToNumber(fn.Env);
    if (!NumberUtil::IsNaN(id))
        pmovie->ClearIntervalTimer(int(id));
}

// Day of the year at which each month ends, for common and leap years.
static const int DateMonthEnds[2][12] = {
    {31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365},
    {31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366}};

// @0x1428fc160
void DateProto::DateGetDate(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    if (pthis->LJDate < DateMonthEnds[Date_IsLeapYear(pthis->LYear)][0])
    {
        fn.Result->SetNumber(Number(pthis->LJDate + 1));
        return;
    }
    for (int m = 1; m < 12; m++)
    {
        if (pthis->LJDate < DateMonthEnds[Date_IsLeapYear(pthis->LYear)][m])
        {
            fn.Result->SetNumber(Number(pthis->LJDate + 1 - DateMonthEnds[Date_IsLeapYear(pthis->LYear)][m - 1]));
            return;
        }
    }
    fn.Result->SetNumber(-1);
}

// 1 Jan 1970 was a Thursday.
// @0x1428fc350
void DateProto::DateGetDay(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number((int(pthis->LDate / 86400000) + 4) % 7));
}

// @0x1428fc410
void DateProto::DateGetFullYear(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number(pthis->LYear));
}

// @0x1428fc490
void DateProto::DateGetHours(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number(pthis->LTime / 3600000));
}

// @0x1428fc520
void DateProto::DateGetMilliseconds(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number(pthis->LTime % 1000));
}

// @0x1428fc5c0
void DateProto::DateGetMinutes(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number((pthis->LTime % 3600000) / 60000));
}

// @0x1428fc680
void DateProto::DateGetMonth(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    for (int m = 0; m < 12; m++)
    {
        if (pthis->LJDate < DateMonthEnds[Date_IsLeapYear(pthis->LYear)][m])
        {
            fn.Result->SetNumber(Number(m));
            return;
        }
    }
    fn.Result->SetNumber(-1);
}

// @0x1428fc7e0
void DateProto::DateGetSeconds(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number((pthis->LTime % 60000) / 1000));
}

// @0x1428fc8a0
void DateProto::DateGetTime(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number(pthis->Date));
}

// Minutes UTC is ahead of local time.
// @0x1428fc920
void DateProto::DateGetTimezoneOffset(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number(-pthis->LocalOffset / 60000));
}

// @0x1428fc9b0
void DateProto::DateGetYear(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number(pthis->LYear - 1900));
}

// @0x1428fca40
void DateProto::DateSetDate(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    if (fn.NArgs < 1)
        return;
    int day = (int)fn.Arg(0).ToNumber(fn.Env);
    for (int m = 0; m < 12; m++)
    {
        if (pthis->LJDate < DateMonthEnds[Date_IsLeapYear(pthis->LYear)][m])
        {
            int delta = day - (pthis->LJDate - (m ? DateMonthEnds[IsLeapYear(pthis->LYear)][m - 1] : 0)) - 1;
            pthis->LJDate += delta;
            pthis->LDate += SInt64(delta) * SInt64(86400000);
            pthis->UpdateGMT();
            return;
        }
    }
}

// @0x1428fcbf0
void DateProto::DateSetFullYear(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    if (fn.NArgs < 1)
        return;
    int year = (int)fn.Arg(0).ToNumber(fn.Env);
    if (pthis->LJDate >= 60)
        pthis->LJDate += IsLeapYear(year) - IsLeapYear(pthis->LYear);
    pthis->LDate = SInt64(pthis->LTime) + SInt64(Date_StartOfYear(year) + pthis->LJDate) * SInt64(86400000);
    pthis->LYear = year;
    pthis->UpdateGMT();
}

// @0x1428fcd60
void DateProto::DateSetHours(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    if (fn.NArgs < 1)
        return;
    int hours = (int)fn.Arg(0).ToNumber(fn.Env);
    int delta = (hours - pthis->LTime / 3600000) * 3600000;
    pthis->LDate += delta;
    pthis->LTime += delta;
    pthis->UpdateGMT();
}

// @0x1428fce60
void DateProto::DateSetMilliseconds(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    if (fn.NArgs < 1)
        return;
    int ms    = (int)fn.Arg(0).ToNumber(fn.Env);
    int delta = ms - pthis->LTime % 1000;
    pthis->LDate += delta;
    pthis->LTime += delta;
    pthis->UpdateGMT();
}

// @0x1428fcf60
void DateProto::DateSetMinutes(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    if (fn.NArgs < 1)
        return;
    int minutes = (int)fn.Arg(0).ToNumber(fn.Env);
    int delta   = (minutes - (pthis->LTime % 3600000) / 60000) * 60000;
    pthis->LDate += delta;
    pthis->LTime += delta;
    pthis->UpdateGMT();
}

// Keeps the day of the month, clamped to the length of the new month.
// @0x1428fd070
void DateProto::DateSetMonth(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    if (fn.NArgs < 1)
        return;
    int month = (int)fn.Arg(0).ToNumber(fn.Env);
    DateGetDate(fn);
    int day        = (int)fn.Result->ToNumber(fn.Env);
    int oldDay     = pthis->LJDate;
    int monthStart = 0;
    if (month > 0)
        monthStart = DateMonthEnds[IsLeapYear(pthis->LYear)][month - 1];
    int monthLength = DateMonthEnds[IsLeapYear(pthis->LYear)][month] - monthStart;
    if (day > monthLength)
        day = monthLength;
    pthis->LJDate = monthStart + day - 1;
    pthis->LDate += SInt64(pthis->LJDate - oldDay) * SInt64(86400000);
    fn.Result->SetUndefined();
}

// @0x1428fd230
void DateProto::DateSetSeconds(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    if (fn.NArgs < 1)
        return;
    int seconds = (int)fn.Arg(0).ToNumber(fn.Env);
    int delta   = (seconds - (pthis->LTime % 60000) / 1000) * 1000;
    pthis->LDate += delta;
    pthis->LTime += delta;
    pthis->UpdateGMT();
}

// @0x1428fd340
void DateProto::DateSetTime(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    if (fn.NArgs < 1)
        return;
    pthis->SetDate((SInt64)fn.Arg(0).ToNumber(fn.Env));
}

// Two digit years count from 1900.
// @0x1428fd400
void DateProto::DateSetYear(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    if (fn.NArgs < 1)
        return;
    int year = (int)fn.Arg(0).ToNumber(fn.Env);
    if (year < 100 && year >= 0)
        year += 1900;
    if (pthis->LJDate >= 60)
        pthis->LJDate += IsLeapYear(year) - IsLeapYear(pthis->LYear);
    pthis->LDate = SInt64(pthis->LTime) + SInt64(Date_StartOfYear(year) + pthis->LJDate) * SInt64(86400000);
    pthis->LYear = year;
    pthis->UpdateGMT();
}

// @0x1428fd580
void DateProto::DateGetUTCDate(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    if (pthis->JDate < DateMonthEnds[Date_IsLeapYear(pthis->Year)][0])
    {
        fn.Result->SetNumber(Number(pthis->JDate + 1));
        return;
    }
    for (int m = 1; m < 12; m++)
    {
        if (pthis->JDate < DateMonthEnds[Date_IsLeapYear(pthis->Year)][m])
        {
            fn.Result->SetNumber(Number(pthis->JDate + 1 - DateMonthEnds[Date_IsLeapYear(pthis->Year)][m - 1]));
            return;
        }
    }
    fn.Result->SetNumber(-1);
}

// @0x1428fd770
void DateProto::DateGetUTCDay(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number((int(pthis->Date / 86400000) + 4) % 7));
}

// @0x1428fd830
void DateProto::DateGetUTCFullYear(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number(pthis->Year));
}

// @0x1428fd8b0
void DateProto::DateGetUTCHours(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number(pthis->Time / 3600000));
}

// @0x1428fd940
void DateProto::DateGetUTCMilliseconds(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number(pthis->Time % 1000));
}

// @0x1428fd9e0
void DateProto::DateGetUTCMinutes(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    fn.Result->SetNumber(Number((pthis->Time % 3600000) / 60000));
}

// @0x1428fdaa0
void DateProto::DateGetUTCMonth(const FnCall& fn)
{
    MS2_AS2_CHECK_THIS(fn, Date);
    DateObject* pthis = (DateObject*)fn.ThisPtr;
    for (int m = 0; m < 12; m++)
    {
        if (pthis->JDate < DateMonthEnds[Date_IsLeapYear(pthis->Year)][m])
        {
            fn.Result->SetNumber(Number(m));
            return;
        }
    }
    fn.Result->SetNumber(-1);
}

// ---- Matrix helper ----

// The out-of-line copy of Matrix2x4::SetInverse the Matrix natives call.
// @0x142446cb0
void Matrix2F_SetInverse(Render::Matrix2F* m, const Render::Matrix2F& src)
{
    float det = src.M[0][0] * src.M[1][1] - src.M[0][1] * src.M[1][0];
    if (det == 0)
    {
        m->SetIdentity();
        m->M[0][3] = -src.M[0][3];
        m->M[1][3] = -src.M[1][3];
    }
    else
    {
        float inv = 1 / det;
        m->M[0][0] = src.M[1][1] * inv;
        m->M[1][1] = src.M[0][0] * inv;
        m->M[0][1] = -src.M[0][1] * inv;
        m->M[1][0] = -src.M[1][0] * inv;
        m->M[0][3] = -(m->M[0][0] * src.M[0][3] + m->M[0][1] * src.M[1][3]);
        m->M[1][3] = -(m->M[1][0] * src.M[0][3] + m->M[1][1] * src.M[1][3]);
    }
}

}}} // namespace Scaleform::GFx::AS2

namespace Scaleform { namespace GFx {

// A second copy of RefCountImpl's scalar deleting destructor (the RefCountImplCore dtor, then the CRT's sized delete).
// No vftable or code in the exe points at it; the live copy is 0x14243fa00 (sfr_as3_06), slot 0 of 0x1431496d0.
// @0x1423dbe60
void* FUN_1423dbe60(RefCountImplCore* object, unsigned flags)
{
    object->RefCountImplCore::~RefCountImplCore();
    if (flags & 1)
        ::operator delete(object, 0x10);
    return object;
}

// ---- AS3Support tag allocation ----

// @0x1423dbf30
PlaceObject2Tag* AS3Support::AllocPlaceObject2Tag(LoadProcess* p, UPInt dataSz, UInt8 swfVer)
{
    return p->AllocTag<PlaceObject2Tag>(dataSz);
}

// @0x1423dbf90
PlaceObject3Tag* AS3Support::AllocPlaceObject3Tag(LoadProcess* p, UPInt dataSz)
{
    return p->AllocTag<PlaceObject3Tag>(dataSz);
}

// @0x1423dbff0
RemoveObject2Tag* AS3Support::AllocRemoveObject2Tag(LoadProcess* p)
{
    return p->AllocTag<RemoveObject2Tag>();
}

// @0x1423dc050
RemoveObjectTag* AS3Support::AllocRemoveObjectTag(LoadProcess* p)
{
    return p->AllocTag<RemoveObjectTag>();
}


// @0x14252b580
void DisplayObjectBase::SetVisible(bool visible)
{
    SetVisibleFlag(visible);
    SetDirtyFlag();
}
}} // namespace Scaleform::GFx
// MS2-PIN: ??_7LocalInvokeCallback@?6??BroadcastMessage@AsBroadcasterProto@AS2@GFx@Scaleform@@SAXAEBVFnCall@345@@Z@6B@ 0x143221850
// MS2-PIN: ??_7LoadVarsStringVisitor@AS2@GFx@Scaleform@@6B@ 0x1432223c8
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {
    __forceinline InteractiveObject::InteractiveObject(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_display::DisplayObject(t)
    {
    }
    __forceinline DisplayObjectContainer::DisplayObjectContainer(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_display::InteractiveObject(t, Instances::fl::InlineCtor())
    {
    }
    __forceinline Sprite::Sprite(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_display::DisplayObjectContainer(t, Instances::fl::InlineCtor())
    {
    }
    __forceinline MovieClip::MovieClip(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_display::Sprite(t, Instances::fl::InlineCtor())
    {
    }
    __forceinline Loader::Loader(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_display::DisplayObjectContainer(t, Instances::fl::InlineCtor())
    {
    }
    __forceinline SimpleButton::SimpleButton(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_display::InteractiveObject(t, Instances::fl::InlineCtor())
    {
    }
    __forceinline Stage::Stage(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_display::DisplayObjectContainer(t, Instances::fl::InlineCtor())
    {
    }
    __forceinline AVM1Movie::AVM1Movie(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_display::DisplayObject(t)
    {
    }
    __forceinline Bitmap::Bitmap(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_display::DisplayObject(t)
        , PixelSnapping(0)
        , Smoothing(true)
    {
    }
    __forceinline BitmapData::BitmapData(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl::Object(t)
        , Width(0)
        , Height(0)
        , Transparent(true)
        , Unk59(false)
    {
    }
    __forceinline FrameLabel::FrameLabel(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl::Object(t)
        , FrameNumber(0xffffffff)
        , FrameName(GetVM().GetStringManager().CreateEmptyString())
    {
    }
    __forceinline Graphics::Graphics(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl::Object(t)
        , pDispObj(NULL)
    {
    }
    __forceinline LoaderInfo::LoaderInfo(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_events::EventDispatcher(t)
    {
        BytesLoaded = 0;
        BytesTotal = 0;
    }
    __forceinline MorphShape::MorphShape(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_display::DisplayObject(t)
    {
    }
    __forceinline Scene::Scene(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl::Object(t)
        , SceneInfo(NULL)
    {
    }
    __forceinline Shape::Shape(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_display::DisplayObject(t)
    {
    }
}}}}}
// ---- fl_display instance makers: a new instance of the traits' class ----
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_display {
// @0x142444c40
Pickable<AVM1Movie::InstanceType> AVM1Movie::MakeInstance(AVM1Movie& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142444cb0
Pickable<Bitmap::InstanceType> Bitmap::MakeInstance(Bitmap& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142444d30
Pickable<BitmapData::InstanceType> BitmapData::MakeInstance(BitmapData& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142444db0
Pickable<DisplayObject::InstanceType> DisplayObject::MakeInstance(DisplayObject& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t));
}
// @0x142444e00
Pickable<DisplayObjectContainer::InstanceType> DisplayObjectContainer::MakeInstance(DisplayObjectContainer& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142444e80
Pickable<FrameLabel::InstanceType> FrameLabel::MakeInstance(FrameLabel& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142444f10
Pickable<Graphics::InstanceType> Graphics::MakeInstance(Graphics& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142444f90
Pickable<InteractiveObject::InstanceType> InteractiveObject::MakeInstance(InteractiveObject& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142445010
Pickable<Loader::InstanceType> Loader::MakeInstance(Loader& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142445090
Pickable<LoaderInfo::InstanceType> LoaderInfo::MakeInstance(LoaderInfo& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142445110
Pickable<MorphShape::InstanceType> MorphShape::MakeInstance(MorphShape& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142445180
Pickable<MovieClip::InstanceType> MovieClip::MakeInstance(MovieClip& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142445200
Pickable<Scene::InstanceType> Scene::MakeInstance(Scene& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142445280
Pickable<Shape::InstanceType> Shape::MakeInstance(Shape& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142445300
Pickable<SimpleButton::InstanceType> SimpleButton::MakeInstance(SimpleButton& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142445380
Pickable<Sprite::InstanceType> Sprite::MakeInstance(Sprite& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x142445400
Pickable<Stage::InstanceType> Stage::MakeInstance(Stage& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
}}}}} // namespace Scaleform::GFx::AS3::InstanceTraits::fl_display

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_text {
    __forceinline CSMSettings::CSMSettings(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl::Object(t), fontSize(0), insideCutoff(0), outsideCutoff(0)
    {
    }
    __forceinline Font::Font(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl::Object(t)
        , fontName(t.GetVM().GetStringManager().CreateEmptyString())
        , fontStyle(t.GetVM().GetStringManager().CreateEmptyString())
        , fontType(t.GetVM().GetStringManager().CreateEmptyString())
    {
    }
    __forceinline StyleSheet::StyleSheet(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_events::EventDispatcher(t)
    {
    }
    __forceinline TextField::TextField(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl_display::InteractiveObject(t)
    {
    }
    __forceinline TextLineMetrics::TextLineMetrics(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl::Object(t), ascent(0), descent(0), height(0), leading(0), width(0), x(0)
    {
    }
    __forceinline TextSnapshot::TextSnapshot(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Instances::fl::Object(t)
    {
    }
}}}}}
// ---- fl_text instance makers ----
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_text {
// @0x1424ad0b0
Pickable<CSMSettings::InstanceType> CSMSettings::MakeInstance(CSMSettings& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x1424ad130
Pickable<Font::InstanceType> Font::MakeInstance(Font& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x1424ad200
Pickable<StaticText::InstanceType> StaticText::MakeInstance(StaticText& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t));
}
// @0x1424ad270
Pickable<StyleSheet::InstanceType> StyleSheet::MakeInstance(StyleSheet& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x1424ad300
Pickable<TextField::InstanceType> TextField::MakeInstance(TextField& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x1424ad370
Pickable<TextFormat::InstanceType> TextFormat::MakeInstance(TextFormat& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t));
}
// @0x1424ad3c0
Pickable<TextLineMetrics::InstanceType> TextLineMetrics::MakeInstance(TextLineMetrics& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x1424ad450
Pickable<TextSnapshot::InstanceType> TextSnapshot::MakeInstance(TextSnapshot& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
}}}}} // namespace Scaleform::GFx::AS3::InstanceTraits::fl_text

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {
    __forceinline GamePadAnalogEvent::GamePadAnalogEvent(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Event(t)
    {
    }
    __forceinline IMECandidateListStyle::IMECandidateListStyle(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Object(t)
        , textColor(-1), selectedTextColor(-1), fontSize(-1), backgroundColor(-1), selectedBackgroundColor(-1)
        , indexBackgroundColor(-1), selectedIndexBackgroundColor(-1), readingWindowTextColor(-1)
        , readingWindowBackgroundColor(-1), readingWindowFontSize(-1)
    {
    }
    __forceinline IMEEventEx::IMEEventEx(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Event(t)
        , message(GetVM().GetStringManager().CreateEmptyString())
    {
    }
    __forceinline KeyboardEventEx::KeyboardEventEx(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : KeyboardEvent(t)
        , controllerIdx(0)
    {
    }
    __forceinline MouseCursorEvent::MouseCursorEvent(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : Event(t)
        , cursor(GetVM().GetStringManager().CreateEmptyString())
    {
        Bubbles = false;
        Cancelable = true;
        mouseIdx = 0;
    }
    __forceinline MouseEventEx::MouseEventEx(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : MouseEvent(t)
        , mouseIdx(0), buttonIdx(0), nestingIdx(0)
    {
    }
    __forceinline TextEventEx::TextEventEx(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : TextEvent(t)
        , controllerIdx(0), buttonIdx(0)
    {
    }
}}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {
    __forceinline FocusEventEx::FocusEventEx(InstanceTraits::Traits& t, Instances::fl::InlineCtor)
        : FocusEvent(t)
        , controllerIdx(0)
    {
    }
}}}}}
// ---- fl_gfx instance makers ----
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_gfx {
// @0x1424c9270
Pickable<FocusEventEx::InstanceType> FocusEventEx::MakeInstance(FocusEventEx& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x1424c92f0
Pickable<GamePadAnalogEvent::InstanceType> GamePadAnalogEvent::MakeInstance(GamePadAnalogEvent& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x1424c9360
Pickable<IMECandidateListStyle::InstanceType> IMECandidateListStyle::MakeInstance(IMECandidateListStyle& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x1424c9400
Pickable<IMEEventEx::InstanceType> IMEEventEx::MakeInstance(IMEEventEx& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x1424c9490
Pickable<KeyboardEventEx::InstanceType> KeyboardEventEx::MakeInstance(KeyboardEventEx& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x1424c9510
Pickable<MouseCursorEvent::InstanceType> MouseCursorEvent::MakeInstance(MouseCursorEvent& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x1424c95b0
Pickable<MouseEventEx::InstanceType> MouseEventEx::MakeInstance(MouseEventEx& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
// @0x1424c9630
Pickable<TextEventEx::InstanceType> TextEventEx::MakeInstance(TextEventEx& t)
{
    return Pickable<InstanceType>(new(t.Alloc()) InstanceType(t, Instances::fl::InlineCtor()));
}
}}}}} // namespace Scaleform::GFx::AS3::InstanceTraits::fl_gfx

// ---- LogBase instances ----
namespace Scaleform { namespace GFx {
// @0x1424ad030
template void LogBase<LogState>::LogScriptWarning(const char* pfmt, ...) const;
// @0x1424c91f0
template void LogBase<DisplayObjectBase>::LogScriptWarning(const char* pfmt, ...) const;
}} // namespace Scaleform::GFx

// ---- AS3 collectable refcount ----
namespace Scaleform { namespace GFx { namespace AS3 {

// The last reference is gone: finalize and delete, or park the object in the collector for a cycle check.
// An object still linked into the collector's work list (a collection is running) is only marked DelayedRelease,
// finalizer or not: Collect frees it itself.
// MS2-FUNCTIONAL tail merging differs (the exe gives the non-root RemoveFromList its own copy of the delete tail and
// shares the root one with RootIndex = ~0u; cl joins ours the other way); the Roots.Resize branch is laid out inline
// @0x1423dfa20
template<int Stat>
void RefCountBaseGC<Stat>::ReleaseInternal() const
{
    if (IsRefCntZero())
    {
        if (HasFinalize())
            const_cast<RefCountBaseGC*>(this)->Finalize_GC();
        if (IsInList())
        {
            RefCount |= Flag_DelayedRelease;
            return;
        }
        RefCount &= ~(Mask_State << Shift_State);
        if (!IsInRootList())
        {
            if (IsInList())
                RemoveFromList();
        }
        else
        {
            if (!IsInList())
            {
                pRCC->RemoveFromRoots(this);
                RefCount &= ~Flag_InRootList;
                if (!IsInList())
                    RootIndex = ~0u;
            }
            else
                RemoveFromList();
        }
        delete const_cast<RefCountBaseGC*>(this);
    }
    else if (GetState() != 3)
    {
        SetState(3);
        if (!IsInList() && !IsInRootList())
            pRCC->AddRoot(this);
    }
}
template void RefCountBaseGC<StatMV_ActionScript_Mem>::ReleaseInternal() const;

// @0x1423dfba0
// noinline: ReleaseChildCall calls it in the exe.
template<int Stat>
__declspec(noinline) void RefCountCollector<Stat>::RemoveRoot(const BaseType* p)
{
    if (!p->IsInRootList() || p->IsInList())
        return;
    UInt32 idx = p->RootIndex;
    if ((UPInt)(idx + 1) != Roots.GetSize())
    {
        Roots[idx] = (const BaseType*)((FirstFreeRootIndex << 1) | 1);
        FirstFreeRootIndex = idx;
    }
    else
        Roots.Resize(idx);
    p->RefCount &= ~BaseType::Flag_InRootList;
    if (!p->IsInList())
        p->RootIndex = ~0u;
}

// MS2-FUNCTIONAL register allocation only (the exe keeps prcc in rbx and pchild in rdi; ours swaps them)
// @0x1423df980
template<int Stat>
void RefCountCollector<Stat>::ReleaseChildCall(RefCountCollector* prcc, const BaseType** pchild)
{
    const BaseType* child = *pchild;
    --child->RefCount;
    if (child->IsRefCntZero())
    {
        prcc->RemoveRoot(*pchild);
        (*pchild)->RefCount |= BaseType::Flag_DelayedRelease;
        if (!(*pchild)->IsInList())
            prcc->AddToList(*pchild);
    }
    else
        (*pchild)->ReleaseInternal();
}
template void RefCountCollector<StatMV_ActionScript_Mem>::RemoveRoot(const BaseType* p);
template void RefCountCollector<StatMV_ActionScript_Mem>::ReleaseChildCall(RefCountCollector* prcc, const BaseType** pchild);

}}} // namespace Scaleform::GFx::AS3

// ---- AS3 class traits factory ----
// The exe inlines the three Math-chain ctors (defined out of line in sfr_as3_01c) into MakeClassTraits.
// These are tagged member-template copies of the SDK bodies (Tag = Instances::fl::InlineCtor), so cl expands
// them here and never emits a second definition of the owner's ctors.
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { namespace fl {
template<class Tag> __forceinline Object::Object(VM& vm, const ClassInfo& ci, Tag) : CTraits(vm, ci) { SetMemSize(sizeof(Instances::fl::Object)); }
}}
namespace Classes { namespace fl {
template<class Tag> __forceinline Math::Math(ClassTraits::Traits& t, Tag) : Class(t), LN10(2.302585092994046), E(2.718281828459045), LN2(0.6931471805599453), LOG10E(0.4342944819032518), LOG2E(1.4426950408889634), PI(3.141592653589793), SQRT1_2(0.7071067811865476), SQRT2(1.4142135623730951) {}
}}
namespace ClassTraits { namespace fl {
template<class Tag> __forceinline Math::Math(VM& vm, Tag)
    : Traits(vm, AS3::fl::MathCI)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    InstanceTraits::Traits* it = new(mh) InstanceTraits::fl::Object(vm, AS3::fl::MathCI, Tag());
    SetInstanceTraits(Pickable<InstanceTraits::Traits>(it));
    it->SetConstructor(Pickable<Class>(new(mh) Classes::fl::Math(*this, Tag())));
}
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl {
// @0x1423e0090
Pickable<Traits> Math::MakeClassTraits(VM& vm)
{
    return Pickable<Traits>(new(vm.GetMemoryHeap()) Math(vm, Instances::fl::InlineCtor()));
}
}}}}} // namespace Scaleform::GFx::AS3::ClassTraits::fl

// ---- AS3 display instance set-up ----
// MovieRoot::AddScriptableMovieClip.
// MovieRoot derives from ASMovieRootBase at offset 0; this unit only sees the as3_support.h stub.
void FUN_1424e9380(Scaleform::GFx::ASMovieRootBase* proot, Scaleform::GFx::DisplayObject* pcont);
// MovieDefImpl::GetCharacterCreateInfo(rid) with its hidden return slot spelled out (as in sfr_as3_06).
typedef Scaleform::GFx::CharacterCreateInfo* (Scaleform::GFx::MovieDefImpl::*MS2_GetCreateInfoFn)(
    Scaleform::GFx::CharacterCreateInfo* pret, const Scaleform::GFx::ResourceId* prid);
// AvmDisplayObj::AssignAS3Obj (sfr_as3_17's Sfr33SetValueDropObject).
namespace Scaleform { namespace GFx { namespace AS3 { void Sfr33SetValueDropObject(UByte* self, void* value); }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {
// A script-created shape gets its stage object right away. The SDK calls Shape::CreateStageObject() qualified, and
// the exe inlines its body (sfr_as3_06 0x142441da0), written out here.
// @0x1424447c0
void Shape::InitInstance(bool extCall)
{
    if (!extCall)
    {
        if (!pDispObj)
        {
            ASMovieRootBase* proot = *reinterpret_cast<ASMovieRootBase**>(reinterpret_cast<UByte*>(&GetVM()) + 0x2d8);
            CharacterCreateInfo ccinfo;
            {
                ResourceId emptyShapeId(0x10004);
                (proot->GetMovieImpl()->pMainMovieDef->*reinterpret_cast<MS2_GetCreateInfoFn>(&MovieDefImpl::GetCharacterCreateInfo))(&ccinfo, &emptyShapeId);
            }
            DisplayObjectBase* pch = proot->pASSupport->CreateCharacterInstance(proot->GetMovieImpl(), ccinfo, NULL,
                                                                                 ResourceId(0x10001), CharacterDef::Shape);
            GFx::DisplayObject* pdisp = static_cast<GFx::DisplayObject*>(pch);
            GFx::DisplayObject*& raw = pDispObj.GetRawRef();
            if (raw)
                raw->Release();
            raw = pdisp;
            Sfr33SetValueDropObject((UByte*)(!pdisp ? NULL : ToAvmDisplayObj(pdisp)), this);
        }
    }
}
// The movie whose library an AS3 object's class came from.
}}}}}
Scaleform::GFx::MovieDefImpl* FUN_14250d8f0(Scaleform::GFx::AS3::VM& vm, const Scaleform::GFx::AS3::Instances::fl::Object* pobj);
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {
// sfr_as3_06: the class's exported library symbol.
bool FindLibrarySymbol(const DisplayObject* pobj, CharacterCreateInfo* pinfo, MovieDefImpl* pdefImpl);
// As Shape: the exe inlines SimpleButton::CreateStageObject (sfr_as3_06 0x142441e60).
// @0x142444890
void SimpleButton::InitInstance(bool extCall)
{
    if (!extCall)
    {
        if (!pDispObj)
        {
            ASMovieRootBase* proot = *reinterpret_cast<ASMovieRootBase**>(reinterpret_cast<UByte*>(&GetVM()) + 0x2d8);
            MovieDefImpl* pdefImpl = FUN_14250d8f0(GetVM(), this);
            if (pdefImpl)
            {
                // the SDK's ctor zeroes all three, then pCharDef again
                CharacterCreateInfo ccinfo;
                ccinfo.pCharDef = NULL;
                ccinfo.pBindDefImpl = NULL;
                ccinfo.pResource = NULL;
                ccinfo.pCharDef = NULL;
                FindLibrarySymbol(this, &ccinfo, pdefImpl);
                if (!ccinfo.pCharDef)
                {
                    ResourceId emptyButtonId(0x10003);
                    CharacterCreateInfo def;
                    ccinfo = *(pdefImpl->*reinterpret_cast<MS2_GetCreateInfoFn>(&MovieDefImpl::GetCharacterCreateInfo))(&def, &emptyButtonId);
                    const UByte* pvm = reinterpret_cast<const UByte*>(&GetVM());
                    UPInt n = *reinterpret_cast<const UPInt*>(pvm + 0x78) - 1;
                    const UByte* ppage = (*reinterpret_cast<UByte* const* const*>(pvm + 0x90))[n >> 6];
                    const UByte* pframe = ppage + (n & 0x3f) * 0xa8;
                    const UByte* pfile = *reinterpret_cast<UByte* const*>(*reinterpret_cast<UByte* const*>(pframe + 0x28) + 0x28);
                    ccinfo.pBindDefImpl = *reinterpret_cast<MovieDefImpl* const*>(pfile + 0x188);
                }
                DisplayObjectBase* pch = proot->pASSupport->CreateCharacterInstance(proot->GetMovieImpl(), ccinfo, NULL,
                                                                                     ResourceId(ResourceId::InvalidId), CharacterDef::Button);
                GFx::DisplayObject* pdisp = static_cast<GFx::DisplayObject*>(pch);
                GFx::DisplayObject*& raw = pDispObj.GetRawRef();
                if (raw)
                    raw->Release();
                raw = pdisp;
                Sfr33SetValueDropObject((UByte*)(!pdisp ? NULL : ToAvmDisplayObj(pdisp)), this);
                static_cast<GFx::Button*>(pDispObj.GetPtr())->CreateCharacters();
            }
        }
    }
}
// A script-created sprite also registers as scriptable; a movie clip always marks its display object.
}}}}}
// MovieRoot::FindLibrarySymbolInAllABCs.
bool FUN_142501a80(Scaleform::GFx::ASMovieRootBase* proot, const Scaleform::GFx::AS3::Instances::fl::Object* pobj,
                   Scaleform::GFx::CharacterCreateInfo* pinfo);
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {
// The exe inlines Sprite::CreateStageObject here too (sfr_as3_06 0x142441ff0).
// @0x142444a00
void Sprite::InitInstance(bool extCall)
{
    if (!extCall)
    {
        if (!pDispObj)
        {
            ASMovieRootBase* proot = *reinterpret_cast<ASMovieRootBase**>(reinterpret_cast<UByte*>(&GetVM()) + 0x2d8);
            MovieDefImpl* pdefImpl = FUN_14250d8f0(GetVM(), this);
            if (pdefImpl)
            {
                CharacterCreateInfo ccinfo;
                ccinfo.pCharDef = NULL;
                ccinfo.pBindDefImpl = NULL;
                ccinfo.pResource = NULL;
                ccinfo.pCharDef = NULL;
                FindLibrarySymbol(this, &ccinfo, pdefImpl);
                if (!ccinfo.pCharDef && !FUN_142501a80(proot, this, &ccinfo))
                {
                    ResourceId emptySpriteId(0x10001);
                    CharacterCreateInfo def;
                    ccinfo = *(pdefImpl->*reinterpret_cast<MS2_GetCreateInfoFn>(&MovieDefImpl::GetCharacterCreateInfo))(&def, &emptySpriteId);
                    const UByte* pvm = reinterpret_cast<const UByte*>(&GetVM());
                    UPInt size = *reinterpret_cast<const UPInt*>(pvm + 0x78);
                    if (size != 0)
                    {
                        UPInt n = size - 1;
                        const UByte* ppage = (*reinterpret_cast<UByte* const* const*>(pvm + 0x90))[n >> 6];
                        const UByte* pframe = ppage + (n & 0x3f) * 0xa8;
                        const UByte* pfile = *reinterpret_cast<UByte* const*>(*reinterpret_cast<UByte* const*>(pframe + 0x28) + 0x28);
                        ccinfo.pBindDefImpl = *reinterpret_cast<MovieDefImpl* const*>(pfile + 0x188);
                    }
                    else
                        ccinfo.pBindDefImpl = pdefImpl;
                }
                DisplayObjectBase* pch = proot->pASSupport->CreateCharacterInstance(proot->GetMovieImpl(), ccinfo, NULL,
                                                                                     ResourceId(ResourceId::InvalidId), CharacterDef::Sprite);
                GFx::DisplayObject* pdisp = static_cast<GFx::DisplayObject*>(pch);
                GFx::DisplayObject*& raw = pDispObj.GetRawRef();
                if (raw)
                    raw->Release();
                raw = pdisp;
                Sfr33SetValueDropObject((UByte*)(!pdisp ? NULL : ToAvmDisplayObj(pdisp)), this);
            }
        }
        GFx::DisplayObject* pspr = pDispObj;
        MovieRoot* as3root = ToAvmDisplayObj(pspr)->GetAS3Root();
        FUN_1424e9380(reinterpret_cast<GFx::ASMovieRootBase*>(as3root), pspr);
    }
    if (IsMovieClip())
        pDispObj->GFx::DisplayObjectBase::Flags |= GFx::DisplayObjectBase::Mask_MovieClip;
}
// @0x142444be0
bool MovieClip::IsMovieClip() const
{
    return true;
}
// @0x142444bf0
bool Sprite::IsMovieClip() const
{
    return false;
}
}}}}} // namespace Scaleform::GFx::AS3::Instances::fl_display

// The out-of-line NumberUtil::IsNaN that the unity build's AS2 call sites call.
namespace Scaleform { namespace GFx { namespace AS2 {
// @0x142444c00
bool NumberUtil_IsNaN(Double v)
{
    return NumberUtil::IsNaN(v);
}
}}} // namespace Scaleform::GFx::AS2

// ---- collector root buffer: out-of-line page buffer copies ----
namespace Scaleform {
typedef const GFx::AS3::ASRefCountBaseType* GCRootPtr;
typedef ArrayPagedBase<GCRootPtr, 10, 5, AllocatorPagedLH_POD<GCRootPtr, Stat_Default_Mem> > GCRootBase;
// @0x1423dfc30
template void GCRootBase::Resize(UPInt newSize);
// @0x1423df8a0
template bool GCRootBase::PushBackSafe(const GCRootBase::ValueType& val);
} // namespace Scaleform

// ---- Matrix2x4 out-of-line copies ----
namespace Scaleform { namespace Render {

// p mapped through the inverse of this matrix (the body is in render_matrix2x4.h).
// @0x1424471c0
template void Matrix2x4<float>::TransformByInverse(Point<float>*, const Point<float>&) const;
// @0x142447090
template Point<float> Matrix2x4<float>::TransformByInverse(const Point<float>&) const;
// @0x1424eb700
template Matrix2x4<float>& Matrix2x4<float>::AppendScaling(float, float);

}} // namespace Scaleform::Render

// ---- AS3 VM string conversion ----
namespace Scaleform { namespace GFx { namespace AS3 {

// A class without type parameters is its own application.
// @0x1424eb770
Class& Class::ApplyTypeArgs(unsigned, const Value*)
{
    return *this;
}

// The value converted to a string (the empty string when it cannot be).
// @0x1424ed770
ASString VM::AsString(const Value& v)
{
    ASString result = GetStringManager().CreateEmptyString();
    v.Convert2String(result);
    return result;
}

}}} // namespace Scaleform::GFx::AS3

// MS2-PIN: ??_7FnCall@AS2@GFx@Scaleform@@6B@ 0x1431b5018
// MS2-PIN: ?LogScriptWarning@?$LogBase@VDisplayObjectBase@GFx@Scaleform@@@GFx@Scaleform@@QEBAXPEBDZZ 0x1424c91f0
// MS2-PIN: ??_7?$LogBase@VFnCall@AS2@GFx@Scaleform@@@GFx@Scaleform@@6B@ 0x1431b4de0
// MS2-PIN: ??_7InvokeCallback@AsBroadcaster@AS2@GFx@Scaleform@@6B@ 0x14321bdb8
// MS2-PIN: ??_7MemberVisitor@ObjectInterface@AS2@GFx@Scaleform@@6B@ 0x143215400
// MS2-PIN: ??_7ExecuteTag@GFx@Scaleform@@6B@ 0x14313ba68
// MS2-PIN: ??_7PlaceObject2Tag@GFx@Scaleform@@6B@ 0x14313bb00
// MS2-PIN: ??_7PlaceObject3Tag@GFx@Scaleform@@6B@ 0x14313bb60
// MS2-PIN: ??_7RemoveObject2Tag@GFx@Scaleform@@6B@ 0x14313bbc0
// MS2-PIN: ??_7RemoveObjectTag@GFx@Scaleform@@6B@ 0x14313bc10
// MS2-PIN: ??_7StaticText@fl_text@Instances@AS3@GFx@Scaleform@@6B@ 0x14316a510
// MS2-PIN: ?TransformByInverse@?$Matrix2x4@M@Render@Scaleform@@QEBA?AV?$Point@M@23@AEBV423@@Z 0x142447090
// MS2-PIN: ??_7ASSetPropFlagsVisitor@AS2@GFx@Scaleform@@6B@ 0x143214fb8
// MS2-PIN: ?Resize@?$ArrayPagedBase@PEBV?$RefCountBaseGC@$0BED@@AS3@GFx@Scaleform@@$09$04U?$AllocatorPagedLH_POD@PEBV?$RefCountBaseGC@$0BED@@AS3@GFx@Scaleform@@$01@4@@Scaleform@@QEAAX_K@Z 0x1423dfc30
// MS2-PIN: ?PushBackSafe@?$ArrayPagedBase@PEBV?$RefCountBaseGC@$0BED@@AS3@GFx@Scaleform@@$09$04U?$AllocatorPagedLH_POD@PEBV?$RefCountBaseGC@$0BED@@AS3@GFx@Scaleform@@$01@4@@Scaleform@@QEAA_NAEBQEBV?$RefCountBaseGC@$0BED@@AS3@GFx@2@@Z 0x1423df8a0
// MS2-PIN: ?allocatePageSafe@?$ArrayPagedBase@PEBV?$RefCountBaseGC@$0BED@@AS3@GFx@Scaleform@@$09$04U?$AllocatorPagedLH_POD@PEBV?$RefCountBaseGC@$0BED@@AS3@GFx@Scaleform@@$01@4@@Scaleform@@AEAA_N_K@Z 0x1423dfe30
// vftables emitted by the InlineCtor copies of the AS3 instance ctors
// MS2-PIN: ??_7StyleManagerBase@Text@Render@Scaleform@@6B@ 0x14316a718
// MS2-PIN: ??_7AVM1Movie@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x143149e60
// MS2-PIN: ??_7Bitmap@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314a2b8
// MS2-PIN: ??_7BitmapData@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314a0a8
// MS2-PIN: ??_7InteractiveObject@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314a4b8
// MS2-PIN: ??_7DisplayObjectContainer@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314b038
// MS2-PIN: ??_7FrameLabel@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314bdf0
// MS2-PIN: ??_7Graphics@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314c188
// MS2-PIN: ??_7Loader@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314b268
// MS2-PIN: ??_7LoaderInfo@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314b748
// MS2-PIN: ??_7Sprite@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314cee0
// MS2-PIN: ??_7MovieClip@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314d0f8
// MS2-PIN: ??_7MorphShape@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314ccd0
// MS2-PIN: ??_7Scene@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314d320
// MS2-PIN: ??_7Shape@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314d6d0
// MS2-PIN: ??_7SimpleButton@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314d8d0
// MS2-PIN: ??_7Stage@fl_display@Instances@AS3@GFx@Scaleform@@6B@ 0x14314b468
// MS2-PIN: ??_7FocusEventEx@fl_gfx@Instances@AS3@GFx@Scaleform@@6B@ 0x1431752e8
// MS2-PIN: ??_7GamePadAnalogEvent@fl_gfx@Instances@AS3@GFx@Scaleform@@6B@ 0x143174fb0
// MS2-PIN: ??_7IMECandidateListStyle@fl_gfx@Instances@AS3@GFx@Scaleform@@6B@ 0x143175be8
// MS2-PIN: ??_7IMEEventEx@fl_gfx@Instances@AS3@GFx@Scaleform@@6B@ 0x143175830
// MS2-PIN: ??_7KeyboardEventEx@fl_gfx@Instances@AS3@GFx@Scaleform@@6B@ 0x143174c10
// MS2-PIN: ??_7MouseCursorEvent@fl_gfx@Instances@AS3@GFx@Scaleform@@6B@ 0x1431741e8
// MS2-PIN: ??_7MouseEventEx@fl_gfx@Instances@AS3@GFx@Scaleform@@6B@ 0x143174908
// MS2-PIN: ??_7TextEventEx@fl_gfx@Instances@AS3@GFx@Scaleform@@6B@ 0x143175508
// MS2-PIN: ??_7StyleManager@Text@GFx@Scaleform@@6B@ 0x14316a738
// MS2-PIN: ??_7CSMSettings@fl_text@Instances@AS3@GFx@Scaleform@@6B@ 0x143169b00
// MS2-PIN: ??_7Font@fl_text@Instances@AS3@GFx@Scaleform@@6B@ 0x143169d18
// MS2-PIN: ??_7StyleSheet@fl_text@Instances@AS3@GFx@Scaleform@@6B@ 0x14316a758
// MS2-PIN: ??_7TextField@fl_text@Instances@AS3@GFx@Scaleform@@6B@ 0x14316afd8
// MS2-PIN: ??_7TextLineMetrics@fl_text@Instances@AS3@GFx@Scaleform@@6B@ 0x14316b1e0
// MS2-PIN: ??_7TextSnapshot@fl_text@Instances@AS3@GFx@Scaleform@@6B@ 0x14316bc50
