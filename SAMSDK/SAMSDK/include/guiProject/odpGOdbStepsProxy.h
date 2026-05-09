/* -*- mode: c++ -*- */
#ifndef odpGOdbStepsProxy_h
#define odpGOdbStepsProxy_h

//
// Begin local includes
//
#include <qryGDictProxy.h>
#include <cowListString.h>

//
// Class definition
//

class odpGOdbStepsProxy : public qryGDictProxy
{
public:
    odpGOdbStepsProxy(const QString& odbName);
    ~odpGOdbStepsProxy();

    void odbSteps(cowListString&);
    void getStepName(QString&, int);

private:
    // Copy constructor and operators with no definitions:
    odpGOdbStepsProxy();
    odpGOdbStepsProxy(const odpGOdbStepsProxy&);
    odpGOdbStepsProxy& operator=(const odpGOdbStepsProxy&);
    int operator==(const odpGOdbStepsProxy&) const;
    int operator!=(const odpGOdbStepsProxy&) const;
};

#endif  // #ifdef odpGOdbStepsProxy_h