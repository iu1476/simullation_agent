#ifndef resStep_h
#define resStep_h

// Begin local includes
#include <utfResEnum.h>
#include <cowArrayCOW.h>
#include <cowMap.h>
#include <odiKElementClassShortcut.h>
#include <resVariableDescription.h>
#include <resHistoryStep.h>
#include <resFieldStep.h>
#include <resNormalStep.h>
#include <resPredefinedFieldStep.h>
#include <kprCStepShortcut.h>
#include <cowListDouble.h>
#include <resFrameContainer.h>
#include <resCoordOverrideContainer.h>
#include <resCoordOverrideContShortcut.h>
#include <resNonActiveClassList.h>
#include <resNonActiveClassMap.h>
#include <clsArrayString.h>
#include <clsxp1DArrayListDouble.h>
#include <ddrRoot.h>
#include <ddrDdbContainer.h>

#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Forward declarations
class QString;

class resStep
{
    friend class resResult;
public:
    resStep(
        const kprCStepShortcut& step,
        const ddrDdbContainer& ddbCont
    );

    // Necessary for the database interface
    resStep();

    ~resStep();

    void SetStepTime(float time, const ddrDdbContainer& ddbCont);
    void SetTotalTime(float time) { totalTime = time; }
    float GetTotalTime() const { return totalTime; }

    void SetModelStep(const kprCStepShortcut& step) { stepshortcut = step; }

    float GetTime(const ddrDdbContainer& ddbCont) const;

    resFieldStep& GetFieldStep();
    const resFieldStep& ConstGetFieldStep() const;

    void CreateFieldStep();

    resNormalStep& GetNormalStep();
    const resNormalStep& ConstGetNormalStep() const;

    void CreateNormalStep();

    void CreatePredefinedFieldStep();

    const resPredefinedFieldStep& ConstGetPredefinedFieldStep() const;
    resPredefinedFieldStep& GetPredefinedFieldStep();

    resHistoryStep& GetHistoryStep();

    const resHistoryStep& ConstGetHistoryStep() const;

    void CreateHistoryStep();

    inline int NumCoordinateOverride() const;

    int NumFrame() const { return frameMap.Size(); }

    void CreateCoordOverride(const QString& name,
        const odiKBaseInstanceShortcut&);

    void CreateCoordOverride(const odiKAssemblyShortcut& assem,
        const resStepShortcut& step);

    const resCoordOverride& ConstGetCoordOverride(const QString& name) const;

    resCoordOverrideContainer& GetCoordOverride() { return coordOverrides; }
    const resCoordOverrideContainer& ConstGetCoordOverride() const { return coordOverrides; }

    bool LookupCoordOverride(const QString& name) const;

    void SetCoordOverrides(const resCoordOverrideContainerShortcut& cosc) { coordOverrideSC = cosc; }

    const resCoordOverrideContainerShortcut& GetCoordOverrideSC() const { return coordOverrideSC; }

    resFrame& CreateFrame(const QString& frameLabel,
        float frameTime,
        int incrNum);

    const resFrame& ConstGetFrame(int frameIndex) const;
    resFrame& GetFrame(int frameIndex);

    resFrameContainer& GetFrame();

    const resFrameContainer& ConstGetFrame() const;

    const clsArrayString& ConstGetFrameLabels() const { return frameLabels; }

    void SetFrameLabel(int frameIndex, const QString& label)
    {
        frameLabels.Get(frameIndex) = label;
    }

    const clsArrayString& ConstGetLoadCaseNames() const
    {
        return loadCaseNames;
    }
    const clsArrayString& ConstGetFrameLoadCaseNames() const
    {
        return frameLoadCaseNames;
    }

    void SetFrameLoadCaseName(int frameIndex, const QString& label)
    {
        frameLoadCaseNames.Get(frameIndex) = label;
    }
    void AddLoadCaseName(const QString& label)
    {
        loadCaseNames.Append(label);
    }

    void SetDefaultFrameToFirst() { defaultFrameIsLast = false; }
    void SetDefaultFrameToLast() { defaultFrameIsLast = true; }
    bool IsDefaultFrameLast() const { return defaultFrameIsLast; }

