#ifndef odbSequenceSequenceNode_h
#define odbSequenceSequenceNode_h

// Begin local includes
#include <odbSequence.h>
#include <odbSequenceNode.h>
#include <cowList.h>
// End local includes

COWLIST_DECL(odbSequenceNode, odbListSequenceNode);
ODBSEQUENCE_DECL(odbSequenceNode, odbListSequenceNode, odbSequenceSequenceNode);

#endif // odbSequenceSequenceNode_h