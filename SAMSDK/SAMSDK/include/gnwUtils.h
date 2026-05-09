/* -*- mode: c++ -*- */
#ifndef gnwUtils_h
#define gnwUtils_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes

#include <gnwTypes.h>

//
// Forward declarations
//

class gnwPrimitive;
class gnwVBuffer;
class gnwPinSet;
class gnwNode;

//
// Class definition
//

class gnwUtils
{
public:
    /////////////////////////////////
    // Older style data movers: These are quite inefficient
    static void PassPrim(
        const gnwPrimitive& prim,
        const gnwPinSet& activePins,
        gnwGRPrimitiveEnum ptype,
        gnwNode* dest
    );

    static void PassData(
        const gnwVBuffer& vertex,
        const gnwPinSet& activePins,
        gnwNode* dest
    );


    /////////////////////////////////
    // Assertions
    static void AssertMem(const void* ptr);
    static void Assert(int condition);
};



#endif  // #ifdef gnwUtils_h