    bool IsPerturbationStep(const ddrDdbContainer& ddbCont) const;
    bool IsFrequencyStep(const ddrDdbContainer& ddbCont) const;
    bool IsRandomResponseStep(const ddrDdbContainer& ddbCont) const;
    bool IsSteadyStateDynamicsStep(const ddrDdbContainer& ddbCont) const;

    bool HasNormals() const { return hasNormals; }
    bool HasField() const { return hasField; }
    bool HasHistory() const { return hasHistory; }
    bool HasPredefinedField() const { return hasPredefinedField; }

    const resNonActiveClassList* GetNonActiveClassesForPart(const QString& partPath) const;

    void AddNonActiveClassForPart(const QString& partPath,
        const odiKElementClassShortcut& elClass);

    void SetMass(double newMass) { mass = newMass; }
    double GetMass() const { return mass; }
    void SetMassCenter(const cowListDouble& list) { massCenter = list; }
    const cowListDouble& ConstGetMassCenter() const { return massCenter; }
    void SetInertiaAboutCenter(const cowListDouble& list) { inertiaAboutCenter = list; }
    const cowListDouble& ConstGetInertiaAboutCenter() const { return inertiaAboutCenter; }
    void SetInertiaAboutOrigin(const cowListDouble& list) { inertiaAboutOrigin = list; }
    const cowListDouble& ConstGetInertiaAboutOrigin() const { return inertiaAboutOrigin; }
    void SetAcousticMass(double newMass) { acousticMass = newMass; }
    double GetAcousticMass() const { return acousticMass; }
    void SetAcousticMassCenter(const cowListDouble& list) { acousticMassCenter = list; }
    const cowListDouble& ConstGetAcousticMassCenter() const { return acousticMassCenter; }

    const kprCStepShortcut& StepShortcut() const { return stepshortcut; }


    virtual resStep* Copy() const;

    // For dynamic casting only
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    resStep(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:

    kprCStepShortcut stepshortcut; // 8
    resFrameContainer frameMap; // 40
    resCoordOverrideContainer coordOverrides; // 120
    resCoordOverrideContainerShortcut coordOverrideSC; // 200
    resFieldStepCOW fieldStep; // 232
    resNormalStepCOW normalStep; // 248
    resPredefinedFieldStepCOW predefFieldStep; // 264
    resHistoryStepCOW historyStep; // 280
    bool hasField; // 296
    bool hasPredefinedField; // 297
    bool hasHistory; // 298
    bool hasNormals; // 299
    resNonActiveClassMap nonActiveClassMap; // 304
    bool defaultFrameIsLast; // 360
    clsArrayString frameLabels; // 368
    clsArrayString loadCaseNames; // 432
    clsArrayString frameLoadCaseNames; // 496

    clsUid m_ClsUid;
    float totalTime; // 568, 142
    float changeableTime; // 572, 143 This data member is used to hold the final step
    // time values for END=SS analyses.  Merging ODB and MDB step objects 
    // caused the model step object (where these values were held) to be
    // in a container that is not flushable.  Therefore to see the proper 
    // values the time value had to be moved into an object in a flushable
    // container.  This should go away once we have flushable containers
    // that can be used on the MDB.
    double mass; // 576, 72
    clsxp1DArrayListDouble massCenter; // 584
    clsxp1DArrayListDouble inertiaAboutCenter; // 632
    clsxp1DArrayListDouble inertiaAboutOrigin; // 680
    double acousticMass; // 728, 91
    clsxp1DArrayListDouble acousticMassCenter; // 736
};

COWARRAYCOW2_DECL(resStep, cowVirtual);

inline int resStep::NumCoordinateOverride() const
{
    if (coordOverrideSC.HasValue())
    {
        const ddrDdbContainer& ddbCont = ddrRoot::Instance().Fetch();
        return coordOverrideSC.ConstGet(ddbCont).Size();
    }
    else
    {
        return coordOverrides.Size();
    }
}

#endif // #ifndef resStep_h