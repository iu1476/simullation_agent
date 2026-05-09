/* -*- mode: c++ -*- */
#ifndef odpGExceptionPoster_h
#define odpGExceptionPoster_h

//
// Begin local includes
//

#include <cmdCExceptions.h>
#include <cmdGExceptionPoster.h>

//
// Class definition
//

class odpGExceptionPoster : public cmdGExceptionPoster
{
public:
    odpGExceptionPoster();

    ~odpGExceptionPoster();

    QString GenStr(const nexException& exc) const;

private:

    odpGExceptionPoster(const odpGExceptionPoster&);

    odpGExceptionPoster& operator=(const odpGExceptionPoster&);

};

#endif