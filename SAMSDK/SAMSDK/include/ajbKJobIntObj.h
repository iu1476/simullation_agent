/* -*- mode: c++ -*- */
#ifndef ajbKJobIntObj_h
#define ajbKJobIntObj_h

// Includes

// Begin Local Includes
#include <ajbCJob.h>
#include <basShortcut.h>
#include <omuMemberIntObj.h>
#include <ajbCMessage.h>

// Forward declarations
class ftrCmdClient;
class basNewModel;

basSHORTCUT_DECL(ajbCJob, ajbKJobShortcut);
basMEMBER_SHORTCUT_DECL(ajbCJob, ajbCListMessage, ajbKMessagesInJobShortcut);

class ajbKJobIntObj : public omuMemberIntObj
{
public:
    ajbKJobIntObj(const omuShortcut&, const ajbCJob&);
    ajbKJobIntObj(const ajbCJob&);
    ajbKJobIntObj(const ajbKJobShortcut&);
    virtual omuPrimitive* Copy() const;
    QString Repr() const;

    // Methods
    static const char* TypeName();
    omuPrimitive* Submit(omuArguments&);
    omuPrimitive* Message(omuArguments&);
    omuPrimitive* Kill(omuArguments&);
    omuPrimitive* WaitForCompletion(omuArguments&);
    omuPrimitive* StampInputFile(omuArguments&);

    // Member functions
    omuPrimitive* GetInputType() const;
    omuPrimitive* GetType() const;

    // Submission
    omuPrimitive* GetQueue() const;
    omuPrimitive* GetAtTime() const;
    omuPrimitive* GetWaitMinutes() const;
    omuPrimitive* GetWaitHours() const;

    // General
    omuPrimitive* GetUserSubroutine() const;
    omuPrimitive* GetScratch() const;

    // Memory
    omuPrimitive* GetMemory() const;
    omuPrimitive* GetMemoryUnits() const;
    omuPrimitive* GetGetMemoryFromAnalysis() const;
    omuPrimitive* GetDeprecatedMemory() const;

    // Parallelization
    omuPrimitive* GetNumCpus() const;
    omuPrimitive* GetParallelizationMethodStandard() const;
    omuPrimitive* GetParallelizationMethodExplicit() const;
    omuPrimitive* GetNumDomains() const;
    omuPrimitive* GetMultiprocessingMode() const;
    omuPrimitive* GetActivateLoadBalancing() const;

    // Precision
    omuPrimitive* GetExplicitPrecision() const;
    omuPrimitive* GetNodalOutputPrecision() const;
    omuPrimitive* GetStatus() const;
    omuPrimitive* GetEnvironment() const;

    // Messages
    omuPrimitive* GetListMessage() const;

    // Query
    const ajbKJobShortcut& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;
    virtual QString CommandPath(const QString& path, const QString& method,
        omuArguments& args) const;
    const ajbCJob& GetJob() { return jobCOW.Get(); }

    // Helper
    static void ReadStringOrNone(
        omuArguments&, QString&, const QString&);

    static void ParseOptionalArguments1(omuArguments& args, ajbCJob* job);
    static void ParseOptionalArguments2(omuArguments& args, ajbCJob* job);

protected:
    // Auxiliary methods
    omuPrimitive* AppendMessage(const ajbCMessage& messageToAppend);
    QString JobContainerPath() const;

    ajbKJobShortcut shortcut;

    // Command Client (TEMPORARY)
    ftrCmdClient* SetCmdClient(basNewModel&, const QString& modelName);

    ajbCJobCOW jobCOW;

private:
    void DefineMethodsMembers();
};

class ajbKModelJobIntObj : public ajbKJobIntObj
{
public:

    ajbKModelJobIntObj(const omuShortcut&, const ajbCModelJob&);
    ajbKModelJobIntObj(const ajbKJobShortcut&);

    virtual omuPrimitive* Copy() const;

    // Methods

    static const char* TypeName();
    omuPrimitive* WriteJobKeywords(omuArguments&);
    omuPrimitive* WriteModelKeywords(omuArguments&);
    omuPrimitive* InputFile(omuArguments&);
    omuPrimitive* SetParameters(omuArguments&);
    omuPrimitive* NastranInputFile(omuArguments&);

    // Member functions

    // General
    omuPrimitive* GetModel() const;
    omuPrimitive* GetDescription() const;
    omuPrimitive* GetAnalysisType() const;
    omuPrimitive* GetStatus() const;

    // Preprint
    omuPrimitive* GetEchoPrint() const;
    omuPrimitive* GetModelPrint() const;
    omuPrimitive* GetContactPrint() const;
    omuPrimitive* GetHistoryPrint() const;

private:
    void DefineMethodsMembers();
    int maxTeachingNodes();
};

class ajbKInputFileJobIntObj : public ajbKJobIntObj
{
public:
    ajbKInputFileJobIntObj(const ajbKJobShortcut&);

    virtual omuPrimitive* Copy() const;

    // Methods
    static const char* TypeName();
    omuPrimitive* SetParameters(omuArguments&);

    // Member functions
    omuPrimitive* GetInputFileName() const;
    omuPrimitive* GetAnalysisType() const;
    omuPrimitive* GetStatus() const;
};

#endif  // #ifdef ajbKJobIntObj_h