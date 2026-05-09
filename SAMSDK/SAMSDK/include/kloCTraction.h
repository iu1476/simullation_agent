/*   -*- mode: c++ -*-   */
#ifndef kloCTraction_h
#define kloCTraction_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kloCTraction.h
//
// Description:  Traction class definition.
//

// Includes

// Begin local includes

#include <kloCLoad.h>
#include <omiComplex.h>
#include <gslModelSegment.h>
#include <dtmCDatumRef.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for Traction state class

class kloCTractionState: public kloCLoadState
{
public:

    kloCTractionState();
    virtual kloCLoadState* Copy() const;

    // Services

    virtual void Modify(const kloCLoadState&);
    virtual void Propagate();
    virtual bool IsModified() const;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    static const char* pythonTypeName();



    // Data members
    mdlPropDouble magnitude;

    // DDB persistence
    kloCTractionState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};



// Class definition for complete pressure load

class kloCTraction: public kloCLoad
{
public:

    kloCTraction();
    virtual kloCLoad* Copy() const = 0;

    enum AxisEnm { AXIS_1, AXIS_2, AXIS_3 };

    const kloCTractionState& ConstGetState(const QString& stepName) const;

    virtual bool AllowedInALoadCase() const;

    bool UseFollower( const typTypeTag step); // true...
    bool UseResultant( const typTypeTag step); // true...

    // If procedure-dependent members do not apply to the
    // given procedure type, mark them as unused
    virtual void ChangeProcedureType(typTypeTag procType);

    // Class data members

    static const char* constructorCmd();
    static const char* followerCmd();
    static const char* resultantCmd();
    static const char* localCoordinatesCmd();
    static const char* globalCsysName();
    static const char* distributionTypeCmd();

    static const char* userCsysCmd();
    static const char* angleCmd();
    static const char* axisCmd();
    static const char* directionVectorCmd();
    static const char* magnitudeCmd();
    static const char* magnitudeStateCmd();

    static inline AxisEnm axisDef();
    static inline double angleDef();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();




    virtual bool ValidInPerturbationStep(int procType,
			    bool canUseBaseState = true) const;

    virtual void AssertValid() const;
    virtual void Regenerate(const ftrFeatureList* fl);
    virtual bool UsesField( QString &fieldNameInUse ) const;

    // Data Members

    bool useComplex; // 200
    omiComplex complexMagnitude; // 208
    dtmCDatumRef csys; // 232
    QString userCsys; // 304
    double angle; // 320, 40
    AxisEnm axis; // 328, 82
    gslModelSegment directionVector; // 336, 42
    bool follower; // 384
    bool resultant; // 385
    DistribTypeEnum distType; // 388, 97

    // DDB persistence
    kloCTraction( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

protected:
    virtual bool CheckForZero( const QString &stepName ) const;
    virtual void SetStateStatusChecks();

private:
    clsUid m_ClsUid;
};

// Type symbolic constant

typedef omuPrimEnum<kloCTraction::AxisEnm,1> kloCAxisConst;


inline kloCTraction::AxisEnm kloCTraction::axisDef() {
    return kloCTraction::AXIS_1;
}
inline double kloCTraction::angleDef() {
    return 0.;
}

#endif
/* kloCTraction_h */
