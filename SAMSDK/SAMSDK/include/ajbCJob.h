#ifndef ajbCJob_h
#define ajbCJob_h

// Begin local includes
#include <ajbCMessage.h>
#include <clsIntCOW.h>
#include <clsUid.h>
#include <cowArrayCOW.h>
#include <omuPrimEnum.h>
#include <typTypeTag.h>

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definitions

class ajbCJob
{
public:

    ajbCJob();
    virtual ajbCJob* Copy() const = 0;

    virtual bool operator==(const ajbCJob&) const;
    virtual bool operator!=(const ajbCJob&) const;

    enum InputEnm { MODEL, INPUT_FILE };
    enum StatusEnm
    {
        NONE, SUBMITTED, RUNNING, COMPLETED, ABORTED, TERMINATED,
        UNKNOWN_STATUS, CHECK_COMPLETED, CHECK_SUBMITTED, CHECK_RUNNING
    };
    enum RunTypeEnm 
    {
        FULL_ANALYSIS, RECOVER, RESTART, SYNTAXCHECK, UNKNOWN_RUNTYPE,
        // The following are for Backward compat ONLY from v67 onward
        DATACHECK, CONTINUE
    };
    enum PhaseEnm 
    {
        BATCHPRE_PHASE, PACKAGER_PHASE, STANDARD_PHASE, EXPLICIT_PHASE,
        CFD_PHASE, CALCULATOR_PHASE, UNKNOWN_PHASE
    };
    // below used both with explicit & odb precision and both internally and with env file to a total of three different symbolic constant types
    enum PrecisionEnm { SINGLE, FORCE_SINGLE, DOUBLE, DOUBLE_CONSTRAINT_ONLY, FULL, DOUBLE_PLUS_PACK };
    // Dead in v68...enum StdMemoryPolicyEnm { MINIMUM, MODERATE, MAXIMUM };
    enum XplParallelizationMethodEnm { LOOP, DOMAIN_MODE }; //"DOMAIN" is a reserved word
    enum MultiprocessingModeEnm { DEFAULT, THREADS, MPI };
    enum MemoryUnits { PERCENTAGE, MEGA_BYTES, GIGA_BYTES };

    virtual void AssertValid() const;
    virtual InputEnm InputType() const = 0;
    virtual StatusEnm ExecutionStatus() const;
    virtual bool PersistentStatus() const;
    virtual cowListString Environment() const; // sam.env in key=value form

    static double convMemSolverToCAE(double memoryBytes);
    static double convMemCAEToSolver(double memoryMegaBytes);
    static void SetDefaultsFromEnvFile(ajbCJob& job);

    // Submission
    RunTypeEnm type;
    QString queue;
    QString atTime;
    int waitMinutes;
    int waitHours;

    // General
    QString userSubroutine;
    QString scratch;
    bool h5;
    bool outputMatrix = false;
    // Memory
    double memory;
    MemoryUnits memoryUnits;
    bool getMemoryFromAnalysis, activateLoadBalancing;

    // Parallelization
    int numCpus;
    XplParallelizationMethodEnm parallelizationMethodExplicit;
    int numDomains;
    MultiprocessingModeEnm multiprocessingMode;


    // Precision
    PrecisionEnm explicitPrecision;
    PrecisionEnm nodalOutputPrecision;

    // Internal (not user data)
    bool knownStatus;

    // Analysis message container
    ajbCListMessage message;

	//FEC
	bool FEC;

    // Defaults
    static inline RunTypeEnm typeDef();
    static inline PrecisionEnm explicitPrecisionDef();
    static inline PrecisionEnm nodalOutputPrecisionDef();
    static int numCpusDef();
    static double memoryDef();  // must match units default
    static MemoryUnits memoryUnitsDef();
    static inline InputEnm inputDef();

    // Cmds
    static const char* jobKeywordCmd();
    static const char* jobRepositoryCmd();
    static const char* copyConstructorCmd();
    static const char* nameCmd();
    static const char* inputTypeCmd();
    static const char* typeCmd();
    static const char* stampInputFileCmd();

    // Submission
    static const char* queueCmd();
    static const char* atTimeCmd();
    static const char* waitMinutesCmd();
    static const char* waitHoursCmd();

    // General
    static const char* userSubroutineCmd();
    static const char* scratchCmd();

    // Memory
    static const char* memoryCmd();
    static const char* memoryUnitsCmd();
    static const char* getMemoryFromAnalysisCmd();

    //Parallelization
    static const char* numCpusCmd();
    static const char* parallelizationMethodExplicitCmd();
    static const char* numDomainsCmd();
    static const char* multiprocessingModeCmd();

