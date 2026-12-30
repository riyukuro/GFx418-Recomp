// Scaleform GFx 4.1.18 video sound (FMOD back end) in the sfr_as2_01 map range: the sound objects' deleting
// destructors, the renderer taking a sound on (and starting its update thread) and the channel sync-point callback.
// Raw-layout free functions under the exe's own FUN_<va> names (these classes are RTTI-less), in the style of
// sfr_d3d9_01h / sfr_kernel_03o. Our own source, written from the exe.
// MS2-UNIT: sfr_as2_01g
// MS2-FLAGS: scaleform
// MS2-RANGE: 0x142743db0-0x142744560 .text$mn

#include "../gfx/sfr_gfx_07raw.h"
#include "ms2/scaleform/include/kernel/sf_refcount.h"

#ifdef MS2_GMS2
#include "ms2/scaleform/include/kernel/sf_hash.h"
#include "ms2/scaleform/include/kernel/sf_array.h"
#endif  // MS2_GMS2
#include <windows.h>
#include "fmod44464/api/inc/fmod.hpp"

#ifndef MS2_GMS2
void __empty_global_delete(void*, size_t);   // the sized operator delete the compiler pairs with ::new
#else   // MS2_GMS2
// by its link name: cl takes a function declared as __empty_global_delete for its own and leaves out the calls
#pragma warning(disable: 4483)   // __identifier with a string
extern "C" void __identifier("?__empty_global_delete@@YAXPEAX_K@Z")(void*, unsigned long long);
#define __empty_global_delete __identifier("?__empty_global_delete@@YAXPEAX_K@Z")
#endif  // !MS2_GMS2

