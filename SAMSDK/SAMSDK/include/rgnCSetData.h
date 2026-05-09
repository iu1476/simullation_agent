/* -*- mode: c++ -*- */
#ifndef rgnCSetData_h
#define rgnCSetData_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <rgnCSubsetData.h>
#include <rgnCSubsetDataList.h>

#include <QString>
#include <cowArrayCOW.h>

#include <typTypeTag.h>
#include <clsUid.h>
//
// Forward declarations
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
////////////////////////////////////////////////////////////////////////////
//
// Define rgnC_SetData class
//

class rgnCSetData
{
public:
    rgnCSetData(const int sIndex,
        const QString& label,
        const resSetTypeEnm setType,
        const bool Internal,
        bool Unsorted = false);

    // Default constructor needed for object materialization
    rgnCSetData();

    virtual ~rgnCSetData();

    bool  Ok() const { return constructionOk; }

    // Number of Subsets
    int  NumSubsets() const { return numSubset; }

    // Name of the set
    const QString& Label() const { return setLabel; }

    // Get SubSet
    const rgnCSubsetData& SubSet(const int  subsetIndex) const;
    const rgnCSubsetData& SubSet(const int  meshIndex, const int  classIndex, resSetTypeEnm subsetType) const;

    void AddSubset(const int meshIndex,
        const int classIndex,
        const cowListInt& members,
        resSetTypeEnm subsetType = res_NUM_SET_TYPE,
        bool unsorted = false,
        const cowListInt& facets = cowListInt());
    // misc 
    int  SetIndex() const { return setIndex; }
    resSetTypeEnm  SetType() const { return  setType; }
    bool  InternalSet() const { return internalSet; }
    bool  UnsortedSet() const { return unsorted; }

    // Needed for shortcuts to work
    rgnCSubsetDataList& SubsetList() { return subsetList; }
    const rgnCSubsetDataList& ConstSubsetList() const { return subsetList; }

    //  same numerical data, but name etc may differ
    bool IsEqual(const rgnCSetData& rhs) const;

public:
    rgnCSetData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    // DDB stuff
    virtual rgnCSetData* Copy() const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

protected:
    int  setIndex; // 8, 2
    bool   constructionOk; // 12
    QString   setLabel; // 16, 2; 24, 3
    int  numSubset; // 32, 8
    resSetTypeEnmPE  setType; // 40
    bool  internalSet; // 96
    bool  unsorted; // 97
    rgnCSubsetDataList subsetList; // 104

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(rgnCSetData, cowVirtual);

#endif // #ifndef rgnCSetData_h