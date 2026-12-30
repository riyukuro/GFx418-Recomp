// Global client only: the end of the comparer list of Array.sortOn is a call in the image, and its body is known to the
// caller (sfr_as2_01.cpp). The declaration has to stand before the headers that use the list.
#pragma once

#include "../../kernel/sf_array.h"

namespace Scaleform {

namespace GFx { namespace AS2 { class ArraySortFunctor; }}

template<> ArrayDataBase<GFx::AS2::ArraySortFunctor, AllocatorGH<GFx::AS2::ArraySortFunctor, 2>, ArrayDefaultPolicy>::~ArrayDataBase();

} // namespace Scaleform
