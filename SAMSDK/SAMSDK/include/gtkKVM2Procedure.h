/* -*- mode: c++ -*- */
#ifndef gtkKVM2Procedure_h
#define gtkKVM2Procedure_h

//
// Begin Local Includes
//

#include <gtkCVM2Enums.h>
#include <modCProcedure.h>
#include <smgSceneManagerRole.h>
#include <sesCPickGC.h>
//
// Forward declarations
//
class modCStrategy;
class modCStep;
class gtkKVMStep;
class modCPickStep;
class modCDialogStep;


class SAMCommand;
class SAMFloatKeyword;
class SAMComSymConstKeyword;
class SAMStringKeyword;
class SAMTupleKeyword;

//
// Class definition
//
class gtkKVM2Procedure : public modCProcedure
{
public:
    virtual ~gtkKVM2Procedure();
    gtkKVM2Procedure(VMModeEnum, bool bAddDefaultMouseTranslations = true,
        bool bAsMovie = false);

protected:
    //
    // Required virtuals from the base class.
    //
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void BackupHook(const  modCStep& CurrentStep);
    void CancelHook(const  modCStep& CurrentStep);

private:

    QString makeCommandString(int vpid);

    modCDialogStep* toolboxStep; // 1840
    gtkKVMStep* vmstep; // 1848, 231
    modCPickStep* vmPickStep; // 1856
    bool    m_bAddDefaultMouseTranslations; // 1864
    bool    m_bAsMovie; // 1865

    VMModeEnum vmmode; // 1868, 467
    sesCPickGC pickGC; // 1872

    smgSceneManagerRole& scenemr; // 2488, 311

    SAMCommand* saveCmd; // 2496
    SAMStringKeyword* nameKw;
    SAMFloatKeyword* nearPlaneKw;
    SAMFloatKeyword* farPlaneKw;
    SAMFloatKeyword* widthKw;
    SAMFloatKeyword* heightKw;
    SAMComSymConstKeyword* projKw;
    SAMTupleKeyword* camPosKw;
    SAMTupleKeyword* camUpKw;
    SAMTupleKeyword* camTgtKw;
    SAMFloatKeyword* xOffsetKw;
    SAMFloatKeyword* yOffsetKw;
    SAMComSymConstKeyword* movieModeKw;
    SAMComSymConstKeyword* autoFitKw;
    SAMCommand* layerCmd;
    SAMTupleKeyword* layerXFormKw;
};

#endif  // #ifdef gtkKVM2Procedure_h