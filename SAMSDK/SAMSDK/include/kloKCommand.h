/* -*- mode: c++ -*- */
#ifndef kloKCommand_h
#define kloKCommand_h

// Begin local includes

#include <ftrCommand.h>
#include <omuAtom.h>

// Forward Declarations

class ftrPrimaryObject;
class basNewModel;
class QString;
class gdyDisplayRep;

//
// Class definition
//

class kloKCommand : public ftrCommand
{

public:

    // Constructor, Destructor
    kloKCommand();
    virtual ~kloKCommand();

    const omuAtom& Type() const { return type_atom; }
    void ExecutePreRegenerate(ftrPrimaryObject*);
    void ExecutePostRegenerate(ftrPrimaryObject*, basNewModel&);
    void ExecutePostVirtualTopology(ftrPrimaryObject*);
    void ExecuteRewire(ftrPrimaryObject*);
    void ExecuteCopy(ftrPrimaryObject*);

protected:

private:

    // Type Information
    omuAtom type_atom;


    void Regenerate(ftrPrimaryObject*);


};

#endif  // #ifdef kloKCommand_h