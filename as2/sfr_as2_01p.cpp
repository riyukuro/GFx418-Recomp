// Recovered from MapleStory2.exe KMS2_DEV x64 (2022-04-13): Scaleform GFx 4.1.18 AS3 (gap recovery of sfr_as2_01):
// the two steps that ready a new script call or object: the registers of a call frame (this, the arguments coerced
// to the parameter types, then ...rest or arguments), and the slot values a class or script declares.
// MS2-UNIT: sfr_as2_01p
// MS2-FLAGS: scaleform
// MS2-RANGE: 0x14252b5a0-0x14252c09c .text$mn
// MS2-RANGE: 0x14252c0e0-0x14252c4d3 .text$mn

#define MS2_AS3_SCU   // AS3_All.cpp SCU: AS3_Object.cpp weak-ref bodies inline (as3_value.h)
#include "ms2/scaleform/include/gfx/as3/as3_callframe.h"
#include "ms2/scaleform/include/gfx/as3/as3_obj_core.h"
#include "ms2/scaleform/include/gfx/as3/as3_vm.h"

#ifdef MS2_GMS2
#include "ms2/scaleform/include/kernel/sf_simd.h"
#endif  // MS2_GMS2

namespace Scaleform { namespace GFx { namespace AS3 {

// Helpers of other units, bound by address. The members among them keep the member call convention (this, then the
// result).
UPInt  Sfr31ResolveClassTraits(UPInt vm, UPInt file, UPInt mn);                      // VM: the class traits mn names
void   Sfr31VMRaiseError(UPInt vm, const unsigned long* error, UPInt classInfo);        // VM: raise as class ci
Value* Sfr33GetDefaultValue(VM* vm, Value* result, const ClassTraits::Traits& tr);     // VM: default of tr
// SlotInfo::SetSlotValue(Object*) returns its CheckResult through the hidden return slot (ok).
static __forceinline char* Sfr27SlotSetValueObj(const SlotInfo* si, char* ok, VM* vm, const Value* v, Object* obj)
{
    ::new (ok) CheckResult(si->SetSlotValue(*vm, *v, obj));
    return ok;
}
}}}
Scaleform::GFx::AS3::Instances::Namespace* FUN_142415c20(Scaleform::GFx::AS3::InstanceTraits::fl::Namespace* self,
                                                         Scaleform::GFx::AS3::Abc::NamespaceKind kind,
                                                         const Scaleform::GFx::ASString& uri,
                                                         const Scaleform::GFx::AS3::Value& prefix);  // the interned namespace {kind, uri}
