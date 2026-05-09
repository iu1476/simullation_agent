/* -*- mode: c++ -*- */
#ifndef gmeReinforcementData_h
#define gmeReinforcementData_h

//
// Includes
//

// Begin local includes

#include <typTypeTag.h>

#include <omuVarrayPtr.h>
#include <clsUid.h>
#include <cowListString.h>
#include <cowListInt.h>
#include <cowMapInt2String.h>
#include <bmeReinforcementData.h>

//
// Class definition
//

class gmeReinforcement;
class omiBlkBitVect;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


class gmeReinforcementData : public bmeReinforcementData
{
public:

    // Constructors, Destructor

    gmeReinforcementData(const uint size = 16);
    gmeReinforcementData(const gmeReinforcementData&);
    virtual ~gmeReinforcementData();

    // Operators

    bool operator==(const gmeReinforcementData&) const;
    bool operator!=(const gmeReinforcementData&) const;
    gmeReinforcementData& operator=(const gmeReinforcementData&);

    // Member functions

    void AppendReinforcement(gmeReinforcement*);

    void DeleteReinforcement(const uint index);

    // get the ith reinforcement
    const gmeReinforcement* GetReinforcement(const uint index) const;
    gmeReinforcement* GetReinforcementNonConst(const uint index) const;

    // Find and get all the  reinforcements of a given id
    void FindReinforcements(const uint rnf_id,
        omuVarrayPtr& rnf_list) const;

    bool ContainsElement(uint elemId) const;
    void GetReinforcementNames(const cowListInt& elemIds, uint instId,
        cowMapInt2String& elemSkin,
        cowMapInt2String& elemStringer) const;

    cowListInt GetElementIds(uint instId, QString reinfName) const;
    void GetElementIds(uint instId, omiBlkBitVect& skinElems, omiBlkBitVect& stringerElems) const;

    void GetElementIds(omiBlkBitVect& ids) const;


    uint NumReinforcements() const { return reinforcements.Length(); }

    // Delete and remove all reinforcements
    void ClearAll();

    void RemoveAndRewireElemIds(const cowListInt& elem_map);

    // Messaging/database interfaceList
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    gmeReinforcementData* DeepCopy() const;
protected:

private:

    omuVarrayPtr reinforcements;
    int GetReinforcementIdFromName(uint instId, QString reinfName) const;
public:

    // Messaging/Database interface
    gmeReinforcementData(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    void DBWriteData(const clsWriteVisitor&) const;
    void DBReadData(const clsReadVisitor&);
    clsUid m_ClsUid;
    clsUid m_DataClsUid;
};


#endif  // #ifdef gmeReinforcementData_h