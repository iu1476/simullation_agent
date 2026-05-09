/* -*- mode: c++ -*- */
#ifndef kprKStepIntObj_h
#define kprKStepIntObj_h

#include <kprKStepShortcut.h>
#include <omuExtendableIntObj.h>
#include <basNewModelShortcut.h>
#include <cowCOW.h>

// Forward declarations 

// Class definition

class kprKStepIntObj : public omuExtendableIntObj<kprKStepIntObj>
{
    friend class omuExtendableIntObj<kprKStepIntObj>;
public:

    kprKStepIntObj(const basNewModelShortcut&, const kprKStepShortcut&);
    ~kprKStepIntObj();

    virtual omuPrimitive* Copy() const;

    omuPrimitive* GeneralSteps(bool forReplacement = false) const;
    omuPrimitive* PerturbationSteps(bool forReplacement = false) const;

    // Members

    omuPrimitive* GetGeneralSteps() const;
    omuPrimitive* GetPerturbationSteps() const;
    omuPrimitive* GetGeneralReplacementSteps() const;
    omuPrimitive* GetPerturbationReplacementSteps() const;
    omuPrimitive* GetDescription() const;
    omuPrimitive* GetSolverInput() const;
    omuPrimitive* GetPrevious() const;
    omuPrimitive* Name();
    omuPrimitive* GetNonmechanical() const;
    omuPrimitive* GetProcedureType() const;
    omuPrimitive* GetExplicit() const;
    omuPrimitive* GetPerturbation() const;
    omuPrimitive* GetNlgeom() const;
    omuPrimitive* GetAllowAdaptiveMeshDomains() const;
    omuPrimitive* GetSuppress() const;

    // Method functions
    omuPrimitive* Suppress();
    omuPrimitive* Resume();

    const kprCStep& ConstGetStep() const;

    const kprKStepShortcut& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const { return shortcut; }

    static const char* TypeName();

    virtual omuPrimWrapper* ConstGetWrapper() const;

protected:

    // Data members

    basNewModelShortcut modelShortcut;
    kprKStepShortcut shortcut;
    const omuShortcut& ConstGetShortcut() const { return shortcut; }
};

#endif  // #ifdef kprK_StepIntObj_h
