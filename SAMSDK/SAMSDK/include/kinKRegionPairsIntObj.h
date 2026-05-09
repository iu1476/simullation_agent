/* -*- mode: c++ -*- */
#ifndef kinKRegionPairsIntObj_h
#define kinKRegionPairsIntObj_h

// Includes


// Begin Local Includes
#include <kinCRegionPair.h>
#include <kinKInteractionShortcut.h>
#include <omuInterfaceObj.h>


// Forward declarations
class omuArguments;
class omuPrimTuple;


// Class definition
class kinKRegionPairsIntObj: public omuInterfaceObj
{
  public:

    kinKRegionPairsIntObj(const omuShortcut &sc,
                           const kinKInteractionShortcut&, bool incl);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

    // Method functions

    omuPrimitive* SetValuesInStep(omuArguments&);

    // member functions


    //Utility functions
    static void ReadRegionPairs(omuArguments& ,
                            const QString& cmdString,
                            kinCRegionPairArray&);

    static rgnCRegion ReadNamedSurface(omuPrimTuple&, int);
    static rgnCRegion ReadNamedSurface(omuPrimTuple&, int, QString&);

    // inherited method to modify command path to trigger query
    virtual QString CommandPath(
                    const QString &,
		    const QString &,
		    omuArguments &) const;

  protected:

    QString ModelName() const;
    kinKInteractionShortcut interactionShortcut;

  private:

    void SetMethodsMembers();

    static omuInterfaceObj::methodTable rpMethods[2];
    static omuInterfaceObj::memberTable rpMembers[1];

    bool boolIncluded;
};

class kinKRegionPairsStateIntObj: public omuInterfaceObj
{
  public:

    kinKRegionPairsStateIntObj(
	const omuShortcut &sc,
        const kinKInteractionShortcut&, const QString& stepName);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

    //Method functions

    // member functions

  protected:

    QString ModelName() const;
    kinKInteractionShortcut interactionShortcut;
    QString stepName;

  private:

    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable rpStateMethods[1];
    static omuInterfaceObj::memberTable rpStateMembers[1];
};

#endif
