// Recovered from MapleStory2.exe KMS2_DEV x64 (2022-04-13): Scaleform GFx 4.1.18 AS3 native classes. Our own
// source, written from the exe. The native method thunks are instances of the ThunkFuncN templates of
// as3_marshalling.h; they call through ThunkFuncN<...>::Method, defined in the sfr_as3di_* units.
// MS2-UNIT: sfr_as3_03
// MS2-FLAGS: scaleform
// MS2-RANGE: 0x1423ff040-0x142409f00 .text$mn
// MS2-RANGE: 0x142409fd0-0x1424133c0 .text$mn
#include "ms2/scaleform/include/gfx/as3/obj/as3_obj_natives.h"
#include "ms2/scaleform/include/gfx/as3/obj/as3_obj_e4x.h"
#include "ms2/scaleform/include/gfx/as3/obj/as3_obj_arraysort.h"
#include "ms2/scaleform/include/gfx/as3/obj/as3_obj_userdefined.h"
#include "ms2/scaleform/include/gfx/as3/as3_callframe.h"
#include "ms2/scaleform/include/kernel/sf_msgformat.h"
#include <windows.h>
#include <sys/timeb.h>

// ValueH's GetAlt is out of line in the exe (0x1423e87e0, instantiated in sfr_as3_01c). Both bodies are written out
// here (noinline), so cl's same-TU mod-ref sees that GetAlt does not write the key: CutHash then keeps i in a
// register across the call, as the exe (LTCG) does. At and the other non-const Hash::Get callers use the second.
namespace Scaleform {
template <> template <>
__declspec(noinline) inline const MS2_SparseValueNode*
HashSetBase<MS2_SparseValueNode, MS2_SparseValueNode::NodeHashF, MS2_SparseValueNode::NodeAltHashF,
            AllocatorDH<MS2_SparseValueNode, Stat_Default_Mem>,
            HashsetCachedNodeEntry<MS2_SparseValueNode, MS2_SparseValueNode::NodeHashF>>::
    GetAlt<UPInt>(const UPInt& key) const
{
    // findIndexAlt and findIndexCore inline, as in the exe's leaf copy.
    SPInt idx = [&]() -> SPInt {
        if (pTable == 0)
            return -1;
        UPInt h = MS2_SparseValueNode::NodeAltHashF()(key) & pTable->SizeMask;
        UPInt i = h;
        const auto* e = &E(i);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != i))
            return -1;
        while (1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == h && e->Value == key)
                return i;
            i = e->NextInChain;
            if (i == (UPInt)-1)
                break;
            e = &E(i);
        }
        return -1;
    }();
    if (idx >= 0)
        return &E(idx).Value;
    return 0;
}
template <> template <>
__declspec(noinline) inline MS2_SparseValueNode*
HashSetBase<MS2_SparseValueNode, MS2_SparseValueNode::NodeHashF, MS2_SparseValueNode::NodeAltHashF,
            AllocatorDH<MS2_SparseValueNode, Stat_Default_Mem>,
            HashsetCachedNodeEntry<MS2_SparseValueNode, MS2_SparseValueNode::NodeHashF>>::
    GetAlt<UPInt>(const UPInt& key)
{
    SPInt idx = [&]() -> SPInt {
        if (pTable == 0)
            return -1;
        UPInt h = MS2_SparseValueNode::NodeAltHashF()(key) & pTable->SizeMask;
        UPInt i = h;
        const auto* e = &E(i);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != i))
            return -1;
        while (1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == h && e->Value == key)
                return i;
            i = e->NextInChain;
            if (i == (UPInt)-1)
                break;
            e = &E(i);
        }
        return -1;
    }();
    if (idx >= 0)
        return &E(idx).Value;
    return 0;
}
} // namespace Scaleform
#undef GetObject

// The exe calls these ResizeNoConstruct instances out of line (explicitly instantiated in sfr_as3_04).
namespace Scaleform {
template<> SF_NOINLINE void ArrayDataBase<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XML>,
    AllocatorLH<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XML>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
template<> SF_NOINLINE void ArrayDataBase<GFx::AS3::SPtr<GFx::AS3::Instances::Namespace>,
    AllocatorDH<GFx::AS3::SPtr<GFx::AS3::Instances::Namespace>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
template<> SF_NOINLINE void ArrayDataBase<GFx::AS3::SPtr<GFx::AS3::Instances::Namespace>,
    AllocatorLH<GFx::AS3::SPtr<GFx::AS3::Instances::Namespace>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
// and the namespace array's RemoveAt (0x14241e8b0)
template<> SF_NOINLINE void ArrayBase<ArrayData<GFx::AS3::SPtr<GFx::AS3::Instances::Namespace>,
    AllocatorLH<GFx::AS3::SPtr<GFx::AS3::Instances::Namespace>, 2>, ArrayDefaultPolicy> >::RemoveAt(UPInt index);
// and the Value array's RemoveMultipleAt (0x14241ebb0)
template<> SF_NOINLINE void ArrayBase<ArrayDataDH<GFx::AS3::Value, AllocatorDH<GFx::AS3::Value, 2>, ArrayDefaultPolicy> >::
    RemoveMultipleAt(UPInt index, UPInt num);
// The Value array's Append (0x142404330) is out of line in the exe; SparseArray::Append calls it.
template<> SF_NOINLINE void ArrayBase<ArrayDataDH<GFx::AS3::Value, AllocatorDH<GFx::AS3::Value, 2>, ArrayDefaultPolicy> >::
    Append(const ValueType other[], UPInt count)
{
    Data.Append(other, count);
}
}

// THUNKS-BEGIN (work/sfr5/gen_thunks.py)
namespace Scaleform { namespace GFx { namespace AS3 {

// thunk 0x14240c4e0: Instances::fl::Array::AS3pop
template struct ThunkFunc0<Instances::fl::Array, 3, Value>;
// thunk 0x14240c500: Instances::fl::Array::AS3reverse
template struct ThunkFunc0<Instances::fl::Array, 5, SPtr<Instances::fl::Array>>;
// thunk 0x14240c5b0: Instances::fl::Array::AS3shift
template struct ThunkFunc0<Instances::fl::Array, 7, Value>;
// thunk 0x14240c5d0: Instances::fl::Date::AS3toString
template struct ThunkFunc0<Instances::fl::Date, 2, ASString>;
// thunk 0x14240c640: Instances::fl::Date::AS3toDateString
template struct ThunkFunc0<Instances::fl::Date, 3, ASString>;
// thunk 0x14240c6b0: Instances::fl::Date::AS3toTimeString
template struct ThunkFunc0<Instances::fl::Date, 4, ASString>;
// thunk 0x14240c720: Instances::fl::Date::AS3toLocaleString
template struct ThunkFunc0<Instances::fl::Date, 5, ASString>;
// thunk 0x14240c790: Instances::fl::Date::AS3toLocaleDateString
template struct ThunkFunc0<Instances::fl::Date, 6, ASString>;
// thunk 0x14240c800: Instances::fl::Date::AS3toLocaleTimeString
template struct ThunkFunc0<Instances::fl::Date, 7, ASString>;
// thunk 0x14240c870: Instances::fl::Date::AS3toUTCString
template struct ThunkFunc0<Instances::fl::Date, 8, ASString>;
// thunk 0x14240c8e0: Instances::fl::Date::AS3getUTCFullYear
template struct ThunkFunc0<Instances::fl::Date, 9, Value::Number>;
// thunk 0x14240c950: Instances::fl::Date::AS3getUTCMonth
template struct ThunkFunc0<Instances::fl::Date, 10, Value::Number>;
// thunk 0x14240c9c0: Instances::fl::Date::AS3getUTCMilliseconds
template struct ThunkFunc0<Instances::fl::Date, 16, Value::Number>;
// thunk 0x14240ca30: Instances::fl::Date::AS3getFullYear
template struct ThunkFunc0<Instances::fl::Date, 17, Value::Number>;
// thunk 0x14240caa0: Instances::fl::Date::AS3getMonth
template struct ThunkFunc0<Instances::fl::Date, 18, Value::Number>;
// thunk 0x14240cb10: Instances::fl::Date::AS3getDate
template struct ThunkFunc0<Instances::fl::Date, 19, Value::Number>;
// thunk 0x14240cb80: Instances::fl::Date::AS3getDay
template struct ThunkFunc0<Instances::fl::Date, 20, Value::Number>;
// thunk 0x14240cbf0: Instances::fl::Date::AS3getHours
template struct ThunkFunc0<Instances::fl::Date, 21, Value::Number>;
// thunk 0x14240cc60: Instances::fl::Date::AS3getMinutes
template struct ThunkFunc0<Instances::fl::Date, 22, Value::Number>;
// thunk 0x14240ccd0: Instances::fl::Date::AS3getSeconds
template struct ThunkFunc0<Instances::fl::Date, 23, Value::Number>;
// thunk 0x14240cd40: Instances::fl::Date::AS3getMilliseconds
template struct ThunkFunc0<Instances::fl::Date, 24, Value::Number>;
// thunk 0x14240cdb0: Instances::fl::Date::AS3getTimezoneOffset
template struct ThunkFunc0<Instances::fl::Date, 25, Value::Number>;
// thunk 0x14240ce20: Instances::fl::Date::AS3getTime
template struct ThunkFunc0<Instances::fl::Date, 26, Value::Number>;
// thunk 0x14240ce90: Instances::fl::Date::fullYearGet
template struct ThunkFunc0<Instances::fl::Date, 41, Value::Number>;
// thunk 0x14240cf00: Instances::fl::Date::monthGet
template struct ThunkFunc0<Instances::fl::Date, 43, Value::Number>;
// thunk 0x14240cf70: Instances::fl::Date::dateGet
template struct ThunkFunc0<Instances::fl::Date, 45, Value::Number>;
// thunk 0x14240cfe0: Instances::fl::Date::hoursGet
template struct ThunkFunc0<Instances::fl::Date, 47, Value::Number>;
// thunk 0x14240d050: Instances::fl::Date::minutesGet
template struct ThunkFunc0<Instances::fl::Date, 49, Value::Number>;
// thunk 0x14240d0c0: Instances::fl::Date::secondsGet
template struct ThunkFunc0<Instances::fl::Date, 51, Value::Number>;
// thunk 0x14240d130: Instances::fl::Date::millisecondsGet
template struct ThunkFunc0<Instances::fl::Date, 53, Value::Number>;
// thunk 0x14240d1a0: Instances::fl::Date::fullYearUTCGet
template struct ThunkFunc0<Instances::fl::Date, 55, Value::Number>;
// thunk 0x14240d210: Instances::fl::Date::monthUTCGet
template struct ThunkFunc0<Instances::fl::Date, 57, Value::Number>;
// thunk 0x14240d280: Instances::fl::Date::dateUTCGet
template struct ThunkFunc0<Instances::fl::Date, 59, Value::Number>;
// thunk 0x14240d2f0: Instances::fl::Date::hoursUTCGet
template struct ThunkFunc0<Instances::fl::Date, 61, Value::Number>;
// thunk 0x14240d360: Instances::fl::Date::minutesUTCGet
template struct ThunkFunc0<Instances::fl::Date, 63, Value::Number>;
// thunk 0x14240d3d0: Instances::fl::Date::secondsUTCGet
template struct ThunkFunc0<Instances::fl::Date, 65, Value::Number>;
// thunk 0x14240d440: Instances::fl::Date::millisecondsUTCGet
template struct ThunkFunc0<Instances::fl::Date, 67, Value::Number>;
// thunk 0x14240d4b0: Instances::fl::Date::timeGet
template struct ThunkFunc0<Instances::fl::Date, 69, Value::Number>;
// thunk 0x14240d520: Instances::fl::Date::timezoneOffsetGet
template struct ThunkFunc0<Instances::fl::Date, 71, Value::Number>;
// thunk 0x14240d590: Instances::fl::Date::dayGet
template struct ThunkFunc0<Instances::fl::Date, 72, Value::Number>;
// thunk 0x14240d600: Instances::fl::Date::dayUTCGet
template struct ThunkFunc0<Instances::fl::Date, 73, Value::Number>;
// thunk 0x14240d670: Instances::fl::Date::AS3getUTCDate
template struct ThunkFunc0<Instances::fl::Date, 11, Value::Number>;
// thunk 0x14240d6e0: Instances::fl::Date::AS3getUTCDay
template struct ThunkFunc0<Instances::fl::Date, 12, Value::Number>;
// thunk 0x14240d750: Instances::fl::Date::AS3getUTCHours
template struct ThunkFunc0<Instances::fl::Date, 13, Value::Number>;
// thunk 0x14240d7c0: Instances::fl::Date::AS3getUTCMinutes
template struct ThunkFunc0<Instances::fl::Date, 14, Value::Number>;
// thunk 0x14240d830: Instances::fl::Date::AS3getUTCSeconds
template struct ThunkFunc0<Instances::fl::Date, 15, Value::Number>;
// thunk 0x14240d8a0: Instances::FunctionBase::lengthGet
template struct ThunkFunc0<Instances::FunctionBase, 2, UInt32>;
// thunk 0x14240d900: Instances::fl::GlobalObjectCPP::getTimer
template struct ThunkFunc0<Instances::fl::GlobalObjectCPP, 20, SInt32>;
// thunk 0x14240d960: Instances::fl::QName::AS3toString
template struct ThunkFunc0<Instances::fl::QName, 3, ASString>;
// thunk 0x14240d9d0: Classes::fl::XML::settings
template struct ThunkFunc0<Classes::fl::XML, 1, SPtr<Instances::fl::Object>>;
// thunk 0x14240da80: Classes::fl::XML::AS3defaultSettings
template struct ThunkFunc0<Classes::fl::XML, 4, SPtr<Instances::fl::Object>>;
// thunk 0x14240db30: Classes::fl::XML::defaultSettings
template struct ThunkFunc0<Classes::fl::XML, 5, SPtr<Instances::fl::Object>>;
// thunk 0x14240dbe0: Instances::fl::XML::AS3attributes
template struct ThunkFunc0<Instances::fl::XML, 8, SPtr<Instances::fl::XMLList>>;
// thunk 0x14240dc90: Instances::fl::XML::AS3childIndex
template struct ThunkFunc0<Instances::fl::XML, 10, SInt32>;
// thunk 0x14240dcf0: Instances::fl::XML::AS3hasComplexContent
template struct ThunkFunc0<Instances::fl::XML, 17, bool>;
// thunk 0x14240dd50: Instances::fl::XML::AS3hasSimpleContent
template struct ThunkFunc0<Instances::fl::XML, 18, bool>;
// thunk 0x14240ddb0: Instances::fl::XML::AS3inScopeNamespaces
template struct ThunkFunc0<Instances::fl::XML, 19, SPtr<Instances::fl::Array>>;
// thunk 0x14240de60: Instances::fl::XML::AS3length
template struct ThunkFunc0<Instances::fl::XML, 22, SInt32>;
// thunk 0x14240dec0: Instances::fl::XML::AS3localName
template struct ThunkFunc0<Instances::fl::XML, 23, ASString>;
// thunk 0x14240df30: Instances::fl::XML::AS3name
template struct ThunkFunc0<Instances::fl::XML, 24, SPtr<Instances::fl::QName>>;
// thunk 0x14240dfe0: Instances::fl::XML::AS3namespaceDeclarations
template struct ThunkFunc0<Instances::fl::XML, 26, SPtr<Instances::fl::Array>>;
// thunk 0x14240e090: Instances::fl::XML::AS3nodeKind
template struct ThunkFunc0<Instances::fl::XML, 27, ASString>;
// thunk 0x14240e100: Instances::fl::XML::AS3normalize
template struct ThunkFunc0<Instances::fl::XML, 28, SPtr<Instances::fl::XML>>;
// thunk 0x14240e1b0: Instances::fl::XML::AS3parent
template struct ThunkFunc0<Instances::fl::XML, 29, Value>;
// thunk 0x14240e1d0: Instances::fl::XML::AS3text
template struct ThunkFunc0<Instances::fl::XML, 38, SPtr<Instances::fl::XMLList>>;
// thunk 0x14240e280: Instances::fl::XML::AS3toXMLString
template struct ThunkFunc0<Instances::fl::XML, 39, ASString>;
// thunk 0x14240e2f0: Instances::fl::XML::AS3valueOf
template struct ThunkFunc0<Instances::fl::XML, 40, SPtr<Instances::fl::XML>>;
// thunk 0x14240e3a0: Instances::fl::XML::AS3children
template struct ThunkFunc0<Instances::fl::XML, 11, SPtr<Instances::fl::XMLList>>;
// thunk 0x14240e450: Instances::fl::XML::AS3comments
template struct ThunkFunc0<Instances::fl::XML, 12, SPtr<Instances::fl::XMLList>>;
// thunk 0x14240e500: Instances::fl::XML::AS3copy
template struct ThunkFunc0<Instances::fl::XML, 14, SPtr<Instances::fl::XML>>;
// thunk 0x14240e5b0: Instances::fl::XMLList::AS3toString
template struct ThunkFunc0<Instances::fl::XMLList, 3, ASString>;
// thunk 0x14240e620: Instances::fl::XMLList::AS3valueOf
template struct ThunkFunc0<Instances::fl::XMLList, 4, SPtr<Instances::fl::XMLList>>;
// thunk 0x14240e6d0: Instances::fl::XMLList::AS3attributes
template struct ThunkFunc0<Instances::fl::XMLList, 8, SPtr<Instances::fl::XMLList>>;
// thunk 0x14240e780: Instances::fl::XMLList::AS3children
template struct ThunkFunc0<Instances::fl::XMLList, 10, SPtr<Instances::fl::XMLList>>;
// thunk 0x14240e830: Instances::fl::XMLList::AS3hasComplexContent
template struct ThunkFunc0<Instances::fl::XMLList, 16, bool>;
// thunk 0x14240e890: Instances::fl::XMLList::AS3hasSimpleContent
template struct ThunkFunc0<Instances::fl::XMLList, 17, bool>;
// thunk 0x14240e8f0: Instances::fl::XMLList::AS3name
template struct ThunkFunc0<Instances::fl::XMLList, 18, SPtr<Instances::fl::QName>>;
// thunk 0x14240e9a0: Instances::fl::XMLList::AS3normalize
template struct ThunkFunc0<Instances::fl::XMLList, 19, SPtr<Instances::fl::XMLList>>;
// thunk 0x14240ea50: Instances::fl::XMLList::AS3parent
template struct ThunkFunc0<Instances::fl::XMLList, 20, Value>;
// thunk 0x14240ea70: Instances::fl::XMLList::AS3text
template struct ThunkFunc0<Instances::fl::XMLList, 22, SPtr<Instances::fl::XMLList>>;
// thunk 0x14240eb20: Instances::fl::XMLList::AS3toXMLString
template struct ThunkFunc0<Instances::fl::XMLList, 23, ASString>;
// thunk 0x14240eb90: Instances::fl::XMLList::AS3childIndex
template struct ThunkFunc0<Instances::fl::XMLList, 26, SInt32>;
// thunk 0x14240ebf0: Instances::fl::XMLList::AS3inScopeNamespaces
template struct ThunkFunc0<Instances::fl::XMLList, 27, SPtr<Instances::fl::Array>>;
// thunk 0x14240eca0: Instances::fl::XMLList::AS3nodeKind
template struct ThunkFunc0<Instances::fl::XMLList, 30, ASString>;
// thunk 0x14240ed10: Instances::fl::XMLList::AS3localName
template struct ThunkFunc0<Instances::fl::XMLList, 32, ASString>;
// thunk 0x14240ed80: Instances::fl::XMLList::AS3namespaceDeclarations
template struct ThunkFunc0<Instances::fl::XMLList, 33, SPtr<Instances::fl::Array>>;
// thunk 0x14240ee30: Instances::fl::XMLList::AS3comments
template struct ThunkFunc0<Instances::fl::XMLList, 11, SPtr<Instances::fl::XMLList>>;
// thunk 0x14240eee0: Instances::fl::XMLList::AS3copy
template struct ThunkFunc0<Instances::fl::XMLList, 13, SPtr<Instances::fl::XMLList>>;
// thunk 0x14240ef90: Instances::fl::Date::AS3setTime
template struct ThunkFunc1<Instances::fl::Date, 1, Value::Number, Value::Number>;
// thunk 0x14240f070: Instances::fl::Date::fullYearSet
template struct ThunkFunc1<Instances::fl::Date, 42, const Value, Value::Number>;
// thunk 0x14240f100: Instances::fl::Date::monthSet
template struct ThunkFunc1<Instances::fl::Date, 44, const Value, Value::Number>;
// thunk 0x14240f190: Instances::fl::Date::dateSet
template struct ThunkFunc1<Instances::fl::Date, 46, const Value, Value::Number>;
// thunk 0x14240f220: Instances::fl::Date::hoursSet
template struct ThunkFunc1<Instances::fl::Date, 48, const Value, Value::Number>;
// thunk 0x14240f2b0: Instances::fl::Date::minutesSet
template struct ThunkFunc1<Instances::fl::Date, 50, const Value, Value::Number>;
// thunk 0x14240f340: Instances::fl::Date::secondsSet
template struct ThunkFunc1<Instances::fl::Date, 52, const Value, Value::Number>;
// thunk 0x14240f3d0: Instances::fl::Date::millisecondsSet
template struct ThunkFunc1<Instances::fl::Date, 54, const Value, Value::Number>;
// thunk 0x14240f460: Instances::fl::Date::fullYearUTCSet
template struct ThunkFunc1<Instances::fl::Date, 56, const Value, Value::Number>;
// thunk 0x14240f4f0: Instances::fl::Date::monthUTCSet
template struct ThunkFunc1<Instances::fl::Date, 58, const Value, Value::Number>;
// thunk 0x14240f580: Instances::fl::Date::dateUTCSet
template struct ThunkFunc1<Instances::fl::Date, 60, const Value, Value::Number>;
// thunk 0x14240f610: Instances::fl::Date::hoursUTCSet
template struct ThunkFunc1<Instances::fl::Date, 62, const Value, Value::Number>;
// thunk 0x14240f6a0: Instances::fl::Date::minutesUTCSet
template struct ThunkFunc1<Instances::fl::Date, 64, const Value, Value::Number>;
// thunk 0x14240f730: Instances::fl::Date::secondsUTCSet
template struct ThunkFunc1<Instances::fl::Date, 66, const Value, Value::Number>;
// thunk 0x14240f7c0: Instances::fl::Date::millisecondsUTCSet
template struct ThunkFunc1<Instances::fl::Date, 68, const Value, Value::Number>;
// thunk 0x14240f850: Instances::fl::Date::timeSet
template struct ThunkFunc1<Instances::fl::Date, 70, const Value, Value::Number>;
// thunk 0x14240f8e0: Instances::fl::GlobalObjectCPP::decodeURI
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 0, ASString, const ASString&>;
// thunk 0x14240fa20: Instances::fl::GlobalObjectCPP::decodeURIComponent
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 1, ASString, const ASString&>;
// thunk 0x14240fb60: Instances::fl::GlobalObjectCPP::encodeURI
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 2, ASString, const ASString&>;
// thunk 0x14240fca0: Instances::fl::GlobalObjectCPP::encodeURIComponent
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 3, ASString, const ASString&>;
// thunk 0x14240fde0: Instances::fl::GlobalObjectCPP::isNaN
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 4, bool, Value::Number>;
// thunk 0x14240feb0: Instances::fl::GlobalObjectCPP::isFinite
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 5, bool, Value::Number>;
// thunk 0x14240ff80: Instances::fl::GlobalObjectCPP::parseFloat
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 7, Value::Number, const ASString&>;
// thunk 0x1424100c0: Instances::fl::GlobalObjectCPP::isXMLName
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 10, bool, const Value&>;
// thunk 0x142410230: Instances::fl::GlobalObjectCPP::clearInterval
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 13, const Value, UInt32>;
// thunk 0x1424102a0: Instances::fl::GlobalObjectCPP::clearTimeout
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 14, const Value, UInt32>;
// thunk 0x142410310: Instances::fl::GlobalObjectCPP::describeType
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 15, SPtr<Instances::fl::XML>, const Value&>;
// thunk 0x1424104d0: Instances::fl::GlobalObjectCPP::escapeMultiByte
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 16, ASString, const ASString&>;
// thunk 0x142410610: Instances::fl::GlobalObjectCPP::getDefinitionByName
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 17, Value, const ASString&>;
// thunk 0x142410710: Instances::fl::GlobalObjectCPP::getQualifiedClassName
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 18, ASString, const Value&>;
// thunk 0x142410890: Instances::fl::GlobalObjectCPP::getQualifiedSuperclassName
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 19, Value, const Value&>;
// thunk 0x1424109e0: Instances::fl::GlobalObjectCPP::unescapeMultiByte
template struct ThunkFunc1<Instances::fl::GlobalObjectCPP, 23, ASString, const ASString&>;
// thunk 0x142410b20: Instances::fl::RegExp::AS3test
template struct ThunkFunc1<Instances::fl::RegExp, 9, bool, const ASString&>;
// Classes::fl::XML::AS3setSettings / setSettings argument 0 defaults to null
template <> struct ThunkMethodDefault<Classes::fl::XML, 2, 0, const Value&>
{
    SF_INLINE static Value Get(StringManager&) { return Value::GetNull(); }
};
template <> struct ThunkMethodDefault<Classes::fl::XML, 3, 0, const Value&>
{
    SF_INLINE static Value Get(StringManager&) { return Value::GetNull(); }
};
// thunk 0x142410c60: Classes::fl::XML::AS3setSettings
template struct ThunkFunc1<Classes::fl::XML, 2, const Value, const Value&>;
// thunk 0x142410db0: Classes::fl::XML::setSettings
template struct ThunkFunc1<Classes::fl::XML, 3, const Value, const Value&>;
// thunk 0x142410f00: Instances::fl::XML::AS3hasOwnProperty
template struct ThunkFunc1<Instances::fl::XML, 3, bool, const ASString&>;
// thunk 0x142411040: Instances::fl::XML::AS3addNamespace
template struct ThunkFunc1<Instances::fl::XML, 5, SPtr<Instances::fl::XML>, const Value&>;
// thunk 0x142411200: Instances::fl::XML::AS3appendChild
template struct ThunkFunc1<Instances::fl::XML, 6, SPtr<Instances::fl::XML>, const Value&>;
// thunk 0x1424113c0: Instances::fl::XML::AS3attribute
template struct ThunkFunc1<Instances::fl::XML, 7, SPtr<Instances::fl::XMLList>, const Value&>;
// thunk 0x142411580: Instances::fl::XML::AS3child
template struct ThunkFunc1<Instances::fl::XML, 9, SPtr<Instances::fl::XMLList>, const Value&>;
// thunk 0x142411740: Instances::fl::XML::AS3prependChild
template struct ThunkFunc1<Instances::fl::XML, 31, SPtr<Instances::fl::XML>, const Value&>;
// thunk 0x142411900: Instances::fl::XML::AS3removeNamespace
template struct ThunkFunc1<Instances::fl::XML, 32, SPtr<Instances::fl::XML>, const Value&>;
// thunk 0x142411ac0: Instances::fl::XML::AS3setChildren
template struct ThunkFunc1<Instances::fl::XML, 34, SPtr<Instances::fl::XML>, const Value&>;
// thunk 0x142411c80: Instances::fl::XML::AS3setLocalName
template struct ThunkFunc1<Instances::fl::XML, 35, const Value, const Value&>;
// thunk 0x142411dd0: Instances::fl::XML::AS3setName
template struct ThunkFunc1<Instances::fl::XML, 36, const Value, const Value&>;
// thunk 0x142411f20: Instances::fl::XML::AS3setNamespace
template struct ThunkFunc1<Instances::fl::XML, 37, const Value, const Value&>;
// thunk 0x142412070: Instances::fl::XML::AS3contains
template struct ThunkFunc1<Instances::fl::XML, 13, bool, const Value&>;
// thunk 0x1424121e0: Instances::fl::XMLList::AS3attribute
template struct ThunkFunc1<Instances::fl::XMLList, 7, SPtr<Instances::fl::XMLList>, const Value&>;
// thunk 0x1424123a0: Instances::fl::XMLList::AS3child
template struct ThunkFunc1<Instances::fl::XMLList, 9, SPtr<Instances::fl::XMLList>, const Value&>;
// thunk 0x142412560: Instances::fl::XMLList::AS3addNamespace
template struct ThunkFunc1<Instances::fl::XMLList, 24, SPtr<Instances::fl::XML>, const Value&>;
// thunk 0x142412720: Instances::fl::XMLList::AS3appendChild
template struct ThunkFunc1<Instances::fl::XMLList, 25, SPtr<Instances::fl::XML>, const Value&>;
// thunk 0x1424128e0: Instances::fl::XMLList::AS3prependChild
template struct ThunkFunc1<Instances::fl::XMLList, 34, SPtr<Instances::fl::XML>, const Value&>;
// thunk 0x142412aa0: Instances::fl::XMLList::AS3removeNamespace
template struct ThunkFunc1<Instances::fl::XMLList, 35, SPtr<Instances::fl::XML>, const Value&>;
// thunk 0x142412c60: Instances::fl::XMLList::AS3setChildren
template struct ThunkFunc1<Instances::fl::XMLList, 37, SPtr<Instances::fl::XML>, const Value&>;
// thunk 0x142412e20: Instances::fl::XMLList::AS3setLocalName
template struct ThunkFunc1<Instances::fl::XMLList, 38, const Value, const Value&>;
// thunk 0x142412f70: Instances::fl::XMLList::AS3setName
template struct ThunkFunc1<Instances::fl::XMLList, 39, const Value, const Value&>;
// thunk 0x1424130c0: Instances::fl::XMLList::AS3setNamespace
template struct ThunkFunc1<Instances::fl::XMLList, 40, const Value, const Value&>;
// thunk 0x142413210: Instances::fl::XMLList::AS3contains
template struct ThunkFunc1<Instances::fl::XMLList, 12, bool, const Value&>;
// thunk 0x142413380: Instances::fl::Array::AS3push
template struct ThunkFunc2<Instances::fl::Array, 4, Value, unsigned, const Value*>;
// thunk 0x1424133a0: Instances::fl::Array::AS3concat
template struct ThunkFunc2<Instances::fl::Array, 6, Value, unsigned, const Value*>;

}}} // namespace Scaleform::GFx::AS3
// THUNKS-END

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl
{
    // Inline copies of the Object/XML instance ctors (their out-of-line copies are in sfr_as3_01c). The exe
    // inlines them into DeepCopy, the parser callbacks and the XMLList MakeInstance users below.
    inline XMLList::XMLList(InstanceTraits::Traits& t)
        : Instance(t), TargetProperty(NULL)
    {
    }

    inline Object::Object(InstanceTraits::Traits& t)
        : Instance(t)
    {
    }

    // The Array ctor, inlined into AS3slice as in the exe (out-of-line copy in sfr_as3_01c).
    __forceinline Array::Array(InstanceTraits::Traits& t)
        : Instance(t), SA(t.GetVM().GetMemoryHeap())
    {
    }

    inline XML::XML(InstanceTraits::Traits& t, const ASString& text, XML* parent)
        : Object(t), Text(text), Parent(parent)
    {
    }

    inline XMLComment::XMLComment(InstanceTraits::Traits& t, const ASString& text, XML* parent)
        : XML(t, text, parent)
    {
    }

    inline XMLProcInstr::XMLProcInstr(InstanceTraits::Traits& t, const ASString& name, const ASString& data, XML* parent)
        : XML(t, name, parent), Data(data)
    {
    }

    inline XMLText::XMLText(InstanceTraits::Traits& t, const ASString& text, XML* parent)
        : XML(t, text, parent)
    {
    }

    // @0x1423ff040
    void Date::AS3setUTCDate(Value& result, unsigned argc, const Value* argv)
    {
        applyDateArgs(result, argc, argv, Date_Day, 0.0);
    }

    // @0x1423ff060
    void Date::AS3setUTCFullYear(Value& result, unsigned argc, const Value* argv)
    {
        applyDateArgs(result, argc, argv, Date_Year, 0.0);
    }

    // @0x1423ff080
    void Date::AS3setUTCHours(Value& result, unsigned argc, const Value* argv)
    {
        applyTimeArgs(result, argc, argv, Time_Hour, 0.0);
    }

    // @0x1423ff0a0
    void Date::AS3setUTCMilliseconds(Value& result, unsigned argc, const Value* argv)
    {
        applyTimeArgs(result, argc, argv, Time_Ms, 0.0);
    }

    // @0x1423ff0c0
    void Date::AS3setUTCMinutes(Value& result, unsigned argc, const Value* argv)
    {
        applyTimeArgs(result, argc, argv, Time_Minute, 0.0);
    }

    // @0x1423ff0e0
    void Date::AS3setUTCMonth(Value& result, unsigned argc, const Value* argv)
    {
        applyDateArgs(result, argc, argv, Date_Month, 0.0);
    }

    // @0x1423ff100
    void Date::AS3setUTCSeconds(Value& result, unsigned argc, const Value* argv)
    {
        applyTimeArgs(result, argc, argv, Time_Second, 0.0);
    }

    // The result is moved out of an inner scope so the final release can be a tail call.
    // @0x142401860
    void RegExp::AS3test(bool& result, const ASString& str)
    {
        SPtr<Instances::fl::Object> r;
        {
            SPtr<Instances::fl::Object> t;
            AS3exec(t, str);
            r.Pick(t);
        }
        result = r.GetPtr() != NULL;
    }

    // @0x142401ae0
    void Date::AS3toDateString(ASString& result)
    {
        char buffer[128];
        const UPInt len = formatDateTimeString(buffer, sizeof(buffer), TimeValue, LocalTZA, true, false);
        result = GetVM().GetStringManager().CreateString(buffer, len);
    }

    // @0x142403050
    void Date::AS3toTimeString(ASString& result)
    {
        char buffer[128];
        const UPInt len = formatDateTimeString(buffer, sizeof(buffer), TimeValue, LocalTZA, false, true);
        result = GetVM().GetStringManager().CreateString(buffer, len);
    }

    // @0x142403110
    void Date::AS3toUTCString(ASString& result)
    {
        char buffer[128];
        const UPInt len = formatDateTimeString(buffer, sizeof(buffer), TimeValue, 0, true, true, true);
        result = GetVM().GetStringManager().CreateString(buffer, len);
    }

    // @0x1424036f0
    void Array::AS3unshift(Value& result, unsigned argc, const Value* argv)
    {
        SA.Insert(0, argc, argv);
        result.SetUInt32(static_cast<UInt32>(SA.GetSize()));
    }

    // @0x142403820
    void QName::AS3valueOf(SPtr<Instances::fl::QName>& result)
    {
        result = this;
    }

    // @0x142403960
    void XML::AS3valueOf(SPtr<Instances::fl::XML>& result)
    {
        result = this;
    }

    // @0x1424039c0
    void XMLList::AS3valueOf(SPtr<Instances::fl::XMLList>& result)
    {
        result = this;
    }
}} // namespace Instances::fl

