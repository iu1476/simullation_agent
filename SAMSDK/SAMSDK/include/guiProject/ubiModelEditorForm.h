/* -*- mode: c++ -*- */
#ifndef ubiModelEditorForm_h
#define ubiModelEditorForm_h


// Begin local includes

#include <SAMCreateEditForm.h>
#include <SAMStringKeyword.h>


// Forward declarations

class SAMGuiObjectManager;
class SAMGuiCommand;
class SAMBoolKeyword;
class SAMFloatKeyword;
class SAMIntKeyword;
class SAMTogglableKeyword;
class SAMSymConstKeyword;
class ubiModelRepository;


class ubiModelEditorForm : public SAMCreateEditForm
{
    Q_OBJECT

public:
    friend class ubiModelEditorDB;

public:

    /// Constructor.
    ubiModelEditorForm(
        SAMGuiObjectManager* owner,  // Owner widget
        ubiModelRepository* repo,   // Will ask for naming services
        Mode mode                    // Specifies whether user is editing or creating
    );

    /// Destructor.
    ~ubiModelEditorForm();

private:

    /// Undefined copy constructor (this class has no copy semantics).
    ubiModelEditorForm(const ubiModelEditorForm&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiModelEditorForm& operator=(const ubiModelEditorForm&);

    // Data Members

    SAMGuiCommand* editorCmd; // 240, 30 it will become wither a constructor or a setValues
    SAMStringKeyword* nameKwd; // 248, 31
    SAMStringKeyword* descriptionKwd; // 256, 32
    SAMFloatKeyword* absoluteZeroKwd;
    SAMFloatKeyword* stefanBoltzmannKwd;
    SAMFloatKeyword* universalGasKwd;
    SAMSymConstKeyword* waveFormulationKwd, * modelTypeKwd;
    SAMStringKeyword* restartJobKwd;
    SAMTogglableKeyword* togRestartJobKwd;
    SAMStringKeyword* restartStepKwd;
    SAMIntKeyword* restartIncrementKwd;
    SAMTogglableKeyword* togRestartIncrementKwd;
    SAMSymConstKeyword* endRestartStepKwd;
    SAMStringKeyword* globalJobKwd;
    SAMTogglableKeyword* togGlobalJobKwd;
    SAMBoolKeyword* shellToSolidKwd, * noPartsInputFileKwd;
    bool		initialWaveForm; // 384
    bool		initialStefanBoltz; // 385
    bool        initialUnivGas; // 386
    bool		initialAbsZero; // 387

protected:
    SAMDialog* getFirstDialog();
    virtual bool doCustomChecks();
    virtual void doCustomTasks();
    virtual bool verifyKeywordValues();

    ubiModelRepository* modelRepo; // 392, 49
};


#endif