    // Precision
    static const char* explicitPrecisionCmd();
    static const char* nodalOutputPrecisionCmd();

    // Other
    static const char* messageCmd();
    static const char* _writeJobKeywordsCmd();
    static const char* _writeModelKeywordsCmd();
    static const char* inputFileCmd();
    static const char* writeNastranInputFileCmd();
    static const char* submitCmd();
    static const char* datacheckCmd();
    static const char* continueCmd();
    static const char* analysisCmd();
    static const char* statusCmd();
    static const char* setParametersCmd();
    static const char* killCmd();
    static const char* environmentCmd();
    static const char* waitForCompletionCmd();
    static const char* nSInconsistencyOverrideCmd();
    static const char* consistencyCheckingCmd();
    static const char* activateLoadBalancingCmd();



    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    static void CowDtor(clsIntCOW*);
    ajbCJob(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(ajbCJob, cowVirtual);
OMUPRIMENUM_DECL(ajbCJob::InputEnm, 1, ajbCJobInputConst);
OMUPRIMENUM_DECL(ajbCJob::PhaseEnm, 1, ajbCPhaseConst);
OMUPRIMENUM_DECL(ajbCJob::RunTypeEnm, 1, ajbCRunTypeConst);
OMUPRIMENUM_DECL(ajbCJob::PrecisionEnm, 1, ajbCExplicitPrecisionConst);
OMUPRIMENUM_DECL(ajbCJob::PrecisionEnm, 2, ajbCOutputPrecisionConst);
OMUPRIMENUM_DECL(ajbCJob::PrecisionEnm, 3, ajbCXplPrecisionEnvConst);
OMUPRIMENUM_DECL(ajbCJob::StatusEnm, 1, ajbCJobStatusConst);
OMUPRIMENUM_DECL(ajbCJob::MemoryUnits, 1, ajbCMemoryUnitsConst);
OMUPRIMENUM_DECL(ajbCJob::XplParallelizationMethodEnm, 1, ajbCXplParallelizationMethodConst);
OMUPRIMENUM_DECL(ajbCJob::MultiprocessingModeEnm, 1, ajbCMultiprocessingModeConst);

// Do not instantiate for abstract class 'ajbCJob'

///////////////////////////////////////////////////////////////////////////////
//
// Job which generates the input file from the model
//

class ajbCModelJob : public ajbCJob
{
public:

    ajbCModelJob();
    ajbCJob* Copy() const;

    virtual bool operator==(const ajbCJob&) const;
    virtual bool operator!=(const ajbCJob&) const;

    // Enums


    // Methods

    virtual void AssertValid() const;
    virtual InputEnm InputType() const;

    // Data members

    QString modelName;
    QString description;

    // Preprint items

    bool echoPrint;
    bool modelPrint;
    bool contactPrint;
    bool historyPrint;

    // Static data members

    static const char* constructorCmd();
    static const char* modelCmd();
    static const char* descriptionCmd();

    // Preprint

    static inline bool echoPrintDef();
    static inline bool modelPrintDef();
    static inline bool contactPrintDef();
    static inline bool historyPrintDef();

    static const char* echoPrintCmd();
    static const char* modelPrintCmd();
    static const char* contactPrintCmd();
    static const char* historyPrintCmd();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    ajbCModelJob(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};



///////////////////////////////////////////////////////////////////////////////
//
// Create a job using a previously generated input file
//

class ajbCInputFileJob : public ajbCJob
{
public:

    ajbCInputFileJob();
    ajbCJob* Copy() const;

    virtual bool operator==(const ajbCJob&) const;
    virtual bool operator!=(const ajbCJob&) const;

    // Methods

    virtual void AssertValid() const;
    virtual InputEnm InputType() const;

    // Data members

    QString inputFileName;

    // Static data members

    static const char* constructorCmd();
    static const char* inputFileNameCmd();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    ajbCInputFileJob(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


inline ajbCJob::RunTypeEnm ajbCJob::typeDef() {
    return ajbCJob::FULL_ANALYSIS;
}
inline ajbCJob::PrecisionEnm ajbCJob::explicitPrecisionDef() {
    return ajbCJob::SINGLE;
}
inline ajbCJob::PrecisionEnm ajbCJob::nodalOutputPrecisionDef() {
    return ajbCJob::SINGLE;
}
inline bool ajbCModelJob::echoPrintDef() {
    return false;
}
inline bool ajbCModelJob::modelPrintDef() {
    return false;
}
inline bool ajbCModelJob::contactPrintDef() {
    return false;
}
inline bool ajbCModelJob::historyPrintDef() {
    return false;
}
#endif /* ajbCJob_h */