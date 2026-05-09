/* -*- Mode: c++ -*- */
#ifndef kinKStdAssignmentIntObj_h
#define kinKStdAssignmentIntObj_h


// Includes


// Begin Local Includes
#include <cowListInt.h>
#include <kinCContactStd.h>
#include <kinKInteractionShortcut.h>
#include <omuInterfaceObj.h>


// Forward declarations
class omuShortcut;
class omuPrimTuple;


// Class definition
class kinKStdAssignmentIntObj: public omuInterfaceObj
{
  public:

    kinKStdAssignmentIntObj(const omuShortcut &sc,
                          const kinKInteractionShortcut&);
    virtual omuPrimitive* Copy() const = 0;

    static const char *TypeName();

    virtual void ChangeValues(omuArguments& args, kinCContactStd& c) = 0;
    virtual void AppendValues(omuArguments& args, kinCContactStd& c) = 0;
    virtual void DeleteValues(const cowListInt&, kinCContactStd& c) = 0;


    // Method functions

    omuPrimitive* ChangeValuesInStep(omuArguments&);
    omuPrimitive* AppendInStep(omuArguments&);
    omuPrimitive* Delete(omuArguments&);

    // inherited method to modify command path to trigger query
    virtual QString CommandPath(const QString &,
	    const QString &, omuArguments &) const;

  protected:

    QString ModelName() const;
    kinKInteractionShortcut interactionShortcut;

  private:

    void SetAttribMethodsMembers();

    static omuInterfaceObj::methodTable attribMethods[4];
    static omuInterfaceObj::memberTable attribMembers[1];
};

class kinKStdAssignmentStateIntObj: public omuInterfaceObj
{
  public:

    kinKStdAssignmentStateIntObj(
        const omuShortcut &sc,
        const kinKInteractionShortcut&, const QString& stepName);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

  protected:

    QString ModelName() const;
    kinKInteractionShortcut interactionShortcut;
    QString stepName;

  private:

    void SetAttribStateMethodsMembers();

    static omuInterfaceObj::methodTable attribStateMethods[1];
    static omuInterfaceObj::memberTable attribStateMembers[1];
};

#endif
