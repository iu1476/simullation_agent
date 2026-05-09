#ifndef odmVectorSetContainer_h
#define odmVectorSetContainer_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <omiBtree.h>
#include <omuVarrayPtr.h>
#include <odpKVectorSet.h>
#include <odmVariable.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

OMIBTREE_DECL(int, int, odmVectorSetMap);


/**
 *  Vector data set container.
 */

class odmVectorSetContainer
{
public:
    /// Constructors
    odmVectorSetContainer();
    odmVectorSetContainer(int numSets);

    /// Destructor
    ~odmVectorSetContainer();

    /// Empty the container
    void clear();

    /// Append a vector to the set, adopting the input pointer
    int appendVectorSet(int id, odpKVectorSet* vectors);

    /// Returns a vector from the set
    const odpKVectorSet& constGetVectorSet(int id) const;

    /// Returns the bounding box of the all the vectors in the set
    void getBounds(odmDataSetRange& bounds) const;

    /// Returns true if the specified variables are the same as those in this coordinate object, false otherwise
    bool isCurrent(int step, omiBlkBitVect inst) const;

    /// Returns true if the specified variables are the same as those in this deformed coordinate object, false otherwise
    bool isCurrent(int step, bool userStep, int frame, const odmVariableRef& var, const odmVector& scale, omiBlkBitVect inst) const;

    /// Sets the the variables
    void updateVariables(omiBlkBitVect inst, int step, bool userStep, bool isDeformed, int frame,
        const odmVariableRef& var, const odmVector& scale);

    /// Returns the number of vector sets in the container
    int size() const { return m_vectorSets.Length(); }

    /// Returns true if the container is empty
    bool empty() const { return m_vectorSets.Length() < 1; }

private:

    /// Undefined copy constructor
    odmVectorSetContainer(const odmVectorSetContainer& copy);

    /// Undefined assignment operator
    odmVectorSetContainer& operator=(const odmVectorSetContainer& rhs);

private:

    odmVectorSetMap m_vectorSetMap;
    omuVarrayPtr m_vectorSets;

    int m_stepIndex;
    int m_frameIndex;
    odmVariableRef m_variableRef;
    odmVector m_scale;
    omiBlkBitVect m_modelInst;
    bool m_deformed;
    bool m_isUserStep;
};

#endif // #ifndef odmVectorSetContainer_h