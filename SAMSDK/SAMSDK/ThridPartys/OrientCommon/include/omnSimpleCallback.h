/* -*- mode: c++ -*- */
#ifndef omnSimpleCallback_h
#define omnSimpleCallback_h

//
// Begin Local Includes
//
#include <omnCallback.h>

//
// Forward Declarations
//
typedef omnCallback<bool> omnSuccessCallback;

//
// Class definition
//
template <class Type>
class omnSimpleCallback : public omnSuccessCallback
{
public:
    typedef void (Type::* CallbackMethod)(bool);
    virtual ~omnSimpleCallback();


    omnSimpleCallback(Type* obj, CallbackMethod cb)
        :object(obj), method(cb) {}

    virtual void OperationComplete(bool sucess);

private:
    CallbackMethod method; // 24, 3
    Type* object; // 32, 4
};

#endif  // #ifdef omnSimpleCallback_h