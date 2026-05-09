#ifndef bmeReinforcementData_h
#define bmeReinforcementData_h

#ifdef InterfaceListPragma
#pragma interfaceList
#endif

//
// Includes
//


// Begin local includes

#include <cowMapInt2String.h>
#include <cowListInt.h>
//
// Constants
//

//
// Class definition
//
class omiBlkBitVect;

class bmeReinforcementData
{
public:

    // Constructors, Destructor

    bmeReinforcementData() {}
    virtual ~bmeReinforcementData() {}

    // Given a list of element ids and an inst id, will return the reinforcement
    // element id and name map
    // inList            - element ids (in)
    // instId            - instance id (in)
    // skinIdNameMap     - skin element id to name map (out)
    // stringerIdNameMap - stringer element id to name map (out)
    virtual void GetReinforcementNames(const cowListInt& inList,
        uint instId,
        cowMapInt2String& skinIdNameMap,
        cowMapInt2String& stringerIdNameMap) const {}

    // Given an instance id and a reinforcement name, the corresponding element ids
    // will be returned
    virtual cowListInt GetElementIds(uint instId, QString reinfName) const
    {
        cowListInt ids; return ids;
    }

    virtual void GetElementIds(omiBlkBitVect& ids) const {}
    virtual void GetElementIds(uint instId, omiBlkBitVect& skinElems, omiBlkBitVect& stringerElems) const {}
};


#endif  // #ifdef bmeReinforcementData_h
