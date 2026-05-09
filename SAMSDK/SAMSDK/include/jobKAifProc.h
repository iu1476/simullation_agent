#ifndef jobKAifProc_h
#define jobKAifProc_h

// Begin Local Includes
#include <ajbCJob.h>
#include <modCProcedure.h>
#include <modCWarningStep.h>
#include <modCErrorStep.h>
#include <cowListString.h>

class ftrCmdClient;
class basNewModel;

class jobKAifProc : public modCProcedure
{
public:
    jobKAifProc();
    ~jobKAifProc();

    virtual void InstallHook(const omuPrimitive*);
    virtual void StepTerminatedHook(const modCStep&);

protected:
    
    bool checkOverwrite; // 1840
    bool inputFileJob; // 1841
    bool runChecks; // 1842
    bool allowCosimulationItems; // 1843
   
    QString jobName;  // 1848, 231; 1856, 232
    QString modelName; // 1864, 233; 1872, 234
    QString coexecutionName; // 1880, 235; 1888, 236

    cowListString errors; // 1912
    cowListString warnings; // 1944

    void SendCommand();
    virtual bool FilesOverwriteStep() = 0;
    virtual bool MissingFilesStep() = 0;
    virtual QString Command() const = 0;
    virtual QString Message(int stepNo) const = 0;
    virtual void CloseOpenOdb() const;

    virtual bool CheckErrorsStep();
    virtual bool CheckWarningsStep();
    virtual bool CheckFollowOnMessageStep();

    virtual void RunChecks();
    virtual bool CheckModel();

    modCDialogStep* overwriteStep; // 1976, 247
    modCWarningStep* warningStep; // 1984, 248

    modCErrorStep* errorStep; // 2000, 250 
    ajbCJobCOW jobCOW; // 2040

    static int overwriteWarnStepNo() { return 1; }
    static int errorStepNo() { return 2; }
    static int warningStepNo() { return 3; }
    static int missingFilesStepNo() { return 4; }
    static int commandStepNo() { return 5; }

    // This has to go ASAP ...
    ftrCmdClient* SetCmdClient(const basNewModel&, const QString& modelName);
};

#endif // #ifdef jobKAifProc_h