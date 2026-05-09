/*   -*- mode: c++ -*-   */
#ifndef korCFieldOutput_h
#define korCFieldOutput_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: korCFieldOutput.h
//
// Description:  FieldOutput base class definition.  Both the propagating
//               and non-propagating portions of the FieldOutput base class
//               are defined here.
//

// Includes

// Begin local includes

#include <korCOutput.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition for FieldOutput state class

class korCFieldOutputState : public korCOutputState
{
public:

    korCFieldOutputState(typTypeTag proc);
    virtual korCOutputState* Copy() const;

    virtual bool IsField() const { return true; }

    virtual bool ValidOutputType(korCTypeEnm outputType, const kprCStep& step) const;

    virtual void AssertValid() const;

    // Convenience method to "clean up" output variables as needed
    virtual void ReconstructVariables(typTypeTag procedureType) {}

    // Convenience method to convert symbols to variables
    virtual void ConvertVariablesSymbolToVariables(typTypeTag procedureType)
    {
        ConvertSymbolToVariables(procedureType, true);
    }
    virtual void ConvertVariablesToVariablesSymbol(typTypeTag procedureType)
    {
        ConvertVariablesToSymbol(procedureType, true);
    }

    virtual cowListString GetInvalidVariables(
        const cowListString&, typTypeTag procedureType) const;
    virtual cowListString GetInvalidVariables(typTypeTag procedureType) const {
        return GetInvalidVariables(variables.ConstGet(), procedureType);
    }

    // Used by step replacement mechanism to retain attributes
    virtual void ChangeFrequencyType(kprCStep& step);

    // Services

    virtual void Modify(const korCOutputState&);
    virtual void Propagate();
    virtual bool IsModified() const;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();




    // Propagating Data members
    mdlPropBool timeMarks;

    static const char* fieldOutputStateCmd();

    // DDB persistence
    korCFieldOutputState(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(korCFieldOutputState, cowVirtual);



// Class definition for the complete FieldOutput class

class korCFieldOutput : public korCOutput
{
    friend class kprCPropagatingContainer<korCFieldOutput>;

public:

    korCFieldOutput();

    virtual korCOutput* Copy() const;

    const korCFieldOutputState& ConstGetState(const QString& stepName) const;

    virtual bool IsField() const { return true; }

    void UpdateRecurranceType(); // DO NOT USE: database upgrade & ifr only

    // members
    bool directions;

    // defaults
    static inline bool directionsDef();

    // Command Strings
    static const char* directionsCmd();
    static const char* timeMarksCmd();
    static const char* timeMarksStateCmd();
    static const char* constructorCmd();
    static const char* fieldOutputCmd();
    static const char* upgradeOperationCmd();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();




    // DDB persistence
    korCFieldOutput(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

inline bool
korCFieldOutput::directionsDef() {
    return true;
}

// Macros

COWARRAYCOW2_DECL(korCFieldOutput, cowVirtual);

COWLIST_ITER_DECL(korCFieldOutput, korCListFieldOutput);

#endif /* korCFieldOutput_h */