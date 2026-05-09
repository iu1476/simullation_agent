#ifndef ddbStep_h
#define ddbStep_h
// Begin local includes
#include <ddbPartInstance.h>
#include <ddbCoordOverride.h>
#include <ddbFieldStep.h>
#include <ddbNormalStep.h>
#include <ddbHistoryStep.h>
#include <ddbPredefinedFieldStep.h>
#include <ddbFrame.h>
#include <ddbElementClass.h>
#include <ddbCoordOverrideContainer.h>
#include <ddbFrameContainer.h>

#include <resStepShortcut.h>
#include <clsArrayString.h>
#include <clsArrayDouble.h>
#include <cowCOW.h>

// Forward declarations
class ddbNonActiveClassList;
class ddbDdbStep;

// Class definition

class ddbStep
{
public:

    ddbStep(resStepShortcut step);

    void setStepTime(float);
    float time() const;

    void setTotalTime(float);
    float totalTime() const;

    //    QString name() const;
    int numberCoordOverrides() const;
    ddbCoordOverride CoordOverride(const QString&, const ddbPartInstance&);
    ddbCoordOverride CoordOverride(const ddbAssembly& assem);
    ddbCoordOverride coordOverride(const QString&) const;
    ddbCoordOverride coordOverride(const ddbPartInstance&) const;
    void setCoordinateOverride(const ddbCoordOverrideContainer& coCont);
    ddbCoordOverrideContainer coordOverride() const;
    ddbCoordOverride assemblyCoordOverride();
    ddbFrame Frame(const QString&, float, int);
    ddbFrame frame(int) const;
    ddbFrameContainer frame() const;
    const clsArrayString& frameLabels() const;
    void setFrameLabel(int frameIndex, const QString& label);
    int numFrames() const;
    bool perturbationStep() const;
    ddbFieldStep FieldStep();
    ddbFieldStep fieldStep() const;
    ddbNormalStep NormalStep();
    ddbNormalStep normalStep() const;
    ddbPredefinedFieldStep PredefinedFieldStep();
    ddbPredefinedFieldStep predefinedFieldStep() const;
    ddbHistoryStep HistoryStep();
    ddbHistoryStep historyStep() const;

    const clsArrayString& loadCaseNames() const;
    void addLoadCaseName(const QString& lcName);
    const clsArrayString& frameLoadCaseNames() const;
    void setFrameLoadCaseName(int frameIndex, const QString& lcName);

    ddbDdbStep modelStep() const;

    void addNonActiveClassForPart(const ddbPartInstance& part,
        const ddbElementClass& elClass);

    ddbNonActiveClassList getNonActiveClassesForPart(const ddbPartInstance& part) const;

    bool hasNonActiveClasses(const ddbPartInstance& partInstance) const;

    bool hasField() const;
    bool hasNormals() const;
    bool hasHistory() const;
    bool hasPredefinedField() const;

    void setDefaultFrameToFirst();
    void setDefaultFrameToLast();
    bool isDefaultFrameLast() const;

    ddbHistoryStep checkOutHistoryStep() const;
    void checkInHistoryStep(ddbHistoryStep& hs) const;

    void setMass(double);
    double mass() const;
    void setMassCenter(const cowListDouble&);
    const cowListDouble& massCenter() const;
    void setInertiaAboutCenter(const cowListDouble&);
    const cowListDouble& inertiaAboutCenter() const;
    void setInertiaAboutOrigin(const cowListDouble&);
    const cowListDouble& inertiaAboutOrigin() const;
    void setAcousticMass(double);
    double acousticMass() const;
    void setAcousticMassCenter(const cowListDouble&);
    const cowListDouble& acousticMassCenter() const;

    resStepShortcut Shortcut() const { return shortcut; }

private:
    resStepShortcut shortcut;
};

// Define class handler
COWCOW_DECL(ddbStep);

#endif // ddbStep_h