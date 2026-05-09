/* -*- Mode: c++ -*- */
#ifndef kinKAssignmentIntObj_h
#define kinKAssignmentIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kinKAssignmentIntObj.h
//
// Description:  Assignment int obj base class
//

// Includes

// Begin Local Includes

#include <omuInterfaceObj.h>
#include <kinCContactExp.h>
#include <kinKInteractionShortcut.h>
#include <cowListInt.h>

// Forward declarations
class omuShortcut;
class omuPrimTuple;


// Class definition

class kinKAssignmentIntObj: public omuInterfaceObj
{
  public:

    kinKAssignmentIntObj(const omuShortcut &sc,
                          const kinKInteractionShortcut&);
    virtual omuPrimitive* Copy() const = 0;

    static const char *TypeName();

    virtual void ChangeValues(
        omuArguments& args, kinCContactExp& c)=0;
    virtual void AppendValues(
        omuArguments& args, kinCContactExp& c)=0;
    virtual void DeleteValues(const cowListInt&,
                              kinCContactExp& c)=0;
    

    // Method functions

    omuPrimitive* ChangeValuesInStep(omuArguments&);
    omuPrimitive* AppendInStep(omuArguments&);
    omuPrimitive* Delete(omuArguments&);

    // member functions

    // Helper funcs
    static void ReadAssignment(        
        omuArguments& , 
        const QString& cmdString, 
        kinCRegionPairArray& , 
        mdlPropStringArray& );

    static void ReadPairStringAssignment(
        omuPrimTuple& tupleAssign, 
        kinCRegionPairArray& , 
        mdlPropStringArray&); 
    
    // inherited method to modify command path to trigger query
    virtual QString CommandPath(const QString &, 
                                   const QString &,
                                   omuArguments &) const;

  protected:

    QString ModelName() const;
    kinKInteractionShortcut interactionShortcut;

  private:

    void SetAttribMethodsMembers();

    static omuInterfaceObj::methodTable attribMethods[4];
    static omuInterfaceObj::memberTable attribMembers[1];
};

class kinKAssignmentStateIntObj: public omuInterfaceObj
{
  public:

    kinKAssignmentStateIntObj(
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

    void SetAttribStateMethodsMembers();

    static omuInterfaceObj::methodTable attribStateMethods[1];
    static omuInterfaceObj::memberTable attribStateMembers[1];
};

#endif  // #ifdef kinKAssignmentIntObj_h