namespace Scaleform { namespace GFx { namespace AS3 {

namespace {

const VM::ErrorID eClassNotFoundError = static_cast<VM::ErrorID>(1014);

// The global object a call without a this runs on: the bottom of the saved scope, else the object in register 0.
inline Object* GlobalOfFrame(const ScopeStackType* scope, const Value& reg0)
{
    if (scope && scope->GetSize() != 0)
        return (*scope)[0].GetObject();
    return reg0.IsObject() ? reg0.GetObject() : NULL;
}

// The innermost register set of a register file (ValueRegisterFile keeps it private; +0x08).
inline Value* RegistersOf(void* prf)
{
    return *reinterpret_cast<Value**>(static_cast<UByte*>(prf) + 0x08);
}

// A method closure of obj (kVTableIndClosure, not a super call), built through a layout view: Value's closure
// constructor calls the out-of-line AddRefClosure, which the exe expands inline everywhere.
inline Value VTableIndClosure(Object* obj, SInt32 ind)
{
    struct Raw { UInt32 Flags; void* Bonus; SInt64 Ind; Object* Obj; };
    const Raw r = { Value::kVTableIndClosure, NULL, ind, obj };
    if (obj)
        obj->AddRef();
    return Value(*reinterpret_cast<const Value*>(&r), Value::NotRefCounted);
}

inline Value DetailValue(VMAbcFile& file, const Abc::ValueDetail& d)
{
    return file.GetDetailValue(d);
}


#ifdef MS2_GMS2
// The name of a trait's type: its own for a slot or constant, the class's name for the others.
__forceinline const Abc::Multiname& TraitTypeName(const Abc::File& f, const Abc::TraitInfo& ti)
{
    switch (ti.GetType())
    {
    case Abc::TraitInfo::tSlot:
    case Abc::TraitInfo::tConst:
        return f.Const_Pool.GetMultiname(ti.Ind);
    default:
        return f.Const_Pool.GetMultiname(f.AS3_Classes.Info[ti.Ind]->inst_info.name_ind);
    }
}

// The namespace of a pool index (0 = the any namespace).
__forceinline const Abc::NamespaceInfo& PoolNamespace(const Abc::ConstPool& cp, SPInt ind)
{
    return ind == 0 ? cp.any_namespace : cp.ConstNamespace[ind];
}

#endif  // MS2_GMS2
// The value a slot without a default starts with: the default of its declared type, undefined for an unknown one.
__forceinline Value* TypeDefaultValue(Value* result, VM& vm, VMAbcFile& file, const Abc::TraitInfo& ti)
{
    const Abc::File& f = file.GetAbcFile();
    // A non-POD copy of the type name: the SDK's Multiname has a ctor, so its address-taken copy is no /GS buffer.
    class TypeName
    {
        Abc::MultinameFlagKind Kind;
        Abc::SInd              Ind;
        Abc::SInd              NameIndex;
        Abc::SInd              NextIndex;
    public:
        explicit TypeName(const Abc::Multiname& x) { *reinterpret_cast<Abc::Multiname*>(this) = x; }
        const Abc::Multiname* operator&() const { return reinterpret_cast<const Abc::Multiname*>(this); }
    };
#ifndef MS2_GMS2
    const TypeName mn(ti.GetType() == Abc::TraitInfo::tSlot || ti.GetType() == Abc::TraitInfo::tConst
                          ? f.Const_Pool.GetMultiname(ti.Ind)
                          : f.Const_Pool.GetMultiname(f.AS3_Classes.Info[ti.Ind]->inst_info.name_ind));
#else   // MS2_GMS2
    const TypeName mn(TraitTypeName(f, ti));
#endif  // !MS2_GMS2
    if (&mn != &f.Const_Pool.AnyType)
    {
        const ClassTraits::Traits* ctr = reinterpret_cast<const ClassTraits::Traits*>(Sfr31ResolveClassTraits(
            reinterpret_cast<UPInt>(&vm), reinterpret_cast<UPInt>(&file), reinterpret_cast<UPInt>(&mn)));
        if (ctr)
            return Sfr33GetDefaultValue(&vm, result, *ctr);
    }
    return ::new (result) Value(Value::GetUndefined());
}

} // namespace


#ifdef MS2_GMS2
// The VM's throw functions as the exe's SCU inlines them.
struct Sfr01pThrow : public VM
{
    __forceinline void Type(const Error& e)      { Raise(e, &fl::TypeErrorCI); }
    __forceinline void Reference(const Error& e) { Raise(e, &fl::ReferenceErrorCI); }
    __forceinline void Argument(const Error& e)  { Raise(e, &fl::ArgumentErrorCI); }
private:
    __forceinline void Raise(const Error& e, const void* ci)
    {
        Sfr31VMRaiseError(reinterpret_cast<UPInt>(static_cast<VM*>(this)), reinterpret_cast<const unsigned long*>(&e), reinterpret_cast<UPInt>(ci));
    }
};

// Value::GetUndefined as the exe's SCU inlines it into SetupSlotValues. The static is a second undefined Value here,
// because sfr_as3_18 defines the real one out of line and its static is internal there.
static __forceinline const Value& Sfr01pUndefined()
{
    static const Value undefinedValue;
    return undefinedValue;
}

inline void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::Namespace* ns = value.VS._1.VNs;
            if ((UPInt)ns & 1)
                value.VS._1.VNs = (Instances::Namespace*)((UPInt)ns - 1);
            else if (ns)
                ns->Release();
        }
        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
        {
            Object* obj = value.VS._1.VObj;
            if ((UPInt)obj & 1)
                value.VS._1.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* obj = value.VS._2.VObj;
            if ((UPInt)obj & 1)
                value.VS._2.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }
        break;
    default:
        break;
    }
}

