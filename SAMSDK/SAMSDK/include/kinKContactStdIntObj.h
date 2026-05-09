/* -*- mode: c++ -*- */
#ifndef kinKContactStdIntObj_h
#define kinKContactStdIntObj_h

// Includes


// Begin Local Includes
#include <kinKContactExpIntObj.h>
#include <kinCContactStd.h>


// Forward declarations


// Class definition
class kinKContactStdIntObj: public kinKContactExpIntObj
{
  public:

    kinKContactStdIntObj(const kinKInteractionShortcut&);
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static const char *TypeName();

    // Methods
    omuPrimitive* SetValues(omuArguments&);

    // Members
    omuPrimitive* GetInitializationAssignments();
    omuPrimitive* GetSmoothingAssignments();
    omuPrimitive* GetGlobalSmoothing() const;

    //Methods
    omuPrimitive* Report(omuArguments& );

  private:

    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[3];
    static omuInterfaceObj::memberTable members[4];
};




class kinKContactStdStateIntObj: public kinKContactExpStateIntObj
{
  public:

    kinKContactStdStateIntObj(
	const kinKInteractionShortcut&, const QString& step);
    virtual omuPrimitive* Copy() const;
//    virtual omuPrimWrapper* ConstGetWrapper() const;

    static const char *TypeName();

    // Methods

    // Members

  private:

    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[1];
    static omuInterfaceObj::memberTable stateMembers[1];
};

#endif
