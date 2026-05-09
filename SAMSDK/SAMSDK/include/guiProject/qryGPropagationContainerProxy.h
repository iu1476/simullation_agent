/* -*- mode: c++ -*- */
#ifndef qryGPropagationContainerProxy_h
#define qryGPropagationContainerProxy_h


// Description:
//
// Abstraction of the Field Output Request container, History Output, 
// Load Container, Interaction Container, and other propagation container
// proxies. Declares an interface that can be used from generic places like 
// gut_PropagationManager


//
// Includes
//

// Begin local includes
#include <qryGInclusiveDictProxy.h>
//
// Forward declarations
//

class QString;

//
// Class definition
//

class qryGPropagationContainerProxy : public qryGInclusiveDictProxy
{

public:

    // Constructor

    qryGPropagationContainerProxy(bool trackRenames, QString modelName, bool supportsInitialStep);

    // Destructor:

    virtual ~qryGPropagationContainerProxy();

    //Returns info from a filtered row of the propagation matrix
    virtual void getObjectInfo(QString objName, cowListString& stepNames, cowListString& statuses, int& suppressed);

    //Returns info from a filtered column of the propagation matrix
    virtual void getStepInfo(QString stepName, cowListString& objectNames, cowListString& statuses, cowListInt& suppressed);

    virtual const QString getStatus(QString objectName, QString stepName);


protected:
    bool supportsInitialStep;
    qryGDictProxy* stepsProxy;

    static void StepContainerCB(void*, bool);
};


#endif  // #ifdef qryGInclusiveDictProxy_h