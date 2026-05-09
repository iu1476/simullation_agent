/* -*- mode: c++ -*- */
#ifndef gutNonPropRepository_h
#define gutNonPropRepository_h

// Includes


// Begin Local Includes
#include <gfwRepository.h>
#include <qryGDictProxy.h>
#include <SAMSequenceString.h>
#include <SVAGMODGAPI.h>

// Forward declarations
class qryGDictProxy;
class SAMSequenceString;

/**
   This class is derived from gfwRepository so we can get access to some protected functions.
 */
class SVAGMODGAPI gutNonPropRepository : public gfwRepository
{
    Q_OBJECT
public:
    // Constructor.
    gutNonPropRepository(qryGDictProxy* dictProxy);
    gutNonPropRepository(gfwRepository* repo);
    // Destructor.
    ~gutNonPropRepository();

    ///< Names of items to suppress.
    void SuppressItems(const SAMSequenceString& seq) 
    {
        suppressItems(seq);
    }

    ///< Names of items to resume.
    void ResumeItems(const SAMSequenceString& seq) 
    {
        resumeItems(seq);
    };

    /// Checks whether the management function can be activated.
    virtual bool mayActivate(
        int func,                    ///< Function ID.
        const SAMSequenceString& items  ///< Names of argument items.
    ) const;
};

#endif  // #ifdef gutNonPropRepository_h