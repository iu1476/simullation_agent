/* -*- mode: c++ -*- */
#ifndef modGStepExceptionPoster_h
#define modGStepExceptionPoster_h

#include <cmdCExceptions.h>
#include <cmdGExceptionPoster.h>

//
// Class definition
//


class modGStepExceptionPoster : public cmdGExceptionPoster
{
public:
    modGStepExceptionPoster();

    ~modGStepExceptionPoster();

    QString GenStr(const nexException& exc) const;

    static modGStepExceptionPoster* TheInstance();

    static void Finalize() { delete theStubExcHandler; }

private:

    modGStepExceptionPoster(const modGStepExceptionPoster&);

    modGStepExceptionPoster&
        operator=(const modGStepExceptionPoster&);

    static modGStepExceptionPoster* theStubExcHandler;

};

inline modGStepExceptionPoster* modGStepExceptionPoster::TheInstance()
{
    if (theStubExcHandler == nullptr)
        theStubExcHandler = new modGStepExceptionPoster;
    return theStubExcHandler;
}

#endif