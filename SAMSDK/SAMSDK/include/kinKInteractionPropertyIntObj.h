/* -*- mode: c++ -*- */
#ifndef kinKInteractionPropertyIntObj_h
#define kinKInteractionPropertyIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kinKInteractionPropertyIntObj.h
//
// Description:  Interaction property interface object.
//

// Includes

// Begin Local Includes

#include <omuMemberIntObj.h>
#include <basShortcut.h>

// Forward declarations 

class kinCInteractionProperty;

// Shortcut

basSHORTCUT_DECL(kinCInteractionProperty, kinKInteractionPropertyShortcut);

// Class definition

class kinKInteractionPropertyIntObj: public omuMemberIntObj
{
  public:

    kinKInteractionPropertyIntObj(const kinKInteractionPropertyShortcut&);
    virtual ~kinKInteractionPropertyIntObj();

    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static const char *TypeName();

    // Member functions

    omuPrimitive* GetCategory() const;

    const kinKInteractionPropertyShortcut& Shortcut() const {return shortcut;}
    const omuShortcut &BaseShortcut() const { return shortcut; }

  protected:

    kinKInteractionPropertyShortcut shortcut;

  private:

    static omuInterfaceObj::methodTable ipMethods[1];
    static omuInterfaceObj::memberTable ipMembers[2];
};

#endif  // #ifdef kinKInteractionPropertyIntObj_h
