/* -*- mode: c++ -*- */
#ifndef kloKTractionIntObj_h
#define kloKTractionIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kloKTractionIntObj.h
//
// Description:  Traction interface object.
//

// Includes

// Begin Local Includes
#include <kloKLoadIntObj.h>
#include <kloCTraction.h>

// Forward declarations

// Class definition

class kloKTractionIntObj: public kloKLoadIntObj
{
public:
    kloKTractionIntObj();
    kloKTractionIntObj(const kloKLoadShortcut&);

    virtual omuPrimitive* Copy() const;

    // Hooks from the base class
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad & load, kloCLoadState & state,bool beingCreated);

    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad & load,kloCLoadState & state, bool beingCreated, const QString& modName);

    // Members
    omuPrimitive* GetAngle() const;
    omuPrimitive* GetAxis() const;
    omuPrimitive* GetLocalCoordinates() const;
    omuPrimitive* GetDirectionVector() const;
    omuPrimitive* GetFollower() const;
    omuPrimitive* GetResultant() const;
    omuPrimitive* GetUserCsys() const;
    omuPrimitive* GetDistributionType() const;

    void ReadDatumCsys( omuArguments&, basMdb&, const QString&,
			dtmCDatumRef&, QString&, bool beingCreated);

    static const char *TypeName(void) { return kloCTraction::constructorCmd(); }
    virtual void ReadRegion(omuArguments& args, const QString &modelName,
                            kloCLoad& load);
    void ReadSegment(gslModelSegment& ,
		     omuArguments& ,
		     const QString& );

    virtual omuPrimWrapper* ConstGetWrapper() const;
};

class kloKTractionStateIntObj: public kloKLoadStateIntObj
{
public:
    kloKTractionStateIntObj(const kloKLoadShortcut&, const QString& stepName);

    virtual omuPrimitive* Copy() const;

    // Members
    omuPrimitive* GetMagnitude() const;
    omuPrimitive* GetMagnitudeState() const;

    static const char *TypeName(void)
        { return kloCTractionState::pythonTypeName(); }
};

#endif
/* #ifdef kloKTractionIntObj_h */


