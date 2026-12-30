// Recovered Scaleform GFx 4.1.18 AS3: a call frame of the AS3 interpreter (0xa8 bytes), held in the VM's paged
// call stack (VM +0x098).
// Shared header of the src/ms2/scaleform units (sfr lane): append, do not reorder.
// Layout from the copy constructor 0x1424d6900.
#ifndef MS2_SF_GFX_AS3_CALLFRAME_H
#define MS2_SF_GFX_AS3_CALLFRAME_H

#include "ms2/scaleform/include/gfx/as3/as3_obj.h"
#include "ms2/scaleform/include/gfx/gfx_asstring.h"
#include "ms2/scaleform/include/gfx/as3/as3_vmabcfile.h"
#include "ms2/scaleform/include/gfx/as3/as3_readargs.h"
#include "ms2/scaleform/include/kernel/sf_timer.h"

// (appended, sfr22) ArrayPagedCC<CallFrame>::allocPage: makes sure page nb of the VM's call stack exists.
void FUN_142427560(void* stack, Scaleform::UPInt nb);

namespace Scaleform { namespace GFx { namespace AS3 {

class VMAbcFile;
class Traits;

class CallFrame
{
public:
    // Copies a frame; the copy is marked as such and its line/file debug position is reset (0x1424d6900).
    CallFrame(const CallFrame& other);
    // (appended, sfr22) a frame running method body mbi_ind of file: keeps the VM's operand stack position and
    // reserves the method's operand stack and registers. Only inlined (VM::AddFrame).
    CallFrame(bool discard_result, VMAbcFile& file, SInt32 mbi_ind, const ScopeStackType& saved_scope,
              const Traits& ot, const ASString& name, const Value& invoker, UInt64 start_ticks);

#ifdef MS2_GMS2
    // The empty frame that the call stack keeps as its default value.
    explicit CallFrame(MemoryHeap* heap);
#endif  // MS2_GMS2
    // (appended, sfr22) 0x1424dde10
    ~CallFrame();

    // (appended, sfr22) fills the registers: this, then the arguments against the method's parameters. 0x14252b5a0
    void SetupRegisters(const Abc::MethodInfo& mi, const Value& _this, unsigned argc, const Value* argv);

    // (appended, sfr33) pops the frame's operand stack values (down to PrevInitialStackPos) off the current page.
    // 0x1424efcd0
    void ClearOpStack();
    // (appended, sfr33) drops the scope stack values the frame pushed (back to ScopeStackBaseInd). 0x1424efd80
    void ClearScopeStack();

    VM& GetVM() const { return pFile->GetVM(); }

    bool                             DiscardResult;       // +0x00
    bool                             ACopy;               // +0x01
    bool                             RegisteredFunction;  // +0x02
    UPInt                            ScopeStackBaseInd;   // +0x08
    const void*                      CP;                  // +0x10 current opcode position
    void*                            pRegisterFile;       // +0x18
    MemoryHeap*                      pHeap;               // +0x20
    VMAbcFile*                       pFile;               // +0x28
    SInt32                           MBIIndex;            // +0x30 method body info index
    const ScopeStackType*            pSavedScope;         // +0x38
    const Traits*                    OriginationTraits;   // +0x40
    ScopeStackType*                  pScopeStack;         // +0x48
    Value*                           PrevInitialStackPos; // +0x50
    SPtr<Instances::Namespace>       DefXMLNamespace;     // +0x58 default XML namespace
    Value*                           PrevFirstStackPos;   // +0x60
    UInt16                           PrevReservedNum;     // +0x68
    SPtr<ASStringNode>               Name;                // +0x70
    UInt32                           CurrFileInd;         // +0x78
    UInt32                           CurrLineNumber;      // +0x7c
    UInt64                           StartTicks;          // +0x80
    Value                            Invoker;             // +0x88 keeps the invoked function alive
};

// (appended, sfr22) the VM's call stack (VM +0x070): frames in pages of 64, then the default frame (VM +0x098).
// A unit whose caller the exe inlines PushBack into (sfr_as3_04 UserDefined::PostInit) defines it __forceinline.
#ifndef MS2_CALLFRAME_PUSHBACK_INLINE
#define MS2_CALLFRAME_PUSHBACK_INLINE inline
#endif
struct CallFrameStack
{
    MS2_CALLFRAME_PUSHBACK_INLINE void PushBack(const CallFrame& cf)
    {
        const UPInt nb = Size >> 6;
        if (nb >= NumPages)
            FUN_142427560(this, nb);
        new (Pages[nb] + (Size & 0x3f)) CallFrame(cf);
        ++Size;
    }

