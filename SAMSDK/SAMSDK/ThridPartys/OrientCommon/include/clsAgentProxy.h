// -*- Mode: C++ -*-
#ifndef clsAgentProxy_h
#define clsAgentProxy_h

// Begin local includes
#include <clsIntCOW.h>
#include <clsUid.h>

class clsMementoWrite;
class clsFieldHandle;
class clsStorageTypeId;

//
// Class implementing deferred loading of an object.
//
class clsAgentProxy
{
public:
    // Destructor.
    virtual ~clsAgentProxy() {}

    // Returns true if the referenced object is not NULL.
    virtual bool HasValue() const = 0;

    // Returns true if the referenced object has already been loaded.
    virtual bool IsLoaded() const = 0;

    // Retrieves the object from the database and returns its COW.
    virtual clsIntCOW Load() const = 0;

    // Retrieves the unique object ID of the referred object.
    virtual clsUid GetUid() const = 0;

    // Copies the object to the given memento and reassigns itself
    // to refer to the memento storage. Returns false if the object
    // couldn't be copied due to incompatible storage types.
    virtual bool Transfer(const clsStorageTypeId& storageType,
        clsMementoWrite* target,
        const clsFieldHandle& fieldHandle);
};


#endif
