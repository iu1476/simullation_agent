/* -*- mode: c++ -*- */
#ifndef modGSystemExceptionPoster_h
#define modGSystemExceptionPoster_h

#include <utiIOErrorException.h>
#include <cmdGExceptionPoster.h>

//
// Class definition
//

class modGSystemExceptionPoster : public cmdGExceptionPoster
{
public:
    modGSystemExceptionPoster();

    ~modGSystemExceptionPoster();

    QString GenStr(const nexException& exc) const;

    static modGSystemExceptionPoster* TheInstance();

    static void Finalize() { delete theSystemExcHandler; }

private:
    modGSystemExceptionPoster(const modGSystemExceptionPoster&);
    modGSystemExceptionPoster& operator=(const modGSystemExceptionPoster&);

private:

    static modGSystemExceptionPoster* theSystemExcHandler;
};

inline modGSystemExceptionPoster* modGSystemExceptionPoster::TheInstance() 
{
    if (theSystemExcHandler == nullptr)
        theSystemExcHandler = new modGSystemExceptionPoster;
    return theSystemExcHandler;
}

#endif