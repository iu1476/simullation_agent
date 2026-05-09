/*   -*- mode: c++ -*-   */
#ifndef korCHistoryOutput_h
#define korCHistoryOutput_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: korCHistoryOutput.h
//
// Description:  HistoryOutput base class definition.  Both the propagating
//               and non-propagating portions of the HistoryOutput base class
//               are defined here.
//

// Includes

// Begin local includes

#include <korCOutput.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for HistoryOutput state class

class korCHistoryOutputState: public korCOutputState
{
  public:

    korCHistoryOutputState(typTypeTag proc);
    virtual korCOutputState* Copy() const;

    virtual bool IsField() const { return false; }
    virtual void AssertValid() const;

    virtual bool ValidOutputType(korCTypeEnm outputType, const kprCStep& step) const;

    virtual bool ValidInAnalysisProcedure( const kprCStep&,
					  const bool canUseBaseState = true) const;

    // Convenience method to "clean up" output variables as needed
    virtual void ReconstructVariables(typTypeTag procedureType);

    // Convenience method to convert preselect symbols to variables
    virtual void ConvertVariablesSymbolToVariables(typTypeTag procedureType)
      { ConvertSymbolToVariables(procedureType, false); }
    virtual void ConvertVariablesToVariablesSymbol(typTypeTag procedureType)
      { ConvertVariablesToSymbol(procedureType, false); }

    virtual cowListString GetInvalidVariables(
        const cowListString&, typTypeTag procedureType) const;
    virtual cowListString GetInvalidVariables(typTypeTag procedureType) const {
        return GetInvalidVariables(variables.ConstGet(), procedureType); }

    // Used by step replacement mechanism to retain attributes
    virtual void ChangeFrequencyType(kprCStep& step);

    // Services
    virtual void Modify(const korCOutputState&);
    virtual void Propagate();
    virtual bool IsModified() const;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    // Members
    mdlPropBool timeMarks;

    static const char* historyOutputStateCmd();

    // DDB persistence
    korCHistoryOutputState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    static void CowDtor( clsIntCOW* cow );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(korCHistoryOutputState, cowVirtual);



// Class definition for the complete HistoryOutput class

class korCHistoryOutput: public korCOutput
{
    friend class kprCPropagatingContainer<korCHistoryOutput>;

  public:

    korCHistoryOutput();

    virtual korCOutput* Copy() const;

    virtual korCDomainTypeEnm DomainType() const;

    virtual void AssertValid() const;
    void AssertValidVariables(const korCStateQuad&) const;

    virtual bool ValidInAnalysisProcedure(const kprCStep&,
			   const bool canUseBaseState = true) const;

    virtual void ClearNonFlowParameters();

    // Enum
    enum ContourTypeEnm { J_INTEGRAL, C_INTEGRAL, T_STRESS, K_FACTORS };
    enum KFactorDirectionEnm { MTS, MERR, KII0 };

    virtual bool IsField() const { return false; }
    void ClearHistoryDomains(); // clear domain members which only exist in history output

    const korCHistoryOutputState& ConstGetState(const QString& stepName) const;
    // Command Strings
    static const char* constructorCmd();
    static const char* historyOutputCmd();
    static const char* contourIntegralCmd();
    static const char* numberOfContoursCmd();
    static const char* contourTypeCmd();
    static const char* kFactorDirectionCmd();
    static const char* integratedOutputSectionCmd();
    static const char* springsCmd();
    static const char* sensorCmd();
    static const char* timeMarksCmd();
    static const char* timeMarksStateCmd();
    static const char* useGlobalCmd();
    static const char* useXFEMCmd();

    // defaults
    static inline ContourTypeEnm contourTypeDef();
    static inline KFactorDirectionEnm kFactorDirectionDef();
    static inline bool sensorDef();
    static inline bool useGlobalDef();
    static inline bool useXFEMDef();

    // data members for domain
    QString integratedOutputSection;
    clsxp1DArrayListString springs; // May be of the form PartInst.Spring
    bool sensor;
    bool useGlobal;

    // data members for contour integral
    bool useXFEM;
    QString contourIntegral;
    int numberOfContours;
    ContourTypeEnm contourType;
    KFactorDirectionEnm kFactorDirection;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();




    // DDB persistence
    korCHistoryOutput( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    static void CowDtor( clsIntCOW* cow );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

typedef omuPrimEnum<korCHistoryOutput::ContourTypeEnm,1> korCContourTypeConst;
typedef omuPrimEnum<korCHistoryOutput::KFactorDirectionEnm,1> korCKFactorDirectionConst;

inline korCHistoryOutput::ContourTypeEnm
korCHistoryOutput::contourTypeDef() {
  return korCHistoryOutput::J_INTEGRAL;
}
inline korCHistoryOutput::KFactorDirectionEnm
korCHistoryOutput::kFactorDirectionDef() {
  return korCHistoryOutput::MTS;
}
inline bool
korCHistoryOutput::sensorDef() {
  return false;
}
inline bool
korCHistoryOutput::useGlobalDef() {
  return true;
}
inline bool
korCHistoryOutput::useXFEMDef() {
  return false;
}

// Macros

COWARRAYCOW2_DECL(korCHistoryOutput, cowVirtual);


COWLIST_ITER_DECL(korCHistoryOutput, korCListHistoryOutput);

#endif /* korCHistoryOutput_h */
