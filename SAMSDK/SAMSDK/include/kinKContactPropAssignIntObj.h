/* -*- Mode: c++ -*- */
#ifndef kinKContactPropAssignmentIntObj_h
#define kinKContactPropAssignmentIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kinKContactPropAssignmentIntObj.h
//
// Description:  Contact property assignment int obj class
//

// Includes

// Begin Local Includes

#include <kinKAssignmentIntObj.h>
#include <kinCContactExp.h>
#include <kinKInteractionShortcut.h>

// Forward declarations

// Class definition

class kinKContactPropAssignmentIntObj: public kinKAssignmentIntObj
{
  public:

    kinKContactPropAssignmentIntObj(const omuShortcut &sc,
                                     const kinKInteractionShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

    virtual void ChangeValues(omuArguments&, kinCContactExp& c);
    virtual void AppendValues(omuArguments&, kinCContactExp& c);
    virtual void DeleteValues(const cowListInt&,
                              kinCContactExp& c);


  private:

    void SetCPAMethodsMembers();

    static omuInterfaceObj::methodTable cpaMethods[1];
    static omuInterfaceObj::memberTable cpaMembers[1];
};

class kinKContactPropAssignmentStateIntObj: public kinKAssignmentStateIntObj
{
  public:

    kinKContactPropAssignmentStateIntObj(
        const omuShortcut &sc,
        const kinKInteractionShortcut&, const QString& stepName);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

  private:

    void SetCPAStateMethodsMembers();

    static omuInterfaceObj::methodTable cpaStateMethods[1];
    static omuInterfaceObj::memberTable cpaStateMembers[1];
};

#endif  // #ifdef kinKContactPropAssignmentIntObj_h



