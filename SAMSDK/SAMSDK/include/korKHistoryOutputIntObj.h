/* -*- mode: c++ -*- */
#ifndef korKHistoryOutputIntObj_h
#define korKHistoryOutputIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: korKHistoryOutputIntObj.h
//
// Description:  HistoryOutput interface object.
//

// Includes

// Begin Local Includes
#include <korKOutputIntObj.h>

// Forward declarations 

// Class definition

class korKHistoryOutputIntObj: public korKOutputIntObj
{
  public:

    korKHistoryOutputIntObj();
    korKHistoryOutputIntObj(const korKOutputShortcut&,
                             const korKHistoryOutputShortcut&);

    virtual omuPrimitive* Copy() const { return new korKHistoryOutputIntObj(*this); }
    virtual omuPrimitive* SetParameters(omuArguments&);

    omuPrimitive* UpgradeMdb(omuArguments&);

    const korKHistoryOutputShortcut& Shortcut() const { return historyShortcut; }
    const omuShortcut &BaseShortcut() const { return historyShortcut; }
    void SetShortcut (const korKHistoryOutputShortcut& sc, const korKOutputShortcut &bsc) {
		historyShortcut = sc; SetMemShortcut(sc); korKOutputIntObj::SetShortcut( bsc );}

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
    virtual void VerifySensorRegion(const korCHistoryOutput& eo, const basMdb& mdb, const QString& modelName) const;

    // Members
    omuPrimitive* GetContourIntegral() const;
    omuPrimitive* GetNumberOfContours() const;
    omuPrimitive* GetContourType() const;
    omuPrimitive* GetKFactorDirection() const;
    omuPrimitive* GetIntegratedOutputSection() const;
    omuPrimitive* GetSprings() const;
    omuPrimitive* GetSensor() const;
    omuPrimitive* GetUseGlobal() const;


    static const char *TypeName(void) { return "HistoryOutputRequest"; }

    
  protected:

    virtual QString ModelName() const { return historyShortcut.ModelShortcut().Name(); }

  private:

    korKHistoryOutputShortcut historyShortcut;

    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[9];
};

class korKHistoryOutputStateIntObj: public korKOutputStateIntObj
{
  public:

    korKHistoryOutputStateIntObj(const korKOutputShortcut&,
                                  const korKHistoryOutputShortcut&,
			          const QString& stepName);

    virtual omuPrimitive* Copy() const {return new korKHistoryOutputStateIntObj(*this); }

    // Members
    omuPrimitive* GetTimeMarks() const;
    omuPrimitive* GetTimeMarksState() const;

    static const char *TypeName(void) { return "HistoryOutputRequestState"; }
    const omuShortcut& BaseShortcut() const { return bsc; }

  protected:

    virtual QString ModelName() const { return historyShortcut.ModelShortcut().Name(); }

  private:

    korKHistoryOutputShortcut historyShortcut;
    omuShortcut bsc; // Used for Path - set in constructor
    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[1];
    static omuInterfaceObj::memberTable stateMembers[3];
};


#endif  // #ifdef korKHistoryOutputIntObj_h
