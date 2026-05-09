/* -*- mode: c++ -*- */
#ifndef modGTextExceptionPoster_h
#define modGTextExceptionPoster_h

//
// Forward Definitions
//

//
// Begin local includes
//

#include <nexTextException.h>
#include <cmdGExceptionPoster.h>

//
// Class definition
//

class modGTextExceptionPoster : public cmdGExceptionPoster
{
public:
    modGTextExceptionPoster();

    ~modGTextExceptionPoster();

    QString GenStr(const nexException& exc) const;

    static modGTextExceptionPoster* TheInstance();

    static void Finalize() { delete theTextExcHandler; }

private:
    modGTextExceptionPoster(const modGTextExceptionPoster&);
    modGTextExceptionPoster& operator=(const modGTextExceptionPoster&);

private:
    static modGTextExceptionPoster* theTextExcHandler;
};

inline modGTextExceptionPoster* modGTextExceptionPoster::TheInstance() 
{
    if (theTextExcHandler == nullptr)
        theTextExcHandler = new modGTextExceptionPoster;
    return theTextExcHandler;
}

#endif