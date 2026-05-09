/*   -*- mode: c++ -*-   */
#ifndef kprCStepSequencer_h
#define kprCStepSequencer_h
// Includes

// Begin local includes

#include <cowList.h>
#include <cowListUint.h>
#include <cowListListUint.h>
#include <cowListBool.h>
#include <kprCStepContainer.h>

// Forward declarations

// Class definition

class kprCStepSequencer
{
public:

    kprCStepSequencer(bool delMode = false);

    // When passing a step container to this constructor, the client should
    // also also call Run() to build the data structure.
    kprCStepSequencer(const kprCStepContainer&, bool delMode = false);

    // Takes a list of procedure type tags.  Use typ_NONE to indicate a suppressed step
    kprCStepSequencer(const cowListUint&, bool delMode = false);

public:
    virtual ~kprCStepSequencer();

    void Append(typTypeTag);
    bool IsAppendable(typTypeTag, const cowListUint& localStateList) const;

    void Remove(int);
    bool IsRemovable(int) const;

    bool IsResumable(int, typTypeTag) const;
    bool IsSuppressable(int) const;

    cowListUint Appendable();
    cowListUint AppendableGeneral();
    cowListUint AppendablePerturbation();

    void Run();
    void Run(const QString& stepName, bool forReplacement = false);

    void InsertAfter(const QString& step, typTypeTag);
    void Replace(const QString& step, typTypeTag);

    // Convenience method
    void ClearStates();
    bool HasFrequencyStep() const { return hasFrequency; }
    void SetHasFrequencyStep(bool val) { hasFrequency = val; }

    cowListUint GetPrecedingCache(const cowListUint& localStateList) const;
    cowListUint GenerateAppendableList(const cowListUint& localStateList);


protected:

    const kprCStepContainer steps;
    bool hasFrequency;
    bool deletionMode;
    cowListUint procedureNames;
    cowListUint states;

    // Cache a list of lists.  
    //   For each step in the container, create a list of appendable
    //   procedure types, as if the given step were the last step in the 
    //   container.
    // 
    //   (In other words, it is not a list of "insertable" steps.)
    cowListListUint appendableCache;
    cowListUint initialStepAppendable;
};

#endif /* kprC_StepSequencer_h */