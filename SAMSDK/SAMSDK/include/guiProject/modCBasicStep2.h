#ifndef modCBasicStep2_h
#define modCBasicStep2_h

//
// Begin Local Includes
#include <modCStep.h>
#include <modCBasicStep.h>

#include <cowListString.h>
#include <cowListInt.h>
#include <omuVarrayPtr.h>
#include <omuVarrayInt.h>

#include <BasicConstants.h>
// End local includes

//
// Forward declarations
class modCMethod;
class modCStepReceiver;
class modCMethodFactory;
class modCProcedure;


///////////////////////////////////////////////////////////////////////////////
// Class declaration

class modCBasicStep2 : public modCBasicStep
{
public:
	modCBasicStep2(const modCProcedure* proc, int seqNum);
	
    virtual ~modCBasicStep2();

	void ToggleSuspend();
	void ToggleResume();

};

#endif