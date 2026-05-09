/* -*- mode: c++ -*- */
#ifndef kfdGAnalyticalFieldRepository_h
#define kfdGAnalyticalFieldRepository_h

// Includes

// Begin Local Includes
#include <gfwRepository.h>

class kfdGRenameForm;
class gfwManagerForm;
class kfdGMergeForm;
class SAMGuiObjectManager;
class qryGDictProxy;
class kfdGPointCloudAFEditForm;
class kfdGOdbMeshAFEditForm;
class SAMSequenceString;

class kfdGAnalyticalFiledCreateForm;

class kfdGAnalyticalFieldRepository : public gfwRepository
{
    Q_OBJECT
public:
    enum
    {
        ID_ANALYTICALFIELD_MENU = gfwRepository::ID_LAST_FUNC,
        ID_ODBMESH,
    };
    /// Constructor.
    kfdGAnalyticalFieldRepository(SAMGuiObjectManager *owner, qryGDictProxy *proxy);
    /// Destructor.
    ~kfdGAnalyticalFieldRepository();

    virtual void onContentsChanged();

    virtual QString getNewItemPrefix() const;

    bool mayActivate(uint func, const SAMSequenceString &seq) const    ;
    
    virtual void deleteItems( 
        const SAMSequenceString& seq    ///< Names of items to delete.
    );

    int onCmdEdit();

protected:

    gfwManagerForm *managerForm;  // 112, 14 ///< Analytical Field manager form.
    kfdGRenameForm *renameForm;   ///< Analytical Field rename form.
    kfdGMergeForm *mergeForm;
	kfdGPointCloudAFEditForm* editPointCloudForm;
	kfdGOdbMeshAFEditForm* editOdbMeshForm;

	kfdGAnalyticalFiledCreateForm* createForm;
	

};

#endif  // #ifdef kfdGAnalyticalFieldRepositoryh
