/* -*- mode: c++ -*- */
#ifndef sesKViewExtension_h
#define sesKViewExtension_h

#pragma warning (disable: 4584)

//
// Forward Declarations
//

class sesKViewExtension;
class omuInterfaceObj;
class smgLayer;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Includes
//

// Begin local includes
#include <typTypeTag.h>
#include <mdlExtensionSubject.h>
#include <sesKExtensionTable.h>
#include <cowCOW.h>
#include <clsUid.h>


//
// Class definitions
//

typedef mdlExtensionSubject<sesKViewExtension, sesKExtensionTable> sesKExtensor;

COWCOW2_DECL(omuInterfaceObj, cowVirtual);

class sesKViewExtension : private sesKExtensor
{
public:
    //
    // Constructors, Destructor
    //
    sesKViewExtension(const int vpId);
    sesKViewExtension(const sesKViewExtension& copy, const int vpId);

    int GetViewportId() const { return vpid; }

    smgLayer& GetDefaultLayer();
    const smgLayer& ConstGetDefaultLayer() const;

    // Extensions

    /// export the Extension registration mechanism
    /// In the initialize function in the facility containing and extension
    /// This method should be called to register the extention.
    sesKExtensor::RegisterExtension;
    sesKExtensor::GetExtension;
    sesKExtensor::ConstGetExtension;

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;

    static typTypeTag TypeId();

    // Initialize must be called before this object can be used. 
    // There is static data assoctiated with this class that must
    // be initialized before the objects of this class can be
    // used. (it need only be called once).
    static void Initialize();
    static void Finalize();


private:

    // The objects in the session are all held as extensions by the
    // mdlExtensionSubject. See the member accessors above to see 
    // the data members of the model class.

    int vpid;

public:

    // Messaging/Database interface
    sesKViewExtension(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef sesKViewExtension_h