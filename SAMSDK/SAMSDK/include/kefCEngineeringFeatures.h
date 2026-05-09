/*   -*- mode: c++ -*-   */
#ifndef kefCEngineeringFeatures_h
#define kefCEngineeringFeatures_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kefCEngineeringFeatures.h
//
// Description:  EngineeringFeature base class definition.
//

// Includes

// Begin local includes

#include <cowCOW.h>
#include <kefCFacilityTag.h>
#include <kefCInertiaContainer.h>
#include <kefCFastenerContainer.h>
#include <kefCCrackContainer.h>
#include <kefCSpringContainer.h>
#include <mdlExtension.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition

class kefCEngineeringFeatures : public mdlExtension
{
public:


    kefCEngineeringFeatures();

    virtual mdlExtension* Copy() const;

    // Enums

    // Services

    // Static data members

    static const char* engineeringFeaturesCmd();
    static const char* engFtrConstructorCmd();

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    bool                    IsA(typTypeTag) const;

    // DDB persistence
    kefCEngineeringFeatures(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    void NewUid();

    // members
    kefCFastenerContainer fastenerContainer;
    kefCInertiaContainer inertiaContainer;
    kefCCrackContainer crackContainer;
    kefCSpringContainer springContainer;

private:
    clsUid m_ClsUid;
};

// Cow
COWCOW_DECL(kefCEngineeringFeatures);
// Map to symbolic constant

#endif /* kefCEngineeringFeatures_h */