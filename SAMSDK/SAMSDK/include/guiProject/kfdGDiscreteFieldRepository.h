/* -*- mode: c++ -*- */
#ifndef KfdGDiscreteFieldRepository_h
#define KfdGDiscreteFieldRepository_h

// Includes

// Begin Local Includes
#include <gfwRepository.h>
#include <kfdGDiscreteFieldContProxy.h>

class gfwCopyForm;
class gfwRenameForm;
class gfwManagerForm;
class fldGDiscreteFieldEditorForm;
class fldGVolumeFractionForm;
class gfwEditorForm;
class SAMGuiObjectManager;

class KfdGDiscreteFieldRepository : public gfwRepository
{
	Q_OBJECT

  public:

    enum {
        ID_VOL_FRACT = gfwRepository::ID_LAST_FUNC,
        ID_LAST_FUNC
    };

	KfdGDiscreteFieldRepository(SAMGuiObjectManager *owner ,qryGDictProxy* proxy);
    ~KfdGDiscreteFieldRepository();

	virtual void onContentsChanged();
    /// Returns the prefix for new items
    virtual QString getNewItemPrefix() const;

    // This method (essentially) provides access to the protected activate()
    // method of the gfw base class; thus allowing programmatic edits.
    bool editField(const QString& fieldName);

    // These methods are a hack to allow fields created from within other
    // dialogs to get automatically selected.  Normally, this is not done!
    void setLastCreated(const QString &n) { lastCreated = n; }
	QString getLastCreated() { return lastCreated; }
    gfwManagerForm *GetManager() { return managerForm; }

  protected:

    /// Checks whether the management function can be activated.
    /// Adds special handling for Move Up and Move Down.
    bool mayActivate(uint func, const SAMSequenceString &seq) const;


    //kfdGDiscreteFieldContProxy proxy;
    fldGVolumeFractionForm *volFractForm;

    gfwManagerForm *managerForm;
    fldGDiscreteFieldEditorForm *DiscreteFieldForm;
    gfwEditorForm  *editorForm;
    gfwCopyForm    *copyForm;
    gfwRenameForm  *renameForm;
    QString lastCreated;
};

#endif
