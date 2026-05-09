/* -*- mode: c++ -*- */
#ifndef gutPropagationRepository_h
#define gutPropagationRepository_h

// Includes


// Begin Local Includes
#include <SVAGMODGAPI.h>
#include <gfwRepository.h>
#include <mdlPropagationStatus.h>
#include <cowListString.h>

class qryGDictProxy;
class gutPropagationManagerGrid;

class SVAGMODGAPI gutPropagationRepository : public gfwRepository
{
    Q_OBJECT
public:
    /// Constructor.
    gutPropagationRepository(qryGDictProxy* dictProxy, const QString& objectName);

    /// Destructor.
    virtual ~gutPropagationRepository();

public slots:
    void onCmdGetVersion(int& val);
    int onCmdEditingFunction(QObject*, uint, void*);

    /* todo
    // Functions that require extra state to be queried from manager
    int onCmdHandleMoveLeftFromManager(QObject*,uint,void*);
    int onCmdHandleMoveRightFromManager(QObject*,uint,void*);
    int onCmdHandleActivateFromManager(QObject*,uint,void*);
    int onCmdHandleDeactivateFromManager(QObject*,uint,void*);

    // Functions that send the tuple (ModelName, StepName, ObjectName)
    // NYI int onCmdHandleMoveLeftInStep(QObject*,uint,void*);
    // NYI int onCmdHandleMoveRightInStep(QObject*,uint,void*);
    int onCmdHandleActivateInStep(QObject*,uint,void*);
    int onCmdHandleDeactivateInStep(QObject*,uint,void*);
    */
    void onCmdGetStringValue(QString& val);

    //TBD: Remove these functions
    void NotifyNoCellSelected();
    void NotifyCellDescription(mdlPropagationStatusEnm firstGAStatus,
        bool hasFirstGAStatus,
        mdlPropagationStatusEnm lastGAStatus,
        bool hasLastGAStatus,
        int nextGAStep,
        int previousGAStep);

    void SetSteps(const cowListString& steps);
    void SetManagerGrid(gutPropagationManagerGrid* theGrid);


    // This is how the editing procedure gets the name of the step
    QString SelectedStep() const { return stepNameForEditing; }

    // The container name, such as Load or Field Output Request
    QString ObjectName() const { return objectName; }

    void Suppress(const QString& eoName);
    void Resume(const QString& eoName);

    // Widgets that don't depend on Context or the manager send an arg 
    // of the form ('Model-1','Step-1','F-Output-1')
    void ParseInStepArg(const QString& arg, QString& modelName, QString& stepName, QString& objectName) const;

protected:
    // Content operations

    /// Function called when the repository contents have
    /// changed. This implementation updates the summary
    /// 2D array string and increases the content version.
    virtual void onContentsChanged();

    /// Checks whether the management function can be activated.
    virtual bool mayActivate(
        uint func,                    ///< Function ID.
        const SAMSequenceString& items  ///< Names of argument items.
    ) const;

    //Rules and aux functions related with history of object and applicability of functions
    bool IsFirstInactiveStatus(const cowListString& objectStatuses, int stepPosition) const;
    mdlPropagationStatusEnm ConvertStatusToEnum(QString statusStr) const;

private:

    uint version; // 112, 28
    mdlPropagationStatusEnm firstGAStatusInManager; // 116, 29
    mdlPropagationStatusEnm lastGAStatusInManager; // 120, 30
    bool hasFirstGAStatusInManager; // 124
    bool hasLastGAStatusInManager; // 125
    int nextGAStepInManager; // 128, 32
    int previousGAStepInManager; // 132, 33
    QString objectName; // 136, 17; 144, 18

    cowListString steps; // 152
    gutPropagationManagerGrid* managerGrid; // 184, 23

    QString stepNameForEditing; // 192, 24; 200, 25
};


#endif  // #ifdef gut_PropagationRepository_h