// The out-of-line copies of Value::Assign / AssignUnsafe of the function, namespace and thunk function kinds, which
// the exe keeps in this TU (the header inlines them).
struct ValueAssignCopies
{
    template <typename T>
    static SF_INLINE void AssignUnsafe(Value& v, Value::KindType kind, T* p)
    {
        v.SetKind(kind);
        v.value = p;
        if (p)
            p->AddRef();
    }
    template <typename T>
    static SF_INLINE void Assign(Value& v, Value::KindType kind, T* p)
    {
        v.Release();
        AssignUnsafe(v, kind, p);
    }
    // Value::Pick of a counted kind as the exe inlines it here (the header's Pick is the out-of-line copy).
    template <typename T>
    static SF_INLINE void Pick(Value& v, Value::KindType kind, Pickable<T> p)
    {
        v.Release();
        v.SetKind(kind);
        v.value = p.GetPtr();
    }

    static void AssignFunction(Value& v, Instances::Function* p);
    static void AssignNamespace(Value& v, Instances::Namespace* p);
    static void AssignThunkFunction(Value& v, Instances::ThunkFunction* p);
    static void AssignUnsafeFunction(Value& v, Instances::Function* p);
    static void AssignUnsafeNamespace(Value& v, Instances::Namespace* p);
    static void AssignUnsafeThunkFunction(Value& v, Instances::ThunkFunction* p);
};

// @0x1424052a0
void ValueAssignCopies::AssignFunction(Value& v, Instances::Function* p)
{
    Assign(v, Value::kFunction, p);
}

// @0x142405310
void ValueAssignCopies::AssignNamespace(Value& v, Instances::Namespace* p)
{
    Assign(v, Value::kNamespace, p);
}

// @0x142405380
void ValueAssignCopies::AssignThunkFunction(Value& v, Instances::ThunkFunction* p)
{
    Assign(v, Value::kThunkFunction, p);
}

// @0x1424053f0
void ValueAssignCopies::AssignUnsafeFunction(Value& v, Instances::Function* p)
{
    AssignUnsafe(v, Value::kFunction, p);
}

// @0x142405420
void ValueAssignCopies::AssignUnsafeNamespace(Value& v, Instances::Namespace* p)
{
    AssignUnsafe(v, Value::kNamespace, p);
}

// @0x142405450
void ValueAssignCopies::AssignUnsafeThunkFunction(Value& v, Instances::ThunkFunction* p)
{
    AssignUnsafe(v, Value::kThunkFunction, p);
}

}}} // namespace Scaleform::GFx::AS3

// ValueStack::PopBack: pops (and releases) the top n values (0x14241de40).
void FUN_14241de40(Scaleform::GFx::AS3::ValueStack* stack, unsigned n);
// Out-of-line Traits::GetConstructor (InitOnDemand when the class is not built yet).
Scaleform::GFx::AS3::Class& FUN_142508460(const Scaleform::GFx::AS3::Traits* t);

namespace Scaleform { namespace GFx { namespace AS3 {

#ifdef MS2_GMS2
// The global client's build sees these two bodies here and keeps the call.
inline SF_NOINLINE Instances::Namespace::Namespace(VM& vm, NamespaceInstanceFactory* pfactory, Abc::NamespaceKind kind,
                                                   const ASString& uri, const Value& prefix)
    : GASRefCountBase(vm.GetGCPtr())
    , Kind(kind)
    , IsInterface(false)
    , VMRef(vm)
    , Uri(uri)
    , pFactory(pfactory)
    , Prefix(prefix)
{
}

inline __declspec(noinline) Pickable<Instances::Namespace> InstanceTraits::fl::Namespace::MakeInstance(
    Abc::NamespaceKind kind, const ASString& uri, const Value& prefix)
{
    return Pickable<Instances::Namespace>(new((MemAddressPtr)((void*)this), StatMV_VM, __FILE__, __LINE__)
                                          Instances::Namespace(GetVM(), InstanceFactory, kind, uri, prefix));
}
#endif  // MS2_GMS2

namespace Classes { namespace fl
{
    // @0x142407120
    void Boolean::Construct(Value& _this, unsigned argc, const Value* argv, bool /*extCall*/)
    {
        if (argc > 0)
            _this.SetBool(argv[0].Convert2Boolean());
        else
            _this.SetBool(false);
    }

    // @0x1424059b0
    void Math::Call(const Value& /*_this*/, Value& /*result*/, unsigned /*argc*/, const Value* const /*argv*/)
    {
        VM& vm = GetVM();
        vm.ThrowTypeError(VM::Error(VM::eMathNotFunctionError, vm));
    }

    // @0x1424072f0
    void Math::Construct(Value& /*_this*/, unsigned /*argc*/, const Value* /*argv*/, bool /*extCall*/)
    {
        VM& vm = GetVM();
        vm.ThrowTypeError(VM::Error(VM::eMathNotConstructorError, vm));
    }

    // @0x142407560
    void Object::Construct(Value& _this, unsigned argc, const Value* argv, bool /*extCall*/)
    {
        InstanceTraits::Traits& itr = GetClassTraits().GetInstanceTraits();
        if (argc > 0)
        {
            if (argv[0].IsThunk())
            {
                // A thunk stands for a function, which is a dynamic object; make a real one so that properties can be
                // added to it.
                const ThunkInfo& thunk = argv[0].AsThunk();
                const Classes::Function& cf = static_cast<const Classes::Function&>(
                    FUN_142508460(&GetVM().GetClassTraitsFunction().GetInstanceTraits()));
                // InstanceTraits::ThunkFunction is local to sfr_as3_04; it is a plain CTraits at offset 0.
                InstanceTraits::Traits& ftr =
                    reinterpret_cast<InstanceTraits::Traits&>(cf.GetClassTraits().GetThunkFunctionTraits());
                ValueAssignCopies::Pick(_this, Value::kThunkFunction, Pickable<Instances::ThunkFunction>(
                    new(ftr.Alloc()) Instances::ThunkFunction(ftr, thunk, itr)));
                return;
            }
            else if (!argv[0].IsNullOrUndefined())
            {
                _this = argv[0];
                return;
            }
        }
        itr.MakeObject(_this, itr);
    }

    // MS2-FUNCTIONAL: the exe swaps the stack slots of the uri temporary and the new namespace
    // @0x142407340
    void Namespace::Construct(Value& _this, unsigned argc, const Value* argv, bool /*extCall*/)
    {
        VM& vm = GetVM();
        if (argc == 1)
        {
            // new Namespace(ns) gives ns itself.
            const Value& v = argv[0];
            const Traits& tr = vm.GetValueTraits(v);
            if (tr.GetTraitsType() == Traits_Namespace && tr.IsInstanceTraits())
            {
                _this.Assign(v);
                return;
            }
        }

        InstanceTraits::fl::Namespace& itr =
            static_cast<InstanceTraits::fl::Namespace&>(GetClassTraits().GetInstanceTraits());
        Pickable<Instances::Namespace> inst =
            itr.MakeInstance(Abc::NS_Public, GetVM().GetStringManager().CreateEmptyString(), Value::GetUndefined());
        // Held by the result before the constructor runs, so a throw does not leak it.
        ValueAssignCopies::Pick(_this, Value::kNamespace, inst);
        inst->AS3Constructor(argc, argv);
        if (vm.IsException())
            return;
        itr.InstanceFactory->NamespaceSet.Add(inst.GetPtr());
    }

