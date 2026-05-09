// -*- Mode: C++ -*-
#ifndef romAgentProxy_h
#define romAgentProxy_h
// Begin local includes
#include <clsAgentProxy.h>
#include <clsUid.h>
#include <typTypeTag.h>

class romTransporter;

//
// Class implementing deferred loading of an object.
class romAgentProxy : public clsAgentProxy
{
public:
    // Constructor.
    romAgentProxy(
        romTransporter& transporter,
        typTypeTag baseCid,           // expected class ID
        typTypeTag cid,               // real class ID
        int oid                        // object ID
    );

    // Returns true if the referenced object is not NULL.
    bool HasValue() const;

    // Returns true if the referenced object has been already loaded.
    bool IsLoaded() const;

    // Retrieves the object from the database and returns its COW.
    clsIntCOW Load() const;

    // Retrieves the unique object ID of the referred object.
    clsUid GetUid() const;

    // Copies the object to the given memento and reassigns itself
    // to refer to the memento storage. Returns false if the object
    // couldn't be copied due to incompatible storage types.
    bool Transfer(const clsStorageTypeId& storageType,
        clsMementoWrite* target,
        const clsFieldHandle& fieldHandle);

private:
    romTransporter* m_transporter; // 8, 1
    typTypeTag      m_baseCid; // 16, 4
    typTypeTag      m_cid; // 20, 5
    int              m_oid; // 24, 6
};

#endif