/* -*- mode: c++ -*- */
#ifndef kbcKDistributedBCIntObj_h
#define kbcKDistributedBCIntObj_h

// Begin Local Includes
#include <kbcKBCIntObj.h>
#include <kbcCDistributedBC.h>

class kbcKDistributedBCStateIntObj: public kbcKBCStateIntObj
{
public:
    kbcKDistributedBCStateIntObj(const kbcKBCShortcut&, const QString& stepName);

    virtual omuPrimitive* Copy() const;

    // Members
    virtual omuPrimitive* GetMagnitude() const;
    virtual omuPrimitive* GetMagnitudeState() const;

    static const char *TypeName(void) { return "DistributedBCState"; }
};

class kbcKDistributedBCIntObj: public kbcKBCIntObj
{
public:
    kbcKDistributedBCIntObj();
    kbcKDistributedBCIntObj(const kbcKBCShortcut&);

    virtual omuPrimitive* Copy() const;

    // Members
    omuPrimitive* GetFixed() const;

    // Hooks from the base class
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                           kbcCBC & bc, kbcCBCState & state, bool beingCreated,
						   bool useComplex);
    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                           kbcCBC & bc,kbcCBCState & state, bool beingCreated,
		                                   const QString modelName);

    static const char *TypeName(void) { return "DistributedBC"; }
};

#endif  // #ifdef kbcKDistributedBCIntObj_h
