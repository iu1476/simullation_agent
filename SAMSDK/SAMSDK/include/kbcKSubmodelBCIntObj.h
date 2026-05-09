/* -*- mode: c++ -*- */
#ifndef kbcKSubmodelBCIntObj_h
#define kbcKSubmodelBCIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kbcKSubmodelBCIntObj.h
//
// Description:  Submodel bc interface object.
//

// Includes

// Begin Local Includes
#include <kbcKBCIntObj.h>
#include <kbcCSubmodelBC.h>

// Forward declarations

// Class definitions
class kbcKSubmodelBCStateIntObj: public kbcKBCStateIntObj
{
public:
    kbcKSubmodelBCStateIntObj(
        const kbcKBCShortcut&, const QString& stepName);

    virtual omuPrimitive* Copy() const;

    // No Methods

    // Members
    omuPrimitive* GetFixed() const;
    omuPrimitive* GetFixedState() const;
    omuPrimitive* GetDof() const;
    omuPrimitive* GetDofState() const;
    omuPrimitive* GetGlobalStep() const;
    omuPrimitive* GetGlobalIncrement() const;
    omuPrimitive* GetCenterZoneSize() const;
    omuPrimitive* GetCenterZoneSizeState() const;
    omuPrimitive* GetTimeScale() const;
    omuPrimitive* GetScale() const;
    omuPrimitive* GetScaleState() const;

    static const char *TypeName(void)
        { return kbcCSubmodelBCState::pythonTypeName(); }

private:
    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};

class kbcKSubmodelBCIntObj: public kbcKBCIntObj
{
public:
    kbcKSubmodelBCIntObj();
    kbcKSubmodelBCIntObj(const kbcKBCShortcut&);
    virtual omuPrimitive* Copy() const;
    // Methods
	omuPrimitive* SetParameters(omuArguments&);
    // Members
    omuPrimitive* GetGlobalDrivingRegion() const;
    omuPrimitive* GetShellThickness() const;
    omuPrimitive* GetAbsoluteExteriorTolerance() const;
    omuPrimitive* GetExteriorTolerance() const;

    static const char *TypeName(void)
        { return kbcCSubmodelBC::constructorCmd(); }

    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                           kbcCBC & bc, kbcCBCState & state,
						   bool beingCreated,
						   bool useComplex);
    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                           kbcCBC & bc, kbcCBCState & state, bool beingCreated,
			   const QString modelName);

private:
    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kbcKSubmodelBCIntObj_h
