#ifndef visKDrawBCs_h
#define visKDrawBCs_h


// Begin Local Includes
#include <utlBtreeInt2Ptr.h>

// Forward Declarations
class gdrRenderer;
class visKPDOHolder;
class bmeFEMNodeList;
class gruBCSymbol;


// functions
void visKBuildSymbolMap(
    utlBtreeInt2Ptr& map,
    const visKPDOHolder& parentHolder,
    const bmeFEMNodeList* nodeList
);

void visKDrawBCs(gdrRenderer& renderer, const utlBtreeInt2Ptr& map);

#endif