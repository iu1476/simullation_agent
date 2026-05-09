/* -*- mode: c++ -*- */
#ifndef cmdGCommandExceptionPoster_h
#define cmdGCommandExceptionPoster_h

//
// Forward Definitions
//

//
// Begin local includes
//

#include <QString>
#include <nexCommandException.h>
#include <cmdGExceptionPoster.h>

//
// Class definition
//

class cmdGCommandExceptionPoster : public cmdGExceptionPoster
{
public:
    cmdGCommandExceptionPoster();

    ~cmdGCommandExceptionPoster();

    QString GenStr(const nexException& exc) const;

    static cmdGCommandExceptionPoster* TheInstance();

    static void Finalize() { delete theTextExcHandler; }

protected:
private:
    cmdGCommandExceptionPoster(const cmdGCommandExceptionPoster&);
    cmdGCommandExceptionPoster& operator=(const cmdGCommandExceptionPoster&);
private:
    static cmdGCommandExceptionPoster* theTextExcHandler;
};

inline cmdGCommandExceptionPoster* cmdGCommandExceptionPoster::TheInstance() 
{
    if (theTextExcHandler == 0)
        theTextExcHandler = new cmdGCommandExceptionPoster;
    return theTextExcHandler;
}

#endif