    // @0x142407480
    void Number::Construct(Value& _this, unsigned argc, const Value* argv, bool /*extCall*/)
    {
        if (argc == 0)
        {
            _this.SetNumber(0.0);
            return;
        }
        if (argc == 1)
        {
            Value::Number v;
            if (argv[0].Convert2Number(v))
                _this.SetNumber(v);
        }
        else
        {
            VM& vm = GetVM();
            vm.ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, vm, "Number::Construct", 0, 1, argc));
        }
    }

    // @0x1424076a0
    void QName::Construct(Value& _this, unsigned argc, const Value* argv, bool extCall)
    {
        if (argc == 1)
        {
            const Traits& tr = GetVM().GetValueTraits(argv[0]);
            if (tr.GetTraitsType() == Traits_QName && tr.IsInstanceTraits())
            {
                _this = argv[0];
                return;
            }
        }
        Class::Construct(_this, argc, argv, extCall);
    }

    // @0x142407730
    void String::Construct(Value& _this, unsigned argc, const Value* argv, bool /*extCall*/)
    {
        ASString r = GetVM().GetStringManager().CreateEmptyString();
        if (argc > 0)
        {
            if (!argv[0].Convert2String(r))
                return;
        }
        _this = r;
    }

    // InstanceTraits::fl::XML::MakeInstanceText(t, str, NULL) (0x14241b7a0) as the exe inlines it into XML::Construct.
    static SF_FORCEINLINE Pickable<Instances::fl::XMLText> Sfr03MakeInstanceText(InstanceTraits::fl::XML& t,
                                                                                 const ASString& str)
    {
        return Pickable<Instances::fl::XMLText>(
            SF_HEAP_NEW(t.GetVM().GetMemoryHeap()) Instances::fl::XMLText(t, str, NULL));
    }

    // new XML(v): a deep copy of an XML value, the one item of a one-item list, the parse of markup, else a text
    // node holding v as a string (empty for no argument, null or undefined).
    // MS2-FUNCTIONAL: register allocation (the exe swaps rsi/rdi and r13/r14/r15 for argv, _this, argc and this) and the
    // order of the StringDataPtr stores before Parse
    // @0x1424077a0
    void XML::Construct(Value& _this, unsigned argc, const Value* argv, bool extCall)
    {
        VM& vm = GetVM();
        InstanceTraits::fl::XML& itr = static_cast<InstanceTraits::fl::XML&>(GetClassTraits().GetInstanceTraits());

        if (argc > 0)
        {
            const Value& v = argv[0];
            const Traits& tr = vm.GetValueTraits(v);
            const BuiltinTraitsType tt = tr.GetTraitsType();

            if (tr.IsClassTraits())
            {
                if (!extCall)
                    FUN_14241de40(reinterpret_cast<ValueStack*>(&vm.OpStack), argc);
                vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm, "XML::Construct"));
                return;
            }

            if (!v.IsNullOrUndefined() && tr.IsInstanceTraits())
            {
                switch (tt)
                {
                case Traits_Boolean:
                case Traits_SInt:
                case Traits_UInt:
                case Traits_Number:
                    {
                        ASString text = vm.GetStringManager().CreateEmptyString();
                        v.Convert2String(text).DoNotCheck();
                        _this = Sfr03MakeInstanceText(itr, text);
                    }
                    return;
                case Traits_String:
                    {
                        ASString text = v.AsString();
                        if (*ASUtils::SkipWhiteSpace(text.ToCStr(), text.GetSize()) != '<')
                        {
                            // Not markup: a single text node.
                            if (ignoreWhitespace)
                                text = ASString(text.TruncateWhitespaceNode());
                            InstanceTraits::fl::XML& titr =
                                static_cast<InstanceTraits::fl::XML&>(GetClassTraits().GetInstanceTraits());
                            _this = Sfr03MakeInstanceText(titr, text);
                        }
                        else
                        {
                            XMLParser parser(itr);
                            UPInt pos = 0;
                            if (parser.Parse(StringDataPtr(text.ToCStr(), text.GetSize()), pos))
                                _this.Assign(parser.CurrElement);
                            else
                            {
                                // Malformed markup gives an empty text node.
                                InstanceTraits::fl::XML& titr =
                                    static_cast<InstanceTraits::fl::XML&>(GetClassTraits().GetInstanceTraits());
                                Pickable<Instances::fl::XMLText> t =
                                    Sfr03MakeInstanceText(titr, vm.GetStringManager().CreateEmptyString());
                                _this = t;
                            }
                        }
                    }
                    return;
                case Traits_XML:
                    {
                        Pickable<Instances::fl::XML> copy = static_cast<Instances::fl::XML*>(v.GetObject())->DeepCopy(NULL);
                        _this = copy;
                    }
                    return;
                case Traits_XMLList:
                    {
                        const Instances::fl::XMLList& list = static_cast<const Instances::fl::XMLList&>(*v.GetObject());
                        if (list.List.GetSize() == 1)
                            _this.Assign(list.List[0]);
                        else
                        {
                            if (!extCall)
                                FUN_14241de40(reinterpret_cast<ValueStack*>(&vm.OpStack), argc);
                            vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm, "XML::Construct"));
                        }
                    }
                    return;
                default:
                    break;
                }
            }
        }

        _this = Sfr03MakeInstanceText(itr, vm.GetStringManager().CreateEmptyString());
    }

    // @0x142407bf0
    void XMLList::Construct(Value& _this, unsigned argc, const Value* argv, bool extCall)
    {
        if (argc == 1)
        {
            const Traits& tr = GetVM().GetValueTraits(argv[0]);
            if (tr.GetTraitsType() == Traits_XMLList && tr.IsInstanceTraits())
            {
                _this = argv[0];
                return;
            }
        }
        Class::Construct(_this, argc, argv, extCall);
    }

    // @0x142405b00
    void XML::Call(const Value& /*_this*/, Value& result, unsigned argc, const Value* const argv)
    {
        if (argc > 0)
        {
            const Traits& tr = GetVM().GetValueTraits(argv[0]);
            if (tr.IsInstanceTraits() && tr.GetTraitsType() == Traits_XML)
            {
                result = argv[0];
                return;
            }
        }
        Construct(result, argc, argv);
    }

    // @0x142407c80
    void int_::Construct(Value& _this, unsigned argc, const Value* argv, bool /*extCall*/)
    {
        if (argc > 0)
        {
            SInt32 v;
            if (argv[0].Convert2Int32(v))
                _this.SetSInt32(v);
        }
        else
            _this.SetSInt32(0);
    }

    // @0x142407d30
    void uint::Construct(Value& _this, unsigned argc, const Value* argv, bool /*extCall*/)
    {
        if (argc > 0)
        {
            UInt32 v;
            if (argv[0].Convert2UInt32(v))
                _this.SetUInt32(v);
        }
        else
            _this.SetUInt32(0);
    }
}} // namespace Classes::fl

namespace Classes
{
    // @0x142405bf0
    void UserDefined::CallStaticConstructor()
    {
        // The static initializer takes no arguments and runs on the class object itself.
        const SInt32 mbi_ind =
            GetFile().GetAbcFile().Methods.Info[GetClassInfo().stat_info.method_info_ind]->MethodBodyInfoInd;
        const ASString name = GetTraits().GetName();
        GetVM().AddFrame(Value(this), GetFile(), mbi_ind, Value(this), 0, NULL, true, GetTraits().InitScope,
                         GetTraits(), name + " class constructor");
    }

    // @0x1424071c0
    void Function::Construct(Value& _this, unsigned argc, const Value* argv, bool extCall)
    {
        if (argc > 0)
        {
            VM& vm = GetVM();
            return vm.ThrowEvalError(VM::Error(VM::eFunctionConstructorError, vm));
        }
        Class::Construct(_this, argc, argv, extCall);
    }
} // namespace Classes

}}} // namespace Scaleform::GFx::AS3

// SF_ECMA_dtostr: shortest round-trip ECMA-262 decimal form of val into buffer, returns its length (sfr_as3_19).
namespace Scaleform { namespace GFx { namespace AS3 {
SPInt Sfr31NumberToChars(char* out, int size, double d);
}}}


namespace Scaleform { namespace GFx { namespace AS3 {

namespace ClassTraits { namespace fl
{
    // @0x1424060c0
    bool Boolean::Coerce(const Value& value, Value& result) const
    {
        result.SetBool(value.Convert2Boolean());
        return true;
    }

    // @0x1424061b0
    bool Namespace::Coerce(const Value& value, Value& result) const
    {
        FUN_142508460(&GetInstanceTraits()).Construct(result, 1, &value);
        return !GetVM().IsException();
    }

    // @0x142406220
    bool String::Coerce(const Value& value, Value& result) const
    {
        if (value.IsNullOrUndefined())
        {
            result.Assign((ASStringNode*)NULL);
        }
        else
        {
            ASString r = GetVM().GetStringManager().CreateEmptyString();
            if (!value.Convert2String(r))
                return false;
            result = r;
        }
        return true;
    }

    // @0x142406360
    bool Number::CoerceValue(const Value& value, Value& result) const
    {
        Value::Number r;
        if (value.Convert2Number(r))
        {
            result.SetNumber(r);
            return true;
        }
        return false;
    }

    // @0x1424063e0
    bool int_::CoerceValue(const Value& value, Value& result) const
    {
        SInt32 r;
        if (value.Convert2Int32(r))
        {
            result.SetSInt32(r);
            return true;
        }
        return false;
    }

    // @0x142406460
    bool uint::CoerceValue(const Value& value, Value& result) const
    {
        UInt32 r;
        if (value.Convert2UInt32(r))
        {
            result.SetUInt32(r);
            return true;
        }
        return false;
    }
}} // namespace ClassTraits::fl

namespace ClassTraits
{
    // @0x142406140
    bool Function::Coerce(const Value& value, Value& result) const
    {
        return CoerceValue(value, result);
    }

    // @0x1424062f0
    bool Function::CoerceValue(const Value& value, Value& result) const
    {
        switch (value.GetKind())
        {
        case Value::kThunk:
        case Value::kVTableInd:
        case Value::kFunction:
        case Value::kThunkFunction:
        case Value::kThunkClosure:
        case Value::kVTableIndClosure:
            result = value;
            return true;
        case Value::kObject:
            if (const Object* obj = value.GetObject())
            {
                const AS3::Traits& tr = obj->GetTraits();
                if (tr.GetTraitsType() == Traits_Function && tr.IsInstanceTraits())
                {
                    result = value;
                    return true;
                }
            }
            break;
        default:
            break;
        }
        return Traits::CoerceValue(value, result);
    }
} // namespace ClassTraits

}}} // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 {

namespace InstanceTraits { namespace fl
{
    // @0x142403750
    void Boolean::AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        if (!_this.IsBool())
            return vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        result = _this;
    }

    // @0x142402710
    void Number::AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        UInt32 radix = 10;
        if (!_this.IsNumber())
            return vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        if (argc > 0 && !argv[0].IsUndefined())
        {
            if (!argv[0].Convert2UInt32(radix))
                return;
            if (radix < 2 || radix > 36)
                return vm.ThrowRangeError(VM::Error(VM::eInvalidRadixError, vm, radix));
        }
        const Value::Number num = _this.AsNumber();
        if (radix != 10 && !_this.IsNaNOrInfinity())
        {
            SInt32 v;
            if (!_this.Convert2Int32(v))
                return;
            LongFormatter f(v);
            f.SetBase(radix).SetBigLetters(false).Convert();
            const StringDataPtr s = f.GetResult();
            result = vm.GetStringManager().CreateString(s.ToCStr(), s.GetSize());
        }
        else
        {
            char buffer[40];
            const UPInt len = Sfr31NumberToChars(buffer, sizeof(buffer), num);
            result = vm.GetStringManager().CreateString(buffer, len);
        }
    }

    // Number.prototype.toLocaleString thunk (the "toLocaleString" entry of Number's method table): toString.
    // No member declared for it (the class header lists AS3toString only); the exe body is a tail jump.
    // @0x142402060
    void FUN_142402060(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        Number::AS3toString(ti, vm, _this, result, argc, argv);
    }

    // Shared body of int/uint toString: the value in the given radix (2..16).
    #define MS2_AS3_INT_TOSTRING(value) \
        if (!_this.IsInt() && !_this.IsUInt()) \
            return vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm)); \
        UInt32 radix = 10; \
        if (argc > 0 && !argv[0].IsUndefined()) \
        { \
            if (!argv[0].Convert2UInt32(radix)) \
                return; \
            if (radix < 2 || radix > 16) \
                return vm.ThrowRangeError(VM::Error(VM::eInvalidRadixError, vm, radix)); \
        } \
        LongFormatter f(value); \
        f.SetBase(radix).SetBigLetters(false).Convert(); \
        const StringDataPtr s = f.GetResult(); \
        result = vm.GetStringManager().CreateString(s.ToCStr(), s.GetSize())

    // @0x142402d50
    void int_::AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        MS2_AS3_INT_TOSTRING(static_cast<SInt32>(_this.AsInt()));
    }

    // @0x142402ed0
    void uint::AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        MS2_AS3_INT_TOSTRING(static_cast<UInt32>(_this.AsUInt()));
    }

    #undef MS2_AS3_INT_TOSTRING

    // Shared body of toFixed/toPrecision: format v with the given type and precision into result.
    #define MS2_AS3_FORMAT_DOUBLE(v, type, prec) \
        DoubleFormatter f(v); \
        f.SetType(DoubleFormatter::type).SetPrecision(prec).Convert(); \
        result = vm.GetStringManager().CreateString(f.GetResult().ToCStr(), f.GetSize())

    // @0x142401ba0
    void Number::AS3toFixed(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        UInt32 digits = 0;
        if (argc > 0 && !argv[0].Convert2UInt32(digits))
            return;
        if (digits > 20)
            return vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
        MS2_AS3_FORMAT_DOUBLE(_this.AsNumber(), FmtDecimal, digits);
    }

    // @0x142402180
    void Number::AS3toPrecision(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        UInt32 precision = 0;
        if (argc > 0 && !argv[0].Convert2UInt32(precision))
            return;
        if (precision == 0 || precision > 21)
            return vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
        MS2_AS3_FORMAT_DOUBLE(_this.AsNumber(), FmtSignificant, precision);
    }

    // @0x1424037c0
    void Number::AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        if (!_this.IsNumber())
            return vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        result = _this;
    }

    // @0x142401d00
    void int_::AS3toFixed(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        UInt32 digits = 0;
        if (argc > 0 && !argv[0].Convert2UInt32(digits))
            return;
        if (digits > 20)
            return vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
        MS2_AS3_FORMAT_DOUBLE(_this.AsInt(), FmtDecimal, digits);
    }

    // @0x1424022e0
    void int_::AS3toPrecision(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        UInt32 precision = 0;
        if (argc > 0 && !argv[0].Convert2UInt32(precision))
            return;
        if (precision == 0 || precision > 21)
            return vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
        MS2_AS3_FORMAT_DOUBLE(_this.AsInt(), FmtSignificant, precision);
    }

    // @0x142403a20
    void int_::AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        if (!_this.IsInt() && !_this.IsUInt())
            return vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        result.SetSInt32(_this.AsInt());
    }

    // @0x142401e60
    void uint::AS3toFixed(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        UInt32 digits = 0;
        if (argc > 0 && !argv[0].Convert2UInt32(digits))
            return;
        if (digits > 20)
            return vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
        MS2_AS3_FORMAT_DOUBLE(_this.AsUInt(), FmtDecimal, digits);
    }

    // @0x142402440
    void uint::AS3toPrecision(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        UInt32 precision = 0;
        if (argc > 0 && !argv[0].Convert2UInt32(precision))
            return;
        if (precision == 0 || precision > 21)
            return vm.ThrowRangeError(VM::Error(VM::eInvalidPrecisionError, vm));
        MS2_AS3_FORMAT_DOUBLE(_this.AsUInt(), FmtSignificant, precision);
    }

    // @0x142403ac0
    void uint::AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        if (!_this.IsInt() && !_this.IsUInt())
            return vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        result.SetUInt32(_this.AsUInt());
    }

    #undef MS2_AS3_FORMAT_DOUBLE
}} // namespace InstanceTraits::fl

}}} // namespace Scaleform::GFx::AS3

// ClassTraits::Traits::IsParentTypeOf: t is base or derives from it.
bool FUN_1425149a0(const Scaleform::GFx::AS3::ClassTraits::Traits& base, const Scaleform::GFx::AS3::ClassTraits::Traits& t);
// VM::IsOfType(v, class name).
bool FUN_1425145d0(Scaleform::GFx::AS3::VM& vm, const Scaleform::GFx::AS3::Value& v, const char* className);
// Multiname::IsAnyNamespace, out of line.
bool FUN_1424198b0(const Scaleform::GFx::AS3::Multiname& mn);
// The parts of str split at each delim (at most limit of them), as a new Array. 0x142424ca0
Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Array> FUN_142424ca0(Scaleform::GFx::AS3::VM& vm,
                                                                               const Scaleform::GFx::ASString& str,
                                                                               const char* delim, Scaleform::UInt32 limit);

namespace Scaleform { namespace GFx { namespace AS3 {

// SparseArray::PushBack, inlined (defined with Array.sort below).
static SF_INLINE void saPushBack03(SparseArray& sa, const Value& v);

namespace InstanceTraits { namespace fl
{
    // The [start, start + length) part of str, clamped to the string; a negative length means "to the end".
    static SF_INLINE ASString StringSubstring(StringManager& sm, const ASString& str, SInt32 start, SInt32 length)
    {
        if (length == 0)
            return sm.CreateEmptyString();
        if (start < 0)
            start = 0;
        const SInt32 len = (SInt32)str.GetLength();
        if (start >= len)
            return sm.CreateEmptyString();
        if (length < 0 || start + length > len)
            length = len - start;
        return ASString(str.SubstringNode(start, start + length));
    }

    // @0x1423ff660
    void String::AS3slice(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        StringManager& sm = vm.GetStringManager();
        ASString str = sm.CreateEmptyString();
        if (!_this.Convert2String(str))
            return;
        if (argc == 0)
        {
            result = str;
            return;
        }

        const SInt32 len = (SInt32)str.GetLength();
        SInt32 start = 0;
        SInt32 end = 0x7fffffff;
        Value::Number startNum, endNum;
        if (argc >= 1)
        {
            if (!argv[0].Convert2Number(startNum))
                return;
            start = (startNum > len) ? len : (SInt32)startNum;
            if (start < 0)
                start += len;
        }
        if (argc >= 2)
        {
            if (!argv[1].Convert2Number(endNum))
                return;
            end = (endNum > len) ? len : (SInt32)endNum;
            if (end < 0)
                end += len;
            if (end < start)
            {
                result = sm.CreateEmptyString();
                return;
            }
        }
        result = ASString(str.SubstringNode(start, end));
    }

    // SparseArray::PushBack with the ValueA PushBack inlined, as the exe has it in AS3split.
    static SF_INLINE void saSplitPushBack03(SparseArray& sa, const Value& v)
    {
        typedef ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> ValueData;
        if (sa.Length == sa.ValueA.GetSize())
        {
            ValueData& d = reinterpret_cast<ValueData&>(sa.ValueA);
            d.ResizeNoConstruct(d.pHeap, d.Size + 1);
            ::new (d.Data + d.Size - 1) Value(v);
        }
        else
        {
            sa.ValueHHighInd = sa.Length;
            sa.ValueH.Set(sa.ValueHHighInd, v);
        }
        ++sa.Length;
    }

    // RegExp.exec's result by value (the match object only tells whether there was a match).
    static SF_INLINE SPtr<Instances::fl::Object> saSplitExec03(Instances::fl::RegExp& re, const ASString& str)
    {
        SPtr<Instances::fl::Object> m;
        re.AS3exec(m, str);
        return m;
    }

