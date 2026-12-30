// Scaleform GFx IME support: the list window takes a row. A file of its own in the GMS2 build: its callers do not see the body.
// The file name is invented.
// MS2-UNIT: sfr_ime_01d_gms2
// MS2-FLAGS: scaleform
#ifdef MS2_GMS2
#include <windows.h>
#include <new>
#include "../include/kernel/sf_std.h"
#include "ms2/scaleform/ime/sfr_ime_01_gms2.h"

extern "C" void FUN_1423d9690(void* array, void* allocator, unsigned long long length);
namespace Scaleform { namespace GFx { namespace IME {

// @gms 0x14134c080
unsigned long long FUN_1423d9490(void* object, Ime01ItemPtr item, unsigned long long)
{
    auto* array = reinterpret_cast<unsigned long long*>(static_cast<unsigned char*>(object) + 0x848);
    FUN_1423d9690(array, array, array[1] + 1);
    unsigned long long* slot = reinterpret_cast<unsigned long long*>(array[0]) + array[1] - 1;
    new (slot) Ime01ItemPtr(item);
    return 0;
}

}}} // namespace Scaleform::GFx::IME
#endif  // MS2_GMS2