SF_FORCEINLINE Value::Value(Object* v, InlineObjType)
    : Flags(kObject)
    , value(v)
{
    if (v)
        v->AddRef();
}

}}}
namespace Scaleform {
// Hash::Set of the dynamic attributes as the exe's SCU inlines it.
typedef GFx::AS3::Object::DynAttrsType::BaseType Sfr01pDynHash;
typedef Sfr01pDynHash::NodeRef Sfr01pDynNodeRef;
typedef decltype(((Sfr01pDynHash*)0)->mHash) Sfr01pDynSet;
typedef Sfr01pDynSet::BaseType Sfr01pDynSetBase;
template<> template<> __forceinline void Sfr01pDynSetBase::Set<Sfr01pDynNodeRef>(void* pheapAddr, const Sfr01pDynNodeRef& key)
{
    UPInt h   = HashNode<GFx::AS3::Object::DynAttrsKey, GFx::AS3::Value, GFx::AS3::Object::DynAttrsKeyHashFunctor>::NodeHashF()(key);
    SPInt idx = (SPInt)-1;
    if (pTable != 0)
        idx = findIndexCore(key, h & pTable->SizeMask);
    if (idx >= 0)
        E(idx).Value = key;
    else
        add(pheapAddr, key, h);
}
template<> template<> __forceinline void Sfr01pDynSet::Set<Sfr01pDynNodeRef>(const Sfr01pDynNodeRef& key) { BaseType::Set(this, key); }
template<> __forceinline void Sfr01pDynHash::Set(const GFx::AS3::Object::DynAttrsKey& key, const GFx::AS3::Value& value)
{
    NodeRef e(key, value);
    mHash.Set(e);
}
}
namespace Scaleform { namespace GFx { namespace AS3 {

// Object::AddDynamicSlotValuePair as the exe's SCU inlines it.
struct Sfr01pDynObj : public Object
{
    __forceinline void AddDyn(const ASString& prop_name, const Value& v, SlotInfo::Attribute a = SlotInfo::aNone)
    {
        DynAttrs.Set(DynAttrsKey(prop_name, a == SlotInfo::aDontEnum), v);
    }
};

inline void Value::Assign(const Value& other)
{
    if (&other != this)
    {
        Release();
        SIMD::PrefetchObj(&other);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}

#endif  // MS2_GMS2
// MS2-FUNCTIONAL: AddDynamicSlotValuePair, Value::GetUndefined and VM::MakeArray are inlined by the exe, and its
// callee value is built in place
// @0x14252b5a0
void CallFrame::SetupRegisters(const Abc::MethodInfo& mi, const Value& _this, unsigned argc, const Value* argv)
{
#ifndef MS2_GMS2
    Value*   regs = RegistersOf(pRegisterFile);
    unsigned reg  = 1;

    regs[0] = _this.IsNullOrUndefined() ? Value(GlobalOfFrame(pSavedScope, regs[0])) : _this;
#else   // MS2_GMS2
    int reg = 1;

    RegistersOf(pRegisterFile)[0] = _this.IsNullOrUndefined() ? Value(GlobalOfFrame(pSavedScope, RegistersOf(pRegisterFile)[0]), Value::InlineObj) : _this;
#endif  // !MS2_GMS2

    const UPInt param_count = mi.ParamTypes.GetSize();
    const UPInt first_opt   = param_count - mi.OptionalParams.GetSize();
    for (unsigned i = 0; i < param_count; ++i)
    {
#ifndef MS2_GMS2
        const Abc::ConstPool&      cp = pFile->GetAbcFile().Const_Pool;
        const Abc::Multiname&      mn = cp.GetMultiname(mi.ParamTypes[i]);
#else   // MS2_GMS2
        const UInt32          type = mi.ParamTypes[i];
        const Abc::Multiname& mn   = type == 0 ? pFile->GetAbcFile().Const_Pool.AnyType : pFile->GetAbcFile().Const_Pool.GetMultiname(type);
#endif  // !MS2_GMS2
        const ClassTraits::Traits* tr = reinterpret_cast<const ClassTraits::Traits*>(Sfr31ResolveClassTraits(
            reinterpret_cast<UPInt>(&pFile->GetVM()), reinterpret_cast<UPInt>(pFile), reinterpret_cast<UPInt>(&mn)));
        if (!tr)
        {
#ifndef MS2_GMS2
            VM&             vm = pFile->GetVM();
            const VM::Error e(eClassNotFoundError, vm, cp.ConstStr[mn.NameIndex].ToStringDataPtr().ToCStr());
            Sfr31VMRaiseError(reinterpret_cast<UPInt>(&vm), reinterpret_cast<const unsigned long*>(&e),
                              reinterpret_cast<UPInt>(&fl::ReferenceErrorCI));
            return;
        }

        Value v = Value::GetUndefined();
#else   // MS2_GMS2
            const StringDataPtr name = pFile->GetAbcFile().Const_Pool.GetString((UInt32)mn.NameIndex);
            static_cast<Sfr01pThrow&>(pFile->GetVM()).Reference(VM::Error(eClassNotFoundError, pFile->GetVM(), name.ToCStr()));
            return;
        }

        Value v = Sfr01pUndefined();
#endif  // !MS2_GMS2
        if (i < argc)
        {
            if (!tr->Coerce(argv[i], v))
            {
#ifndef MS2_GMS2
                VM&             vm = pFile->GetVM();
                const VM::Error e(VM::eCheckTypeFailedError, vm, argv[i], tr->GetName().ToCStr());
                Sfr31VMRaiseError(reinterpret_cast<UPInt>(&vm), reinterpret_cast<const unsigned long*>(&e),
                                  reinterpret_cast<UPInt>(&fl::TypeErrorCI));
#else   // MS2_GMS2
                static_cast<Sfr01pThrow&>(pFile->GetVM()).Type(VM::Error(VM::eCheckTypeFailedError, pFile->GetVM(), argv[i], tr->GetName().ToCStr()));
#endif  // !MS2_GMS2
                return;
            }
        }
        else if (mi.HasOptionalParams() && i >= first_opt)
        {
#ifndef MS2_GMS2
            const Abc::ValueDetail& d = mi.OptionalParams[i - first_opt];
            if (!tr->Coerce(DetailValue(*pFile, d), v))
            {
                VM&             vm = pFile->GetVM();
                const VM::Error e(VM::eCheckTypeFailedError, vm, DetailValue(*pFile, d), tr->GetName().ToCStr());
                Sfr31VMRaiseError(reinterpret_cast<UPInt>(&vm), reinterpret_cast<const unsigned long*>(&e),
                                  reinterpret_cast<UPInt>(&fl::TypeErrorCI));
#else   // MS2_GMS2
            if (!tr->Coerce(pFile->GetDetailValue(mi.OptionalParams[i - first_opt]), v))
            {
                static_cast<Sfr01pThrow&>(pFile->GetVM()).Type(VM::Error(VM::eCheckTypeFailedError, pFile->GetVM(), pFile->GetDetailValue(mi.OptionalParams[i - first_opt]), tr->GetName().ToCStr()));
#endif  // !MS2_GMS2
                return;
            }
        }
        else if (tr != pFile->GetVM().TraitsClassClass.GetPtr())
        {
            // a missing argument without a default
#ifndef MS2_GMS2
            VM&             vm = pFile->GetVM();
            const VM::Error e(VM::eWrongArgumentCountError, vm, Name->pData, (int)first_opt, (int)param_count,
                              (int)argc);
            Sfr31VMRaiseError(reinterpret_cast<UPInt>(&vm), reinterpret_cast<const unsigned long*>(&e),
                              reinterpret_cast<UPInt>(&fl::ArgumentErrorCI));
            return;
        }
        regs[reg++] = v;
#else   // MS2_GMS2
            static_cast<Sfr01pThrow&>(pFile->GetVM()).Argument(VM::Error(VM::eWrongArgumentCountError, pFile->GetVM(), Name->pData, (int)first_opt, (int)param_count, (int)argc));
            return;
        }
        RegistersOf(pRegisterFile)[reg] = v;
        ++reg;
#endif  // !MS2_GMS2
    }

    if (mi.Flags & Abc::MethodInfo::fNEED_REST)
    {
        // ...rest: the arguments past the parameters
        InstanceTraits::fl::Array& itr = static_cast<InstanceTraits::fl::Array&>(
            pFile->GetVM().GetClassTraitsArray().GetInstanceTraits());
        Pickable<Instances::fl::Array> parr = itr.MakeInstance(itr);
#ifndef MS2_GMS2
        Instances::fl::Array*          rest = parr.GetPtr();
        regs[reg] = Value(parr);
        if (argc > param_count)
            rest->SA.Append(argc - (unsigned)param_count, argv + param_count);
#else   // MS2_GMS2
        RegistersOf(pRegisterFile)[reg] = Value(parr);
        if (argc > param_count)
            parr->SA.Append(argc - (unsigned)param_count, argv + param_count);
#endif  // !MS2_GMS2
    }
    else if (mi.Flags & Abc::MethodInfo::fNEED_ARGUMENTS)
    {
        // arguments: every argument, the coerced value where there is a parameter, and the callee
        InstanceTraits::fl::Array& itr = static_cast<InstanceTraits::fl::Array&>(
            pFile->GetVM().GetClassTraitsArray().GetInstanceTraits());
        Pickable<Instances::fl::Array> parr = itr.MakeInstance(itr);
#ifndef MS2_GMS2
        Instances::fl::Array*          args = parr.GetPtr();
        regs[reg] = Value(parr);
        for (unsigned i = 0; i < argc; ++i)
            args->SA.PushBack(i < reg - 1 ? regs[i + 1] : argv[i]);

        Value callee;
        if (Invoker.GetKind() == Value::kVTableInd)
            callee = VTableIndClosure(_this.GetObject(), Invoker.GetVTableInd());
        else
            callee = Invoker;
        args->AddDynamicSlotValuePair(pFile->GetVM().GetStringManager().GetStringManager()->CreateConstString(
                                          "callee", 6),
                                      callee);
#else   // MS2_GMS2
        RegistersOf(pRegisterFile)[reg] = Value(parr);
        const unsigned coerced = reg - 1;
        for (unsigned i = 0; i < argc; ++i)
            parr->SA.PushBack(i < coerced ? RegistersOf(pRegisterFile)[i + 1] : argv[i]);

        Value callee;
        if (Invoker.GetKind() != Value::kVTableInd)
            callee = Invoker;
        else
            callee.Assign(Value(_this.GetObject(), Invoker.GetVTableInd()));
        static_cast<Sfr01pDynObj*>(static_cast<Object*>(parr.GetPtr()))->AddDyn(
            pFile->GetVM().GetStringManager().GetStringManager()->CreateConstString("callee", 6), callee);
#endif  // !MS2_GMS2
    }
}

// Slots::FindSlotInfo as the SCU inlines it; FindSlotInfoIndex is protected in Slots.
struct Sfr01pSlots : Slots
{
    __forceinline const SlotInfo* Find(const ASString& name, const Instances::Namespace& ns) const
    {
        const AbsoluteIndex ind = FindSlotInfoIndex(name, ns);
        return ind.IsValid() ? (ind.Get() < FirstOwnSlotNum ? &Parent->GetSlotInfo(ind)
                                                            : &VArray[static_cast<UInt32>(ind.Get()) - FirstOwnSlotNum].Value)
                             : NULL;
    }
};

#ifndef MS2_GMS2
// Value::GetUndefined as the exe's SCU inlines it into SetupSlotValues. The static is a second undefined Value here,
// because sfr_as3_18 defines the real one out of line and its static is internal there.
static __forceinline const Value& Sfr01pUndefined()
{
    static const Value undefinedValue;
    return undefinedValue;
}

#endif  // !MS2_GMS2
// MS2-FUNCTIONAL: follows the SDK (the switch on the trait type, one SetSlotValue per branch that cross-jump into one tail)
// with the exe's inlined namespace and slot lookups. What remains is register colouring: the exe has vm in rbx and the
// index in rdi, keeps the Slots base in a register where ours rematerialises it, and keeps the Ind half of the first
// multiname from xmm0. 986 of 1011 bytes.
// @0x14252c0e0
CheckResult Traits::SetupSlotValues(VMAbcFile& file, const Abc::HasTraits& t, Object& for_obj) const
{
    VM& vm = GetVM();
    ++vm.InInitializer;
#ifndef MS2_GMS2
    for (unsigned i = 0; i < t.obj_traits.GetSize(); ++i)
#else   // MS2_GMS2
    for (UPInt i = 0; i < t.obj_traits.GetSize(); ++i)
#endif  // !MS2_GMS2
    {
        const Abc::File&      abc = file.GetAbcFile();
        const Abc::ConstPool& cp  = abc.Const_Pool;
        const Abc::TraitInfo& ti  = *abc.Traits.TraitInfos[t.obj_traits[i]];
        switch (ti.GetType())
        {
        case Abc::TraitInfo::tSlot:
        case Abc::TraitInfo::tConst:
        {
        const Abc::Multiname      mn  = cp.GetMultiname(ti.name_ind);
#ifndef MS2_GMS2
        const Abc::NamespaceInfo& nsi = mn.Ind == 0 ? cp.any_namespace : cp.ConstNamespace[mn.Ind];
#else   // MS2_GMS2
        const Abc::NamespaceInfo& nsi = PoolNamespace(cp, mn.Ind);
#endif  // !MS2_GMS2
        const Instances::Namespace* ns;
        {
            VM& nsvm = GetVM();
            const Abc::NamespaceKind kind = nsi.Kind;
            const ASString uri =
                nsvm.GetStringManager().GetStringManager()->CreateString(nsi.NameURI.ToCStr(), nsi.NameURI.GetSize());
            if (uri.IsEmpty() && kind == Abc::NS_Public)
                ns = &nsvm.GetPublicNamespace();
            else
            {
                InstanceTraits::fl::Namespace& itr =
                    static_cast<InstanceTraits::fl::Namespace&>(nsvm.GetClassTraitsNamespace().GetInstanceTraits());
                ns = FUN_142415c20(&itr, kind, uri, Sfr01pUndefined());
            }
        }

        const SlotInfo* si;
        {
            const Slots& slots = *this;
            si = static_cast<const Sfr01pSlots&>(slots).Find(file.GetInternedString(mn.NameIndex), *ns);
        }
        if (si)
        {
        // The slot's start value, built in place (the exe constructs both kinds into one temporary).
        union ValueSlot
        {
            ValueSlot() {}
            ~ValueSlot() {}
            Value v;
        } slot;
        bool r;
        if (ti.default_value.ValueIndex > 0)
        {
            VM& dvm = GetVM();
            r = si->SetSlotValue(dvm, *::new (&slot.v) Value(file.GetDetailValue(ti.default_value)), &for_obj);
        }
        else
        {
            TypeDefaultValue(&slot.v, GetVM(), file, ti);
            r = si->SetSlotValue(GetVM(), slot.v, &for_obj);
        }
        slot.v.~Value();
        if (!r)
        {
            --vm.InInitializer;
            return false;
        }
        }
        break;
        }
        default:
            break;
        }
    }
    --vm.InInitializer;
    return true;
}

}}} // namespace Scaleform::GFx::AS3
