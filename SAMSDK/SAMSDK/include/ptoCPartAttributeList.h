/* -*- mode: c++ -*- */
#ifndef ptoCPartAttributeList_h
#define ptoCPartAttributeList_h

//
// Includes
//

// Begin local includes
#include <ptoCPartAttribute.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations
class ptoCPartAttribute;
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class ptoCPartAttributeList
{

public:
    ptoCPartAttributeList();

    virtual void Append(const ptoCPartAttribute& pa);
    virtual const ptoCPartAttribute& ConstGet(int i) const;
    virtual ptoCPartAttribute& Get(int i);
    /*
    This method will call new and returns the pointer.
    It is users responsibility to delete the pointer.
    */
    ptoCPartAttributeList* GetAttributes(const rgnCRegion&) const;

    void RewireRegionOwner(const QString& partName);
    int Size() const { return attribArray.Length(); }

    //This method will search for the part attribute on the passed region 
    //starting with the index start.
    int GetIndex(const rgnCRegion&, int start = 0)const;

    const ptoCPartAttributeCOW& ConstGetCOW(int i) const;
    void SetArray(const ptoCPartAttributeArrayImpl& arr);
    const ptoCPartAttributeArrayImpl& ConstGetArray() const { return attribArray; }
	ptoCPartAttributeArrayImpl& GetArray()  { return attribArray; }


    // Timestamp
    void UpdateTimeStamp(int i = -1);
    double GetTimeStamp() const { return _timestamp; }

private:
    ptoCPartAttributeArrayImpl attribArray;
    double _timestamp; // container timestamp;

public:
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    static void* Ctor(clsReadVisitor& rv);
    ptoCPartAttributeList(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);


private:
    clsUid m_ClsUid;
};

#endif