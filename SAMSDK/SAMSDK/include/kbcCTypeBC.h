/*   -*- mode: c++ -*-   */
#ifndef kbcCTypeBC_h
#define kbcCTypeBC_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kbcCTypeBC.h
//
// Description:  Type BC class definition.  Both the propagating
//               and non-propagating portions of the BC are defined here.
//

// Includes

// Begin local includes

#include <kbcCBC.h>


// Forward declarations

class kbcCTypeBCState;
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for the complete typeBC class

class kbcCTypeBC: public kbcCBC
{
public:

    kbcCTypeBC();
    virtual kbcCBC* Copy() const;

    // Enums
    enum TypeNameEnm
    {
        XSYMM, YSYMM, ZSYMM, ENCASTRE, PINNED, XASYMM, YASYMM, ZASYMM
    };

    // Query
    virtual CategoryEnm Category() const;
    const kbcCTypeBCState& ConstGetState(const QString& stepName) const;
    virtual bool IsConditionModified(const QString &stepName) const;
    virtual void AssertValid() const;         // Consistency checking
    virtual bool AllowedInALoadCase() const;
    virtual bool IsEditable( const QString &stepName ) const;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Class data members
    static const char* xsymmConstructorCmd();
    static const char* ysymmConstructorCmd();
    static const char* zsymmConstructorCmd();
    static const char* encastreConstructorCmd();
    static const char* pinnedConstructorCmd();
    static const char* xasymmConstructorCmd();
    static const char* yasymmConstructorCmd();
    static const char* zasymmConstructorCmd();
    static const char* typeNameCmd();
    static const char* typeNameStateCmd();
    static const char* buckleCaseCmd();

    virtual bool ValidInPerturbationStep(int step,
                             bool canUseBaseStates = true) const;

    // DDB persistence
    kbcCTypeBC( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

OMUPRIMENUM_DECL(kbcCTypeBC::TypeNameEnm,1,kbcCTypeBCNameConst);
MDLPROP_ATTR_DECL(kbcCTypeBC::TypeNameEnm, kbcCPropTypeBCName);


// Class definition for typeBC state class

class kbcCTypeBCState: public kbcCBCState
{
  public:

    kbcCTypeBCState();
    virtual kbcCBCState* Copy() const;

    // Services
    virtual void AssertValid() const;         // Consistency checking
    virtual void Modify(const kbcCBCState&);
    virtual void Propagate();
    virtual void Zero();
    virtual bool IsModified() const;
    virtual bool IsConditionModified() const;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kbcCTypeBCState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

    // Data members
    kbcCPropTypeBCName typeName;
    kbcCBucklingCaseEnm buckleCase;

private:
    clsUid m_ClsUid;
};





#endif /* kbcCTypeBC_h */
