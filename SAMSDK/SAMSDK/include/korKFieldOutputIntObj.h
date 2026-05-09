/* -*- mode: c++ -*- */
#ifndef korKFieldOutputIntObj_h
#define korKFieldOutputIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: korKFieldOutputIntObj.h
//
// Description:  FieldOutput interface object.
//

// Includes

// Begin Local Includes
#include <korKOutputIntObj.h>

// Forward declarations 

// Class definition

class korKFieldOutputIntObj: public korKOutputIntObj
{
  public:

    korKFieldOutputIntObj();
    korKFieldOutputIntObj(const korKOutputShortcut&,
                           const korKFieldOutputShortcut&);

    virtual omuPrimitive* Copy() const { return new korKFieldOutputIntObj(*this); }

    virtual omuPrimitive* SetParameters(omuArguments&);

    omuPrimitive* UpgradeMdb(omuArguments&);
    
    // Helper functions
    const korKFieldOutputShortcut& Shortcut() const { return fieldShortcut; }
    const omuShortcut &BaseShortcut() const { return fieldShortcut; }
    void SetShortcut (const korKFieldOutputShortcut& sc, const korKOutputShortcut &bsc) {
		fieldShortcut = sc; SetMemShortcut(sc); korKOutputIntObj::SetShortcut( bsc );}

	       

    // Hooks from the base class
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
						   korCOutput & output,
						   korCOutputState & state,
						   bool beingCreated,
                                                   typTypeTag procedureType);

    virtual void ReadNonPropagatingParametersFromArgs(basNewModelShortcut modelSc,
						      omuArguments &args,
						      korCOutput & output,
						      korCOutputState & state,
						      bool beingCreated);

    // Members
    omuPrimitive* GetDirections() const;

    static const char *TypeName(void) { return "FieldOutputRequest"; }

  protected:

    virtual QString ModelName() const {return fieldShortcut.ModelShortcut().Name(); }

  private:

    korKFieldOutputShortcut fieldShortcut;

    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[2];
};

class korKFieldOutputStateIntObj: public korKOutputStateIntObj
{
  public:

    korKFieldOutputStateIntObj(const korKOutputShortcut&,
                                const korKFieldOutputShortcut&,
			        const QString& stepName);

    virtual omuPrimitive* Copy() const {return new korKFieldOutputStateIntObj(*this); }

    // Members
    omuPrimitive* GetTimeMarks() const;
    omuPrimitive* GetTimeMarksState() const;

    static const char *TypeName(void) { return "FieldOutputRequestState"; }
    const omuShortcut& BaseShortcut() const { return bsc; }

  protected:

    virtual QString ModelName() const {return fieldShortcut.ModelShortcut().Name(); }

  private:

    korKFieldOutputShortcut fieldShortcut;
    omuShortcut bsc; // Used for Path - set in constructor

    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[1];
    static omuInterfaceObj::memberTable stateMembers[3];
};


#endif  // #ifdef korKFieldOutputIntObj_h
