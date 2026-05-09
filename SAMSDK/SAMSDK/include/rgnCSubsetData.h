/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: rgnC_SubsetData.h
//
// Description:
//
//    Header file for Set Data ( ELSET and NSET )
//

#ifndef rgnCSubsetData_h
#define rgnCSubsetData_h

//
// SECTION: System includes
//

//
// Begin Local includes
#include <omiIntTableInt.h>
#include <BasicConstants.h>
#include <cowList.h>
#include <cowArrayCOW.h>
#include <cowListInt.h>
#include <typTypeTag.h>
#include <clsUid.h>
#include <clsIntCOW.h>
#include <clsxp1DArrayListInt.h>
#include <rgnCResEnum.h>

#ifdef SAM_FOR_GCH
#include <climits>
#endif
//
// SECTION: Forward declarations
//

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

////////////////////////////////////////////////////////////////////////////
//
// SECTION: Define rgnC_SubsetData class
//

class rgnCSubsetData
{
public:
    rgnCSubsetData(const int  meshIndex,
        const int  classIndex,
        const int  subsetIndex,
        const int  setIndex,		// index of parent set
        resSetTypeEnm subsetType,
        bool unsorted,
        const cowListInt& members,
        const cowListInt& facets = cowListInt());


    // Default constructor needed for object materialization
    rgnCSubsetData();
    rgnCSubsetData(const rgnCSubsetData&);

    virtual ~rgnCSubsetData();

    bool  Ok() const { return constructionOk; }
    bool  UnsortedSubset() const { return unsorted; }

    int  SetIndex() const { return setIndex; }
    int  SubsetIndex() const { return subsetIndex; }
    int  NumItems() const { return idArray.Length(); }
    int  MeshIndex() const { return meshIndex; }
    int  ClassIndex() const { return classIndex; }
    resSetTypeEnm SubsetType() const { return subsetType; }

    void SetMeshIndex(int mi) { meshIndex = mi; }
    void SetClassIndex(int ci) { classIndex = ci; }
    void SetSubsetType(resSetTypeEnm sst) { subsetType = sst; }

    clsxp1DArrayListInt& GetMembers() { safeTable = false; return idArray; }
    clsxp1DArrayListInt& GetFacets() { return facetIdArray; }

    // DNOTE: The following method provides bounds checking and returns INT_MAX
    int  operator[](const int n) const;
    int  FacetId(const int n) const;

    inline cowListInt  Subset()   const { return  idArray; }
    inline cowListInt  FacetIds() const { return  facetIdArray; }

    // Given an id, return the index in the subset array.
    // Returns INT_MAX if not found.
    int  LookupIndex(const int  id) const;

    // QA procedures
    bool operator == (const rgnCSubsetData& rhs) const;
    bool operator != (const rgnCSubsetData& rhs) const;

    rgnCSubsetData& operator = (const rgnCSubsetData& rhs);

    // DDB stuff
    virtual rgnCSubsetData* Copy() const;

public: // Database interface
    rgnCSubsetData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

protected:
    bool    constructionOk; // 8
    bool    unsorted; // 9
    clsxp1DArrayListInt idArray; // 16
    clsxp1DArrayListInt facetIdArray; // 64
    resSetTypeEnmPE subsetType; // 112
    int   setIndex; // 168, 42
    int   subsetIndex; // 172, 43

    int   meshIndex; // 176, 44
    int   classIndex; // 180, 45

private:
    clsUid m_ClsUid;
    bool safeTable; // 192
    mutable omiIntTableInt idTable; // 200
};


//
// Get item
//

inline int rgnCSubsetData::operator[](const int  index) const
{
    if (idArray.IsEmpty() || index < 0 || index >= idArray.Length())
        return  INT_MAX;
    else
        return  idArray[index];
}

inline int rgnCSubsetData::FacetId(const int  index) const
{
    if (facetIdArray.IsEmpty() || index < 0 || index >= facetIdArray.Length())
        return  INT_MAX;
    else
        return  facetIdArray[index];
}

COWARRAYCOW2_DECL(rgnCSubsetData, cowVirtual);

#endif // #ifndef rgnC_SubsetData_h
