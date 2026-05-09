/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: omnCallback.h
// 
// Description:
//      A callback object used to notify a client of the 
//      of the completion of a task.


#ifndef omnCallback_h
#define omnCallback_h

//
// Begin Local Includes
//

//
// Forward Declarations
//

//
// Class definition
//

template <class CallBackData> class omnCallback
{
public:
    // Constructors, Destructor
    omnCallback() {};
    virtual ~omnCallback();

    virtual void OperationComplete(CallBackData) = 0;
};
#endif  // #ifdef omnCallback_h