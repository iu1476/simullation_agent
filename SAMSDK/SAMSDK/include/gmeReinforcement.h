/* -*- mode: c++ -*- */
#ifndef gmeReinforcement_h
#define gmeReinforcement_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes

#include <cowListInt.h>

#include <typTypeTag.h>
#include <clsUid.h>

//
// Constants
//

//
// Class definition
//

class ftrFeatureList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class gmeReinforcement
{
public:

    // Constructors, Destructor

    gmeReinforcement();
    gmeReinforcement(const gmeReinforcement&);
    gmeReinforcement(const uint id,
        const uint number_of_elements,
        const uint* element_ids);

    virtual ~gmeReinforcement();

    // Operators 

    gmeReinforcement& operator=(const gmeReinforcement&);
    bool operator==(const gmeReinforcement&) const;
    bool operator!=(const gmeReinforcement&) const;

    virtual gmeReinforcement* Copy()const;

    // Member functions

        // SetDataMembers applies a shallow copy. Only, pointers are copied
    void SetDataMembers(const uint id,
        const uint num_elem,
        uint* elements);

    void RewireElemIds(const cowListInt& map);

    // Access Methods

    const uint* ElementIndices() const { return elementIndices; }
    uint* ElementIndicesNonConst() const { return elementIndices; }
    uint NumElements() const { return numElements; }
    uint RnfId() const { return rnfId; }

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    gmeReinforcement* DeepCopy() const;


protected:

    // number of elements associated with the reinforcement.
    uint numElements;

    // Array of elements along the gmeReinforcement. The size
    // of the array is as equal to numElements.
    uint* elementIndices;

    // id of the reinforcement
    uint rnfId;

private:


public:

    // Messaging/Database interface
    gmeReinforcement(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef gmeReinforcement_h