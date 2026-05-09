/* -*- mode: c++ -*- */
#ifndef kprGStepContainerProxy_h
#define kprGStepContainerProxy_h

// Includes

// Begin Local Includes

#include <qryGInclusiveDictProxy.h>
#include <cowListBool.h>
#include <cow2DArrayString.h>
#include <kprCTypeUtils.h>

// Forward declarations

class kprGStepProxy;

// Class definition

class kprGStepContainerProxy : public qryGInclusiveDictProxy
{
public:

    kprGStepContainerProxy();
    kprGStepContainerProxy(const qryGContext& context);
    ~kprGStepContainerProxy();

    // *** WARNING *** Code that calls GetStep is also 
    // responsible for deleting the resulting kprGStepProxy
    // after its use.

    kprGStepProxy* GetStep(const QString&);

    QString GetNlgeom(); // Name of the step where nlgeom begins

    QString FirstGeneralAnalysisStep();
    QString LastGeneralAnalysisStep();
    QString LastPerturbationStep();
    cowListString UnsuppressedKeys();
    cowListBool SuppressionList();
    kprCAnalysisProductEnm AnalysisProduct();
    bool HasUnsuppressedAnalysisStep()
    {
        return AnalysisProduct() != kprC_UNDEFINED_ANALYSIS;
    }

    static QString initialStepProc();

protected:

    // Function for updating private members when data members are updated

    virtual void NotifyHook(bool);

    void ComputeNlgeomStart();
    QString nlgeomStart;
};

class kprGUnsuppressedAnalysisStepContainerProxy : public kprGStepContainerProxy
{
public:

    kprGUnsuppressedAnalysisStepContainerProxy();
    kprGUnsuppressedAnalysisStepContainerProxy(const qryGContext& context);
    ~kprGUnsuppressedAnalysisStepContainerProxy();

    virtual cowListString Keys();
};

class kprGUnsuppressedStepContainerProxy : public kprGStepContainerProxy
{
public:

    kprGUnsuppressedStepContainerProxy();
    kprGUnsuppressedStepContainerProxy(const qryGContext& context);
    ~kprGUnsuppressedStepContainerProxy();

    virtual cowListString Keys();

};

#endif  // #ifdef kprGStepContainerProxy_h