/* -*- mode: c++ -*- */
#ifndef kprKAnalysisStepIntObj_h
#define kprKAnalysisStepIntObj_h
// Includes

// Begin Local Includes

#include <kprKStepIntObj.h>
#include <kprCAnalysisStep.h>

// Forward declarations 

class kprKAnalysisStep;

// Class definition

class kprKAnalysisStepIntObj : public kprKStepIntObj
{
public:

    kprKAnalysisStepIntObj(
        const basNewModelShortcut&, const kprKStepShortcut&);
    ~kprKAnalysisStepIntObj();

    virtual omuPrimitive* Copy() const;

    static const char* TypeName();

    omuPrimitive* GetMatrixSolver() const;
    omuPrimitive* GetMatrixStorage() const;
    omuPrimitive* GetConvertSDI() const;

    omuPrimitive* UpgradeMdb(omuArguments&);

    const kprCAnalysisStep& ConstGetStep() const;

    static void ReadSolverInput(omuArguments&, QString&);
    static void ReadDescription(omuArguments&, QString&);
    static void ReadNlgeom(omuArguments&,
        kprCStep::NlgeomEnm&,
        const cowListString& stepKeys,
        const QString& lastUnchangedStepName);
    static void ReadSolver(omuArguments&, kprCStep::MatrixSolverEnm&,
        kprCStep::MatrixStorageEnm& matrixStorage);
    static void ReadConvertSDI(omuArguments&, kprCStep::ConvertSDIEnm&);

    static void UpdateStepFragmentLeaf(kprCAnalysisStep& step);

private:
    static omuInterfaceObj::methodTable pmethods[2];
    static omuInterfaceObj::memberTable pmembers[4];
};

#endif  // #ifdef kprK_AnalysisStepIntObj_h
