// Recovered Scaleform 4.1.18 kernel: strings (only the parts used by recovered units so far).
// Shared header of the src/ms2/scaleform units (sfr lane): append, do not reorder.
#ifndef MS2_SF_KERNEL_STRING_H
#define MS2_SF_KERNEL_STRING_H

#include "sf_memory.h"
#include <intrin.h>
#include <string.h>

namespace Scaleform {

class StringBuffer;
// The kernel's inline compare, as in either sf_std.h (both share one guard, so this header does not include one).
#ifndef MS2_SF_SFSTRCMP_DEFINED
#define MS2_SF_SFSTRCMP_DEFINED
inline int SF_CDECL SFstrcmp(const char* a, const char* b) { return strcmp(a, b); }
#endif

// Shared, reference counted UTF-8 text. pData points at a DataDesc whose two low address bits carry the heap type;
// the top bit of DataDesc::Size flags "length == byte size". The out-of-line members live in the kernel string unit
// (exe: String() 0x142584ce0, String(const char*) 0x142584b70, String(const wchar_t*) 0x142584ca0,
// String(const String&) 0x142584950, operator=(const char*) 0x1425857d0, operator=(const String&) 0x142585580,
// CompareNoCase 0x142586710).
class String
{
protected:
    // Leaves pData unset for derived classes that fill it themselves.
    struct NoConstructor {};
    String(const NoConstructor&) {}

public:
    enum
    {
        HeapTypeMask = 3
    };

    struct DataDesc
    {
        UPInt           Size;      // +0
        volatile SInt32 RefCount;  // +8
        char            Data[1];   // +0xc

        // the mask comes from a static member, as the exe's /Od copies have it (gfximageloader: GetSize 0x1422eeed0
        // calls GetLengthFlagBit 0x1422eeeb0)
        static UPInt GetLengthFlagBit() { return (UPInt)1 << (sizeof(UPInt) * 8 - 1); }
        UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        void  AddRef()        { _InterlockedExchangeAdd((volatile long*)&RefCount, 1); }
        void  Release()
        {
            // the value goes through a union as the kernel's AtomicOps does (this decides the compare form)
            union
            {
                SInt32 c;
                long   t;
            } u;
            u.c = -1;
            u.t = _InterlockedExchangeAdd((volatile long*)&RefCount, u.t);
            if ((u.c - 1) == 0)
                Memory::Free(this);
        }
    };

    // Writes a value's text into a caller buffer (the MsgFormat formatters implement it).
    struct InitStruct
    {
        virtual ~InitStruct() {}
        virtual void InitString(char* pbuffer, UPInt size) const = 0;
    };

    String();
    String(const char* pdata);
    // Concatenation of the three strings.
    String(const char* pdata1, const char* pdata2, const char* pdata3);
    String(const wchar_t* pdata);
    String(const String& src);
    // First size bytes of pdata (exe 0x142584c10).
    String(const char* pdata, UPInt size);
    // (appended, sfr15) size characters produced by src.InitString (exe 0x1425848c0)
    String(const InitStruct& src, UPInt size);
#ifdef MS2_SF_STRING_FROM_BUFFER
    // The SDK copy of a StringBuffer (exe 0x142584a00). Opt-in: other units' String(buf) go through operator const char*.
    explicit String(const StringBuffer& src);
#endif
    ~String() { GetData()->Release(); }

    void operator=(const char* pstr);
    void operator=(const String& src);
    void operator=(const StringBuffer& src); // exe 0x1425856c0
    // utf8 walk: the character at index i, then the ones after it (0 at the end).
    UInt32 GetFirstCharAt(UPInt index, const char** offset) const; // exe 0x142586f50
    UInt32 GetNextChar(const char** offset) const;                 // exe 0x1425870b0
    // Empties the string (exe 0x1425866a0); replaces it with size bytes of utf8 (0x142586530) or of a generated
    // text (0x142586430).
    void Clear();
    void AssignString(const char* utf8, UPInt size);
    void AssignString(const InitStruct& src, UPInt size);

    // The data through SFstrcmp, as the exe (GFxManager copy 0x1422b4570).
    bool operator==(const String& str) const { return SFstrcmp(GetData()->Data, str.GetData()->Data) == 0; }

    static int SF_STDCALL CompareNoCase(const char* a, const char* b);
    // (appended, sfr24) only the first len characters (exe 0x142586720).
    static int SF_STDCALL CompareNoCase(const char* a, const char* b, SPInt len);

    // Key wrapper that makes a hash lookup compare case-insensitively.
    struct NoCaseKey
    {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
    bool operator==(const NoCaseKey& key) const { return CompareNoCase(ToCStr(), key.pStr->ToCStr()) == 0; }