namespace Scaleform { class Event { public: virtual ~Event(); void PulseEvent(); }; }
// Only Thread's ctor (exe 0x14258a490) and its CreateParams, which the update thread is made from.
namespace Scaleform {
#ifndef MS2_GMS2
class Thread
{
public:
#else   // MS2_GMS2
class Thread : public RefCountImpl
{
public:
#endif  // !MS2_GMS2
    struct CreateParams
    {
        int (*Func)(void*, void*);
        void*    UserHandle;
        size_t   StackSize;
        int      Processor;
        int      InitialState;
        int      Priority;
    };
#ifndef MS2_GMS2
    explicit Thread(const CreateParams& params);
#else   // MS2_GMS2
    virtual int  Run();
    virtual void OnExit();
    virtual void V3();
    virtual void V4();
    virtual bool Start(int initialState);
    virtual void V6();
    virtual void SetThreadName(const char* name);
    explicit Thread(const CreateParams& params);
#endif  // !MS2_GMS2
};
}
namespace Scaleform {
void* FindAudioRequestEntry(void** set, const unsigned char* key);                  // sfr_as3_22.cpp; sync-point set: the value at key
void ReserveVideoPlayerArray(void** array, void* heap, std::size_t requested);     // sfr_as3_22.cpp; ArrayData<VideoPlayerImpl*>::Reserve
}

namespace Scaleform { namespace GFx {

extern "C" char DAT_1431bcbb0[];   // the sound objects' outermost base
extern "C" char DAT_1431bec40[];   // list node
extern "C" char DAT_1431bec50[];   // listed sound object
extern "C" char DAT_1431bec80[];
extern "C" char DAT_1431bef00[];   // buffered sound
extern "C" char DAT_1431bef38[];
extern "C" char DAT_1431bee50[];   // streamed sound
extern "C" char DAT_1431bee68[];
#ifdef MS2_HOOK_DLL
extern "C" char DAT_1431b80b8[];   // SoundRenderer::AuxStreamer
#else
#pragma warning(disable : 4483)   // __identifier("<mangled name>")
extern "C" char __identifier("??_7AuxStreamer@SoundRenderer@Sound@Scaleform@@6B@")[];   // SoundRenderer::AuxStreamer
#define DAT_1431b80b8 __identifier("??_7AuxStreamer@SoundRenderer@Sound@Scaleform@@6B@")
#endif

// An empty ArrayPOD (data, size, policy).
// FixedSizeHash<UPInt>: SDBM over the key's bytes, last to first. This is the SDK body (SF_Hash.h SDBM_Hash); the
// shift form and the size countdown decide which key bytes cl forwards from the register.
static __forceinline UPInt SdbmHash01g(const void* data_in, UPInt size, UPInt seed = 5381)
{
    const UByte* data = (const UByte*) data_in;
    UPInt        h = seed;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (UPInt)data[size];
    }
    return h;
}
struct RawArrayPOD
{
    U Data, Size, Policy;
};

void FUN_142743730(void* self);             // sound dtor

#ifdef MS2_GMS2
// The renderer's channels by FMOD sound, and a channel's sync points.
typedef Array<void*> SoundList;
typedef Hash<UPInt, SoundList> SoundListMap;
struct SyncPointInfo
{
    UPInt Data[2];
};
typedef Hash<UPInt, SyncPointInfo> SyncPointMap;
#endif  // MS2_GMS2
U* FUN_142743900(U* self, const U* source);                                // ArrayPOD<VideoPlayerImpl*> assign
void FUN_142742d10(U** self, void* heap, const NodeRef* node, U hash);     // array-valued set add
int FUN_142747310(void* thread, void* renderer);                            // the FMOD update thread's body
void FUN_1427474d0(void* channel, const void* syncinfo);                          // audio channel: sync point reached

static inline void RawRefCountAddRef(void* p)
{
    static_cast<RefCountImpl*>(p)->AddRef();
}

static inline void RawRefCountRelease(void* p)
{
    static_cast<RefCountImpl*>(p)->Release();
}

static inline void RawRefCountNTSRelease(void* p)
{
    static_cast<RefCountNTSImpl*>(p)->Release();
}

static inline void* RawDeleteTail(void* self, unsigned flags, UPInt size)
{
    if (flags & 1)
    {
        if (!(flags & 4))
            Memory::Free(self);
        else
            __empty_global_delete(self, size);
    }
    return self;
}

// Unlinks the list node at +0x10 (prev +0x18, next +0x20) from its owner's list.
static inline void RawUnlinkNode(void* self)
{
    if (char* next = RawField<char*>(self, 0x20))
    {
        RawField<char*>(RawField<char*>(self, 0x18), 0x10) = next;
        RawField<char*>(RawField<char*>(self, 0x20), 8) = RawField<char*>(self, 0x18);
        RawField<char*>(self, 0x18) = 0;
        RawField<char*>(self, 0x20) = 0;
    }
}

// The sound objects' outermost base (0x10 bytes).
// @0x142743db0
void* FUN_142743db0(void* self, unsigned flags)
{
    RawField<void*>(self, 0) = DAT_1431bcbb0;
    return RawDeleteTail(self, flags, 0x10);
}

// Sound (0x40 bytes).
// @0x142743e00
void* FUN_142743e00(void* self, unsigned flags)
{
    FUN_142743730(self);
    return RawDeleteTail(self, flags, 0x40);
}

// Buffered sound (0x78 bytes): frees its sample buffer (+0x58) and its file (+0x40).
// @0x142743e60
void* FUN_142743e60(void* self, unsigned flags)
{
    RawField<void*>(self, 0) = DAT_1431bef00;
    RawField<void*>(self, 0x10) = DAT_1431bef38;
    if (RawField<void*>(self, 0x58))
        Memory::Free(RawField<void*>(self, 0x58));
    if (RawField<void*>(self, 0x40))
        RawRefCountRelease(RawField<void*>(self, 0x40));
    FUN_142743730(self);
    return RawDeleteTail(self, flags, 0x78);
}

// Listed sound object (0x28 bytes).
// @0x142743f00
void* FUN_142743f00(void* self, unsigned flags)
{
    // vptr stores: kept although the base's overwrite them
    RawField<void* volatile>(self, 0) = DAT_1431bec50;
    RawField<void* volatile>(self, 0x10) = DAT_1431bec80;
    RawUnlinkNode(self);
    RawField<void*>(self, 0x10) = DAT_1431bec40;
    RawField<void*>(self, 0) = DAT_1431bcbb0;
    return RawDeleteTail(self, flags, 0x28);
}

// Streamed sound (0x40 bytes): releases its FMOD sound (+0x30), leaves the list and drops the renderer (+0x28).
// @0x142743fa0
void* FUN_142743fa0(void* self, unsigned flags)
{
    RawField<void*>(self, 0) = DAT_1431bee50;
    RawField<void*>(self, 0x10) = DAT_1431bee68;
    if (RawField<void*>(self, 0x30))
        RawField<FMOD::Sound*>(self, 0x30)->release();
    RawField<void*>(self, 0x30) = 0;
    RawUnlinkNode(self);
    if (RawField<void*>(self, 0x28))
        RawRefCountNTSRelease(RawField<void*>(self, 0x28));
    RawField<void*>(self, 0x10) = DAT_1431bec40;
    RawField<void*>(self, 0) = DAT_1431b80b8;
    RawRefCountCoreDtor(self);
    return RawDeleteTail(self, flags, 0x40);
}

// Thread::CreateParams.

// The renderer takes on a sound: under its lock (+0x80) the sound joins the list kept for its FMOD sound's key
// (+0x40 of the sound data, in the set at +0xa8); with updates on (+0xf1) and no update thread yet (+0x18) one is
// started, and turned off if it fails to. Then the update event (+0x20) is pulsed.
// MS2-FUNCTIONAL raw-offset model. The key is read once into k (rsi, as in the exe) and copied into the find key and
// the add key. What is left: the exe zeroes the empty array's Data/Size with one xmm store and has a 0x90 frame
// (ours 0x80), so the locals sit at other offsets and the chain-walk registers differ.
// @0x142744070
__declspec(safebuffers) void FUN_142744070(char* self, void* psound)
{
    if (!psound)
        return;
    char* data = RawField<char*>(psound, 0x30);
    if (!data || !RawField<U>(data, 0x40))
        return;
#ifndef MS2_GMS2
    EnterCriticalSection((LPCRITICAL_SECTION)(self + 0x80));
    U k = RawField<U>(data, 0x40);
    U key = k;
    U* list = (U*)FindAudioRequestEntry(RawFieldPtr<void*>(self, 0xa8), (const unsigned char*)&key);
    if (!list)
    {
        U nkey = k;
        RawArrayPOD empty = {};
        NodeRef ref = { &nkey, (void* const*)&empty };
        U* table = RawField<U*>(self, 0xa8);
        const U hash = SdbmHash01g(&nkey, sizeof(nkey));
        bool set = false;
        if (table)
        {
            U index = table[1] & hash;
            const U home = index;
            char* e = RawEntry(table, index, 0x30);
            if (RawField<U>(e, 0) != (U)-2 && RawField<U>(e, 8) == home)
            {
                while (RawField<U>(e, 8) != home || RawField<U>(e, 0x10) != nkey)
                {
                    index = RawField<U>(e, 0);
                    if (index == (U)-1)
                        break;
                    e = RawEntry(table, index, 0x30);
                }
                if ((SPInt)index >= 0)
                {
                    e = RawEntry(table, index, 0x30);
                    RawField<U>(e, 0x10) = nkey;
                    FUN_142743900(RawFieldPtr<U>(e, 0x18), &empty.Data);
                    set = true;
                }
            }
        }
        if (!set)
            FUN_142742d10(RawFieldPtr<U*>(self, 0xa8), self + 0xa8, &ref, hash);
        if (empty.Data)
            Memory::Free((void*)empty.Data);
        U again = RawField<U>(data, 0x40);
        list = (U*)FindAudioRequestEntry(RawFieldPtr<void*>(self, 0xa8), (const unsigned char*)&again);
    }
    const U n = list[1] + 1;
    if (n < list[1])
    {
        if (n < (list[2] >> 1))
            ReserveVideoPlayerArray((void**)list, list, n);
    }
    else if (n > list[2])
        ReserveVideoPlayerArray((void**)list, list, n + (n >> 2));
    list[1] = n;
    ((void**)list[0])[n - 1] = psound;
    RawRefCountAddRef(psound);
    LeaveCriticalSection((LPCRITICAL_SECTION)(self + 0x80));

    if (RawField<char>(self, 0xf1) && !RawField<void*>(self, 0x18))
    {
        RawField<char>(self, 0x78) = 0;
        Thread::CreateParams params = { FUN_142747310, self, 0x8000, -1, 0, 1 };
        void* mem = Memory::Alloc(0x60);
        void* pthread = mem ? new (mem) Thread(params) : NULL;
        if (RawField<void*>(self, 0x18))
            RawRefCountRelease(RawField<void*>(self, 0x18));
        RawField<void*>(self, 0x18) = pthread;
        // Thread::Start(Running), Thread::SetThreadName
        typedef bool (*StartFunc)(void*, int);
        typedef void (*SetNameFunc)(void*, const char*);
        if ((*reinterpret_cast<StartFunc**>(pthread))[5](pthread, 1))
        {
            void* t = RawField<void*>(self, 0x18);
            (*reinterpret_cast<SetNameFunc**>(t))[7](t, "Scaleform FMOD Update");
        }
        else
        {
            RawField<char>(self, 0x78) = 1;
            if (RawField<void*>(self, 0x18))
                RawRefCountRelease(RawField<void*>(self, 0x18));
            RawField<void*>(self, 0x18) = 0;
            RawField<char>(self, 0xf1) = 0;
        }
    }
#else   // MS2_GMS2
    EnterCriticalSection((LPCRITICAL_SECTION)(self + 0x80));
    void* k = RawField<void*>(data, 0x40);
    UPInt newKey, sampleKey;
    SoundList empty;
    SoundListMap* map = RawFieldPtr<SoundListMap>(self, 0xa8);
    UPInt key = (UPInt)k;
    SoundList* list = map->Get(key);
    if (!list)
    {
        newKey = (UPInt)k;
        map->Set(newKey, empty);
        sampleKey = (UPInt)RawField<void*>(data, 0x40);
        list = map->Get(sampleKey);
    }
    list->PushBack(psound);
    RawRefCountAddRef(psound);
    LeaveCriticalSection((LPCRITICAL_SECTION)(self + 0x80));

    if (RawField<char>(self, 0xf1) && !RawField<void*>(self, 0x18))
    {
        RawField<char>(self, 0x78) = 0;
        Thread::CreateParams params = { FUN_142747310, self, 0x100000, -1, 0, 1 };
        Ptr<Thread>& updateThread = *RawFieldPtr<Ptr<Thread> >(self, 0x18);
        void* mem = Memory::Alloc(0x60);
        updateThread = *(mem ? new (mem) Thread(params) : NULL);
        if (updateThread->Start(1))
            updateThread->SetThreadName("Scaleform FMOD Update");
        else
        {
            RawField<char>(self, 0x78) = 1;
            updateThread = NULL;
            RawField<char>(self, 0xf1) = 0;
        }
    }
#endif  // !MS2_GMS2
    reinterpret_cast<Event*>(self + 0x20)->PulseEvent();
}

// FixedSizeHash::SDBM_Hash.
static inline U Sfr01gSdbmHash(const void* data_in, U size, U seed = 5381)
{
    const unsigned char* data = (const unsigned char*)data_in;
    U h = seed;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (U)data[size];
    }
    return h;
}

struct Sfr01gFixedSizeHash
{
    U operator()(const U& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(U);
        return Sfr01gSdbmHash(p, size);
    }
};

// HashSet::FindIndex + Get over a raw table (entries of stride bytes: next, hash, key at +0x10): the entry's pair or NULL.
static inline SPInt Sfr01gFindIndexCore(U* table, const U& key, U hashValue, U stride)
{
    U index = hashValue;
    char* e = RawEntry(table, index, stride);
    if (RawField<U>(e, 0) == (U)-2 || RawField<U>(e, 8) != index)
        return -1;
    for (;;)
    {
        if (RawField<U>(e, 8) == hashValue && RawField<U>(e, 0x10) == key)
            return (SPInt)index;
        index = RawField<U>(e, 0);
        if (index == (U)-1)
            break;
        e = RawEntry(table, index, stride);
    }
    return -1;
}

static inline SPInt Sfr01gFindIndex(U* table, const U& key, U stride)
{
    if (!table)
        return -1;
    U hashValue = Sfr01gFixedSizeHash()(key) & table[1];
    return Sfr01gFindIndexCore(table, key, hashValue, stride);
}

static inline char* Sfr01gFindPair(U* table, const U& key, U stride)
{
    SPInt index = Sfr01gFindIndex(table, key, stride);
    if (index >= 0)
        return RawEntry(table, (U)index, stride) + 0x10;
    return NULL;
}

// FMOD channel callback: at a sync point (type 2) of the channel's sound, a sync point the sound listens for
// (the set at +0x40 of the channel's owner) goes to the owner's audio channel (+0x38).
// MS2-FUNCTIONAL scheduling only: the exe loads the hash's folded seed constant early into rdx (ours late, into rax)
// @0x1427443c0
int FUN_1427443c0(void* channel, int type, void* commanddata1, void* commanddata2)
{
    (void)commanddata2;
    void* vp;
    static_cast<FMOD::Channel*>(channel)->getUserData(&vp);
    if (!vp)
        return 0;
    char* owner = (char*)vp;
    if (type == 2)
    {
        char* data = RawField<char*>(owner, 0x30);
        if (owner && data && RawField<void*>(data, 0x30))
        {
            U point;
            if (RawField<FMOD::Sound*>(data, 0x30)->getSyncPoint((int)(SPInt)commanddata1, (FMOD_SYNCPOINT**)&point) == FMOD_OK)
            {
#ifndef MS2_GMS2
                U* table = RawField<U*>(owner, 0x40);
                char* found = Sfr01gFindPair(table, point, 0x28);
                char* value = found ? found + 8 : NULL;
                if (value)
                    FUN_1427474d0(RawField<void*>(owner, 0x38), value);
#else   // MS2_GMS2
                SyncPointMap& points = *RawFieldPtr<SyncPointMap>(owner, 0x40);
                if (SyncPointInfo* value = points.Get(point))
                    FUN_1427474d0(RawField<void*>(owner, 0x38), value);
#endif  // !MS2_GMS2
            }
        }
    }
    return 0;
}

}} // namespace Scaleform::GFx

