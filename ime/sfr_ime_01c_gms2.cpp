// Scaleform GFx IME support: the table of the script commands (name -> type and handler). A file of its own in the GMS2 build:
// the growth of this table expands the bit search which the growth of the string sets in sfr_ime_01.cpp calls.
// The file name is invented.
// MS2-UNIT: sfr_ime_01c_gms2
// MS2-FLAGS: scaleform
#ifdef MS2_GMS2
#include <windows.h>
#include <cstring>
#define MS2_SF_UPPERBIT_INLINE
namespace Scaleform { namespace Alg { __forceinline unsigned char UpperBit(unsigned __int64 v); } }
#include "../include/kernel/sf_std.h"
#include "../include/kernel/sf_memory.h"
#include "../include/kernel/sf_hash.h"
#include "../include/kernel/sf_string.h"

namespace Scaleform { namespace GFx { namespace IME {

struct Ime01CmdKey
{
    const char* Text;
    Ime01CmdKey(const char* text) : Text(text) {}
    bool operator==(const Ime01CmdKey& o) const { return std::strcmp(Text, o.Text) == 0; }
};
struct Ime01CmdKeyHash
{
    UPInt operator()(const Ime01CmdKey& key) const
    {
        return Scaleform::String::BernsteinHashFunction(key.Text, std::strlen(key.Text), 0x1505);
    }
};
struct Ime01Cmd
{
    unsigned Type;
    void* Handler;
};
typedef Scaleform::Hash<Ime01CmdKey, Ime01Cmd, Ime01CmdKeyHash> Ime01CmdMap;
struct Ime01CmdRecord
{
    unsigned Type;
    const char* Name;
};

// Walks the source's command array (0x10-byte {type, name} entries, ended by a null name) and adds name -> {type, source}.
// @gms 0x14134bbd0
void FUN_1423d8e80(void* table, void* source)
{
    void** sourceVtable = *reinterpret_cast<void***>(source);
    auto* record = reinterpret_cast<Ime01CmdRecord*(*)(void*)>(sourceVtable[0])(source);
    while (record->Name) {
        const unsigned type = record->Type;
        Ime01CmdKey key(record->Name);
        Ime01Cmd value = { type, source };
        static_cast<Ime01CmdMap*>(table)->Add(key, value);
        ++record;
    }
}

}}} // namespace Scaleform::GFx::IME
#endif  // MS2_GMS2
