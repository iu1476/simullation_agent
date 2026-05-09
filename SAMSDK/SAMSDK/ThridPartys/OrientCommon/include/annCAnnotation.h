// -*- Mode: C++ -*-
#ifndef annCAnnotation_h
#define annCAnnotation_h

// Begin local includes
#include <cowArrayCOW.h>
#include <typTypeTag.h>

#include <clsUid.h>
#include <clsIntCOW.h>

//
// Forward declarations
//
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

//
// Class definition
//
class annCAnnotation
{
public:

    // Constructor.
    annCAnnotation();

    // Destructor.
    virtual ~annCAnnotation();

    // Establishes a new identity in DDB.
    virtual void NewUid();

    // Virtual copy.
    virtual annCAnnotation* Copy() const = 0;

    // Services
    virtual void Translate(double x, double y) = 0;

    // Static members
    static const char* nameCmd();
    static const char* copyCmd();
    static const char* annotationCmd();
    static const char* annotationRepositoryCmd();
    static const char* setParametersCmd();
    static const char* translateCmd();
    static const char* xCmd();
    static const char* yCmd();

    static const char* bringToFrontCmd();
    static const char* sendToBackCmd();
    static const char* bringForwardCmd();
    static const char* sendBackwardCmd();
    static const char* moveBeforeCmd();
    static const char* moveAfterCmd();


public: // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    // DDB persistence
    annCAnnotation(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    static void CowDtor(clsIntCOW* cow);

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(annCAnnotation, cowVirtual);

#endif