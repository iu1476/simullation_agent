/* -*- mode: c++ -*- */
#ifndef prtGPartRepository_h
#define prtGPartRepository_h

// Includes

// Begin Local Includes
#include <gfwRepository.h>
#include <gfwPartReposProxy.h>
#include <gfwInstanceReposProxy.h>
#include <gfwInstancePartProxy.h>

/*todo
#include <prtGPartEditForm.h>
#include <prtGPartCopyForm.h>
#include <gfwRenameForm.h>
*/
class SAMGuiObjectManager;
class prtGPartManagerForm;
class prtGPartEditForm;
class gfwFunctionData;
class gfwCopyForm;
class gfwRenameForm;

/**

 */
class prtGPartRepository : public gfwRepository
{
    Q_OBJECT

public Q_SLOTS:
    void onCmdHandleLock();
    void onCmdCancelModesForDelete();
    void onUpdIgnoreInvalidityToggle();

public:
    virtual bool mayActivate(uint func, const SAMSequenceString& seq) const;

    virtual QString UnpackNameFromIDString(const SAMSequenceString& seq) const;
    virtual QString UnpackNameFromIDString(const QString& sourceNames) const;
public:

    /// Constructor.
    prtGPartRepository(SAMGuiObjectManager* owner);

    /// Destructor.
    ~prtGPartRepository();

protected:

    virtual omuPrimitive* getModeArguments(
        uint func,                    ///< Function ID.
        const SAMSequenceString& arg    ///< Names of items.
    );


    /// Sends commands deleting the items from this repository.
    virtual void deleteItems(
        const SAMSequenceString& seq    ///< Names of items to delete.
    );

    gfwPartReposProxy proxy;     ///< 112 Part repository proxy.

    prtGPartManagerForm*	managerForm;  ///< 1072, 134 Part manager form.
	prtGPartEditForm*		partEditForm;  ///< 1072, 134 Part edit form.
	gfwInstanceReposProxy* instancesProxy;
	gfwInstancePartProxy* instancePartProxy;
    // todo, prtGPartCopyForm    copyForm;     ///< Part copy form.
    // todo, gfwRenameForm  renameForm;   ///< Part rename form.
};

#endif  // #ifdef prtGPartRepository_h