    // @0x142400e50
    void String::AS3split(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        StringManager& sm = vm.GetStringManager();
        ASString str = sm.CreateEmptyString();
        if (!_this.Convert2String(str))
            return;

        Value delimiter;
        if (argc >= 1 && !argv[0].IsNullOrUndefined())
            delimiter = argv[0];

        UInt32 limit = 0x7fffffff;
        if (argc >= 2 && !argv[1].IsNullOrUndefined())
        {
            Value::Number nlimit;
            if (!argv[1].Convert2Number(nlimit))
                return;
            limit = (UInt32)nlimit;
        }

        if (delimiter.IsObject() && FUN_1425145d0(vm, delimiter, "RegExp"))
        {
            SPtr<Instances::fl::RegExp> pre = static_cast<Instances::fl::RegExp*>(delimiter.GetObject());
            pre->IsGlobal = true;

            // RegExp.source
            ASString src = pre->GetVM().GetStringManager().CreateEmptyString();
            src = pre->GetVM().GetStringManager().CreateString(pre->Pattern);
            if (!src.IsEmpty())
            {
                SPtr<Instances::fl::Array> parr = vm.MakeArray();
                unsigned next = 0;
                unsigned cnt = 0;
                while (saSplitExec03(*pre, str) && cnt++ < limit)
                {
                    const SInt32 matchOffset = pre->MatchOffset;
                    const SInt32 matchLength = pre->MatchLength;
                    {
                        ASString sub(str.SubstringNode(next, matchOffset));
                        Value vsub(sub);
                        saSplitPushBack03(parr->SA, vsub);
                    }
                    next = matchOffset + matchLength;
                }
                if (cnt < limit)
                {
                    ASString sub(str.SubstringNode(next, str.GetLength()));
                    Value vsub(sub);
                    saSplitPushBack03(parr->SA, vsub);
                }
                result = parr;
                return;
            }
            delimiter = src;
        }

        ASString delimStr = sm.CreateEmptyString();
        if (!delimiter.Convert2String(delimStr))
            return;
        result.Pick(FUN_142424ca0(vm, str, delimStr.ToCStr(), limit));
    }

    // @0x1424013f0
    void String::AS3substr(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        StringManager& sm = vm.GetStringManager();
        ASString str = sm.CreateEmptyString();
        if (!_this.Convert2String(str))
            return;

        Value::Number startNum, lengthNum;
        SInt32 start = 0;
        SInt32 length = -1;
        const unsigned len = str.GetLength();
        if (argc >= 1)
        {
            if (!argv[0].Convert2Number(startNum))
                return;
            start = (startNum > len) ? (SInt32)len : (SInt32)startNum;
            if (start < 0)
                start += len;
        }
        if (argc >= 2)
        {
            if (!argv[1].Convert2Number(lengthNum))
                return;
            length = (lengthNum > len) ? (SInt32)len : (SInt32)lengthNum;
            // Unlike substring, a negative length gives the empty string.
            if (length < 0)
                length = 0;
        }
        result = StringSubstring(sm, str, start, length);
    }

    // @0x1424015b0
    void String::AS3substring(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        StringManager& sm = vm.GetStringManager();
        ASString str = sm.CreateEmptyString();
        if (!_this.Convert2String(str))
            return;

        const unsigned len = str.GetLength();
        Value::Number startNum = 0;
        Value::Number endNum = 0x7fffffff;
        if (argc >= 1 && !argv[0].Convert2Number(startNum))
            return;
        if (argc >= 2 && !argv[1].Convert2Number(endNum))
            return;

        const Value vs(startNum);
        if (vs.IsNaN())
            startNum = NumberUtil::NEGATIVE_INFINITY();
        const Value ve(endNum);
        if (ve.IsNaN())
            endNum = NumberUtil::NEGATIVE_INFINITY();

        if (endNum == startNum)
        {
            result = sm.CreateEmptyString();
            return;
        }

        SInt32 start = (startNum > len) ? (SInt32)len : (SInt32)startNum;
        SInt32 end = (endNum > len) ? (SInt32)len : (SInt32)endNum;
        if (end < start)
            Alg::Swap(start, end);
        if (start < 0)
            start = 0;
        const SInt32 length = end - start;
        result = StringSubstring(sm, str, start, length);
    }
}} // namespace InstanceTraits::fl

}}} // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Classes { namespace fl
{
    // @0x142405670
    void Date::Call(const Value& _this, Value& result, unsigned argc, const Value* const argv)
    {
        Value::Number timeValue;
        SInt32 localTZA;
        char buffer[128];
        {
            // Instances::fl::Date::GetCurrentTimeValue, inlined.
            __timeb64 tb;
            TIME_ZONE_INFORMATION tzi;
            _ftime64(&tb);
            GetTimeZoneInformation(&tzi);
            localTZA = tzi.Bias * -60000;
            timeValue = static_cast<Value::Number>(tb.time) * 1000.0 + tb.millitm;
        }
        const UPInt len = Instances::fl::Date::formatDateTimeString(buffer, sizeof(buffer), timeValue, localTZA, true, true, false);
        result = GetVM().GetStringManager().CreateString(buffer, len);
    }

    // @0x142405a80
    void RegExp::Call(const Value& _this, Value& result, unsigned argc, const Value* const argv)
    {
        Construct(result, argc, argv);
        Instances::fl::RegExp* re = static_cast<Instances::fl::RegExp*>(result.GetObject());
        result = re->ToString();
    }
}} // namespace Classes::fl

}}} // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl
{
    // @0x142408710
    Value::Number Date::DayFromYear(Value::Number year)
    {
        return ::floor((year - 1969.0) * 0.25) + (year - 1970.0) * 365.0 - ::floor((year - 1901.0) / 100.0) +
               ::floor((year - 1601.0) / 400.0);
    }

    // @0x1424085c0
    SInt32 Date::DateFromTime(Value::Number t)
    {
        const Value::Number year = YearFromTime(t);
        SInt32 day = static_cast<SInt32>(::floor(t / 86400000.0) - DayFromYear(year));
        const SInt32 y = static_cast<SInt32>(year);
        const bool leap = (y % 4) == 0 && ((y % 100) != 0 || (y % 400) == 0);
        const SInt32 month = MonthFromYearDay(y, day);
        ++day;
        if (month > 0)
            day -= *(Months[leap ? 1 : 0] + month - 1);
        return day;
    }
}}}}}


namespace Scaleform { namespace GFx { namespace AS3
{
    // @0x142405480
    const Value& SparseArray::At(UPInt ind) const
    {
        if (ind < ValueA.GetSize())
            return ValueA[ind];
        else if (ind < ValueHLowInd || ind > ValueHHighInd)
            return DefaultValue;
        else
        {
            const Value* vp;

            // Through the non-const Get, which keeps the exe's cmove null select of the node.
            if ((vp = const_cast<SparseArray*>(this)->ValueH.Get(ind)) != NULL)
                return *vp;
            else
                return DefaultValue;
        }
    }

    // @0x1424051b0
    void SparseArray::Assign(const SparseArray& other)
    {
        if (this != &other)
        {
            Length = other.Length;
            ValueHLowInd = other.ValueHLowInd;
            ValueHHighInd = other.ValueHHighInd;
            ValueH = other.ValueH;
            ValueA = other.ValueA;
        }
    }

    // MS2-FUNCTIONAL: the inlined FixedSizeHash of ValueH.Set reads the key bytes in another order (same hash)
    // @0x1424046c0
    void SparseArray::Append(const ValueArrayDH& x)
    {
        const UPInt size = x.GetSize();
        if (Length == ValueA.GetSize())
        {
            ValueA.Append(x);
            Length = ValueA.GetSize();
        }
        else
        {
            for (UPInt i = 0; i < size; ++i)
            {
                ValueHHighInd = Length;
                ValueH.Set(ValueHHighInd, x[i]);
                ++Length;
            }
        }
    }

    // @0x1424048a0
    void SparseArray::Append(const ValueArray& x, UPInt ind, UPInt num)
    {
        const UPInt sizeX = x.GetSize();
        if (Length == ValueA.GetSize())
        {
            for (UPInt i = 0; i < num && (ind + i) < sizeX; ++i)
                ValueA.PushBack(x[ind + i]);
            Length = ValueA.GetSize();
        }
        else
        {
            for (UPInt i = 0; i < num && (ind + i) < sizeX; ++i)
            {
                ValueHHighInd = Length;
                ValueH.Set(ValueHHighInd, x[ind + i]);
                ++Length;
            }
        }
    }

    // @0x1424043e0
    void SparseArray::Append(const SparseArray& other, UPInt ind, UPInt num)
    {
        const UPInt sizeO = other.GetSize();
        if (Length == ValueA.GetSize())
        {
            for (UPInt i = 0; i < num && (ind + i) < sizeO; ++i)
                ValueA.PushBack(other.At(ind + i));
            Length = ValueA.GetSize();
        }
        else
        {
            for (UPInt i = 0; i < num && (ind + i) < sizeO; ++i)
            {
                ValueHHighInd = Length;
                ValueH.Set(ValueHHighInd, other.At(ind + i));
                ++Length;
            }
        }
    }

    // @0x142404b20
    void SparseArray::Append(unsigned argc, const Value* argv)
    {
        if (Length == ValueA.GetSize())
        {
            for (unsigned i = 0; i < argc; ++i)
                ValueA.PushBack(argv[i]);
            Length = ValueA.GetSize();
        }
        else
        {
            for (unsigned i = 0; i < argc; ++i)
            {
                ValueHHighInd = Length;
                ValueH.Set(ValueHHighInd, argv[i]);
                ++Length;
            }
        }
    }

    // @0x14240b510
    void SparseArray::ForEach(ArrayFunc& f) const
    {
        const UPInt sizeA = ValueA.GetSize();
        for (UInt32 i = 0; i < sizeA; ++i)
            f(i, ValueA[i]);

        HashDH<UPInt, Value>::ConstIterator it = ValueH.Begin();
        while (!it.IsEnd())
        {
            f(static_cast<UInt32>(it->First), it->Second);
            ++it;
        }
    }

    // SparseArray::PushBack (0x14241e4b0, sfr_as3_04), which the exe inlines into CutHash/CutMultipleAt.
    static SF_INLINE void saCutPushBack(SparseArray& sa, const Value& v)
    {
        if (sa.Length == sa.ValueA.GetSize())
            sa.ValueA.PushBack(v);
        else
        {
            sa.ValueHHighInd = sa.Length;
            sa.ValueH.Set(sa.ValueHHighInd, v);
        }
        ++sa.Length;
    }

    // The exe's index steps down from first_ind until it wraps past 0 (keys below first_ind then count as past the
    // cut and move down by offset); kept as is.
    // @0x142407e30
    void SparseArray::CutHash(UPInt first_ind, UPInt cut_num, UPInt offset, SparseArray* deleted)
    {
        Value v;
        for (UPInt i = first_ind; i <= ValueHHighInd; --i)
        {
            if (ValueH.Get(i, &v))
            {
                ValueH.Remove(i);
                if (i - first_ind >= cut_num)
                    ValueH.Set(i - offset, v);
                else if (deleted)
                    saCutPushBack(*deleted, v);
            }
        }
    }

    // @0x142408230
    void SparseArray::CutMultipleAt(UPInt pos, UPInt count, SparseArray* deleted)
    {
        if (count == 0)
            return;

        if (pos < ValueA.GetSize())
        {
            const UPInt count_a = Alg::Min(count, ValueA.GetSize() - pos);
            if (deleted)
            {
                for (UPInt i = pos; i < pos + count_a; ++i)
                    saCutPushBack(*deleted, ValueA[i]);
            }
            ValueA.RemoveMultipleAt(pos, count_a);
        }

        if (ValueHLowInd)
        {
            if (ValueHLowInd < pos + count)
            {
                if (ValueHHighInd < pos + count)
                {
                    // Every hashed value is at or past pos: the hash empties.
                    while (ValueH.GetSize() > 0)
                    {
                        HashDH<UPInt, Value>::Iterator it = ValueH.Begin();
                        if (deleted)
                            saCutPushBack(*deleted, it->Second);
                        ValueH.Remove(it->First);
                    }
                    ValueHHighInd = 0;
                    ValueHLowInd = 0;
                }
                else
                {
                    CutHash(ValueHLowInd, pos - ValueHLowInd + count, count, deleted);
                    ValueHLowInd = ValueH.Begin()->First;
                    // As the exe: the bound is read again through the end iterator (a null hash), which faults.
                    ValueHLowInd = ValueH.End()->First;
                }
            }
            else
            {
                MoveHashLeft(ValueHLowInd, count);
                // The exe moves the low bound down twice (the high bound stays).
                ValueHLowInd -= count;
                ValueHLowInd -= count;
            }
        }

        Length = ValueHHighInd ? ValueHHighInd + 1 : ValueA.GetSize();
    }
}}}

namespace Scaleform { namespace GFx { namespace AS3
{
    // MS2-FUNCTIONAL: exe reads CaseInsensitive before the Desc branch (register/scheduling only)
    // The SDK's inline ASString::LocaleCompare_CaseCheck(const ASString&, bool) (GFx_ASString.h).
    static SF_INLINE int LocaleCompare_CaseCheck(const ASString& self, const ASString& str, bool caseSensitive)
    {
        return self.LocaleCompare_CaseCheck(str.ToCStr(), str.GetLength(), caseSensitive);
    }

    // @0x1424066d0
    int CompareAsString::Compare(const ASString& a, const ASString& b) const
    {
        if (UseLocale)
        {
            if (Desc)
                return LocaleCompare_CaseCheck(b, a, !CaseInsensitive);

            return LocaleCompare_CaseCheck(a, b, !CaseInsensitive);
        }

        int result = 0;
        if (CaseInsensitive)
            result = String::CompareNoCase(a.ToCStr(), b.ToCStr());
        else
            result = strcmp(a.ToCStr(), b.ToCStr());

        if (Desc)
            result = -result;

        return result;
    }

    namespace InstanceTraits { namespace fl
    {
        // @0x142407090
        SInt32 String::Compare(ASString& l, ASString& r)
        {
            SInt32 result = 0;

            if (l == r)
                return 0;

            const char* l_str = l.ToCStr();
            const char* r_str = r.ToCStr();

            UInt32 l_char = UTF8Util::DecodeNextChar(&l_str);
            UInt32 r_char = UTF8Util::DecodeNextChar(&r_str);

            while (!result && l_char && r_char)
            {
                result = r_char - l_char;

                if (!result)
                {
                    l_char = UTF8Util::DecodeNextChar(&l_str);
                    r_char = UTF8Util::DecodeNextChar(&r_str);
                }
            }

            if (!result && l_char != r_char)
            {
                if (r_char == 0)
                    result = -1;
                else
                    result = 1;
            }

            return result;
        }
    }}
}}}

// ---- Array.sort: the elements are collected (as numbers, strings or element pointers), sorted, then copied back

namespace Scaleform { namespace GFx { namespace AS3
{

    // Array.sort option bits.
    enum
    {
        SortFlags_CaseInsensitive    = 0x1,
        SortFlags_Descending         = 0x2,
        SortFlags_UniqueSort         = 0x4,
        SortFlags_ReturnIndexedArray = 0x8,
        SortFlags_Numeric            = 0x10,
        SortFlags_Locale             = 0x400
    };

    // numeric ordering of the keys. 1 byte, passed by value.
    class CompareAsNumber
    {
    public:
        CompareAsNumber(bool desc) : Desc(desc) {}

        bool operator()(const NumberValueTriple& a, const NumberValueTriple& b) const
        {
            if (Desc)
                return b.First < a.First;
            return a.First < b.First;
        }
        bool Equal(const NumberValueTriple& a, const NumberValueTriple& b) const { return a.First == b.First; }

    private:
        CompareAsNumber& operator=(const CompareAsNumber&);

        const bool Desc;
    };

    // string ordering of the keys, by CompareAsString::Compare.
    class CompareAsStringTriple
    {
    public:
        CompareAsStringTriple(bool desc, bool ci, bool use_locale) : Cmp(desc, ci, use_locale) {}

        bool operator()(const StringValueTriple& a, const StringValueTriple& b) const { return Cmp.Compare(a.First, b.First) < 0; }
        bool Equal(const StringValueTriple& a, const StringValueTriple& b) const { return Cmp.Compare(a.First, b.First) == 0; }

    private:
        CompareAsStringTriple& operator=(const CompareAsStringTriple&);

        CompareAsString Cmp;
    };

    // SparseArray::PushBack (0x14241e4b0, sfr_as3_04), which the exe inlines into Array.sort.
    static SF_INLINE void PushBackInline(SparseArray& sa, const Value& v)
    {
        if (sa.Length == sa.ValueA.GetSize())
            sa.ValueA.PushBack(v);
        else
        {
            sa.ValueHHighInd = sa.Length;
            sa.ValueH.Set(sa.ValueHHighInd, v);
        }
        ++sa.Length;
    }

    // @0x142406e70
    int CompareValuePtr::Compare(const Value& a, const Value& b) const
    {
        Value result;
        Value argv[2] = {a, b};
        VM& vm = Vm;
        const Value& _this = Value::GetUndefined();

        vm.ExecuteInternalUnsafe(Func, _this, result, 2, argv, false);
        if (Vm.IsException())
            return 0;

        Value::Number n;
        if (!result.Convert2Number(n))
            return 0;
        if (NumberUtil::IsNEGATIVE_INFINITY(n))
            return -1;
        if (NumberUtil::IsPOSITIVE_INFINITY(n))
            return 1;
        if (NumberUtil::IsNEGATIVE_ZERO(n))
            return -1;
        if (NumberUtil::IsPOSITIVE_ZERO(n))
            return 1;
        return n == 0.0 ? 0 : (n < 0.0 ? -1 : 1);
    }

    namespace Instances { namespace fl
    {
        // @0x1423ffba0
        void Array::AS3sort(Value& result, unsigned argc, const Value* argv)
        {
            Value compareFunction;
            SInt32 flags = 0;

            if (argc > 0)
            {
                if (argv[0].IsCallable())
                    compareFunction = argv[0];
                else if (!argv[0].Convert2Int32(flags))
                    return;
            }
            if (argc > 1)
                if (!argv[1].Convert2Int32(flags))
                    return;

            SparseArray newSA(GetVM().GetMemoryHeap());

            if (!compareFunction.IsNullOrUndefined())
            {
                ArrayDH<ValuePtrPair> pairs(GetVM().GetMemoryHeap());
                ValuePtrCollector vc(pairs);
                SA.ForEach(vc);

                CompareValuePtr functor(GetVM(), compareFunction);
                Alg::QuickSortSafe(pairs, functor);
                const UPInt size = pairs.GetSize();

                if (flags & SortFlags_UniqueSort)
                {
                    for (UInt32 i = 1; i < size; ++i)
                    {
                        if (functor.Equal(pairs[i - 1], pairs[i]))
                        {
                            result.SetNull();
                            return;
                        }
                    }
                }

                if (flags & SortFlags_ReturnIndexedArray)
                    for (UPInt i = 0; i < size; ++i)
                        PushBackInline(newSA, Value(pairs[i].Second));
                else
                    for (UPInt i = 0; i < size; ++i)
                        PushBackInline(newSA, *pairs[i].First);

                if (size < GetSize())
                    newSA.Resize(GetSize());
            }
            else if (flags & SortFlags_Numeric)
            {
                ArrayDH<NumberValueTriple> pairs(GetVM().GetMemoryHeap());
                Value2NumberCollector vc(pairs);
                SA.ForEach(vc);

                CompareAsNumber functor((flags & SortFlags_Descending) != 0);
                Alg::QuickSortSafe(pairs, functor);
                const UPInt size = pairs.GetSize();

                if (flags & SortFlags_UniqueSort)
                {
                    for (UInt32 i = 1; i < size; ++i)
                    {
                        if (functor.Equal(pairs[i - 1], pairs[i]))
                        {
                            result.SetNull();
                            return;
                        }
                    }
                }

                if (flags & SortFlags_ReturnIndexedArray)
                    for (UPInt i = 0; i < size; ++i)
                        PushBackInline(newSA, Value(pairs[i].Third));
                else
                    for (UPInt i = 0; i < size; ++i)
                        PushBackInline(newSA, *pairs[i].Second);

                if (size < GetSize())
                    newSA.Resize(GetSize());
            }
            else
            {
                ArrayDH<StringValueTriple> pairs(GetVM().GetMemoryHeap());
                Value2StrCollector vc(GetVM(), pairs);
                SA.ForEach(vc);

                CompareAsStringTriple functor((flags & SortFlags_Descending) != 0,
                                               (flags & SortFlags_CaseInsensitive) != 0,
                                               (flags & SortFlags_Locale) != 0);
                Alg::QuickSortSafe(pairs, functor);
                const UPInt size = pairs.GetSize();

                if (flags & SortFlags_UniqueSort)
                {
                    for (UInt32 i = 1; i < size; ++i)
                    {
                        if (functor.Equal(pairs[i - 1], pairs[i]))
                        {
                            result.SetNull();
                            return;
                        }
                    }
                }

                if (flags & SortFlags_ReturnIndexedArray)
                    for (UPInt i = 0; i < size; ++i)
                        PushBackInline(newSA, Value(pairs[i].Third));
                else
                    for (UPInt i = 0; i < size; ++i)
                        PushBackInline(newSA, *pairs[i].Second);

                if (size < GetSize())
                    newSA.Resize(GetSize());
            }

            if (flags & SortFlags_ReturnIndexedArray)
            {
                Pickable<Instances::fl::Array> newArr = GetVM().MakeArray();
                result.Pick(newArr);
                newArr->SA.Assign(newSA);
            }
            else
            {
                SA.Assign(newSA);
                result.Assign(this);
            }
        }
    }}
}}}

namespace Scaleform { namespace GFx { namespace AS3
{
    // @0x142406120
    bool ClassTraits::ClassClass::Coerce(const Value& value, Value& result) const
    {
        result.Assign(value);
        return true;
    }

