#ifndef romMapClassID2ClassBag_h
#define romMapClassID2ClassBag_h

// Begin local includes
#include <typTypeTag.h>
#include <cowCountedHld.h>

#include <clsPTrie.h>
#include <romTypeTagKey.h>
#include <romClassBag.h>
// End local includes

COWCOUNTEDHLD_DECL(romClassBag, romClassBagHld);
CLS_PTRIE_DECL(typTypeTag, romClassBagHld, 1, romMapClassID2ClassBag);
CLS_PTRIE_ITER_DECL(typTypeTag, romClassBagHld, 1, romMapClassID2ClassBagIT);

#endif
