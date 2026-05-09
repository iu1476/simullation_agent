/* -*- mode: c++ -*- */
#ifndef visKQueryNodeProc_h
#define visKQueryNodeProc_h

//
// Begin Local Includes
//
#include <visKQueryBaseProc.h>
#include <visCEnums.h>

//
// Forward Declarations
//

class visKPickItemsStep;

//
// Class definition
//
class visKQueryNodeProc : public visKQueryBaseProc
{
public:
    // Constructors, Destructor
    visKQueryNodeProc();
    ~visKQueryNodeProc();

    // Member functions
protected:
    virtual void InstallHook(const omuPrimitive*);
    virtual void StepTerminatedHook(const modCStep&);

private:

    void DisplayNodeInfo(int partId, unsigned int nodeId);
	void StartPickStep();
	void ClearStepStk();

    visKPickItemsStep* pickStep;
    static int userLabelKeyin;
};

#endif  // #ifdef visKQueryNodeProc_h