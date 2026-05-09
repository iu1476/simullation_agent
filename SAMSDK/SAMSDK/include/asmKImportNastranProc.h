/* -*- mode: c++ -*- */
#ifndef asmKImportNastranProc_h
#define asmKImportNastranProc_h

// Begin Local Includes
#include <QString>
#include <modCProcedure.h>

// Forward declarations
class modCDialogStep;
class modCWarningStep;

class asmKImportNastranProc : public modCProcedure
{
public:
    // Enumerations
    enum SectionConsolidationEnm
    {
        PRESERVE_SECTION,
        GROUP_BY_MATERIAL,
        NONE
    };

    asmKImportNastranProc();
    ~asmKImportNastranProc();

protected:
    // place to initialize the step
    void InstallHook(const omuPrimitive*);
    // called after every step is done, also place to invoke following step
    void StepTerminatedHook(const modCStep&);

private:
    // invoke the step to show import Nastran dialog
    void StartDialogStep(int);

    const bool ExecuteFilesOverwriteStep();
    void SendCommand();

    // invoke the step to show message dialog and log file
    void DisplayMessageStep(const QString&, const bool, int);
    void StartViewLogFileStep();

    // file being imported
    QString m_szFileName; // 1840, 230; 1848, 231
    QString m_szModelName; // 1856, 232; 1864, 233
    QString m_szCmd; // 1872, 234; 1880, 235

    // import Nastran step
    modCDialogStep* m_importStep; // 1888, 236
    modCDialogStep* messageStep; // 1896, 237
    modCDialogStep* m_warningStep; // 1904, 238
};

typedef omuPrimEnum<asmKImportNastranProc::SectionConsolidationEnm, 1> asmKImportNastranProcSectionConsolidationConst;

#endif