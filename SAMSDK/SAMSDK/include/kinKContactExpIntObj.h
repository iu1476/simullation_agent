/* -*- mode: c++ -*- */
#ifndef kinKContactExpIntObj_h
#define kinKContactExpIntObj_h

// Includes

// Begin Local Includes

#include <kinKInteractionIntObj.h>
#include <kinCContactExp.h>

// Forward declarations

class kinKContactExpIntObj: public kinKInteractionIntObj
{
  public:

    kinKContactExpIntObj(const kinKInteractionShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

    // Methods

    // Members
    omuPrimitive* GetIncludedPairs();
    omuPrimitive* GetExcludedPairs();
    omuPrimitive* GetContactPropertyAssignments();
    omuPrimitive* GetSurfThickAssign();
    omuPrimitive* GetSurfOffsetAssign();
    omuPrimitive* GetSurfFeatureAssign();
    omuPrimitive* GetMasterSlaveAssign();

    //Methods
    omuPrimitive* Report(omuArguments& );

  private:

    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[8];
};




class kinKContactExpStateIntObj: public kinKInteractionStateIntObj
{
  public:

    kinKContactExpStateIntObj(
	const kinKInteractionShortcut&, const QString& step);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

    // Methods

    // Members

  private:

    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[1];
    static omuInterfaceObj::memberTable stateMembers[1];
};

#endif  // #ifdef kinKContactExpIntObj_h
