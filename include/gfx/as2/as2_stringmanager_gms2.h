// Global client only: GlobalContext::GetStringManager (ToAS2Root of the movie), which the image's compiler expands at some
// calls (GFx 4.1.18 AS2). The root is read through the library's Ptr<ASMovieRootBase>, which gives the image's load order.
#pragma once

#include "as2_movieroot.h"

namespace Scaleform { namespace GFx { namespace AS2 {

SF_FORCEINLINE StringManager* GlobalContext_GetStringManager(const GlobalContext* pgc)
{
    return static_cast<MovieRoot*>(
        reinterpret_cast<Ptr<ASMovieRootBase>&>(pgc->pMovieRoot->pASMovieRoot).GetPtr())->GetStringManager();
}

}}} // namespace Scaleform::GFx::AS2
