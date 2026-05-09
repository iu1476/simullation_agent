/* -*- mode: c++ -*- */
#ifndef rgnGSurfaceRepository_h
#define rgnGSurfaceRepository_h

// Includes

// Begin Local Includes
#include <gfwRepository.h>

class rgnGRenameForm;
class rgnGMergeForm;
class gfwManagerForm;
class SAMGuiObjectManager;
class rgnGSurfaceCreateForm;


class rgnGSurfaceRepository : public gfwRepository
{
    Q_OBJECT

public:
    /// Constructor.
    rgnGSurfaceRepository(SAMGuiObjectManager *owner, qryGDictProxy *proxy);

    /// Destructor.
    ~rgnGSurfaceRepository();

    virtual QString getNewItemPrefix() const;

    // to stipple some operations for instance surfaces
    bool mayActivate(uint func, const SAMSequenceString &seq) const;

    // re-implement due to problems with repository name
    // (allSurfaces vs surfaces)
    virtual void deleteItems( 
        const SAMSequenceString &seq    ///< Names of items to delete.
    );    
protected:

    gfwManagerForm *managerForm;  ///< Surface manager form.
    rgnGRenameForm  *renameForm;   ///< Surface rename form.
    rgnGMergeForm  *mergeForm;
    rgnGSurfaceCreateForm *createForm;
};

#endif  // #ifdef rgnGSurfaceRepository_h
