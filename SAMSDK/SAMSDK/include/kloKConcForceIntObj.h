/* -*- mode: c++ -*- */
#ifndef kloKConcForceIntObj_h
#define kloKConcForceIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kloKConcForceIntObj.h
//
// Description:  Concentrated Force interface object.
//

// Includes

// Begin Local Includes

#include <kloKVectorIntObj.h>
#include <kloCConcForce.h>

// Forward declarations

// Class definition

class kloKConcentratedForceIntObj: public kloKVectorIntObj
{
public:
    kloKConcentratedForceIntObj();
    kloKConcentratedForceIntObj(const kloKLoadShortcut&);
    virtual omuPrimitive* Copy() const;

    // Methods
    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                        kloCLoad & load, kloCLoadState & state,bool beingCreated, const QString& modName);
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                        kloCLoad & load, kloCLoadState & state,bool beingCreated);

    // Members
    omuPrimitive* GetDistribution() const;
    omuPrimitive* GetFollower() const;
    omuPrimitive* GetLocalCoordinates() const;
    static const char *TypeName(void)
        { return kloCConcentratedForce::constructorCmd(); }
    //void ReadDatumCsys( omuArguments&, basMdb&, const QString&,
	//		dtmCDatumRef&, bool beingCreated);

private:
    void SetMethodsMembers();
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};


class kloKConcentratedForceStateIntObj: public kloKVectorStateIntObj
{
public:
    kloKConcentratedForceStateIntObj(const kloKLoadShortcut&,
				      const QString& stepName);

    virtual omuPrimitive* Copy() const;
    static const char *TypeName(void)
        { return kloCConcentratedForceState::pythonTypeName(); }

protected:
    virtual void SetVectorStateMethodsMembers();
private:
    void SetStateMethodsMembers();
    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};

#endif  // #ifdef kloKConcForceIntObj_h
