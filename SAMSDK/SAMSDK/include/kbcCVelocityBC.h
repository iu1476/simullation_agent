/*   -*- mode: c++ -*-   */
#ifndef kbcCVelocityBC_h
#define kbcCVelocityBC_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kbcCVelocityBC.h
//
// Description:  Velocity BC class definition.  Both the propagating
//               and non-propagating portions of the BC are defined here.
//

// Includes

// Begin local includes

#include <kbcCBC.h>

// Forward declarations

// Class definition for velocityBC state class

class kbcCVelocityBCState: public kbcCBCState
{
  public:

    kbcCVelocityBCState();
    virtual kbcCBCState* Copy() const;

    // Services

    virtual void Modify(const kbcCBCState&);
    virtual void Propagate();
    virtual void Zero();
    virtual bool IsModified() const;
    virtual bool IsConditionModified() const;

    virtual bool UseAmplitude(const typTypeTag step ) const;
    virtual bool UseComplex(const typTypeTag step ) const;

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    static const char* pythonTypeName();

    // Data members

    mdlPropDouble v1;
    mdlPropDouble v2;
    mdlPropDouble v3;
    mdlPropDouble vr1;
    mdlPropDouble vr2;
    mdlPropDouble vr3;

    // DDB persistence
    kbcCVelocityBCState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};



// Class definition for the complete velocityBC class

class kbcCVelocityBC: public kbcCBC
{
  public:

    kbcCVelocityBC();
    virtual kbcCBC* Copy() const;
    virtual CategoryEnm Category() const;

    virtual bool AllowedInALoadCase() const;

    virtual void AssertValid() const;
    const kbcCVelocityBCState& ConstGetState(
	const QString& stepName) const;
    virtual bool IsConditionModified(const QString &stepName) const {
	return ConstGetState(stepName).IsConditionModified();};

    // Class data members

    static const char* constructorCmd();

    static const char* v1Cmd();
    static const char* v2Cmd();
    static const char* v3Cmd();
    static const char* vr1Cmd();
    static const char* vr2Cmd();
    static const char* vr3Cmd();
    static const char* v1StateCmd();
    static const char* v2StateCmd();
    static const char* v3StateCmd();
    static const char* vr1StateCmd();
    static const char* vr2StateCmd();
    static const char* vr3StateCmd();

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    virtual bool ValidInPerturbationStep(int step,
			     bool canUseBaseStates = true) const; // false
    // DDB persistence
    kbcCVelocityBC( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

    // Accessors for state/procedure/step dependant data
    mdlPropAttributeStateConst GetV1State( const QString& stepName ) const,
                                GetV2State( const QString& stepName ) const,
                                GetV3State( const QString& stepName ) const,
                                GetVR1State( const QString& stepName ) const,
                                GetVR2State( const QString& stepName ) const,
                                GetVR3State( const QString& stepName ) const;
    // Imaginary retVrns -REAL_MAX if not valid for the given step name
    double GetV1Real( const QString& ) const,  GetV1Imag( const QString& ) const,
           GetV2Real( const QString& ) const,  GetV2Imag( const QString& ) const,
           GetV3Real( const QString& ) const,  GetV3Imag( const QString& ) const,
           GetVR1Real( const QString& ) const, GetVR1Imag( const QString& ) const,
           GetVR2Real( const QString& ) const, GetVR2Imag( const QString& ) const,
           GetVR3Real( const QString& ) const, GetVR3Imag( const QString& ) const;

private:
    clsUid m_ClsUid;
};


#endif /* kbcCVelocityBC_h */
