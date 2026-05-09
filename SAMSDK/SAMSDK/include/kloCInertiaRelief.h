/*   -*- mode: c++ -*-   */
#ifndef kloCInertiaRelief_h
#define kloCInertiaRelief_h

// Includes

// Begin local includes
#include <BasicConstants.h>

#include <kloCLoad.h>
#include <cowList.h>
#include <omuPrimEnum.h>
#include <dtmCDatumRef.h>
#include <clsUid.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for InertiaRelief state class

class kloCInertiaReliefState : public kloCLoadState
{
public:

    kloCInertiaReliefState();
    virtual kloCLoadState* Copy() const;

    // Services

    virtual void Modify(const kloCLoadState&);
    virtual void Propagate();
    virtual bool IsModified() const;

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    static const char* pythonTypeName();



    static inline mdlProp1DArrayListFloat referencePointDef();

    kloCInertiaReliefState(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();

    enum ReferencePointTypeEnm 
    {
        FIXED_ROTATION_POINT,
        POINT_ON_SYMMETRY_LINE,
        POINT_ON_ROTATION_AXIS,
        POINT_NOT_REQUIRED
    };

    bool IsRefPointReqd(int space, int transDir, int rotDir,
        ReferencePointTypeEnm& refPointType) const;

    // Data members
    mdlPropBool fixed; // 64
    mdlPropBool u1, u2, u3, ur1, ur2, ur3; // 88; 112; 136; 160; 184; 208
    mdlProp1DArrayListFloat referencePoint; // 232
    mdlPropBool isReferencePointDefined; // 304



private:
    clsUid m_ClsUid;
};



// Class definition for complete pressure load

class kloCInertiaRelief : public kloCLoad
{
public:

    kloCInertiaRelief();
    virtual kloCLoad* Copy() const;

    const kloCInertiaReliefState& ConstGetState(const QString& stepName) const;

    virtual bool AllowedInALoadCase() const;

    // Class data members

    static const char* constructorCmd();
    static const char* pythonTypeName();
    static const char* fixedCmd();
    static const char* fixedStateCmd();

    static const char* u1Cmd();
    static const char* u1StateCmd();
    static const char* u2Cmd();
    static const char* u2StateCmd();
    static const char* u3Cmd();
    static const char* u3StateCmd();
    static const char* ur1Cmd();
    static const char* ur1StateCmd();
    static const char* ur2Cmd();
    static const char* ur2StateCmd();
    static const char* ur3Cmd();
    static const char* ur3StateCmd();

    static const char* referencePointCmd();
    static const char* referencePointStateCmd();

    static const char* localCoordinatesCmd();

    static const char* globalCsysName();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();




    virtual bool ValidInPerturbationStep(int procType,
        bool canUseBaseState = true) const;

    virtual void AssertValid() const;

    kloCInertiaRelief(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    dtmCDatumRef localCsys;

protected:
    virtual bool CheckForZero(const QString& stepName) const;
    virtual void SetStateStatusChecks();

private:
    clsUid m_ClsUid;
};



inline mdlProp1DArrayListFloat kloCInertiaReliefState::referencePointDef()
{
    mdlProp1DArrayListFloat refPoint;
    refPoint.Get().Append(DBL_MAX);
    refPoint.Get().Append(DBL_MAX);
    refPoint.Get().Append(DBL_MAX);

    return refPoint;
}
#endif