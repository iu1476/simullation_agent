/* -*- mode: c++ -*- */
#ifndef cnvGExceptionPoster_h
#define cnvGExceptionPoster_h

//
// Forward Definitions
//

//
// Begin local includes
//

#include <cmdGExceptionPoster.h>

//
// Class definition
//

class cnvGExceptionPoster : public cmdGExceptionPoster
{
public:
    cnvGExceptionPoster();
    ~cnvGExceptionPoster();
    QString GenStr(const nexException& exc)const;

private:
    cnvGExceptionPoster(const cnvGExceptionPoster&);
    cnvGExceptionPoster& operator=(const cnvGExceptionPoster&);
};

#endif