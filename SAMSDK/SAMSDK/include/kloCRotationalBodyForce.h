/*   -*- mode: c++ -*-   */
#ifndef kloCRotationalBodyForce_h
#define kloCRotationalBodyForce_h

// Includes

// Begin local includes

#include <kloCScalar.h>
#include <dtmCDatumRef.h>
#include <clsxp1DArrayListDouble.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for RotationalBodyForce state class

class kloCRotationalBodyForceState : public kloCScalarState
{
public:

    kloCRotationalBodyForceState();
    virtual kloCLoadState* Copy() const;


    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    static const char* pythonTypeName();



    virtual void AssertValid() const;

    // Propagating Data members

    // DDB persistence
    kloCRotationalBodyForceState(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};



// Class definition for the complete RotationalBodyForce class

class kloCRotationalBodyForce : public kloCScalar
{
public:

    kloCRotationalBodyForce();
    ~kloCRotationalBodyForce() {};
    virtual kloCLoad* Copy() const;

    const kloCRotationalBodyForceState& ConstGetState(const QString& stepName) const;

    virtual bool AllowedInALoadCase() const;

    // Command Strings
    static const char* constructorCmd();

    static const char* pickedAxisPt1Cmd();
    static const char* pickedAxisPt2Cmd();
    static const char* coordAxisPt1Cmd();
    static const char* coordAxisPt2Cmd();
    static const char* axisSelPoint1Cmd();
    static const char* axisSelPoint2Cmd();

    static const char* centrifugalCmd();
    static const char* rotaryAccelerationCmd();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    virtual bool ValidInPerturbationStep(int procType, bool canUseBaseState = true) const;
    virtual void AssertValid() const;

    // Non-propagating data members
    dtmCDatumRef pickedAxisPt1; // 248
    dtmCDatumRef pickedAxisPt2; // 320
    clsxp1DArrayListDouble coordAxisPt1; // 392
    clsxp1DArrayListDouble coordAxisPt2; // 440


    enum AxisSelectionEnum { PICKEDPOINTS, ENTEREDCOORD };

    AxisSelectionEnum DefaultSelectionType() const { return ENTEREDCOORD; }

    AxisSelectionEnum axisSelPoint1, axisSelPoint2; // 488, 122; 492, 123

    bool centrifugal; // 496
    bool rotaryAcceleration; // 497

    // DDB persistence
    kloCRotationalBodyForce(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

protected:
    virtual bool CheckForZero(const QString& stepName) const;

private:
    clsUid m_ClsUid;
};

// Type symbolic constant
typedef omuPrimEnum<kloCRotationalBodyForce::AxisSelectionEnum, 1> kloCAxisSelectionConst;


#endif /* kloCRotationalBodyForce_h */