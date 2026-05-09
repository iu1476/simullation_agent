/*   -*- mode: c++ -*-   */
#ifndef dtmCDatumRef_h
#define dtmCDatumRef_h
// Includes

// Begin local includes
#include <typTypeTag.h>
#include <cowCOW.h>

#include <clsUid.h>
#include <clsIntCOW.h>
#include <clsxpListString.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


// Class definition

class dtmCDatumRef

{
public:

    dtmCDatumRef();
    dtmCDatumRef(int datumId, int instId = 0, const QString& instName = "", int axisId = 0);

    bool IsNullRef() const;

    int DatumId()const { return _datumId; }
    int& DatumId() { return _datumId; }

    int InstanceId()const { return _instanceId; }
    int& InstanceId() { return _instanceId; }

    int AxisId()const { return _axisId; }
    int& AxisId() { return _axisId; }

    const cowListString OwnerNames() const { return _ownerNames; }

    // Clone function
    dtmCDatumRef* Copy() const;

    bool operator==(const dtmCDatumRef&) const;
    bool operator!=(const dtmCDatumRef&) const;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    // Database interface
    dtmCDatumRef(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsxpListString _ownerNames; // 8
    int _datumId; // 48, 12
    int _instanceId; // 52, 13
    int _axisId; // 56, 14

    clsUid m_ClsUid; // 64


    friend class dtmKDatum;

};

COWCOW2_DECL(dtmCDatumRef, cowVirtual);


#endif /* dtmCDatumRef_h */