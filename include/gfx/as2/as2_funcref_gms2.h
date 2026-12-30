// Global client only: the copy of an AS2 function reference as the image's compiler expands it (GFx 4.1.18 AS2).
#pragma once

#include "as2_action.h"

namespace Scaleform { namespace GFx { namespace AS2 {

struct FunctionRefCopyTag {};

// FunctionRefBase::SetLocalFrame, expanded; the weak flag arrives as a bool.
SF_FORCEINLINE void FunctionRef_SetLocalFrame(FunctionRefBase* p, LocalFrame* localFrame, bool weakRef)
{
    if (p->pLocalFrame && !(p->Flags & FunctionRefBase::FuncRef_Weak))
        p->pLocalFrame->Release();
    p->pLocalFrame = localFrame;
    if (weakRef)
        p->Flags |= FunctionRefBase::FuncRef_Weak;
    else
        p->Flags &= ~FunctionRefBase::FuncRef_Weak;
    if (p->pLocalFrame && !(p->Flags & FunctionRefBase::FuncRef_Weak))
        p->pLocalFrame->AddRef();
}

template<>
SF_FORCEINLINE FunctionRef::FunctionRef(const FunctionRefBase& orig, FunctionRefCopyTag)
{
    Flags    = 0;
    Function = orig.Function;
    if (Function)
        Function->AddRef();
    pLocalFrame = 0;
    if (orig.pLocalFrame)
        FunctionRef_SetLocalFrame(this, orig.pLocalFrame, (orig.Flags & FuncRef_Weak) != 0);
}

// Value::ToFunction as the library writes it, expanded. The derived view reaches the protected resolver.
struct FunctionValueView : Value
{
    using Value::ResolveFunctionName;

    SF_FORCEINLINE FunctionRef ToFunctionInline(const Environment* penv) const
    {
        switch (T.Type)
        {
        case FUNCTIONNAME:
            return ResolveFunctionName(penv);
        case FUNCTION:
            return FunctionRef(V.FunctionValue, FunctionRefCopyTag());
        default:;
        }
        return FunctionRef();
    }
};

SF_FORCEINLINE FunctionRef ValueToFunctionInline(const Value& v, const Environment* penv)
{
    return static_cast<const FunctionValueView&>(v).ToFunctionInline(penv);
}

}}} // namespace Scaleform::GFx::AS2