    // @0x1424057c0
    void Instances::FunctionBase::Call(const Value& _this, Value& result, unsigned argc, const Value* const argv)
    {
        Value r = Value::GetUndefined();
        ExecuteUnsafe(_this, r, argc, argv);
        r.Swap(result);
    }

    // @0x142407230
    void Instances::FunctionBase::Construct(Value& _this, unsigned argc, const Value* argv, bool /*extCall*/)
    {
        // A constructor call runs the body on a new plain object and keeps that object, not the returned value.
        _this = GetVM().MakeObject();
        Execute(_this, argc, argv, true);
    }

    // Slot 21 is the shared empty body at 0x14240ad10 (a folded `ret 0`, owned by no unit).
    void Instances::FunctionBase::ExecuteUnsafe(const Value& /*_this*/, Value& /*result*/, unsigned /*argc*/,
                                                const Value* /*argv*/)
    {
    }

    // Slot 22 is the shared empty body at 0x14240a490 (a folded `ret 0`, owned by no unit).
    void Instances::FunctionBase::Execute(const Value& /*_this*/, unsigned /*argc*/, const Value* /*argv*/,
                                          bool /*discard_result*/)
    {
    }

    // @0x1424058a0
    void Instances::fl::GlobalObject::Call(const Value& _this, Value& result, unsigned argc, const Value* const argv)
    {
        GetVM().ThrowTypeError(VM::Error(VM::eCallOfNonFunctionError, GetVM(),
                                         GetVM().GetValueTraits(_this).GetName().ToCStr()));
    }

    // @0x1424072a0
    void Instances::fl::GlobalObject::Construct(Value& _this, unsigned argc, const Value* argv, bool extCall)
    {
        GetVM().ThrowTypeError(VM::Error(VM::eConstructOfNonFunctionError, GetVM()));
    }
}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl
{
    // @0x142402910
    void QName::AS3toString(ASString& result)
    {
        if (Ns.GetPtr() == NULL)
        {
            const String s = String("*::") + String(LocalName.ToCStr(), LocalName.GetSize());
            result.AssignNode(result.GetManager()->CreateStringNode(s.ToCStr(), s.GetSize()));
        }
        else if (Ns->GetUri().IsEmpty())
            result = LocalName;
        else
        {
            result = Ns->GetUri();
            result += "::";
            result += LocalName;
        }
    }
}}}}}


namespace Scaleform { namespace GFx { namespace AS3 {

// The exe inlines SparseArray::At and PushBack into the Array natives (same as sfr_as3_02).
static SF_INLINE const Value& saAt03(const SparseArray& sa, UPInt ind)
{
    if (ind < sa.ValueA.GetSize())
        return sa.ValueA[ind];
    if (ind >= sa.ValueHLowInd && ind <= sa.ValueHHighInd)
    {
        // The non-const Get, as in SparseArray::At (it keeps the exe's cmove null select).
        if (const Value* v = const_cast<SparseArray&>(sa).ValueH.Get(ind))
            return *v;
    }
    return sa.DefaultValue;
}

static SF_INLINE void saPushBack03(SparseArray& sa, const Value& v)
{
    if (sa.Length == sa.ValueA.GetSize())
        sa.ValueA.PushBack(v);
    else
    {
        sa.ValueHHighInd = sa.Length;
        sa.ValueH.Set(sa.ValueHHighInd, v);
    }
    ++sa.Length;
}

namespace Instances { namespace fl
{
    // @0x1423ff400
    void Array::AS3shift(Value& result)
    {
        if (SA.GetSize() == 0)
        {
            result.SetUndefined();
            return;
        }
        result = SA.At(0);
        SA.ShiftLeft();
    }

    // MS2-FUNCTIONAL: SDK clamp order (start += size; Max; end += size; Min). Only register choice differs: the exe keeps
    // this in rdi and the index in rsi (ours the reverse), and the inlined SparseArray ctor loads the heap via rcx/rdx.
    // @0x1423ff4d0
    void Array::AS3slice(SPtr<Instances::fl::Array>& result, SInt32 startIndex, SInt32 endIndex)
    {
        InstanceTraits::Traits& itr = GetInstanceTraits();
        Array* arr = new(itr.Alloc()) Array(itr);
        result.Pick(arr);
        if (startIndex < 0)
            startIndex += static_cast<SInt32>(SA.GetSize());
        startIndex = Alg::Max<SInt32>(0, startIndex);
        if (endIndex < 0)
            endIndex += static_cast<SInt32>(SA.GetSize());
        endIndex = Alg::Min<SInt32>(static_cast<SInt32>(SA.GetSize()), endIndex);
        for (SInt32 i = startIndex; i < endIndex; ++i)
            saPushBack03(arr->SA, saAt03(SA, i));
    }

    // @0x1423ff800
    void Array::AS3some(bool& result, const Value& callback, const Value& thisObject)
    {
        if (!callback.IsNullOrUndefined())
        {
            Value _this(thisObject.IsNullOrUndefined() ? callback : thisObject);
            for (UPInt i = 0; i < SA.GetSize(); ++i)
            {
                Value argv[3] = {saAt03(SA, i), Value(static_cast<UInt32>(i)), Value(this)};
                if (!callback.IsCallable())
                    break;
                Value r;
                GetVM().ExecuteInternalUnsafe(callback, _this, r, 3, argv, false);
                if (GetVM().IsException())
                    break;
                if (!r.IsBool() || r.AsBool() == true)
                {
                    result = true;
                    return;
                }
            }
        }
        result = false;
    }

    // SDK body (AS3_Obj_Array.cpp); the new array's pointer is read once, before Pick
    // @0x142400d30
    void Array::AS3splice(Value& result, unsigned argc, const Value* argv)
    {
        SInt32 startIndex = 0;
        if (argc > 0)
            if (!argv[0].Convert2Int32(startIndex))
                return;

        if (startIndex < 0)
            startIndex += static_cast<SInt32>(SA.GetSize());

        startIndex = Alg::Max<SInt32>(0, startIndex);

        UInt32 deleteCount = static_cast<UInt32>(SA.GetSize());

        if (argc > 1)
        {
            if (!argv[1].Convert2UInt32(deleteCount))
                return;
        }
        else
            deleteCount -= startIndex;

        InstanceTraits::fl::Array& itr = static_cast<InstanceTraits::fl::Array&>(GetInstanceTraits());
        Pickable<Array> r = itr.MakeInstance(itr);
        Array* arr = r.GetPtr();
        result.Pick(arr);
        SA.CutMultipleAt(startIndex, deleteCount, arr ? &arr->SA : NULL);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(SA.GetSize()), startIndex);
            SA.Insert(startIndex, argc - 2, argv + 2);
        }
    }
}}
}}}

namespace Scaleform { namespace GFx { namespace AS3 {

// FindObjProperty: the slot or dynamic value named mn of the object a value stands for (sfr_as3_17). 0x142501b00
void Sfr33FindObjProperty(PropRef& result, VM& vm, const Value& value, const Multiname& mn, int attr);

// ---- Array.sortOn: elements ordered by one or more named properties, each with its own option bits
namespace
{
    // A property lookup that found something (same test as sfr_as3_17 Sfr33PropFound).
    SF_INLINE bool PropRefFound03(const PropRef& prop)
    {
        return prop.This.GetKind() != Value::kUndefined && reinterpret_cast<UPInt>(prop.pValue) != 1 &&
               !((static_cast<UByte>(reinterpret_cast<UPInt>(prop.pValue) >> 1) & 1) &&
                 (reinterpret_cast<UPInt>(prop.pValue) & ~UPInt(2)) == 0);
    }
}

    // The first field both elements have and that differs decides; a failed read compares equal.
    // @0x1424067e0
    int CompareOn::Compare(const Value& a, const Value& b) const
    {
        int result = 0;
        const UPInt size = Names.GetSize();
        for (UPInt i = 0; i < size && result == 0; ++i)
        {
            Multiname mn(Vm.GetPublicNamespace(), Names[i]);
            PropRef propA;
            PropRef propB;
            Sfr33FindObjProperty(propA, Vm, a, mn, 0);
            Sfr33FindObjProperty(propB, Vm, b, mn, 0);
            if (PropRefFound03(propA) && PropRefFound03(propB))
            {
                Value va;
                Value vb;
                if (!propA.GetSlotValueUnsafe(Vm, va) || !propB.GetSlotValueUnsafe(Vm, vb))
                    break;

                const UInt32 flags = Flags[i];
                const bool descending = (flags & SortFlags_Descending) != 0;
                int r;
                if (flags & SortFlags_Numeric)
                {
                    Value::Number na = 0.0;
                    Value::Number nb = 0.0;
                    if (!va.Convert2Number(na) || !vb.Convert2Number(nb))
                        break;
                    r = static_cast<int>(na - nb);
                }
                else
                {
                    ASString sa = Vm.GetStringManager().CreateEmptyString();
                    ASString sb = sa;
                    if (!va.Convert2String(sa) || !vb.Convert2String(sb))
                        break;
                    const bool caseSensitive = (flags & SortFlags_CaseInsensitive) == 0;
                    if (flags & SortFlags_Locale)
                        r = sa.LocaleCompare_CaseCheck(sb.ToCStr(), sb.GetLength(), caseSensitive);
                    else if (caseSensitive)
                        r = strcmp(sa.ToCStr(), sb.ToCStr());
                    else
                        r = String::CompareNoCase(sa.ToCStr(), sb.ToCStr());
                }
                result = descending ? -r : r;
            }
        }
        return result;
    }

namespace Instances { namespace fl
{
    // fieldName is a name or an array of names; options is one set of option bits for all of them or an array with
    // one per name (ignored unless the lengths agree). The first name's bits decide unique / indexed-array result.
    // @0x142400500
    void Array::AS3sortOn(SPtr<Instances::fl::Array>& result, const Value& fieldName, const Value& options)
    {
        MemoryHeap* heap = GetVM().GetMemoryHeap();
        ASString tmp = GetVM().GetStringManager().CreateEmptyString();
        ValueArrayDH fields(heap);
        ArrayDH<UInt32> flags(heap);

        const Traits& tr = GetVM().GetValueTraits(fieldName);
        if (tr.GetTraitsType() == Traits_Array && tr.IsInstanceTraits())
        {
            Instances::fl::Array* arr = static_cast<Instances::fl::Array*>(fieldName.GetObject());

            for (UPInt i = 0; i < arr->GetSize(); ++i)
            {
                if (!saAt03(arr->SA, i).Convert2String(tmp))
                    return;

                fields.PushBack(tmp);
            }
        }
        else
        {
            if (!fieldName.Convert2String(tmp))
                return;

            fields.PushBack(tmp);
        }

        flags.Resize(fields.GetSize());
        for (UPInt i = 0; i < flags.GetSize(); ++i)
            flags[i] = 0;

        if (!options.IsNullOrUndefined())
        {
            const Traits& tr = GetVM().GetValueTraits(options);
            if (tr.GetTraitsType() == Traits_Array && tr.IsInstanceTraits())
            {
                Instances::fl::Array* arr = static_cast<Instances::fl::Array*>(options.GetObject());

                if (arr->GetSize() == fields.GetSize())
                {
                    for (UPInt i = 0; i < arr->GetSize() && i < flags.GetSize(); ++i)
                    {
                        UInt32 num;

                        if (!saAt03(arr->SA, i).Convert2UInt32(num))
                            return;

                        flags[i] = num;
                    }
                }
            }
            else
            {
                UInt32 flag_set;
                if (!options.Convert2UInt32(flag_set))
                    return;

                for (UPInt i = 0; i < flags.GetSize(); ++i)
                    flags[i] = flag_set;
            }
        }

        {
            SparseArray newSA(heap);

            ArrayDH<ValuePtrPair> pairs(GetVM().GetMemoryHeap());
            ValuePtrCollector vc(pairs);
            SA.ForEach(vc);

            CompareOn functor(GetVM(), fields, flags);
            Alg::QuickSortSafe(pairs, functor);

            const UInt32 cur_flags = flags[0];
            const UPInt size = pairs.GetSize();

            if (cur_flags & SortFlags_UniqueSort)
            {
                for (UInt32 i = 1; i < size; ++i)
                {
                    if (functor.Equal(pairs[i - 1], pairs[i]))
                    {
                        result = NULL;
                        return;
                    }
                }
            }

            {
                if (cur_flags & SortFlags_ReturnIndexedArray)
                    for (UPInt i = 0; i < size; ++i)
                        saPushBack03(newSA, Value(pairs[i].Second));
                else
                    for (UPInt i = 0; i < size; ++i)
                        saPushBack03(newSA, *pairs[i].First);

                if (size < GetSize())
                    newSA.Resize(GetSize());
            }

            if (cur_flags & SortFlags_ReturnIndexedArray)
            {
                Pickable<Instances::fl::Array> newArr = GetVM().MakeArray();
                result = newArr;
                newArr->SA.Assign(newSA);
            }
            else
            {
                SA.Assign(newSA);
                result = this;
            }
        }
    }
}}
}}}


namespace Scaleform { namespace GFx { namespace AS3 {
// The body of the XMLList MakeInstance (out of line in sfr_as3_04), which the exe inlines into AS3text. A free
// function, not an inline MakeInstance definition: cl emits some unit-local inline copies even when every call is
// inlined, and an emitted MakeInstance clashes with sfr_as3_04's in the fullexe link (LNK2005).
static __forceinline Pickable<Instances::fl::XMLList> MS2_MakeXMLList(InstanceTraits::fl::XMLList& t)
{
    return Pickable<Instances::fl::XMLList>(new(t.Alloc()) Instances::fl::XMLList(t));
}

namespace Instances { namespace fl
{
    // A new list of the text children.
    // @0x1424018e0
    __declspec(noinline) void XML::AS3text(SPtr<XMLList>& result)
    {
        InstanceTraits::fl::XMLList& itr = static_cast<InstanceTraits::fl::XMLList&>(
            GetVM().GetXMLSupport().GetClassTraitsXMLList()->GetInstanceTraits());
        XMLList* list = MS2_MakeXMLList(itr).GetPtr();
        result.Pick(list);
        GetChildren(*list, kText);
    }

    // @0x1424018c0
    SPtr<XMLList> XML::AS3text()
    {
        SPtr<XMLList> result;
        AS3text(result);
        return result;
    }

    // SDK XMLList::MakeInstance(), which the exe inlines into AS3text
    static __forceinline Pickable<XMLList> MS2_MakeXMLListLike(XMLList& self)
    {
        InstanceTraits::fl::XMLList& itr = static_cast<InstanceTraits::fl::XMLList&>(self.GetInstanceTraits());

        if (self.TargetNamespace && self.TargetObject && self.TargetProperty)
            return itr.MakeInstance(itr, *self.TargetObject, ASString(self.TargetProperty), *self.TargetNamespace);

        return MS2_MakeXMLList(itr);
    }

    // A new list (with this list's target, when it has one) of the text children of every item.
    // @0x1424019b0
    void XMLList::AS3text(SPtr<XMLList>& result)
    {
        Pickable<XMLList> list = MS2_MakeXMLListLike(*this);
        result = list;

        const UPInt size = List.GetSize();
        for (UPInt i = 0; i < size; ++i)
        {
            XML* xml = List[i];
            xml->GetChildren(*list, XML::kText);
        }
    }
}}

namespace Classes { namespace fl
{
    // A new Object with the current settings.
    // @0x1423ff120
    void XML::AS3settings(SPtr<Instances::fl::Object>& result)
    {
        VM& vm = GetVM();
        StringManager& sm = vm.GetStringManager();
        Pickable<Instances::fl::Object> obj = vm.MakeObject();
        result = obj;
        obj->AddDynamicSlotValuePair(sm.CreateConstString("ignoreComments"), Value(ignoreComments));
        obj->AddDynamicSlotValuePair(sm.CreateConstString("ignoreProcessingInstructions"), Value(ignoreProcessingInstructions));
        obj->AddDynamicSlotValuePair(sm.CreateConstString("ignoreWhitespace"), Value(ignoreWhitespace));
        obj->AddDynamicSlotValuePair(sm.CreateConstString("prettyPrinting"), Value(prettyPrinting));
        obj->AddDynamicSlotValuePair(sm.CreateConstString("prettyIndent"), Value(prettyIndent));
    }
}}
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { namespace fl
{
    // @0x142401fd0
    void String::AS3toLocaleLowerCase(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        ASString str = vm.GetStringManager().CreateEmptyString();
        if (_this.Convert2String(str))
            result = ASString(str.ToLowerNode());
    }

    // @0x142402080
    void String::AS3toLocaleUpperCase(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        ASString str = vm.GetStringManager().CreateEmptyString();
        if (_this.Convert2String(str))
            result = ASString(str.ToUpperNode());
    }

    // @0x142402100
    void String::AS3toLowerCase(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        ASString str = vm.GetStringManager().CreateEmptyString();
        if (_this.Convert2String(str))
            result = ASString(str.ToLowerNode());
    }

    // @0x1424031d0
    void String::AS3toUpperCase(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        ASString str = vm.GetStringManager().CreateEmptyString();
        if (_this.Convert2String(str))
            result = ASString(str.ToUpperNode());
    }

    // @0x142402a90
    void String::AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        if (!_this.IsString())
            vm.ThrowTypeError(VM::Error(VM::eInvalidEnumError, vm,
                                        _this.IsNullOrUndefined() ? "null" : vm.GetValueTraits(_this).GetName().ToCStr(),
                                        "String"));
        else
            result.Assign(_this);
    }

    // @0x142403880
    void String::AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        if (!_this.IsString())
            vm.ThrowTypeError(VM::Error(VM::eInvalidEnumError, vm,
                                        _this.IsNullOrUndefined() ? "null" : vm.GetValueTraits(_this).GetName().ToCStr(),
                                        "String"));
        else
            result.Assign(_this);
    }

    // @0x1424026a0
    void Namespace::AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        if (!_this.IsNamespace())
            return vm.ThrowTypeError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        result = _this.AsNamespace().GetUri();
    }
}}

namespace Instances { namespace fl
{
    // "Invalid Date" for the prototype.
    // @0x1424025b0
    void Date::AS3toString(ASString& result)
    {
        const Traits& tr = GetTraits();
        StringManager& sm = tr.GetVM().GetStringManager();
        if (this == &FUN_142508460(&tr).GetPrototype())
        {
            result = sm.CreateConstString("Invalid Date");
            return;
        }
        char buffer[128];
        const UPInt len = formatDateTimeString(buffer, sizeof(buffer), TimeValue, LocalTZA, true, true, false);
        result = sm.CreateString(buffer, len);
    }

    // @0x142402b70
    void XML::AS3toString(ASString& result)
    {
        VM& vm = GetVM();
        StringBuffer buf(vm.GetMemoryHeap());
        ToString(buf, 0);
        result = vm.GetStringManager().CreateString(buf.ToCStr(), buf.GetSize());
    }

    // Simple content: the text of every item but comments and processing instructions; else toXMLString.
    // @0x142402c20
    void XMLList::AS3toString(ASString& result)
    {
        bool simple;
        {
            bool s;
            AS3hasSimpleContent(s);
            simple = s;
        }
        if (simple)
        {
            VM& vm = GetVM();
            StringBuffer buf(vm.GetMemoryHeap());
            const UPInt size = List.GetSize();

            for (UPInt i = 0; i < size; ++i)
            {
                XML* xml = List[i];
                const XML::Kind k = xml->GetKind();

                if (k == XML::kInstruction || k == XML::kComment)
                    continue;

                xml->ToString(buf, 0);
            }

            result = vm.GetStringManager().CreateString(buf.ToCStr(), buf.GetSize());
        }
        else
            AS3toXMLString(result);
    }

    // @0x142403250
    void XML::AS3toXMLString(ASString& result)
    {
        VM& vm = GetVM();
        StringBuffer buf(vm.GetMemoryHeap());
        ToXMLString(buf, 0, NULL, NULL);
        result = vm.GetStringManager().CreateString(buf.ToCStr(), buf.GetSize());
    }
}}
}}}

namespace
{
    using namespace Scaleform::GFx::AS3;

    // Whether na holds a namespace equal to ns.
    SF_INLINE bool HoldsNamespace03(const NamespaceArray& na, const Instances::Namespace& ns)
    {
        for (Scaleform::UPInt j = 0; j < na.Namespaces.GetSize(); ++j)
            if (*na.Namespaces[j] == ns)
                return true;
        return false;
    }

    // Add the non-public namespaces of nss to na that it doesn't hold yet.
    SF_INLINE void AddNamespaces03(NamespaceArray& na, const NamespaceArray* nss, const Instances::Namespace& pub)
    {
        if (!nss)
            return;
        const Scaleform::UPInt n = nss->Namespaces.GetSize();
        for (Scaleform::UPInt i = 0; i < n; ++i)
        {
            Instances::Namespace* ns = nss->Namespaces[i];
            if (*ns == pub)
                continue;
            if (!HoldsNamespace03(na, *ns))
                na.Namespaces.PushBack(ns);
        }
    }
}

namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl
{
    // The items, a line each, with the namespaces in scope at the target passed down.
    // @0x142403310
    void XMLList::AS3toXMLString(ASString& result)
    {
        VM& vm = GetVM();
        const UPInt size = List.GetSize();
        NamespaceArray na(vm.GetMemoryHeap());
        if (size)
        {
            const Instances::Namespace& pub = vm.GetPublicNamespace();
            AS3::Object* o = TargetObject;
            while (o)
            {
                if (IsXMLObject(o))
                {
                    for (XML* x = static_cast<XML*>(o); x; x = x->Parent)
                        AddNamespaces03(na, x->GetInScopeNamespaces(), pub);
                    break;
                }
                // As the exe: a target that is neither XML nor XMLList is tested again forever.
                if (IsXMLListObject(o))
                {
                    XMLList* l = static_cast<XMLList*>(o);
                    const UPInt n = l->List.GetSize();
                    for (UPInt i = 0; i < n; ++i)
                        AddNamespaces03(na, l->List[i]->GetInScopeNamespaces(), pub);
                    o = l->TargetObject;
                }
            }
        }

        StringBuffer buf(vm.GetMemoryHeap());
        for (UPInt i = 0; i < size; ++i)
        {
            if (i)
                buf.AppendChar('\n');
            List[i]->ToXMLString(buf, 0, NULL, &na);
        }
        result = vm.GetStringManager().CreateString(buf.ToCStr(), buf.GetSize());
    }
}}
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl
{
    // @0x142403c10
    void XMLElement::AddAttr(const Instances::Namespace& ns, const ASString& name, const ASString& value)
    {
        InstanceTraits::fl::XML& itr = static_cast<InstanceTraits::fl::XML&>(GetInstanceTraits());
        Attrs.PushBack(SPtr<XMLAttr>(itr.MakeInstanceAttr(itr, ns, name, value, this)));
    }

    // @0x142404d80
    CheckResult XMLElement::AppendChild(const Value& child)
    {
        return InsertChildAt(Children.GetSize(), child);
    }

    // @0x142404db0
    void XMLElement::AppendChild(const SPtr<XML>& child)
    {
        Children.PushBack(child);
    }

    // @0x142404e90
    void XMLList::Append(const XMLList& l)
    {
        const UPInt size = l.List.GetSize();
        for (UPInt i = 0; i < size; ++i)
            List.PushBack(l.List[i]);
    }

    // @0x142404f20
    void XMLList::Append(XML* x)
    {
        List.PushBack(x);
    }
}}
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
    // @0x142403b60
    void NamespaceArray::Add(Instances::Namespace& ns, bool checkUnique)
    {
        if (checkUnique)
        {
            for (UPInt i = 0; i < Namespaces.GetSize(); ++i)
                if (*Namespaces[i] == ns)
                    return;
        }
        Namespaces.PushBack(SPtr<Instances::Namespace>(&ns));
    }

    // @0x142404230
    void NamespaceArray::AddUnique(const NamespaceArray& other)
    {
        const UPInt size = other.Namespaces.GetSize();
        for (UPInt i = 0; i < size; ++i)
            Add(*other.Namespaces[i], true);
    }
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl
{
    // @0x142403ff0
    void XMLElement::AddInScopeNamespace(const Instances::Namespace& ns)
    {
        const Value& prefix = ns.GetPrefix();
        if (prefix.IsUndefined())
            return;

        const ASString p = prefix.IsString() ? prefix.AsString() : GetVM().GetStringManager().CreateEmptyString();
        if (p.IsEmpty() && Ns->GetUri().IsEmpty())
            return;

        UPInt match = SF_MAX_UPINT;
        const UPInt n = Namespaces.Namespaces.GetSize();
        for (UPInt i = 0; i < n; ++i)
        {
            if (StrictEqual(prefix, Namespaces.Namespaces[i]->GetPrefix()))
            {
                match = i;
                break;
            }
        }

        SPtr<Instances::Namespace> nns = GetVM().MakeNamespace(Abc::NS_Public, ns.GetUri(), prefix);
        if (match != SF_MAX_UPINT && Namespaces.Namespaces[match]->GetUri().GetNode() != ns.GetUri().GetNode())
            Namespaces.Namespaces.RemoveAt(match);
        Namespaces.Namespaces.PushBack(nns);

        // the element's own and its attributes' prefixes are shadowed by the new declaration
        if (StrictEqual(Ns->GetPrefix(), prefix))
            Ns->SetPrefix(Value::GetUndefined());
        const UPInt size = Attrs.GetSize();
        for (UPInt i = 0; i < size; ++i)
        {
            Instances::Namespace& ans = Attrs[i]->GetCurrNamespace();
            if (StrictEqual(ans.GetPrefix(), prefix))
                ans.SetPrefix(Value::GetUndefined());
        }
    }
}}
}}}

// ---- collector visits ----

namespace Scaleform { namespace GFx { namespace AS3 {

// Visits the collectable a value holds (0x142504530).
void ForEachChild_GC_Internal(RefCountCollector<StatMV_ActionScript_Mem>* prcc, const Value& v,
                              ASRefCountBaseType::GcOp op, const ASRefCountBaseType& owner);

SF_INLINE void ForEachChild_GC(RefCountCollector<StatMV_ActionScript_Mem>* prcc, const Value& v,
                               ASRefCountBaseType::GcOp op, const ASRefCountBaseType& owner)
{
    if (v.IsGarbageCollectable() && !v.IsWeakRef())
        ForEachChild_GC_Internal(prcc, v, op, owner);
}

// The exe passes the owner as a third argument to every GcOp (r8); the shared GcOp typedef has two.
typedef void (*GcOpWithOwner)(RefCountCollector<StatMV_ActionScript_Mem>* prcc, const ASRefCountBaseType** pchild,
                              const ASRefCountBaseType& owner);
SF_INLINE void CallGcOp(ASRefCountBaseType::GcOp op, RefCountCollector<StatMV_ActionScript_Mem>* prcc,
                        const ASRefCountBaseType** pchild, const ASRefCountBaseType& owner)
{
    reinterpret_cast<GcOpWithOwner>(op)(prcc, pchild, owner);
}

// Visits a counted pointer member.
template <class T>
SF_INLINE void ForEachChild_GC(RefCountCollector<StatMV_ActionScript_Mem>* prcc, const SPtr<T>& p,
                               ASRefCountBaseType::GcOp op, const ASRefCountBaseType& owner)
{
    if (p.GetPtr())
        CallGcOp(op, prcc, const_cast<const ASRefCountBaseType**>((ASRefCountBaseType**)(p.GetRawPtr())), owner);
}

// Visits every item of a counted pointer array.
template <class T>
SF_INLINE void ForEachChild_GC(RefCountCollector<StatMV_ActionScript_Mem>* prcc, const ArrayLH<SPtr<T> >& a,
                               ASRefCountBaseType::GcOp op, const ASRefCountBaseType& owner)
{
    const UPInt size = a.GetSize();
    for (UPInt i = 0; i < size; ++i)
        ForEachChild_GC(prcc, a[i], op, owner);
}

namespace Instances { namespace fl
{
    // @0x14240c010
    void QName::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        Instance::ForEachChild_GC(prcc, op);
        AS3::ForEachChild_GC(prcc, Ns, op, *this);
    }

    // @0x14240c240
    void XML::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        Instances::fl::Object::ForEachChild_GC(prcc, op);
        AS3::ForEachChild_GC(prcc, Parent, op, *this);
    }

    // @0x14240c280
    void XMLAttr::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        XML::ForEachChild_GC(prcc, op);
        AS3::ForEachChild_GC(prcc, Ns, op, *this);
        AS3::ForEachChild_GC(prcc, Data, op, *this);
    }

    // @0x14240c340
    void XMLElement::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        XML::ForEachChild_GC(prcc, op);
        AS3::ForEachChild_GC(prcc, Ns, op, *this);
        AS3::ForEachChild_GC(prcc, Namespaces.Namespaces, op, *this);
        AS3::ForEachChild_GC(prcc, Attrs, op, *this);
        AS3::ForEachChild_GC(prcc, Children, op, *this);
    }

    // @0x14240c440
    void XMLList::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        Instance::ForEachChild_GC(prcc, op);
        AS3::ForEachChild_GC(prcc, TargetObject, op, *this);
        AS3::ForEachChild_GC(prcc, TargetNamespace, op, *this);
        AS3::ForEachChild_GC(prcc, List, op, *this);
    }
}}
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
// Visits every value of a value array for owner (sfr_as3_17's raw model). 0x142503660
void Sfr33ValueArrayForEachChildGCa(RefCountCollector<StatMV_ActionScript_Mem>* prcc, const UByte* arr,
                                    ASRefCountBaseType::GcOp op, const ASRefCountBaseType& owner);

    // @0x14240c050
    void SparseArray::ForEachChild_GC(RefCountCollector<StatMV_ActionScript_Mem>* prcc, ASRefCountBaseType::GcOp op,
                                      const ASRefCountBaseType& owner) const
    {
        Sfr33ValueArrayForEachChildGCa(prcc, reinterpret_cast<const UByte*>(&ValueA), op, owner);
        for (HashDH<UPInt, Value>::ConstIterator it = ValueH.Begin(); !it.IsEnd(); ++it)
            AS3::ForEachChild_GC(prcc, it->Second, op, owner);
    }

namespace Instances { namespace fl
{
    // @0x14240bc90
    void Array::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        Instance::ForEachChild_GC(prcc, op);
        SA.ForEachChild_GC(prcc, op, *this);
    }
}}
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances
{
    // @0x14240c160
    void ThunkFunction::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        FunctionBase::ForEachChild_GC(prcc, op);
        AS3::ForEachChild_GC(prcc, OriginationTraits, op, *this);
    }

    // VM::IsOfType(v, ctr), inlined.
    static SF_INLINE bool IsOfType03(VM& vm, const Value& v, const ClassTraits::Traits& ctr)
    {
        return FUN_1425149a0(ctr, vm.GetClassTraits(v));
    }

    // The TypeError of a 'this' of class from where a to is expected.
    static SF_INLINE void ThrowCheckTypeError03(const FunctionBase& f, const ClassTraits::Traits& from,
                                                const ClassTraits::Traits& to)
    {
        f.GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, f.GetVM(), from.GetName().ToCStr(),
                                           to.GetName().ToCStr()));
    }

    // @0x14240ad20
    void ThunkFunction::ExecuteUnsafe(const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        GetVM().ExecuteInternalUnsafe(Value(Function), _this, result, argc, argv, false);
    }

    // @0x14240a9a0
    void ThunkFunction::Execute(const Value& _this, unsigned argc, const Value* argv, bool discard_result)
    {
        const Value func(Function);
        VM& vm = GetVM();
        Value result(Value::GetUndefined());
        vm.ExecuteInternalUnsafe(func, _this, result, argc, argv, !discard_result);
    }

    // @0x14240aac0
    void CheckTypeTF::ExecuteUnsafe(const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        if (!IsOfType03(GetVM(), _this, DataTypeClass.GetClassTraits()))
            return ThrowCheckTypeError03(*this, GetVM().GetClassTraits(_this), DataTypeClass.GetClassTraits());
        ThunkFunction::ExecuteUnsafe(_this, result, argc, argv);
    }

    // @0x142409fd0
    void CheckTypeTF::Execute(const Value& _this, unsigned argc, const Value* argv, bool discard_result)
    {
        if (!IsOfType03(GetVM(), _this, DataTypeClass.GetClassTraits()))
            return ThrowCheckTypeError03(*this, GetVM().GetClassTraits(_this), DataTypeClass.GetClassTraits());
        ThunkFunction::Execute(_this, argc, argv, discard_result);
    }
}

namespace Instances { namespace fl
{
    // The class traits table is the only collectable member the exe visits here. @0x14240bf10
    void GlobalObjectCPP::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        Instances::fl::Object::ForEachChild_GC(prcc, op);
        AS3::ForEachChild_GC(prcc, CTraits, op, *this);
    }
}}
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
namespace fl { extern const char* NS_XML; }
namespace Instances { namespace fl
{
    // @0x14240b200
    Instances::Namespace* XML::FindNamespaceByPrefix(const ASString& prefix, XML* lp) const
    {
        if (Parent.GetPtr() != lp)
            return Parent->FindNamespaceByPrefix(prefix, lp);
        if (strcmp(prefix.ToCStr(), "xml") == 0)
            return GetVM().XMLNamespace.GetPtr();
        return NULL;
    }

    // @0x14240b380
    Instances::Namespace* XML::FindNamespaceByURI(const ASString& uri, XML* lp) const
    {
        if (Parent.GetPtr() != lp)
            return Parent->FindNamespaceByURI(uri, lp);
        if (strcmp(uri.ToCStr(), AS3::fl::NS_XML) == 0)
            return GetVM().XMLNamespace.GetPtr();
        return NULL;
    }

    // @0x14240b260
    Instances::Namespace* XMLElement::FindNamespaceByPrefix(const ASString& prefix, XML* lp) const
    {
        Instances::Namespace* result = NULL;
        const SPtr<Instances::Namespace>* r = NULL;
        const UPInt nsize = Namespaces.Namespaces.GetSize();
        for (UPInt i = 0; i < nsize; ++i)
        {
            const Instances::Namespace& ns = *Namespaces.Namespaces[i];
            const Value& pref = ns.GetPrefix();

            if (pref.IsString() && pref.AsString() == prefix)
            {
                r = &Namespaces.Namespaces[i];
                break;
            }
        }

        if (r)
            result = *r;
        else
            result = XML::FindNamespaceByPrefix(prefix, lp);

        return result;
    }

    // The SDK falls back to the prefix lookup (XML::FindNamespaceByPrefix) with the uri, not to a uri lookup.
    // @0x14240b3e0
    Instances::Namespace* XMLElement::FindNamespaceByURI(const ASString& uri, XML* lp) const
    {
        Instances::Namespace* result = NULL;
        const SPtr<Instances::Namespace>* r = NULL;
        const UPInt nsize = Namespaces.Namespaces.GetSize();

        for (UPInt i = 0; i < nsize; ++i)
        {
            const Instances::Namespace& ns = *Namespaces.Namespaces[i];
            const ASString& cur_uri = ns.GetUri();

            if (cur_uri == uri)
            {
                r = &Namespaces.Namespaces[i];
                break;
            }
        }

        if (r)
            result = *r;
        else
            result = XML::FindNamespaceByPrefix(uri, lp);

        return result;
    }

    // @0x14240b490
    Instances::Namespace* XMLList::FindNamespaceByURI(const ASString& uri) const
    {
        AS3::Object* obj = TargetObject.GetPtr();
        while (obj)
        {
            if (IsXMLObject(obj))
                return static_cast<XML*>(obj)->FindNamespaceByURI(uri, NULL);
            if (IsXMLListObject(obj))
            {
                XMLList* l = static_cast<XMLList*>(obj);
                Instances::Namespace* ns = l->TargetNamespace.GetPtr();
                if (ns && ns->GetUri() == uri)
                    return ns;
                obj = l->TargetObject.GetPtr();
            }
        }
        return NULL;
    }
}}
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl
{
    // @0x14240b630
    UInt32 XMLElement::ForEachAttr(const Multiname& prop_name, CallBack& cb)
    {
        UInt32 num = 0;
        if (prop_name.Name.IsString())
        {
            const UPInt size = Attrs.GetSize();
            for (UPInt i = 0; i < size; ++i)
            {
                if (Attrs[i]->Matches(prop_name))
                {
                    ++num;
                    if (!cb.Call(i))
                        break;
                }
            }
        }
        return num;
    }

    // XML::Matches (0x14241ca70, in sfr_as3_04) as the exe inlines it into ForEachChild.
    static SF_INLINE bool saXMLMatches(const XML& x, const Multiname& prop_name)
    {
        bool result = false;
        if (prop_name.Name.IsString())
        {
            const ASString name = prop_name.Name.AsString();
            if (x.GetName() == name || prop_name.IsAnyType())
            {
                if (prop_name.IsQName())
                {
                    if (prop_name.IsAnyNamespace())
                        result = true;
                    else
                    {
                        const Instances::Namespace& ns = prop_name.GetNamespace();
                        VM& vm = x.GetVM();
                        Instances::Namespace* def_xml_ns = vm.GetDefXMLNamespace();
                        const Instances::Namespace& def_ns = def_xml_ns ? *def_xml_ns : vm.GetPublicNamespace();
                        const ASString& uri = ns.GetKind() == Abc::NS_Public &&
                                              (prop_name.IsAttr() || !ns.GetUri().IsEmpty()) ? ns.GetUri()
                                                                                              : def_ns.GetUri();
                        if (uri == x.GetNamespace().GetUri())
                            result = true;
                    }
                }
                else if (prop_name.IsAnyType())
                    result = true;
                else
                {
                    VM& vm = x.GetVM();
                    const Instances::Namespace& cur_ns = x.GetNamespace();
                    Instances::Namespace* def_ns = NULL;
                    if (!prop_name.IsAttr())
                        def_ns = vm.GetDefXMLNamespace();
                    if (def_ns == NULL)
                        def_ns = &vm.GetPublicNamespace();

                    if (prop_name.ContainsNamespace(vm.GetPublicNamespace()))
                    {
                        const ArrayLH<SPtr<Instances::Namespace> >& nss =
                            static_cast<const NamespaceSet*>(prop_name.Obj.GetPtr())->GetNamespaces();
                        for (UPInt i = 0; i < nss.GetSize(); ++i)
                        {
                            const Instances::Namespace& ns = *nss[i];
                            if (ns.GetKind() != Abc::NS_Public)
                                continue;
                            if (ns.GetUri().IsEmpty())
                            {
                                if (def_ns->GetUri() == cur_ns.GetUri())
                                {
                                    result = true;
                                    break;
                                }
                            }
                            else if (ns.GetUri() == cur_ns.GetUri())
                            {
                                result = true;
                                break;
                            }
                        }
                    }
                    else if (*def_ns == cur_ns)
                        result = true;
                }
            }
        }
        return result;
    }

    // @0x14240b6d0
    UInt32 XMLElement::ForEachChild(const Multiname& prop_name, CallBack& cb)
    {
        UInt32 num = 0;
        const UPInt size = Children.GetSize();
        for (UPInt i = 0; i < size; ++i)
        {
            XML* child = Children[i];
            if (saXMLMatches(*child, prop_name))
            {
                ++num;
                if (!cb.Call(i))
                    break;
            }
        }
        return num;
    }
}}
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl
{
    // XMLElement::ForEachAttr as the exe inlines it into FindDynamicSlot.
    static SF_INLINE UInt32 saForEachAttr(XMLElement& e, const Multiname& prop_name, XMLElement::CallBack& cb)
    {
        UInt32 num = 0;
        if (prop_name.Name.IsString())
        {
            const UPInt size = e.Attrs.GetSize();
            for (UPInt i = 0; i < size; ++i)
            {
                if (e.Attrs[i]->Matches(prop_name))
                {
                    ++num;
                    if (!cb.Call(i))
                        break;
                }
            }
        }
        return num;
    }

    // @0x14240b080
    PropRef XMLElement::FindDynamicSlot(const Multiname& mn)
    {
        if (mn.IsAttr())
        {
            AttrGetFirst f(*this);
            if (saForEachAttr(*this, mn, f) != 0)
                return PropRef(this, f.Result.GetPtr());
            return PropRef();
        }
        ChildGetFirst f(*this);
        if (ForEachChild(mn, f) != 0)
            return PropRef(this, f.Result.GetPtr());
        return PropRef();
    }
}}
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl
{
    // @0x142405500
    bool AttrGet::Call(UPInt ind)
    {
        List.List.PushBack(SPtr<XML>(Element.Attrs[ind].GetPtr()));
        return true;
    }

    // @0x142405590
    bool AttrGetFirst::Call(UPInt ind)
    {
        if (Result.GetPtr() == NULL)
            Result = Element.Attrs[ind].GetPtr();
        return true;
    }

    // @0x1424055e0
    bool ChildGet::Call(UPInt ind)
    {
        List.List.PushBack(Element.Children[ind]);
        return true;
    }

    // @0x142405640
    bool ChildGetFirst::Call(UPInt ind)
    {
        if (Result.GetPtr() == NULL)
            Result = Element.Children[ind].GetPtr();
        return true;
    }
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

    // @0x142409100
    CheckResult XML::DeleteProperty(const Multiname& prop_name)
    {
        return Object::DeleteProperty(prop_name);
    }

    // @0x142409a60
    Boolean3 XML::EqualsInternal(const XML& other)
    {
        if (this == &other)
            return true3;
        if (GetKind() == other.GetKind() && Text == other.Text)
            return undefined3;
        return false3;
    }

    // @0x142409ae0
    Boolean3 XMLAttr::EqualsInternal(const XML& other)
    {
        Boolean3 r = XML::EqualsInternal(other);
        if (r == undefined3)
            r = (Data == static_cast<const XMLAttr&>(other).Data) ? true3 : false3;
        return r;
    }

    // @0x142409b20
    Boolean3 XMLComment::EqualsInternal(const XML& other)
    {
        Boolean3 r = XML::EqualsInternal(other);
        if (r == undefined3)
            r = true3;
        return r;
    }

    // @0x142409d40
    Boolean3 XMLProcInstr::EqualsInternal(const XML& other)
    {
        Boolean3 r = XML::EqualsInternal(other);
        if (r == undefined3)
            r = (Data == static_cast<const XMLProcInstr&>(other).Data) ? true3 : false3;
        return r;
    }
}}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

    // @0x1424087b0
    Pickable<XML> XML::DeepCopy(XML* parent)
    {
        InstanceTraits::Traits& itr = GetInstanceTraits();
        return Pickable<XML>(SF_HEAP_NEW(itr.GetVM().GetMemoryHeap()) XML(itr, Text, parent));
    }

    // @0x142408860
    Pickable<XML> XMLAttr::DeepCopy(XML* parent)
    {
        InstanceTraits::fl::XML& itr = static_cast<InstanceTraits::fl::XML&>(GetInstanceTraits());
        return Pickable<XML>(itr.MakeInstanceAttr(itr, *Ns, Text, Data, parent).GetPtr());
    }

    // @0x1424088b0
    Pickable<XML> XMLComment::DeepCopy(XML* parent)
    {
        InstanceTraits::Traits& itr = GetInstanceTraits();
        return Pickable<XML>(SF_HEAP_NEW(itr.GetVM().GetMemoryHeap()) XMLComment(itr, Text, parent));
    }

    // @0x142408d40
    Pickable<XML> XMLProcInstr::DeepCopy(XML* parent)
    {
        InstanceTraits::Traits& itr = GetInstanceTraits();
        return Pickable<XML>(SF_HEAP_NEW(itr.GetVM().GetMemoryHeap()) XMLProcInstr(itr, Text, Data, parent));
    }
}}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

    // @0x142408e00
    Pickable<XML> XMLText::DeepCopy(XML* parent)
    {
        InstanceTraits::Traits& itr = GetInstanceTraits();
        return Pickable<XML>(SF_HEAP_NEW(itr.GetVM().GetMemoryHeap()) XMLText(itr, Text, parent));
    }

    // @0x142408ed0
    void XMLElement::DeleteByIndex(UPInt ind)
    {
        if (ind < Children.GetSize())
        {
            Children[ind]->Parent = NULL;
            Children.RemoveAt(ind);
        }
    }

    // @0x142408f50
    void XMLElement::DeleteChildren(XML* child)
    {
        const UPInt size = Children.GetSize();
        if (child)
        {
            for (UPInt i = 0; i < size; ++i)
            {
                if (Children[i] == child)
                {
                    Children[i]->Parent = NULL;
                    Children.RemoveAt(i);
                    return;
                }
            }
        }
        else
        {
            for (UPInt i = 0; i < size; ++i)
                Children[i]->Parent = NULL;
            Children.Clear();
        }
    }

    // @0x142409060
    CheckResult Array::DeleteProperty(const Multiname& prop_name)
    {
        UInt32 ind;
        if (GetArrayInd(prop_name, ind))
        {
            if (ind >= SA.GetSize())
                return false;
            SA.RemoveMultipleAt(ind, 1);
            return true;
        }
        return Object::DeleteProperty(prop_name);
    }
}}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

    // @0x142409120
    CheckResult XMLElement::DeleteProperty(const Multiname& prop_name)
    {
        if (prop_name.IsAttr())
        {
            for (UPInt i = 0; i < Attrs.GetSize();)
            {
                XMLAttr* attr = Attrs[i];
                if (attr->Matches(prop_name))
                {
                    attr->Parent = NULL;
                    Attrs.RemoveAt(i);
                }
                else
                    ++i;
            }
            return true;
        }

        for (UPInt i = 0; i < Children.GetSize();)
        {
            XML* child = Children[i];
            if (child->Matches(prop_name))
            {
                child->Parent = NULL;
                Children.RemoveAt(i);
            }
            else
                ++i;
        }
        return true;
    }
}}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

    // @0x142409340
    CheckResult XMLList::DeleteProperty(const Multiname& prop_name)
    {
        UInt32 ind;
        if (GetVectorInd(prop_name, ind))
        {
            if (ind < List.GetSize())
            {
                XML* x = List[ind];
                XML* parent = x->Parent;
                if (parent)
                {
                    if (x->GetKind() == XML::kAttr)
                    {
                        Multiname mn(x->GetCurrNamespace(), Value(x->GetName()));
                        parent->DeleteProperty(mn);
                    }
                    else
                    {
                        UPInt pos;
                        if (x->GetChildIndex(pos))
                            parent->DeleteByIndex(pos);
                    }
                }
                List.RemoveAt(ind);
            }
        }
        else
        {
            const UPInt size = List.GetSize();
            for (UPInt i = 0; i < size; ++i)
            {
                XML* x = List[i];
                if (x->GetKind() == XML::kElement)
                {
                    if (!x->DeleteProperty(prop_name))
                        return false;
                }
            }
        }
        return true;
    }
}}}}}
// the space runs AddIndent appends: [n] is n spaces, n = 0..10.
extern const char* DAT_143a2d0d0[11];

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

    // @0x142404e10
    void XML::AddIndent(StringBuffer& buf, SInt32 ident)
    {
        while (ident != 0)
        {
            const SInt32 n = ident < 10 ? ident : 10;
            buf.AppendString(DAT_143a2d0d0[n], n);
            ident -= n;
        }
    }

    // @0x142409d80
    void XML::EscapeAttributeValue(StringBuffer& buf, const ASString& s)
    {
        const char* p = s.ToCStr();
        const char* end = p + s.GetSize();
        while (p < end)
        {
            const UInt32 ch = UTF8Util::DecodeNextChar_Advance0(&p);
            switch (ch)
            {
            case '\t':  buf.AppendString("&#x9;", 5); break;
            case '\n':  buf.AppendString("&#xA;", 5); break;
            case '\r':  buf.AppendString("&#xD;", 5); break;
            case '<':   buf.AppendString("&lt;", 4); break;
            case '"':   buf.AppendString("&quot;", 6); break;
            case '\'':  buf.AppendString("&apos;", 6); break;
            case '&':   buf.AppendString("&amp;", 5); break;
            default:    buf.AppendChar(ch); break;
            }
        }
    }

    // 0x142409f00 XML::EscapeElementValue(buf, s) is defined in as3_obj_fl.h, so its callers in sfr_as3_03/04/19 see
    // the body as the exe's did.
}}}}}
namespace Scaleform { namespace GFx { namespace AS3 {