    // Case-insensitive hash of a string or a NoCaseKey.
    struct NoCaseHashFunctor
    {
        UPInt operator()(const String& data) const
        {
            return String::BernsteinHashFunctionCIS(data.ToCStr(), data.GetSize());
        }
        UPInt operator()(const NoCaseKey& data) const
        {
            return String::BernsteinHashFunctionCIS(data.pStr->ToCStr(), data.pStr->GetSize());
        }
    };

    const char* ToCStr() const  { return GetData()->Data; }
    UPInt       GetSize() const { return GetData()->GetSize(); }
    bool        IsEmpty() const { return GetSize() == 0; }
    // (appended, sfh) SDK SF_String.h
    const char& operator[](int index) const   { return GetData()->Data[index]; }
    const char& operator[](UPInt index) const { return GetData()->Data[index]; }

    bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }
    bool operator!=(const char* str) const { return !operator==(str); }
    // (appended, GFxManager's CRBMap<String, ...> key order) the exe compares the data through SFstrcmp.
    bool operator<(const char* str) const   { return SFstrcmp(GetData()->Data, str) < 0; }
    bool operator<(const String& str) const { return *this < str.GetData()->Data; }

    // exe: operator+(const char*) 0x142585c90, AppendString 0x142586130, ToLower 0x142587bf0.
    String operator+(const char* str) const;
    void   AppendString(const char* putf8str, SPInt utf8StrSz = -1);
    void   operator+=(const char* str) { AppendString(str); }
    String ToLower() const;
    // exe: ToUpper 0x142587e00, AppendString(const wchar_t*, SPInt) 0x142586230.
    String ToUpper() const;
    void   AppendString(const wchar_t* pstr, SPInt len = -1);
    // Removes len characters at character index posAt (exe 0x142587840).
    void   Remove(UPInt posAt, SPInt len = 1);
    // (exe 0x1425869b0 / 0x142588010)
    static void EscapeSpecialHTML(const char* psrc, UPInt length, String* pescaped);
    static void UnescapeSpecialHTML(const char* psrc, UPInt length, String* punescaped);

    // Character (not byte) count and character range [start, end) (exe: GetLength 0x142587010, Substring 0x142587b20).
    UPInt  GetLength() const;
    String Substring(UPInt start, UPInt end) const;
    // Code point at character index (exe 0x142586ef0); appends a string (exe 0x142585ce0).
    UInt32 GetCharAt(UPInt index) const;
    void   operator+=(const String& src);

    // Path helpers (exe: HasExtension 0x1425a4fb0, GetExtension 0x1425a4d00, StripExtension 0x1425a5180).
    static bool SF_STDCALL HasExtension(const char* path);
    bool   HasExtension() const { return HasExtension(ToCStr()); }
    String GetExtension() const;
    void   StripExtension();

    // djb2 run from the last byte to the first: h = h * 33 ^ c.
    static UPInt SF_STDCALL BernsteinHashFunction(const void* pdata, UPInt size, UPInt seed = 5381);
    static UPInt SF_STDCALL BernsteinHashFunctionCIS(const void* pdata, UPInt size, UPInt seed = 5381);

private:
#ifdef MS2_SF_STRING_SDK_GETDATA
    // The SDK's union form. It changes register allocation where the String pointer is reloaded, so a unit whose
    // exe bodies match it defines MS2_SF_STRING_SDK_GETDATA (sfr_gfx_04 and others).
    typedef union { DataDesc* pData; UPInt HeapTypeBits; } DataDescUnion;
    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
        return u.pData;
    }
#else
    DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)HeapTypeMask); }
#endif

    DataDesc* pData; // low bits carry the heap type

public:
    // (appended for the static text, sfr_gfx_05d) one code point, UTF-8 encoded (exe 0x142585f70; the exe's
    // UInt32 is unsigned long)
    void AppendChar(unsigned long ch);

    // (appended for the font manager, sfr_gfx_07g) concatenation (exe 0x142585b80)
    String operator+(const String& src) const;

    // (appended for the font config reader, sfr_gfx_11) the text pointer as a cast (explicit here so that the
    // include tree keeps its overloads unambiguous), case-insensitive compares and the case-sensitive hash.
#if !defined(_MSC_VER) || _MSC_VER >= 1800  // cl 17.00 (the vc11 toolset) has no explicit conversion operators
    explicit operator const char*() const { return GetData()->Data; }
#endif
    int CompareNoCase(const char* pstr) const { return CompareNoCase(GetData()->Data, pstr); }
    int CompareNoCase(const String& str) const { return CompareNoCase(GetData()->Data, str.ToCStr()); }

    struct HashFunctor
    {
        UPInt operator()(const String& data) const
        {
            UPInt size = data.GetSize();
            return String::BernsteinHashFunction(data.ToCStr(), size);
        }
    };

    // (appended, sfr_gfx_11) the UTF-8 encoding of a wide string (exe 0x1425858e0)
    void operator=(const wchar_t* wstr);
};

