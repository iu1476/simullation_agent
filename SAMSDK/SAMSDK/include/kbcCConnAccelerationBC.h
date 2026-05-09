/*   -*- mode: c++ -*-   */
#ifndef kbcCConnAccelerationBC_h
#define kbcCConnAccelerationBC_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: kbcCConnAccelerationBC.h
//
// Description:  Acceleration BC class definition.  Both the propagating
//               and non-propagating portions of the BC are defined here.
//
// Includes

// Begin local includes
#include <kbcCConnectorBC.h>
#include <clsUid.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for ConnAccelerationBC state class
class kbcCConnAccelerationBCState : public kbcCConnectorBCState
{
public:
    kbcCConnAccelerationBCState();
    virtual kbcCBCState* Copy() const;

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    static const char* pythonTypeName();

    static void* Ctor(clsReadVisitor& rv);
    kbcCConnAccelerationBCState(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};



// Class definition for the complete ConnAccelerationBC class
class kbcCConnAccelerationBC : public kbcCConnectorBC
{
public:
    kbcCConnAccelerationBC();
    virtual kbcCBC* Copy() const;

    virtual void AssertValid() const;
    const kbcCConnAccelerationBCState& ConstGetState(const QString& stepName) const;

    static const char* constructorCmd();
    static const char* a1Cmd();
    static const char* a2Cmd();
    static const char* a3Cmd();
    static const char* ar1Cmd();
    static const char* ar2Cmd();
    static const char* ar3Cmd();
    static const char* a1StateCmd();
    static const char* a2StateCmd();
    static const char* a3StateCmd();
    static const char* ar1StateCmd();
    static const char* ar2StateCmd();
    static const char* ar3StateCmd();

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Class data members
    virtual bool ValidInPerturbationStep(int step,
        bool canUseBaseStates = true) const; // false

    static void* Ctor(clsReadVisitor& rv);
    kbcCConnAccelerationBC(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};


#endif /* kbcCConnAccelerationBC_h */