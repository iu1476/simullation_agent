/* -*- mode: c++ -*- */
#ifndef sesCKerBase_h
#define sesCKerBase_h

//
// Forward Declarations
//

class sesCKerBase;
class omuPrimNumber;
class omuPrimEnumBase;
//
// Includes
//
// Begin local includes
#include <ipcArchitecture.h>
//
// Define message ids.
//
// messages

#define SESC_QUIT_SESSION_MSG        ((TYP_FAC_Job_ses_srvr << 16) | 0x0001)
#define SESC_SET_REPLAY_MODE_MSG     ((TYP_FAC_Job_ses_srvr << 16) | 0x0002)
#define SESC_SET_MODEL_NAME_MSG      ((TYP_FAC_Job_ses_srvr << 16) | 0x0003)
#define SESC_SET_REPLAY_TYPE_MSG     ((TYP_FAC_Job_ses_srvr << 16) | 0x0004)

//
// Class definition - sesCKerBase
//

class sesCKerBase_MessageMethods
{
public:
    // destructor

    virtual ~sesCKerBase_MessageMethods();

    //  Virtual method declarations for role methods 
    //  that are the targets of send.

    virtual int QuitSession(const void*) = 0;

    virtual int SetReplayMode(const void*) = 0;

    virtual int SetReplayType(const void*) = 0;

    virtual int SetModelName(const void*) = 0;

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    sesCKerBase_MessageMethods();

private:


    // copy and assignment not provided

    // explicitly not provided
    sesCKerBase_MessageMethods(const sesCKerBase_MessageMethods&);

    // explicitly not provided
    sesCKerBase_MessageMethods& operator=(const sesCKerBase_MessageMethods&);
};

class sesCKerBase_ReturnMethods
{
public:

    // destructor

    virtual ~sesCKerBase_ReturnMethods();

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base
    sesCKerBase_ReturnMethods();

private:

    // copy and assignment not provided

    // explicitly not provided
    sesCKerBase_ReturnMethods(const sesCKerBase_ReturnMethods&);

    // explicitly not provided
    sesCKerBase_ReturnMethods& operator=(const sesCKerBase_ReturnMethods&);

};
class sesCKerBase
{

    //  Really above classes should be nested in here.  However due to
    //  virtual inheritance of nested classes this was not possible.

};

#endif /*sesCKerBase_h*/
