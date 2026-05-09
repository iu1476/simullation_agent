#ifndef sesKSessionRole_h
#define sesKSessionRole_h

// Begin local includes
#include <sesKKerSrvrBase.h>
#include <sesKGuiClntBase.h>
#include <omiSingletonExplicit.h>
#include <omuShortcut.h>
#include <sesCOptionsEnums.h>
#include <sesKOptionDefaults.h>

class kerKernelActor;
class QString;

// signature of static method supplied for creating step shortcut from name
typedef omuShortcut(*StepScFunc)(const QString&);

enum sesKGuiAttachmentStateEnum
{
    sesK_DettachedFromGui,
    sesK_AttachingToGui,
    sesK_AttachedToGui
};


class sesKSessionRole : public omiSingletonExplicit<sesKSessionRole>, public sesKKerSrvrBase
{
    friend class kerKernelActor;

    // Copy constructor and operators with no definitions:
    sesKSessionRole(const sesKSessionRole&);
    sesKSessionRole& operator=(const sesKSessionRole&);
    int operator==(const sesKSessionRole&) const;
    int operator!=(const sesKSessionRole&) const;

    // Hide default ctor (by providing no definition)
    sesKSessionRole();

    sesKSessionRole(bool bAttachToGui);

public:

    ~sesKSessionRole();

    bool GetReplayMode() const { return replayMode; }
    int  GetReplayType() const { return replayType; }
    bool AttachedToGui() const { return (m_eGuiAttachment != sesK_DettachedFromGui); }

    sesKGuiAttachmentStateEnum GetGuiAttachmentState() const
    {
        return m_eGuiAttachment;
    }

    // Methods for getting and settin gui test active state
    bool GuiTestActive() const { return guiTestActive; }
    void setGuiTestActive(bool tf) { guiTestActive = tf; }

    // Methods for manipulating option defaults
    void SaveOptions(sesCSaveOptionsDirectoryEnm directory);
    void InitializeDefaults(sesKOptionDefaults** options);
    void LoadOptionsFile(const QString& name, omuPrimStrDictionary* options);
    void SetViewportReady();

    // methods needed to provide conduit for step shortcuts
    void SetStepScFunc(StepScFunc sc) { scFunc = sc; }
    omuShortcut GetStepSC(const QString&);

    // Methods for messages:

    virtual int QuitSession(const void*);
    virtual int SetReplayMode(const void*);
    virtual int SetReplayType(const void*);
    virtual int SetModelName(const void*);

private:

    class sesKGuiClient : public sesKGuiClntBase
    {
    public:

        // constructor/destructor
        sesKGuiClient();
        ~sesKGuiClient();

    private:

        // copy and assignment explicitly not provided

        sesKGuiClient(const sesKGuiClient&);
        sesKGuiClient& operator = (const sesKGuiClient&);

    };

    void LoadOptions();
    const omuPrimStrDictionary& GetDefaultOptionValues(const QString& target) const;
    void AugmentOptions(omuPrimStrDictionary* dict) const;
    void InitializeDelayedDefaults();

    void SetGuiAttachmentState(sesKGuiAttachmentStateEnum eGuiAttachment);

    bool replayMode; // 49
    int  replayType; // 52, 13
    sesKGuiAttachmentStateEnum m_eGuiAttachment; // 56, 14
    StepScFunc scFunc; // 64, 8
    bool guiTestActive; // 80
    sesKListOptionDefaults optionDefaults; // 88
    omuPrimStrDictionary userDefaults; // 120
    omuPrimStrDictionary empty; // 208

    sesKListOptionDefaults delayedDefaults; // 296
    bool viewportReady; // 328

    static void recNameChangeCBProc(void*, const QString&);
    sesKGuiClient* proxy; // 336, 42
};

#endif  // #ifdef sesKSessionRole_h