// MultinameHash: {Name, Namespace} -> C map kept by the VM (class traits cache). Recovered from the
// setRawCapacity instantiation at 0x14242a640 (entry 0x28: NextInChain, HashValue, Key{Name, pNs}, C;
// table allocated with AllocAutoHeap on the owner address, so a local-heap map).
#ifndef MS2_SCALEFORM_GFX_AS3_AS3_MNHASH_H
#define MS2_SCALEFORM_GFX_AS3_AS3_MNHASH_H

#include "ms2/scaleform/include/kernel/sf_hash.h"
#include "ms2/scaleform/include/gfx/as3/as3_obj.h"

namespace Scaleform { namespace GFx { namespace AS3 {

namespace ClassTraits { class Traits; }

template<class C, int SID = Stat_Default_Mem>
class MultinameHash
{
public:
    struct Key
    {
        ASString                              Name;     // +0x00
        SPtr<const Instances::Namespace>  pNs;      // +0x08

        Key(const ASString& name, const Instances::Namespace* ns) : Name(name), pNs(ns) {}
        Key(const Key& other) : Name(other.Name), pNs(other.pNs) {}

        bool operator==(const Key& other) const
        { return (Name == other.Name) && (*pNs == *other.pNs); }

        struct HashFunctor
        {
            static unsigned NsHash(const Instances::Namespace& ns)
            { return (ns.GetUri().GetHash() << 2) ^ ns.GetKind(); }

            UPInt operator()(const Key& key) const
            { return key.Name.GetHash() ^ NsHash(*key.pNs); }
        };
    };

    typedef HashLH<Key, C, typename Key::HashFunctor, SID> TContainer;
    // (appended, sfr22) a new entry name/ns -> v (no check for an existing one).
    void Add(const ASString& name, const Instances::Namespace& ns, const C& v) { Entries.Add(Key(name, &ns), v); }

    TContainer Entries;

    MultinameHash() {}

#ifdef MS2_GMS2
    ~MultinameHash() { Entries.Clear(); }
#endif  // MS2_GMS2
};

typedef MultinameHash<ClassTraits::Traits*, StatMV_VM_VM_Mem> TClassTraitsCache;

}}} // namespace Scaleform::GFx::AS3

#endif
