/* -*- mode: c++ -*- */
#ifndef mduGSwitchModuleProcessor_h
#define mduGSwitchModuleProcessor_h

//
// Begin Local Includes
//
#include <QString>
#include <cowListString.h>

#include <omnSimpleCallback.h>
#include <cmdGCommandDoneCB.h>
#include <gfwSwitchModuleProcessor.h>

class mduGSwitchModuleProcessor;
typedef omnSimpleCallback<mduGSwitchModuleProcessor> mduGSwitchModuleProcessorCB;

class mduGSwitchModuleProcessor : public gfwSwitchModuleProcessor, public cmdGCommandDoneCB
{
public:
    mduGSwitchModuleProcessor();
    virtual ~mduGSwitchModuleProcessor();

    virtual void OnSwitchCompletion(bool sucess, bool newType);
    // This method is part of the protocol for the switch module
    // processor that should be provided by derivation from
    // fwk_Switch.. However, this is a special sub-class of
    // fwk_Switch.. which implements the module switching behaviour,
    // it does not implement any additional behaviours.
    void cmdContinue();

private:
    // internal callback methods
    void CancelModesComplete(bool sucess);
    void KernelInitialized();
    void ActivateModuleComplete(bool);
    void SendSwitchCommand(bool);
    void kerInitDone(bool);

    // data members
    QString moduleName; // 48, 6; 56, 7
    QString oldModuleName; // 64, 8; 72, 9
    QString moduleNameBeforeLoad; // 80, 10; 88, 11
    QString moduleNameToLoad; // 96, 12; 104, 13
    mduGSwitchModuleProcessorCB cancelModesCB; // 112, 14
    mduGSwitchModuleProcessorCB noPendingCmdCB; // 152, 19
    mduGSwitchModuleProcessorCB switchCmdReadyCB; // 192, 24
    mduGSwitchModuleProcessorCB kerInitDoneCB; // 232, 29

    bool typeChanged; // 272
    bool pathChanged; // 273
    int commandNum; // 276, 69

    // the "real" instance of fwk SwitchModuleProcessor. This 
    // self pointer is the instance which provides the additional
    // behaviour after the switch module. This pointer allows us to invert
    // the dependencies in fwk. 
    gfwSwitchModuleProcessor* selfAFX; // 280, 35 borrowed pointer.

    virtual void SwitchModuleImpl(QString, gfwSwitchModuleProcessor*);
    QString afterInitCmd; // 288, 36; 296, 37

};

#endif