    // @0x14240ada0
    bool NamespaceArray::Find(const Instances::Namespace& ns) const
    {
        const UPInt size = Namespaces.GetSize();
        for (UPInt i = 0; i < size; ++i)
        {
            const Instances::Namespace& cur = *Namespaces[i];
            if (cur.GetUri() == ns.GetUri() && StrictEqual(cur.GetPrefix(), ns.GetPrefix()))
                return true;
        }
        return false;
    }

    // @0x14240aed0
    bool NamespaceArray::FindByPrefix(const ASString& prefix) const
    {
        bool found = false;
        const UPInt n = Namespaces.GetSize();
        for (UPInt i = 0; !found; ++i)
        {
            if (i >= n)
                return found;
            const Value& p = Namespaces[i]->GetPrefix();
            if (!p.IsNullOrUndefined())
                found = p.AsString() == prefix;
        }
        return found;
    }

    // @0x14240af70
    bool NamespaceArray::FindByUri(const ASString& uri) const
    {
        bool found = false;
        for (UPInt i = 0; !found; ++i)
        {
            if (i >= Namespaces.GetSize())
                return found;
            found = Namespaces[i]->GetUri() == uri;
        }
        return found;
    }
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

    // XMLAttr::NameMatches, which the exe inlines into EqualsInternal.
    static SF_FORCEINLINE bool Sfr03AttrNameMatches(const XMLAttr& a, const XMLAttr& b)
    {
        if (!(a.Text == b.Text))
            return false;
        return (a.Ns.GetPtr() == NULL && b.Ns.GetPtr() == NULL) ||
            ((a.Ns.GetPtr() != NULL && b.Ns.GetPtr() != NULL) && *a.Ns == *b.Ns);
    }

    // @0x142409b40
    Boolean3 XMLElement::EqualsInternal(const XML& other)
    {
        Boolean3 result = XML::EqualsInternal(other);

        if (result == undefined3)
        {
            const XMLElement& other_el = static_cast<const XMLElement&>(other);

            if (!(*Ns == *other_el.Ns))
                return false3;
            if (Attrs.GetSize() != other_el.Attrs.GetSize())
                return false3;
            if (Children.GetSize() != other_el.Children.GetSize())
                return false3;

            // Check attributes.
            {
                const UPInt size = Attrs.GetSize();
                for (UPInt i = 0; i < size; ++i)
                {
                    const XMLAttr* attr1 = Attrs[i];
                    bool found = false;
                    for (UPInt j = 0; j < size; ++j)
                    {
                        const XMLAttr* attr2 = other_el.Attrs[j];
                        if (Sfr03AttrNameMatches(*attr1, *attr2) && attr1->Data == attr2->Data)
                        {
                            found = true;
                            break;
                        }
                    }
                    if (!found)
                        return false3;
                }
            }

            // Check children.
            {
                const UPInt size = Children.GetSize();
                for (UPInt i = 0; i < size; ++i)
                {
                    bool r;
                    AbstractEqual(r, Value(Children[i]), Value(other_el.Children[i]));
                    if (r == false)
                        return false3;
                }
            }

            result = true3;
        }

        return result;
    }

    // @0x14240ae20
    bool XMLElement::FindAttr(const Multiname& mn, UPInt& ind) const
    {
        if (mn.Name.IsString())
        {
            ASString name = mn.Name.AsString();
            const UPInt size = Attrs.GetSize();
            for (ind = 0; ind < size; ++ind)
            {
                if (Attrs[ind]->Matches(mn))
                    return true;
            }
        }
        return false;
    }

    // @0x14240afb0
    bool XMLElement::FindChild(const Multiname& mn, UPInt& ind) const
    {
        if (mn.Name.IsString())
        {
            ASString name = mn.Name.AsString();
            const UPInt size = Children.GetSize();
            for (ind = 0; ind < size; ++ind)
            {
                XML* child = Children[ind];
                if (child->GetKind() == kElement && child->Matches(mn))
                    return true;
            }
        }
        return false;
    }
}}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

    // @0x142409890
    CheckResult XMLList::Equals(bool& result, const Value& v)
    {
        if (v.IsUndefined() && List.GetSize() == 0)
        {
            result = true;
            return true;
        }

        if (IsXMLListObject(v))
        {
            XMLList* other = static_cast<XMLList*>(v.GetObject());

            if (other->List.GetSize() == List.GetSize())
            {
                const UPInt size = List.GetSize();
                for (UPInt i = 0; i < size; ++i)
                {
                    if (!AbstractEqual(result, Value(List[i]), Value(other->List[i])))
                        return false;

                    if (result == false)
                        break;
                }

                return true;
            }
        }
        else if (List.GetSize() == 1)
        {
            return AbstractEqual(result, Value(List[0]), v);
        }

        result = false;
        return true;
    }
}}}}}

namespace Scaleform { namespace GFx { namespace AS3
{
// The body of the XML MakeInstanceComment (out of line in sfr_as3_04), which the exe inlines into
// CommentExpatCallback; a free function for the reason given at MS2_MakeXMLList.
static __forceinline Pickable<Instances::fl::XMLComment> MS2_MakeXMLComment(InstanceTraits::fl::XML& t, const ASString& str,
                                                                             Instances::fl::XML* parent)
{
    return Pickable<Instances::fl::XMLComment>(new(t.GetVM().GetMemoryHeap()) Instances::fl::XMLComment(t, str, parent));
}

    // @0x142405ef0
    void XMLParser::CharacterDataExpatCallback(void* userData, const char* s, int len)
    {
        XMLParser* p = static_cast<XMLParser*>(userData);
        p->SetNodeKind(kText);
        p->Text.Append(s, len);
    }

    // @0x1424064e0
    void XMLParser::CommentExpatCallback(void* userData, const char* data)
    {
        XMLParser* p = static_cast<XMLParser*>(userData);
        InstanceTraits::fl::XML& itr = p->ITr;
        StringManager& sm = itr.GetVM().GetStringManager();
        p->SetNodeKind(kComment);
        Pickable<Instances::fl::XMLComment> comment = MS2_MakeXMLComment(itr, sm.CreateString(data), p->CurrElement);
        SPtr<Instances::fl::XML> el(comment);
        if (p->CurrElement && p->CurrElement->GetKind() == Instances::fl::XML::kElement)
            p->CurrElement->AppendChild(el);
        else
        {
            p->CurrElement = el;
            p->RootElements.PushBack(el);
        }
    }

    // @0x142409730
    void XMLParser::EndElementExpatCallback(void* userData, const char* name)
    {
        XMLParser* p = static_cast<XMLParser*>(userData);
        p->SetNodeKind(kElement);
        p->PopNodeKind();
        // climb to the parent of the element being closed
        while (p->CurrElement)
        {
            Instances::fl::XML* el = p->CurrElement;
            Instances::fl::XML* parentRaw = el->Parent;
            if (parentRaw)
            {
                SPtr<Instances::fl::XML> parent(parentRaw);
                p->CurrElement = parent;
                if (el->Text == name)
                    break;
            }
            else
                break;
        }
    }

    // @0x142409670
    void XMLParser::EndCDataSectionExpatCallback(void* userData)
    {
        static_cast<XMLParser*>(userData)->PopNodeKind();
    }

    // @0x1424096d0
    void XMLParser::EndDoctypeDeclExpatCallback(void* userData)
    {
        static_cast<XMLParser*>(userData)->PopNodeKind();
    }
}}} // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl
{
    // @0x142405920
    void ListGet::Call(UPInt ind1, UPInt ind2)
    {
        SPtr<XML> child = static_cast<XMLElement*>(List.List[ind1].GetPtr())->Children[ind2];
        Result.List.PushBack(child);
    }

    // The exe (LTCG) knows that MakeInstanceElement does not keep its result slot, so r lives in rdi. Copying the
    // pointer out of the returned object into r gets the same here.
    // MS2-FUNCTIONAL: stack slots differ (exe shares the MakeInstanceElement result slot with the loop temps; frame 0x10 larger here)
    // @0x142408960
    Pickable<XML> XMLElement::DeepCopy(XML* parent)
    {
        InstanceTraits::fl::XML& itr = static_cast<InstanceTraits::fl::XML&>(GetInstanceTraits());
        Pickable<XMLElement> made = itr.MakeInstanceElement(itr, *Ns, Text, parent);
        Pickable<XMLElement> r(made.GetPtr());

        UPInt size = Attrs.GetSize();
        for (UPInt i = 0; i < size; ++i)
        {
            SPtr<XMLAttr> a;
            a.Pick(static_cast<XMLAttr*>(Attrs[i]->DeepCopy(r.GetPtr()).GetPtr()));
            r->Attrs.PushBack(a);
        }

        size = Children.GetSize();
        for (UPInt i = 0; i < size; ++i)
        {
            const Classes::fl::XML& cl = static_cast<const Classes::fl::XML&>(FUN_142508460(&itr));
            if (!(Children[i]->GetKind() == kComment && cl.ignoreComments) &&
                !(Children[i]->GetKind() == kInstruction && cl.ignoreProcessingInstructions))
            {
                SPtr<XML> c = Children[i]->DeepCopy(r.GetPtr());
                r->Children.PushBack(c);
            }
        }

        for (UPInt i = 0; i < Namespaces.Namespaces.GetSize(); ++i)
        {
            VM& vm = GetVM();
#ifndef MS2_GMS2
            SPtr<Instances::Namespace> nsCopy = vm.MakeNamespace(Abc::NS_Public,
#else   // MS2_GMS2
            Pickable<Instances::Namespace> copied = vm.MakeNamespace(Abc::NS_Public,
#endif  // !MS2_GMS2
                                                                 vm.GetStringManager().CreateEmptyString(),
                                                                 Value::GetUndefined());

#ifdef MS2_GMS2
            SPtr<Instances::Namespace> nsCopy(copied);
#endif  // MS2_GMS2
            *nsCopy = *Namespaces.Namespaces[i];
            r->Namespaces.Namespaces.PushBack(nsCopy);
        }

        return Pickable<XML>(r.GetPtr());
    }

    // Multiname::IsAnyType as the exe inlines it here (its out-of-line copy is 0x1424198d0).
    static SF_INLINE bool saIsAnyType(const Multiname& mn)
    {
        return mn.Name.IsNullOrUndefined() || (mn.Name.IsString() && mn.Name.AsString().IsEmpty());
    }

    // Multiname::IsQName through the enum-typed namespace bits, which the exe tests as a byte here.
    enum saNsBits { saNsQualified, saNsRuntime, saNsMulti };
    static SF_INLINE bool saIsQName(const Multiname& mn)
    {
        const saNsBits bits = (saNsBits)(mn.Kind & 3);
        return bits == saNsQualified || bits == saNsRuntime;
    }

    // @0x14240b9a0
    UInt32 XMLList::ForEachChild(const Multiname& prop_name, CallBack& cb)
    {
        UInt32 num = 0;
        if (prop_name.Name.IsString())
        {
            const ASString name = prop_name.Name.AsString();
            const UPInt size = List.GetSize();
            for (UPInt i = 0; i < size; ++i)
            {
                XML* item = List[i];
                if (item->GetKind() != XML::kElement)
                    continue;
                XMLElement* el = static_cast<XMLElement*>(item);
                const UPInt csize = el->Children.GetSize();
                for (UPInt j = 0; j < csize; ++j)
                {
                    XML* child = el->Children[j];
                    if (child->GetName() == name || saIsAnyType(prop_name))
                    {
                        if (saIsQName(prop_name))
                        {
                            if (FUN_1424198b0(prop_name))
                            {
                                cb.Call(i, j);
                                ++num;
                            }
                            else
                            {
                                const Instances::Namespace& ns = prop_name.GetNamespace();
                                if (ns == child->GetNamespace())
                                {
                                    cb.Call(i, j);
                                    ++num;
                                }
                            }
                        }
                        else
                        {
                            const NamespaceSet& nss = *static_cast<NamespaceSet*>(prop_name.Obj.GetPtr());
                            const UPInt nsize = nss.GetNamespaces().GetSize();
                            for (UPInt k = 0; k < nsize; ++k)
                            {
                                if (*nss.GetNamespaces()[k] == child->GetNamespace())
                                {
                                    cb.Call(i, j);
                                    ++num;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        return num;
    }

    // @0x142408c70
    Pickable<XMLList> XMLList::DeepCopy(XML* parent)
    {
        Pickable<XMLList> r = MakeXMLListInstance();
        const UPInt size = List.GetSize();
        for (UPInt i = 0; i < size; ++i)
        {
            SPtr<XML> c = List[i]->DeepCopy(parent);
            r->List.PushBack(c);
        }
        return r;
    }
}}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl
{
    // @0x142403ca0
    void GlobalObjectCPP::AddFixedSlot(Class& cl)
    {
        UPInt index = 0;
        ASString name = cl.GetClassTraits().GetName();
        VM& vm = GetVM();
        ClassTraits::Traits* ctr = &cl.GetClassTraits();
        AddFixedSlotValuePair(name, Pickable<const Namespace>(vm.PublicNamespace.GetPtr(), PickValue), ctr, Value(&cl),
                              index);
    }

    // Slots::GetSlotInfo (0x142416fb0, in sfr_as3_04) as the exe inlines it into AddFixedSlotValuePair.
    static SF_INLINE const SlotInfo& saGetSlotInfo(const Slots& s, AbsoluteIndex ind)
    {
        if (ind < s.FirstOwnSlotNum)
            return s.Parent->GetSlotInfo(ind);
        return s.VArray[static_cast<UInt32>(ind.Get()) - s.FirstOwnSlotNum].Value;
    }

    // @0x142403d70
    const SlotInfo& GlobalObjectCPP::AddFixedSlotValuePair(const ASString& prop_name, Pickable<const Namespace> ns,
                                                           const ClassTraits::Traits* ctr, const Value& v, UPInt& index)
    {
        Values.PushBack(v);
        AS3::Traits& tr = GetTraits();
        tr.AddSlotCPP(prop_name, ns, ctr, SlotInfo::BT_ValueArray, AbsoluteIndex(tr.FixedValueSlotNumber++), false);
        GetVM().ClassTraitsSet.Add(prop_name, *ns, const_cast<ClassTraits::Traits*>(ctr));
        index = tr.GetSlotInfoNum() - 1;
        return saGetSlotInfo(tr, AbsoluteIndex(index));
    }
}}}}}


namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { namespace fl
{
    // @0x14240bf90
    void GlobalObjectScript::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        Traits::ForEachChild_GC(prcc, op);
        AS3::ForEachChild_GC(prcc, File, op, *this);
    }
}} // namespace InstanceTraits::fl

namespace ClassTraits
{
    // @0x14240c1a0
    void UserDefined::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        Traits::ForEachChild_GC(prcc, op);
        AS3::ForEachChild_GC(prcc, File, op, *this);
    }
} // namespace ClassTraits

// Only inlined (Function::Execute and the other frame pushers here).
inline Value::Value(Instances::Function* v)
    : Flags(kFunction)
    , value(v)
{
    if (v)
        v->AddRef();
}

namespace Instances
{
    // @0x14240bea0
    void Function::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        FunctionBase::ForEachChild_GC(prcc, op);
        Sfr33ValueArrayForEachChildGCa(prcc, reinterpret_cast<const UByte*>(&StoredScopeStack), op, *this);
        AS3::ForEachChild_GC(prcc, StoredThis, op, *this);
    }

    // @0x14240a1c0
    void Function::Execute(const Value& _this, unsigned argc, const Value* argv, bool discard_result)
    {
        const InstanceTraits::Function& itr = static_cast<const InstanceTraits::Function&>(GetTraits());
        VM& vm = GetVM();
        const Value& real_this = StoredThis.IsNullOrUndefined() ? _this : StoredThis;
        VMAbcFile& file = *itr.File;
        const SInt32 mbi_ind = file.GetAbcFile().Methods.Info[itr.MethodInfoInd]->MethodBodyInfoInd;
        const Traits& otr = itr.GOS->GetTraits();
        vm.AddFrame(Value(this), file, mbi_ind, real_this, argc, argv, discard_result, StoredScopeStack, otr, Name);
    }

    // @0x14240ac30
    void Function::ExecuteUnsafe(const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        Execute(_this, argc, argv);
        if (GetVM().IsException())
            return;

        // The frame holds this until it is popped; keep it alive past that.
        SPtr<Function> gc_guard(this);
        GetVM().ExecuteCode();
        VM& vm = GetVM();
        if (!vm.IsException())
            result.Pick(*reinterpret_cast<ValueStack*>(&vm.OpStack));
    }
} // namespace Instances

}}} // namespace Scaleform::GFx::AS3

