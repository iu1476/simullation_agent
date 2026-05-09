/* -*- mode: c++ -*- */
#ifndef modCTreeStep_h
#define modCTreeStep_h

//
// Begin Local Includes
//
#include <modCStep.h>
#include <BasicConstants.h>
#include <modCTreeMethod.h>

//
// Forward Declarations.
//
class modCMethodFactory;

//
// Class definition
//

class modCTreeStep : public modCStep
{
public:
    // Constructors, Destructor

    modCTreeStep(
        int sequence,
        const QString& treeAlias,
        const cowListString& patterns
    );

    ~modCTreeStep();

    // Member functions
    //
    // Required interface steps must support.
    //
    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // Method Receiver interface
    //
    // Done is a required interface. must be implemented
    virtual void Done(modCMethod*);
    virtual void ValueChanged(modCMethod*);

    //
    // GetValue interface. This is how procedures retrieve the value
    //
    const modCListPath& GetValue() const;

private:

    QString treeAlias; // 40, 5; 48, 6
    cowListString treePatterns; // 56
    modCListPath value; // 88
    modCTreeMethod* method; // 120, 15
};

#endif  // #ifdef modCTreeStep_h
