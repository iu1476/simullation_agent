// -*- Mode: C++ -*-
#ifndef hdfAgentProxy_h
#define hdfAgentProxy_h

// Begin local includes
#include <clsAgentProxy.h>
//
// IPC does not support deferred loading of objects. Therefore
// this class becomes just a wrapper around a COW.
//
class hdfAgentProxy : public clsAgentProxy
{
public:
    hdfAgentProxy(const clsIntCOW& cow);

    // Returns true if the referenced object is not NULL.
    bool HasValue() const;

    // Returns true always.
    bool IsLoaded() const;

    // Returns the object's COW.
    clsIntCOW Load() const;

    // Returns the unique object ID.
    clsUid GetUid() const;

    virtual bool Transfer(const clsStorageTypeId& storageType,
        clsMementoWrite* target,
        const clsFieldHandle& fieldHandle);

private:
    clsIntCOW m_cow;
    clsUid m_uid;
};

#endif