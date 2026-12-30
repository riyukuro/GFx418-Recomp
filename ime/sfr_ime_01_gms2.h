// Scaleform GFx IME support: what the list window (sfr_ime_01d_gms2.cpp) and its callers share. The file name is invented.
#pragma once
#ifdef MS2_GMS2
void FUN_14257dcd0(void*);

namespace Scaleform { namespace GFx { namespace IME {

// Owning pointer to a row of the candidate list; handed to the list window by value.
struct Ime01ItemPtr
{
    unsigned long long* p;
    struct Adopt {};
    Ime01ItemPtr(unsigned long long* made, Adopt) : p(made) {}
    Ime01ItemPtr(unsigned long long* item) { if (item) ++*reinterpret_cast<int*>(item + 1); p = item; }
    Ime01ItemPtr(const Ime01ItemPtr& other) { if (other.p) ++*reinterpret_cast<int*>(other.p + 1); p = other.p; }
    ~Ime01ItemPtr() { if (p) FUN_14257dcd0(p); }
};

// Appends a row to the list window.
unsigned long long FUN_1423d9490(void* object, Ime01ItemPtr item, unsigned long long);

}}} // namespace Scaleform::GFx::IME
#endif  // MS2_GMS2
