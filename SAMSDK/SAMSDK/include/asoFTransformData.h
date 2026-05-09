/* -*- mode: c++ -*- */
#ifndef asoFTransformData_h
#define asoFTransformData_h

// Begin local includes
#include <gslPoint.h>
#include <gslPersistentVector.h>
#include <gslMatrix.h>
#include <clsxo1DArrayList.h>
#include <clsUid.h>

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class asoFTransformData
{
public:
    // rotation data
    gslPoint rotPoint; // 8,1;16,2;24,3;32,4
    gslPersistentVector rotAxis;//48,6;
    double angle;//96,12

    // translation data
    gslPersistentVector translation;//104,13

    // methods
    asoFTransformData();
    gslMatrix GetMatrix()const;

    bool IsTranslation()const;
    bool IsRotation()const;

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public:

    // Messaging/Database interface
    asoFTransformData(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

CLSxo1DARRAYLIST_DECL(asoFTransformData, asoFTransformDataArray);
CLSxo1DARRAYLIST_DECL(asoFTransformDataArray, asoFArrayTransformDataArray);

#endif // asoFTransformData_h