    UPInt       Unk00;      // +0x00
    UPInt       Size;       // +0x08
    UPInt       NumPages;   // +0x10
    UPInt       MaxPages;   // +0x18
    CallFrame** Pages;      // +0x20
};


#ifdef MS2_GMS2
SF_FORCEINLINE CallFrame::CallFrame(MemoryHeap* heap)
    : DiscardResult(false)
    , ACopy(false)
    , RegisteredFunction(false)
    , ScopeStackBaseInd(0)
    , CP(NULL)
    , pRegisterFile(NULL)
    , pHeap(heap)
    , pFile(NULL)
    , MBIIndex(0)
    , pSavedScope(NULL)
    , OriginationTraits(NULL)
    , pScopeStack(NULL)
    , PrevInitialStackPos(NULL)
    , PrevFirstStackPos(NULL)
    , PrevReservedNum(0)
    , CurrFileInd(0)
    , CurrLineNumber(0)
    , StartTicks(0)
{
}
#endif  // MS2_GMS2
SF_INLINE CallFrame::CallFrame(bool discard_result, VMAbcFile& file, SInt32 mbi_ind, const ScopeStackType& saved_scope,
                               const Traits& ot, const ASString& name, const Value& invoker, UInt64 start_ticks)
    : DiscardResult(discard_result)
    , ACopy(false)
    , RegisteredFunction(false)
    , ScopeStackBaseInd(file.GetVM().ScopeStack.GetSize())
    , CP(NULL)
    , pRegisterFile(file.GetVM().RegisterFile)
    , pHeap(file.GetVM().MHeap)
    , pFile(&file)
    , MBIIndex(mbi_ind)
    , pSavedScope(&saved_scope)
    , OriginationTraits(&ot)
    , pScopeStack(&file.GetVM().ScopeStack)
    , DefXMLNamespace(NULL)
    , Name(name.GetNode())
    , CurrFileInd(0)
    , CurrLineNumber(0)
    , StartTicks(start_ticks)
    , Invoker(invoker)
{
    ValueStack& os = *reinterpret_cast<ValueStack*>(&file.GetVM().OpStack);
    PrevInitialStackPos = os.pCurrent;
    PrevReservedNum = os.ReservedNum;
    PrevFirstStackPos = os.pStack;
#ifndef MS2_GMS2
    const Abc::MethodBodyInfo& mbi = *pFile->GetAbcFile().MethodBodies.Info[MBIIndex];
#else   // MS2_GMS2
#ifdef MS2_AS3_CALLFRAME_PARAMS   // the units whose callers know the file and the index from the arguments
    const Abc::MethodBodyInfo& mbi = *file.GetAbcFile().MethodBodies.Info[mbi_ind];
#else
    const Abc::MethodBodyInfo& mbi = *pFile->GetAbcFile().MethodBodies.Info[MBIIndex];
#endif
#endif  // !MS2_GMS2
    os.Reserve(static_cast<UInt16>(mbi.max_stack + 1));
    static_cast<ValueRegisterFile*>(pRegisterFile)->Reserve(static_cast<UInt16>(mbi.local_reg_count));
}

#ifdef MS2_AS3_ADDFRAME_RAISE
// (sfm) MS2_AS3_ADDFRAME_RAISE: in some exe copies of the inlined AddFrame the stack-overflow throw is ThrowError
// inlined too, i.e. ThrowErrorInternal(e, fl::ErrorCI) (0x14252ecb0), not a call to VM::ThrowError (0x14252eca0).
void Sfr31VMRaiseError(UPInt vm, const unsigned long* error, UPInt classInfo);   // 0x14252ecb0
namespace fl { extern const ClassInfo ErrorCI; }
// VM::ThrowError(e) inlined: ThrowErrorInternal(e, fl::ErrorCI).
static __forceinline void Ms2AddFrameRaise(VM& vm, const VM::Error& e)
{
    Sfr31VMRaiseError(reinterpret_cast<UPInt>(&vm), reinterpret_cast<const unsigned long*>(&e),
                      reinterpret_cast<UPInt>(&fl::ErrorCI));
}
#endif

SF_INLINE void VM::AddFrame(const Value& invoker, VMAbcFile& file, SInt32 mbi_ind, const Value& _this, unsigned argc,
                            const Value* argv, bool discard_result, const ScopeStackType& saved_scope, const Traits& ot,
                            const ASString& name)
{
    if (Unk070[1] == 128)
    {
#ifdef MS2_AS3_ADDFRAME_RAISE
        Ms2AddFrameRaise(*this, Error(eStackOverflowError, *this));
#else
        ThrowError(Error(eStackOverflowError, *this));
#endif
        return;
    }

    CallFrame cf(discard_result, file, mbi_ind, saved_scope, ot, name, invoker, Timer::GetProfileTicks());
    const Abc::File& abc = file.GetAbcFile();
    cf.SetupRegisters(*abc.Methods.Info[abc.MethodBodies.Info[mbi_ind]->method_info_ind], _this, argc, argv);
#ifndef MS2_GMS2
    if (IsException())
        cf.ACopy = true;
    else
        reinterpret_cast<CallFrameStack*>(&Unk070)->PushBack(cf);
#else   // MS2_GMS2
    if (IsException())
    {
        cf.ACopy = true;
        return;
    }
    reinterpret_cast<CallFrameStack*>(&Unk070)->PushBack(cf);
#endif  // !MS2_GMS2
}

}}} // Scaleform::GFx::AS3

#endif
