/* -*- mode: c++ -*- */
#ifndef mmgGStepProxy_h
#define mmgGStepProxy_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethodReceiver.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <omuPrimTuple.h>
#include <omuPrimStrDictionary.h>
#include <omuPrimString.h>
#include <cowMap.h>
#include <SAMProcedureForm.h>
#include <QObject>

//
// Forward Declarations.
//

class modCProcedure;
class modCMethodFactory;
class modCMethodImpl;
class mmgGModeManagerRole;
class modCMethod;
class modCScalarMethod;
class modCButtonMethodImpl;
class modCIconBtnMethodImpl;
class modCPopupMenuMethodImpl;
class modCRadioBtnMethodImpl;
class modCDialogMethodImpl;
class modCFilterMethodImpl;
class modCPromptMethodImpl;
class modCPositionMethodImpl;
class modCComboMethodImpl;
class modCToggleMethodImpl;
class modCToolsetMethod;
class modCTreeMethod;
class MethodInfo;

class QAbstractButton;
class QButtonGroup;

typedef enum 
{
    NoMethod,
    KeyinInt,
    KeyinFloat,
    KeyinPoint,
    KeyinArray,
    KeyinString,
    PositionMethod,
    ButtonMethod,
    IconBtnMethod,
    RadioBtnMethod,
    PopupMenuMethod,
    DialogMethod,
    ToggleMethod,
    ComboMethod,
    FilterMethod,
    PromptMethod,
    ToolsetMethod,
    TreeMethod
}MethodType;


class MethodInfo {

    union MethodUnion 
    {
        modCMethod* any;
        modCScalarMethod* scalarMethod;
        modCPositionMethodImpl* positionMethod;
        modCButtonMethodImpl* buttonMethod;
        modCIconBtnMethodImpl* iconBtnMethod;
        modCRadioBtnMethodImpl* radioBtnMethod;
        modCPopupMenuMethodImpl* popupMenuMethod;
        modCDialogMethodImpl* dialogMethod;
        modCFilterMethodImpl* filterMethod;
        modCPromptMethodImpl* promptMethod;
        modCComboMethodImpl* comboMethod;
        modCToggleMethodImpl* toggleMethod;
        modCToolsetMethod* toolsetMethod;
        modCTreeMethod* treeMethod;
    };

    friend class mmgGStepProxy;
public:
    // Constructors, Destructor
    MethodInfo() :methodType(NoMethod) { method.any = 0; }

    ~MethodInfo() { }

private:
    // data held about the method
    QString mthdName; // 0, 0; 8, 1
    MethodUnion method; // 16, 2
    MethodType methodType; // 24, 6
};

COWMAP_ITER_DECL(int, MethodInfo, num2MthdInfoMap)

//
// Class definition
//

class mmgGStepProxy : public QObject, public modCMethodReceiver
{
    Q_OBJECT
public:
    // Constructors, Destructor
    mmgGStepProxy(mmgGModeManagerRole*);
    ~mmgGStepProxy();

    // Member functions
    //
    // Required interface steps must support.
    //
    virtual void Execute(int, const modCMethodFactory*);
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    void ExecuteMethod(
        omuPrimTuple&,
        const modCMethodFactory*);
    void ResetMethod(
        omuPrimTuple&);
    void CancelMethod(int methodnum);
    void SuspendMethod(int methodnum);
    void ResumeMethod(int methodnum);
    void CommitData(int methodnum);

    int getMethodImplSlot(const modCMethodImpl*);
    void clearMethodImplSlot(int);


    //
    // Method Receiver interface
    //
    // Done is a required interface. must be implemented
    virtual void Done(modCMethod*);

    // The others are optional
    virtual void DirectManipulation(
        DirectManipReason,	     // Reason the DirectManip method is called
        modCMethod*	             // which method
    );
    virtual void ValueChanged(modCMethod*);

    // Objects of this class handle messages with IDs defined in AFXProcedureForm,
    // thus messages must not overlap !
public slots:
    int onCmdIconBtn(QObject*, uint, void*);
    int onCmdRadioBtn(QObject*, uint, void*);
    int onCmdPopupMenu(QObject*, uint, void*);
    void onCmdButton(bool);
    int onUpdIconBtn(QObject*, uint, void*);
    int onVerifyKeyin(QObject*, uint, void*);
    void onActivateKeyin();
    int onCmdFilterBtn(QObject*, uint, void*);
    void onCmdComboActivated();
    void onCmdToggleActivated();
    void onCmdAmbiguousBtnActivated(bool);
    int onCmdFormValueChanged(void*);
    int onCmdFormDone(void*);
    int onCmdFormCancel(void*);
    int onCmdFormBackup(QObject*, uint, void*);
    int onSelTree(QObject*, uint, void*);
    int onCmdTree(QObject*, uint, void*);

private:
    int numMethods; // 24, 6
    omuPrimString stringDefault; // 32
    QString prompt;  // 80, 10; 88, 11
    QString promptString; // 96, 12; 104, 13
    int ilow, ihigh; // 112, 28; 116, 29
    double rlow, rhigh; // 120, 15; 128, 16
    bool lowInc, highInc; // 136, 137

    mmgGModeManagerRole* role; // 144, 18
    int numChoices; // 152, 38
    int defChoice; // 156, 39
    int numPts; // 160, 40
    int numCol; // 164, 41
    bool emptyMb2ok; // 168
    cowListString choices; // 176
    cowListString altChoices; // 208
    uint* pixArr; // 240, 30
    omuPrimTuple initValues;     // 248 dialog box initial data
    omuPrimStrDictionary visInfo; // 408 visiblity info for filter method
    cowListInt toggleState;    // 496 initial state of toggle buttons
    cowListString comboLabels;    // 528 labels for combo box
    QString toolsetName; // 560, 70; 568, 71
    QString singleAlias; // 576, 72; 584, 73
    cowListString listAlias; // 592
    cowListString treePatterns; // 624
    bool onlyValueChanged; // 656
    num2MthdInfoMap  mthdMap; // 664
    double fillVal; // 688, 86
    int maxSize; // 696, 174
    bool flag; // 700
    bool setComboSize;

    int FindMethodNum(const modCMethod* mthd) const;
    void DeleteChoices();
    void GetListChoices(const omuPrimList& list);
    void GetTupleChoices(const omuPrimTuple& tuple);
};


#endif  // #ifdef mmgGStepProxy_h