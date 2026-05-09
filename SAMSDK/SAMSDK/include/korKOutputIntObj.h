/* -*- mode: c++ -*- */
#ifndef korKOutputIntObj_h
#define korKOutputIntObj_h
///////////////////////////////////////////////////////////////////////////////
//
//  File name: korKOutputIntObj.h
//
//  Description:  This class is used to hold the output output ids for an 
//  output output.
//

// Includes

// Begin local includes 

#include <korKOutputShortcut.h>
#include <omuMemberIntObj.h>

// Forward declarations

class basMdb;
class korCOutput;

// Class definition

class korKOutputIntObj: public omuMemberIntObj 
{
  public:

    korKOutputIntObj();
    korKOutputIntObj(const korKOutputShortcut&);
//    ~korKOutputIntObj();
    virtual omuPrimitive* Copy() const = 0;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    // Method functions

    omuPrimitive* Deactivate(omuArguments&);
    omuPrimitive* Move(omuArguments&);
    omuPrimitive* Reset(omuArguments&);
    omuPrimitive* Suppress();
    omuPrimitive* Resume();
    omuPrimitive* ModifyParameters(omuArguments&);

    virtual omuPrimitive* SetParameters(omuArguments&) = 0;

    //  Members

    omuPrimitive* GetBoltLoad() const;
    omuPrimitive* GetRegion() const;
    omuPrimitive* GetSectionPoints() const;
    omuPrimitive* GetRebar() const;
    omuPrimitive* GetConnectors() const;
    omuPrimitive* GetFasteners() const;
    omuPrimitive* GetInteractions() const;
    omuPrimitive* GetSuppress() const;
    omuPrimitive* GetFilter() const;
    omuPrimitive* GetLayupNames() const;
    omuPrimitive* GetLayupLocationMethod() const;
    omuPrimitive* GetOutputAtPlyTop() const;
    omuPrimitive* GetOutputAtPlyMid() const;
    omuPrimitive* GetOutputAtPlyBottom() const;


    // Helper functions
    const korKOutputShortcut& Shortcut() const { return shortcut; }
    const omuShortcut &BaseShortcut() const { return shortcut; }
    void SetShortcut (const korKOutputShortcut& sc) { 
        shortcut = sc; SetMemShortcut(sc); }

    static const char *TypeName(void) { return "OutputRequest"; }

    // Hook Methods
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
						   korCOutput &output,
						   korCOutputState &state,
						   bool beingCreated,
                                                   typTypeTag procedureType);

    virtual void ReadNonPropagatingParametersFromArgs(basNewModelShortcut modelSc,
						      omuArguments &args,
						      korCOutput &output,
						      korCOutputState &state,
						      bool beingCreated);

    virtual void ReadRegion(omuArguments& args, 
			    const QString &modelName,
			    korCOutput& output);

  protected:

    virtual QString ModelName() const = 0;

    // Data members

    korKOutputShortcut shortcut;

    bool isModelDomain;

  private:

    // Convenience method for sorting -- infrastructure deficiency
    void Sort(clsxp1DArrayInt&);
    void Sort(clsxp1DArrayListString&);

    void SetMethodsMembers();

    static omuInterfaceObj::methodTable outputMethods[];
    static omuInterfaceObj::memberTable outputMembers[];
};

class korKOutputStateIntObj: public omuInterfaceObj
{
  public:

    korKOutputStateIntObj(
        const korKOutputShortcut&, const QString& stepName);
    virtual omuPrimitive* Copy() const = 0;

    virtual omuPrimWrapper* ConstGetWrapper() const;

    // No Method functions
   
    // member functions

    omuPrimitive* GetFrequency() const;
    omuPrimitive* GetFrequencyState() const;
    omuPrimitive* GetNumIntervals() const;
    omuPrimitive* GetNumIntervalsState() const;
    omuPrimitive* GetTimeInterval() const;
    omuPrimitive* GetTimeIntervalState() const;
    omuPrimitive* GetModes() const;
    omuPrimitive* GetModesState() const;
    omuPrimitive* GetTimePoint() const;
    omuPrimitive* GetTimePointState() const;
    omuPrimitive* GetVariables() const;
    omuPrimitive* GetVariablesState() const;
    omuPrimitive* GetFrequencyType() const;

    omuPrimitive* GetStatus()         const;  // Return propagation status

    static const char *TypeName(void) { return "OutputRequestState"; }


  protected:

    virtual QString ModelName() const = 0;

    korKOutputShortcut shortcut;
    QString stepName;

  private:

    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable outputStateMethods[];
    static omuInterfaceObj::memberTable outputStateMembers[];
};


#endif