// "Global Object constructor. Method ind: ", the name prefix of script initializer frames.
extern const char* DAT_143a2d150;

namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl
{
    // @0x14240a4b0
    void GlobalObjectScript::Execute()
    {
        if (Initialized)
            return;

        InstanceTraits::fl::GlobalObjectScript& itr = GetTraits();
        const SInt32 mbi_ind = itr.GetFile().GetAbcFile().Methods.Info[itr.GetScript().method_info_ind]->MethodBodyInfoInd;
        {
            String ind;
            Format(ind, "{0}", mbi_ind);
            GetVM().AddFrame(Value(this), GetFile(), mbi_ind, Value(this), 0, NULL, true, GetTraits().InitScope,
                             GetTraits(), GetVM().GetStringManager().CreateConstString(DAT_143a2d150) + ind.ToCStr());
        }
        if (!GetVM().IsException())
            Initialized = true;
    }
}} // namespace Instances::fl

namespace InstanceTraits
{
    // @0x14240be40
    void Function::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        Traits::ForEachChild_GC(prcc, op);
        AS3::ForEachChild_GC(prcc, File, op, *this);
        AS3::ForEachChild_GC(prcc, GOS, op, *this);
    }
} // namespace InstanceTraits

namespace ClassTraits
{
    // @0x14240bdb0
    void Function::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        Traits::ForEachChild_GC(prcc, op);
        AS3::ForEachChild_GC(prcc, ThunkTraits, op, *this);
        AS3::ForEachChild_GC(prcc, ThunkFunctionTraits, op, *this);
        AS3::ForEachChild_GC(prcc, MethodIndTraits, op, *this);
        AS3::ForEachChild_GC(prcc, VTableTraits, op, *this);
    }
} // namespace ClassTraits

namespace InstanceTraits
{
    // @0x14240c1f0
    void UserDefined::ForEachChild_GC(Collector* prcc, GcOp op) const
    {
        RTraits::ForEachChild_GC(prcc, op);
        AS3::ForEachChild_GC(prcc, Script, op, *this);
    }
} // namespace InstanceTraits
}}} // namespace Scaleform::GFx::AS3

// ---- (sfr24) bodies the full exe links by name (work/sfr35/outside-units.tsv) ----

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl {

// The locale variants format like the plain ones: tail calls in the exe, so nothing is inlined here.
#pragma inline_depth(0)
// @0x142401fc0
void Date::AS3toLocaleDateString(ASString& result)
{
    AS3toDateString(result);
}

// @0x142402050
void Date::AS3toLocaleString(ASString& result)
{
    AS3toString(result);
}

// @0x142402070
void Date::AS3toLocaleTimeString(ASString& result)
{
    AS3toTimeString(result);
}
#pragma inline_depth()

// @0x1424037b0
void Date::AS3valueOf(Value::Number& result)
{
    result = TimeValue;
}

}} // namespace Instances::fl

// Only the prefix value can hold a collectable.
// @0x14240bfe0
void Instances::Namespace::ForEachChild_GC(Collector* prcc, GcOp op) const
{
    AS3::ForEachChild_GC(prcc, Prefix, op, *this);
}

namespace Classes { namespace fl {

// Calling these classes as functions converts like constructing does.
// @0x1424054e0
void Array::Call(const Value& /*_this*/, Value& result, unsigned argc, const Value* const argv)
{
    Construct(result, argc, argv);
}

// @0x1424055c0
void Boolean::Call(const Value& /*_this*/, Value& result, unsigned argc, const Value* const argv)
{
    Construct(result, argc, argv);
}

// @0x142405780
void Error::Call(const Value& /*_this*/, Value& result, unsigned argc, const Value* const argv)
{
    Construct(result, argc, argv);
}

// @0x142405a00
void Namespace::Call(const Value& /*_this*/, Value& result, unsigned argc, const Value* const argv)
{
    Construct(result, argc, argv);
}

// @0x142405a20
void Number::Call(const Value& /*_this*/, Value& result, unsigned argc, const Value* const argv)
{
    Construct(result, argc, argv);
}

// @0x142405a40
void Object::Call(const Value& /*_this*/, Value& result, unsigned argc, const Value* const argv)
{
    Construct(result, argc, argv);
}

// @0x142405a60
void QName::Call(const Value& /*_this*/, Value& result, unsigned argc, const Value* const argv)
{
    Construct(result, argc, argv);
}

// @0x142405ae0
void String::Call(const Value& /*_this*/, Value& result, unsigned argc, const Value* const argv)
{
    Construct(result, argc, argv);
}

// @0x142405b90
void XMLList::Call(const Value& /*_this*/, Value& result, unsigned argc, const Value* const argv)
{
    Construct(result, argc, argv);
}

// @0x142405bb0
void int_::Call(const Value& /*_this*/, Value& result, unsigned argc, const Value* const argv)
{
    Construct(result, argc, argv);
}

// @0x142405bd0
void uint::Call(const Value& /*_this*/, Value& result, unsigned argc, const Value* const argv)
{
    Construct(result, argc, argv);
}

}} // namespace Classes::fl

namespace ClassTraits { namespace fl {

// Tail calls into CoerceValue in the exe.
#pragma inline_depth(0)
// @0x142406210
bool Number::Coerce(const Value& value, Value& result) const
{
    return CoerceValue(value, result);
}

// @0x1424062d0
bool int_::Coerce(const Value& value, Value& result) const
{
    return CoerceValue(value, result);
}

// @0x1424062e0
bool uint::Coerce(const Value& value, Value& result) const
{
    return CoerceValue(value, result);
}
#pragma inline_depth()

}} // namespace ClassTraits::fl

// An XML declaration becomes its own node kind.
// @0x1424087a0
void XMLParser::XmlDeclExpatCallback(void* userData, const char*, const char*, int)
{
    static_cast<XMLParser*>(userData)->SetNodeKind(kDecl);
}

// Anything expat does not report otherwise is dropped.
// @0x142408eb0
void XMLParser::DefaultExpatCallback(void*, const char*, int)
{
}

}}} // namespace Scaleform::GFx::AS3


// The element destructor of GlobalObjectCPP::CTraits (ArrayLH<SPtr<ClassTraits::Traits> >), shared with the array
// resize of that type. 0x142409550
template void Scaleform::ConstructorMov<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::Traits> >::
    DestructArray(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::Traits>* p, Scaleform::UPInt count);

// MS2-PIN: ?Func@?$ThunkFunc0@VArray@fl@Instances@AS3@GFx@Scaleform@@$02VValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240c4e0
// MS2-PIN: ?Func@?$ThunkFunc0@VArray@fl@Instances@AS3@GFx@Scaleform@@$04V?$SPtr@VArray@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240c500
// MS2-PIN: ?Func@?$ThunkFunc0@VArray@fl@Instances@AS3@GFx@Scaleform@@$06VValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240c5b0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$01VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240c5d0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$02VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240c640
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$03VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240c6b0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$04VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240c720
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$05VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240c790
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$06VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240c800
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$07VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240c870
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$08N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240c8e0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$09N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240c950
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0BA@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240c9c0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0BB@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240ca30
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0BC@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240caa0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0BD@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240cb10
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0BE@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240cb80
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0BF@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240cbf0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0BG@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240cc60
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0BH@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240ccd0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0BI@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240cd40
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0BJ@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240cdb0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0BK@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240ce20
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0CJ@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240ce90
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0CL@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240cf00
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0CN@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240cf70
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0CP@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240cfe0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DB@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d050
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DD@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d0c0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DF@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d130
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DH@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d1a0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DJ@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d210
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DL@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d280
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DN@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d2f0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DP@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d360
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0EB@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d3d0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0ED@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d440
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0EF@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d4b0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0EH@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d520
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0EI@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d590
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0EJ@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d600
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0L@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d670
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0M@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d6e0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0N@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d750
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0O@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d7c0
// MS2-PIN: ?Func@?$ThunkFunc0@VDate@fl@Instances@AS3@GFx@Scaleform@@$0P@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d830
// MS2-PIN: ?Func@?$ThunkFunc0@VFunctionBase@Instances@AS3@GFx@Scaleform@@$01K@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d8a0
// MS2-PIN: ?Func@?$ThunkFunc0@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$0BE@J@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d900
// MS2-PIN: ?Func@?$ThunkFunc0@VQName@fl@Instances@AS3@GFx@Scaleform@@$02VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d960
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Classes@AS3@GFx@Scaleform@@$00V?$SPtr@VObject@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240d9d0
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Classes@AS3@GFx@Scaleform@@$03V?$SPtr@VObject@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240da80
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Classes@AS3@GFx@Scaleform@@$04V?$SPtr@VObject@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240db30
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$07V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240dbe0
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$09J@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240dc90
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0BB@_N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240dcf0
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0BC@_N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240dd50
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0BD@V?$SPtr@VArray@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240ddb0
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0BG@J@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240de60
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0BH@VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240dec0
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0BI@V?$SPtr@VQName@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240df30
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0BK@V?$SPtr@VArray@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240dfe0
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0BL@VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e090
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0BM@V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e100
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0BN@VValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e1b0
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0CG@V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e1d0
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0CH@VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e280
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0CI@V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e2f0
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0L@V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e3a0
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0M@V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e450
// MS2-PIN: ?Func@?$ThunkFunc0@VXML@fl@Instances@AS3@GFx@Scaleform@@$0O@V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e500
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$02VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e5b0
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$03V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e620
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$07V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e6d0
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$09V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e780
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0BA@_N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e830
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0BB@_N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e890
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0BC@V?$SPtr@VQName@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e8f0
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0BD@V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240e9a0
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0BE@VValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240ea50
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0BG@V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240ea70
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0BH@VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240eb20
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0BK@J@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240eb90
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0BL@V?$SPtr@VArray@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240ebf0
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0BO@VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240eca0
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0CA@VASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240ed10
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0CB@V?$SPtr@VArray@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240ed80
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0L@V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240ee30
// MS2-PIN: ?Func@?$ThunkFunc0@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0N@V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240eee0
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$00NN@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240ef90
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0CK@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f070
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0CM@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f100
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0CO@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f190
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DA@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f220
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DC@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f2b0
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DE@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f340
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DG@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f3d0
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DI@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f460
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DK@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f4f0
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DM@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f580
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0DO@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f610
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0EA@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f6a0
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0EC@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f730
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0EE@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f7c0
// MS2-PIN: ?Func@?$ThunkFunc1@VDate@fl@Instances@AS3@GFx@Scaleform@@$0EG@$$CBVValue@456@N@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f850
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$0A@VASString@56@AEBV756@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240f8e0
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$00VASString@56@AEBV756@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240fa20
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$01VASString@56@AEBV756@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240fb60
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$02VASString@56@AEBV756@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240fca0
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$03_NN@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240fde0
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$04_NN@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240feb0
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$06NAEBVASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x14240ff80
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$09_NAEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x1424100c0
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$0N@$$CBVValue@456@K@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142410230
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$0O@$$CBVValue@456@K@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x1424102a0
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$0P@V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142410310
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$0BA@VASString@56@AEBV756@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x1424104d0
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$0BB@VValue@456@AEBVASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142410610
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$0BC@VASString@56@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142410710
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$0BD@VValue@456@AEBV7456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142410890
// MS2-PIN: ?Func@?$ThunkFunc1@VGlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@$0BH@VASString@56@AEBV756@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x1424109e0
// MS2-PIN: ?Func@?$ThunkFunc1@VRegExp@fl@Instances@AS3@GFx@Scaleform@@$08_NAEBVASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142410b20
// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Classes@AS3@GFx@Scaleform@@$01$$CBVValue@456@AEBV7456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142410c60
// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Classes@AS3@GFx@Scaleform@@$02$$CBVValue@456@AEBV7456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142410db0
// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Instances@AS3@GFx@Scaleform@@$02_NAEBVASString@56@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142410f00
// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Instances@AS3@GFx@Scaleform@@$04V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142411040
// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Instances@AS3@GFx@Scaleform@@$05V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142411200
// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Instances@AS3@GFx@Scaleform@@$06V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x1424113c0
// The builtin class-info table uses a borrowed C-string key and a GH-backed
// Hash. Its out-of-line CheckExpand instance is shared by the registry code.
namespace {
using CIKey = Scaleform::GFx::AS3::Instances::fl::ConstStringKey;
using CIHash = Scaleform::GFx::AS3::Instances::fl::ConstStringHashFn;
using CIInfo = Scaleform::GFx::AS3::ClassInfo;
using CINode = Scaleform::HashNode<CIKey, const CIInfo*, CIHash>;
using CISet = Scaleform::HashSetBase<CINode, typename CINode::NodeHashF, typename CINode::NodeAltHashF,
                                     Scaleform::AllocatorGH<CIKey, 328>,
                                     Scaleform::HashsetCachedNodeEntry<CINode, typename CINode::NodeHashF>>;
}
template void CISet::CheckExpand(void*);

// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Instances@AS3@GFx@Scaleform@@$08V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142411580
// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Instances@AS3@GFx@Scaleform@@$0BP@V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142411740
// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Instances@AS3@GFx@Scaleform@@$0CA@V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142411900
// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Instances@AS3@GFx@Scaleform@@$0CC@V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142411ac0
// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Instances@AS3@GFx@Scaleform@@$0CD@$$CBVValue@456@AEBV7456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142411c80
// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Instances@AS3@GFx@Scaleform@@$0CE@$$CBVValue@456@AEBV7456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142411dd0
// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Instances@AS3@GFx@Scaleform@@$0CF@$$CBVValue@456@AEBV7456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142411f20
// MS2-PIN: ?Func@?$ThunkFunc1@VXML@fl@Instances@AS3@GFx@Scaleform@@$0N@_NAEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142412070
// MS2-PIN: ?Func@?$ThunkFunc1@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$06V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x1424121e0
// MS2-PIN: ?Func@?$ThunkFunc1@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$08V?$SPtr@VXMLList@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x1424123a0
// MS2-PIN: ?Func@?$ThunkFunc1@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0BI@V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142412560
// MS2-PIN: ?Func@?$ThunkFunc1@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0BJ@V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142412720
// MS2-PIN: ?Func@?$ThunkFunc1@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0CC@V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x1424128e0
// MS2-PIN: ?Func@?$ThunkFunc1@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0CD@V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142412aa0
// MS2-PIN: ?Func@?$ThunkFunc1@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0CF@V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@456@AEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142412c60
// MS2-PIN: ?Func@?$ThunkFunc1@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0CG@$$CBVValue@456@AEBV7456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142412e20
// MS2-PIN: ?Func@?$ThunkFunc1@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0CH@$$CBVValue@456@AEBV7456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142412f70
// MS2-PIN: ?Func@?$ThunkFunc1@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0CI@$$CBVValue@456@AEBV7456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x1424130c0
// MS2-PIN: ?Func@?$ThunkFunc1@VXMLList@fl@Instances@AS3@GFx@Scaleform@@$0M@_NAEBVValue@456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142413210
// MS2-PIN: ?Func@?$ThunkFunc2@VArray@fl@Instances@AS3@GFx@Scaleform@@$03VValue@456@IPEBV7456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x142413380
// MS2-PIN: ?Func@?$ThunkFunc2@VArray@fl@Instances@AS3@GFx@Scaleform@@$05VValue@456@IPEBV7456@@AS3@GFx@Scaleform@@SAXAEBUThunkInfo@234@AEAVVM@234@AEBVValue@234@AEAV7234@IPEBV7234@@Z 0x1424133a0
// MS2-PIN: ??_7InitStruct@String@Scaleform@@6B@ 0x14313f358
// MS2-PIN: ?DestructArray@?$ConstructorMov@V?$SPtr@VNamespace@Instances@AS3@GFx@Scaleform@@@AS3@GFx@Scaleform@@@Scaleform@@SAXPEAV?$SPtr@VNamespace@Instances@AS3@GFx@Scaleform@@@AS3@GFx@2@_K@Z 0x1424094f0
// MS2-PIN: ?DestructArray@?$ConstructorMov@V?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@AS3@GFx@Scaleform@@@Scaleform@@SAXPEAV?$SPtr@VXML@fl@Instances@AS3@GFx@Scaleform@@@AS3@GFx@2@_K@Z 0x1424095b0
// MS2-PIN: ?DestructArray@?$ConstructorMov@V?$SPtr@VXMLAttr@fl@Instances@AS3@GFx@Scaleform@@@AS3@GFx@Scaleform@@@Scaleform@@SAXPEAV?$SPtr@VXMLAttr@fl@Instances@AS3@GFx@Scaleform@@@AS3@GFx@2@_K@Z 0x142409610
// MS2-PIN: ?DestructArray@?$ConstructorMov@V?$SPtr@VTraits@ClassTraits@AS3@GFx@Scaleform@@@AS3@GFx@Scaleform@@@Scaleform@@SAXPEAV?$SPtr@VTraits@ClassTraits@AS3@GFx@Scaleform@@@AS3@GFx@2@_K@Z 0x142409550
// MS2-PIN: ??_7Array@fl@Instances@AS3@GFx@Scaleform@@6B@ 0x1431415b0
// MS2-PIN: ??_7ArrayFunc@AS3@GFx@Scaleform@@6B@ 0x143141570
// MS2-PIN: ??_7ValuePtrCollector@AS3@GFx@Scaleform@@6B@ 0x143141580
// MS2-PIN: ??_7Value2StrCollector@AS3@GFx@Scaleform@@6B@ 0x143141590
// MS2-PIN: ??_7Value2NumberCollector@AS3@GFx@Scaleform@@6B@ 0x1431415a0
// MS2-PIN: ??_7ThunkFunction@Instances@AS3@GFx@Scaleform@@6B@ 0x14313fa78
// MS2-PIN: ??_7CallBack@XMLElement@fl@Instances@AS3@GFx@Scaleform@@6B@ 0x143142f90
// MS2-PIN: ??_7AttrGetFirst@fl@Instances@AS3@GFx@Scaleform@@6B@ 0x1431439c8
// MS2-PIN: ??_7ChildGetFirst@fl@Instances@AS3@GFx@Scaleform@@6B@ 0x1431439d8
// MS2-PIN: ??_7FunctionBase@Instances@AS3@GFx@Scaleform@@6B@ 0x14313f8f8
// MS2-PIN: ??_7Object@fl@Instances@AS3@GFx@Scaleform@@6B@ 0x14313f590
// MS2-PIN: ??_7XML@fl@Instances@AS3@GFx@Scaleform@@6B@ 0x1431429d0
// MS2-PIN: ??_7XMLComment@fl@Instances@AS3@GFx@Scaleform@@6B@ 0x1431434f8
// MS2-PIN: ??_7XMLList@fl@Instances@AS3@GFx@Scaleform@@6B@ 0x1431436d0
// MS2-PIN: ??_7XMLProcInstr@fl@Instances@AS3@GFx@Scaleform@@6B@ 0x143143330
// MS2-PIN: ??_7XMLText@fl@Instances@AS3@GFx@Scaleform@@6B@ 0x143143168
