/* -*- mode: c++ -*- */
#ifndef mesSeqIntObj_h
#define mesSeqIntObj_h

//
// Begin Local Includes
//
#include <cowListInt.h>
#include <bmeTypes.h>
#include <gdyTypes.h>
#include <omuIdSeqIntObj.h>
#include <omuVarrayPtr.h>
#include <omuVarrayInt.h>
#include <ftrPrimaryObjShortcut.h>
#include <rgnCSpaceDimBits.h>
#include <gslBBox.h>
#include <gslPoint.h>

// End Local Includes

//
// Forward Declarations
//

class omuPrimitive;
class omuArguments;
class bmeMesh;
class ftrFeatureList;
class gdyCompositeHitSet;
class gslBBox;
class omiBlkBitVect;

//
// Class definition
//

class mesSeqIntObj : public omuIdSeqIntObj
{
public:
    // Constructors, Destructor

    // Creates a sequence with the given elements
    mesSeqIntObj(
        const ftrPrimaryObjShortcut& po,
        bmeCType eType,
        omuListArrayInt _subs   // List for each instance Id
    );

    // Creates a container with all unique elements (single instance)
    mesSeqIntObj(
        const omuShortcut&,
        const ftrPrimaryObjShortcut& po,
        uint instId,
        bmeCType eType
    );

    ~mesSeqIntObj();

    static const char* TypeName();    // used for dynamic typing.

    bmeCType EntityType() const { return entType; }

    virtual  int Length() const;

    virtual  omuPrimitive*  //get a value from the sequence at given index
        Index(const int& _index) const;

    virtual  omuPrimitive*  //create new sequence with range of values from 
        Slice(const int& _lo, const int& _hi) const;  //original sequence

    virtual omuPrimitive*   //create new sequence which is original sequence
        Repeat(const int& _num)const; //repeated n times

    virtual omuPrimitive*   //create new sequence which is original sequence
        Concat(omuSeqIntObj* _newSeq)const; // "+" new sequence

    virtual int
        Remove(const int& _index);  //remove value from seq at given index

    virtual int
        RemoveSlice(const int& _lo, const int& _hi);//remove range of values from seq 


        // Bracket operator to support commands
    omuPrimitive* operator[](omuArguments& args);

    virtual omuPrimitive* GetIndex(omuArguments& args);
    omuPrimitive* GetSequenceFromLabels(omuArguments& args)const;
    omuPrimitive* GetFromLabel(omuArguments& args)const;
    omuPrimitive* GetSequenceFromMask(omuArguments& args)const;
    omuPrimitive* GetElemClassSizes(omuArguments& args) const;

    omuPrimitive* FindAt(omuArguments& args) const;

    omuPrimitive* GetHostGeometry(omuArguments& args) const;
    
    bool BoxContainsPoint(const gslBBox& bBox, const gslPoint& pnt) const;
    omuPrimitive* GetByBoundingRegion(omuArguments &args, gdyBoundingRegionType regionType) const;
    
    omuPrimitive* GetByBoundingBox(omuArguments& args) const;
    omuPrimitive* GetByBoundingSphere(omuArguments& args) const;
    omuPrimitive* GetByBoundingCylinder(omuArguments& args) const;
    omuPrimitive* GetBoundingBox(omuArguments& args) const;

    // Provide a full repr, which might be a list of paths to each
    //     entity in the sequence
    virtual QString FullRepr() const;

    // Provide a list of paths to each entity in the sequence
    virtual QString MyRepr() const;

    
    void GetHitRecords(omuVarrayPtr&, gdySurfType = gdy_INVALID_SURF)const;

    void GetCompositeHits(gdyCompositeHitSet* comphitset, gdySurfType = gdy_INVALID_SURF)const;

    // account for shell sidedness
    void GetFaceCompositeHits(gdyCompositeHitSet* comphitset, const cowListInt& negIndexList) const;
    
    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    const ftrPrimaryObjShortcut& Owner() const { return owner; }

    void GetInstanceIds(cowListInt&) const;
    void GetMeshIds(int, omiBlkBitVect&) const;

    QString RepositoryPath(int instId) const;

    int PopulatePickData(omuVarrayInt& pickData,
        int startIndex,
        rgnCSpaceBits& space,
        rgnCDimBits& dim)const;

    //
    // CommandPath is used to get path(s) for queries (omu_CmdHistory)
    //    Return an empty string for methods that do not change the model
    //
    QString CommandPath(const QString& path, const QString& method, omuArguments& args) const;

private:

    const bmeMesh* GetMesh(int instId) const;
    const ftrFeatureList* GetFeatureList() const;
    int GetIndexFromLabel(int label, const bmeMesh* mesh)const;
    bool ContainerChanged(const bmeMesh* mesh = 0) const;

    bool GetNodes(const bmeMesh* m, int idx, cowListInt& nodes) const;

    // Owner Identifiers
    ftrPrimaryObjShortcut owner; // 656

    // Entity type (Node, Element etc)
    bmeCType entType; // 680, 170

    // If this is a full container on a single instance, we will try to
    // give current results even when the mesh has changed since construction.
    bool _fullContainer; // 684
    int _containerLength;   // 688, 172 Only used if _fullContainer is true
};

#endif  // #ifdef mes_SeqIntObj_h