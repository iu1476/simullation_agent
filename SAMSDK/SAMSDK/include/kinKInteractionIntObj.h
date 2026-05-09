/* -*- Mode: c++ -*- */
#ifndef kinKInteractionIntObj_h
#define kinKInteractionIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kinKInteractionIntObj.h
//
// Description:  Interaction interface object.
//

// Includes

// Begin Local Includes

#include <omuMemberIntObj.h>
#include <kinKInteractionShortcut.h>
#include <kinCInteraction.h>

// Forward declarations

class rgnCRegion;

// Class definition

class kinKInteractionIntObj: public omuMemberIntObj
{
  public:
    // Warning use of this constructor does NOT set the shortcut...
    kinKInteractionIntObj();
    kinKInteractionIntObj(const kinKInteractionShortcut&);
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static const char *TypeName();

    // Method functions

    omuPrimitive* Deactivate(omuArguments&);
    omuPrimitive* Move(omuArguments&);
    omuPrimitive* Reset(omuArguments&);
    omuPrimitive* Suppress();
    omuPrimitive* Resume();
    omuPrimitive* UpgradeMdb(omuArguments&);


    // TO DO: The interaction interface objects and the model fragment
    // need to be rewritten in the style of loads/bc/field.  The interface
    // objects will do all the work.  Model fragment will create
    // an interface object pointer and access everything through it.
    // Once this is done, the following methods can be non-static.
    static QString FirstGeneralAnalysisStep(const QString& modelName);
    static void FirstGeneralAnalysisStepType(const QString& modelName,
                                             QString& rtnName,
                                             typTypeTag& rtnType);
    static void CheckInteractionType(typTypeTag interactionType,
				     const QString& createStepName,
				     const QString& modelName);

    // member functions

    omuPrimitive* GetCategory() const;
    omuPrimitive* GetHistory()  const;
    omuPrimitive* GetSuppress() const;
    omuPrimitive* GetField() const;

    const kinKInteractionShortcut& Shortcut() const { return shortcut; }
    const omuShortcut &BaseShortcut() const { return shortcut; }
    void SetShortcut (const kinKInteractionShortcut& sc)
    { shortcut = sc; SetMemShortcut(sc); }

    static void DeleteDanglingRegionsStatic(basMdb&, const rgnCRegionList&, 
        basNewModelShortcut& );

  protected:

    QString ModelName() const;
    void DeleteDanglingRegions(basMdb&, const rgnCRegionList&);

    kinKInteractionShortcut shortcut;

  private:

    void SetInteractionMethodsMembers();

    static omuInterfaceObj::methodTable interactionMethods[7];
    static omuInterfaceObj::memberTable interactionMembers[4];
};

class kinKInteractionStateIntObj: public omuInterfaceObj
{
  public:

    kinKInteractionStateIntObj(const kinKInteractionShortcut&, const QString& stepName);
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static const char *TypeName();

    // No Method functions

    // member functions

    omuPrimitive* GetStatus()   const;  // Return propagation status

    const kinKInteractionShortcut& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const { return bsc; }

  protected:

    QString ModelName() const; // HACK

    kinKInteractionShortcut shortcut;
    omuShortcut bsc; // Used for Path - set in constructor
    QString stepName;

  private:

    void SetInteractionStateMethodsMembers();

    static omuInterfaceObj::methodTable interactionStateMethods[1];
    static omuInterfaceObj::memberTable interactionStateMembers[2];
};

#endif  // #ifdef kinKInteractionIntObj_h
