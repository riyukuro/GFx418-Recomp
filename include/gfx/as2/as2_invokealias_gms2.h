// Global client only: the node and table types of MovieRoot's invoke aliases, for the units that see AddInvokeAlias.
#pragma once

#include "as2_movieroot.h"

namespace Scaleform { namespace GFx { namespace AS2 {

typedef HashNode<ASString, MovieRoot::InvokeAliasInfo, ASStringHashFunctor> MS2_AS2InvokeAliasNode;
typedef HashLH<ASString, MovieRoot::InvokeAliasInfo, ASStringHashFunctor, StatMV_ASString_Mem, MS2_AS2InvokeAliasNode,
               HashsetNodeEntry<MS2_AS2InvokeAliasNode, MS2_AS2InvokeAliasNode::NodeHashF> >
    MS2_AS2InvokeAliasHash;

}}} // namespace Scaleform::GFx::AS2