// String whose buffer lives in the heap that owns the StringLH itself (exe: CopyConstructHelper 0x1425868d0).
class StringLH : public String
{
public:
    StringLH(); // exe 0x142585540
    StringLH(const StringLH& src) : String(NoConstructor()) { CopyConstructHelper(src); }
    explicit StringLH(const String& src) : String(NoConstructor()) { CopyConstructHelper(src); }

    void operator=(const String& src) { String::operator=(src); }
    void operator=(const char* str)   { String::operator=(str); }

    StringLH(const char* data); // exe 0x1425853a0

private:
    void CopyConstructHelper(const String& src);
};

// String with an explicit heap (exe: StringDH(MemoryHeap*) 0x142584fc0).
class StringDH : public String
{
    MemoryHeap* pHeap;

public:
    StringDH(MemoryHeap* heap = Memory::GetGlobalHeap());

    void operator=(const char* str) { String::operator=(str); }

    MemoryHeap* GetHeap() const { return pHeap; }

    StringDH(const StringDH& src) : String(NoConstructor()) { CopyConstructHelper(src, src.GetHeap()); }
    explicit StringDH(MemoryHeap* heap, const String& src) : String(NoConstructor()) { CopyConstructHelper(src, heap); }

private:
    void CopyConstructHelper(const String& src, MemoryHeap* heap); // exe 0x1425867f0
};

// Growable UTF-8 buffer: 0x30 bytes.
class StringBuffer
{
    char*        pData;
    UPInt        Size;
    UPInt        BufferSize;
    UPInt        GrowSize;
    mutable bool LengthIsSize;
    MemoryHeap*  pHeap;

public:
    StringBuffer(MemoryHeap* pheap = Memory::GetGlobalHeap());
    StringBuffer(const char* pdata, MemoryHeap* pheap);                                       // exe 0x142584dd0
    StringBuffer(const char* pdata, UPInt size, MemoryHeap* pheap = Memory::GetGlobalHeap()); // exe 0x142584e50
    ~StringBuffer();

    MemoryHeap* GetHeap() const     { return pHeap; }
    UPInt       GetGrowSize() const { return GrowSize; }

    void Clear();

    operator const char*() const { return pData ? pData : ""; }
    const char* ToCStr() const   { return pData ? pData : ""; }
    UPInt       GetSize() const  { return Size; }
    UPInt       GetLength() const;  // exe 0x142587070 (UTF-8 character count)
    bool        IsEmpty() const  { return GetSize() == 0; }

    void Resize(UPInt size);
    void Reserve(UPInt size);

    void AppendChar(UInt32 ch);
    void AppendString(const char* putf8str, SPInt utf8StrSz = -1);
    // (appended, gb18) substr put in at byte posAt (exe 0x1425873e0).
    void Insert(const char* substr, UPInt posAt, SPInt len = -1);
};

// Non-owning (pointer, byte count) view.
class StringDataPtr
{
public:
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const char* p, UPInt n) : pStr(p), Size(n) {}

#ifdef MS2_GMS2
    explicit StringDataPtr(const String& s) : pStr(s.ToCStr()), Size(s.GetSize()) {}
#endif  // MS2_GMS2
    // The SDK's user-declared copy ctor: it lets cl split a copied StringDataPtr into registers.
    StringDataPtr(const StringDataPtr& p) : pStr(p.pStr), Size(p.Size) {}

    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
    bool        IsEmpty() const { return Size == 0; }
    // (appended for the AS3 units, sfr12) a C string, its length counted
    StringDataPtr(const char* p) : pStr(p), Size(p ? strlen(p) : 0) {}

    // The very same view, or a text whose first o.Size bytes are o's.
    bool operator==(const StringDataPtr& o) const
    {
        return (o.pStr == pStr && o.Size == Size) || (pStr && o.pStr && strncmp(pStr, o.pStr, o.Size) == 0);
    }

    // The view without leading and trailing white space (exe 0x142587110).
    StringDataPtr GetTruncateWhitespace() const;

    // (appended, fe11) the text up to the first separator (all of it when there is none). exe 0x1425870d0
    StringDataPtr GetNextToken(char separator = ':') const;
    // (appended, sfr19) index of the last c at or before initInd, -1 for none (exe 0x142586e30).
    SPInt FindLastChar(char c, UPInt initInd = ~0) const;
    // (appended, sfr19) the view without its first size bytes.
    StringDataPtr GetTrimLeft(UPInt size) const
    {
        size = GetSize() < size ? GetSize() : size;
        return StringDataPtr(ToCStr() + size, GetSize() - size);
    }
    // (appended, ug9) drop the first size bytes from this view.
    StringDataPtr& TrimLeft(UPInt size)
    {
        size = GetSize() < size ? GetSize() : size;
        pStr += size;
        Size -= size;
        return *this;
    }

protected:
    const char* pStr;
    UPInt       Size;
};

} // namespace Scaleform

#endif
