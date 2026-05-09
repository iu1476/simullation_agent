/* -*- mode: c++ -*- */
#ifndef rgnGSetRepository_h
#define rgnGSetRepository_h

// Includes

// Begin Local Includes
#include <gfwRepository.h>

class rgnGRenameForm;
class gfwManagerForm;
class rgnGMergeForm;
class SAMGuiObjectManager;
class qryGDictProxy;
class rgnGRegionCreateForm;
class SAMSequenceString;

class rgnGSetRepository : public gfwRepository
{
    Q_OBJECT
public:
    enum 
    {
        ID_HANDLE_EDIT = gfwRepository::ID_LAST_FUNC,
        ID_EDIT_GEOM,
        ID_EDIT_NODE,
        ID_EDIT_ELEMENT,
        ID_EDIT_MIXED,
        ID_MERGE,
        ID_LAST_FUNC
    };
    /// Constructor.
    rgnGSetRepository(SAMGuiObjectManager *owner, qryGDictProxy *proxy);
    /// Destructor.
    ~rgnGSetRepository();

    virtual QString getNewItemPrefix() const;

    bool mayActivate(uint func, const SAMSequenceString &seq) const    ;
    
    virtual void deleteItems( 
        const SAMSequenceString& seq    ///< Names of items to delete.
    );

public slots:
    int onCmdEdit(QObject*, uint, void*);

protected:

    gfwManagerForm *managerForm;  // 112, 14 ///< Region manager form.
    rgnGRenameForm  *renameForm;   ///< Region rename form.
    rgnGMergeForm  *mergeForm;
    rgnGRegionCreateForm  *createForm;  // 136, 17 ///< Region create form.


};

#endif  // #ifdef rgnGSetRepositoryh
