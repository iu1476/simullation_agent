/* -*- mode: c++ -*- */
#ifndef visKQueryElementProc_h
#define visKQueryElementProc_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: visK_QueryElementProc.h
// 
// Description:
//
//    This class will implement a procedure for querying coordinates
//    of nodes in the visualization module. 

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
class visKQueryElementProc: public visKQueryBaseProc
{
public:
// Constructors, Destructor
    visKQueryElementProc();
	virtual ~visKQueryElementProc();

// Member functions
protected:
    virtual void InstallHook(const omuPrimitive  *);
    virtual void StepTerminatedHook(const modCStep &);
 
private:

	void StartPickStep();
	void ClearStepStk();

    visKPickItemsStep* pickStep;
    static int userLabelKeyin;

};

#endif  // #ifdef visKQueryElementProc_h

