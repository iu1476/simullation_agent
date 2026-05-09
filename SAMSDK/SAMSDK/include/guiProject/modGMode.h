/* -*- mode: c++ -*- */
#ifndef modGMode_h
#define modGMode_h

//
// Forward declarations
//
class cmdGCommandDeliveryRole;
class SAMPromptArea;
class modGModeCmdDone;
class QString;

//
// Begin local includes 
//
#include <QString>

//
// Class definition
//

class modGMode
{
public:

    // Constructors, Destructor
    modGMode();

    virtual ~modGMode();

    // install the mode
    virtual void install() = 0;

    // cancel the mode after calling bailout.
    // returns 1 if mode canceled.
    // returns 0 is mode refuses to cancel.
    virtual int cancel();

    // od method expects a command argument
    // and will use the command role to
    // issue the command
    virtual void okMethod(const QString&);

    // apply method is an empty method that can
    // can be redefined in derrived class to
    // send value changed info
    virtual void applyMethod(const QString&);

    //
    // Member functions 
    // to be provided by te derived classes.
    //

    // initialize the mode, and set
    // any state for mode.. ie. mode
    // static feedback.
    virtual void initialize() = 0;

    // undo any state set when mode
    // was installed.
    virtual void uninitialize() = 0;
    
    // gives the mode a chance to
    // react to a cancel befor exiting
    // returns 1 if mode should cancel
    virtual int bailout();

    // cancel mode w/out calling bailout.
    virtual void Abort() = 0;

protected:
    SAMPromptArea* promptAreaSAM; // 8, 1
    QString prompt; // 16, 2; 24, 3

    virtual void commitContinued() = 0;

    virtual void deinstall() = 0; // Uninstall the form

private:

    void cmdReplied();		             //continue after cmd replied
    modGModeCmdDone* cb; // 32, 4

    //  Copy constructor and operators not provided
    modGMode(const modGMode&);
    modGMode& operator=(const modGMode&);
    int operator==(const modGMode&)const;
    int operator!=(const modGMode&)const;
};

#endif  // #ifdef modGMode_h