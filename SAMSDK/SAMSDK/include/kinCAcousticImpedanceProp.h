/*   -*- mode: c++ -*-   */
#ifndef kinCAcousticImpedanceProp_h
#define kinCAcousticImpedanceProp_h

// Includes

// Begin local includes

#include <kinCOtherIP.h>
#include <kinCSymConst.h>
#include <typTypeTag.h>
#include <mdlPropertyTable.h>

// Forward declarations

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition

class kinCAcousticImpedanceProp: public kinCOtherIP
{
public:
    kinCAcousticImpedanceProp();
   ~kinCAcousticImpedanceProp();

    virtual kinCInteractionProperty* Copy() const;

    // Services

    virtual TypeEnm Type() const;     // Other iteraction property type
    virtual void AssertValid() const; // Consistency checking

    // Data members

    kinCTableTypeEnm	tableType;
    bool		frequencyDependency;
    mdlPropertyTable	table;

    // Static data members

    static const char* constructorCmd();
    static const char* setParametersCmd();

    static const char* tableTypeCmd();
    static const char* frequencyDependencyCmd();
    static const char* tableCmd();

    static inline kinCTableTypeEnm	tableTypeDef();
    static inline bool			frequencyDependencyDef();

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    // DDB persistence
    kinCAcousticImpedanceProp( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

inline kinCTableTypeEnm kinCAcousticImpedanceProp::tableTypeDef()
{
    return kinC_IMPEDANCE;
}

inline bool kinCAcousticImpedanceProp::frequencyDependencyDef()
{
    return false;
}
typedef omuPrimEnum<kinCTableTypeEnm, 1> kinCAcousticImpedancePropEnumCount;
#endif
