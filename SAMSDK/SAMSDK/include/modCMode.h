/* -*- mode: c++ -*- */
#ifndef modCMode_h
#define modCMode_h

//
// Begin Local Includes
//
#include <QString>
#include <cowCOW.h>
#include <modCModePreReq.h>

class modCStrategy;
class omuPrimitive;

//
// Constants
//

//
// Class definition
//
// typedefs
COWCOW2_DECL(modCModePreReq, cowVirtual)

class modCMode
{
public:
    // Constructors, Destructor
    virtual ~modCMode();

    virtual void Install(modCStrategy*, const omuPrimitive*) = 0;

    virtual void InstallHook(const omuPrimitive*) = 0;

    virtual void Cancel() = 0;	   // cancel the mode Returns
                   // returns true : mode cancled
                   //         false: mode refuses to cancel.
    virtual void Suspend() = 0;		   // Suspend the mode momentarily
                   // to allow a mode of a different type to
                   // be installed.
    virtual void Resume() = 0;		   // Resume the mode.

    virtual int CheckPrompt(const QString&);

    virtual int CommandIsSent() const;

    //  access methods for getting and setting the modeName
    //  modes must know their name in order to build resource strings for
    //  labels and prompts in support of i18n
    const QString& ModeName()const { return modeName; }
    void  SetModeName(const QString& _mn) { modeName = _mn; }
    const modCModePreReq& ModePreReq()const { return modePreReq.ConstGet(); }

    // Virtual Method to allow procedures to define PreChecks before InstallHook
    // returns false and populates cowstring if prechecks fail

    virtual bool CheckPreRequisites(QString& errorStr);


protected:
    modCMode(const modCModePreReq& pr) : modePreReq(pr) { }


    // modeName is set by the mode factory when the procedure mode is created
    QString modeName; // 8, 1; 16, 2
    modCModePreReqCOW modePreReq; // 24, 3; 32, 4

private:

};

#endif  // #ifdef modCMode_h