/* -*- mode: c++ -*- */
#ifndef kamGAmplitudeRepository_h
#define kamGAmplitudeRepository_h

// Includes

// Begin Local Includes
#include <gfwRepository.h>

class kamGRenameForm;
class gfwManagerForm;
class kamGMergeForm;
class SAMGuiObjectManager;
class qryGDictProxy;
class kamGAmplitudeCreateForm;
class SAMSequenceString;
class gfwEditorForm;
class kamGAmplitudeEditorForm;
class gfwCreateDB;

class kamGAmplitudeRepository : public gfwRepository
{
    Q_OBJECT
public:
    /// Constructor.
    kamGAmplitudeRepository(SAMGuiObjectManager *owner, qryGDictProxy *proxy);
    /// Destructor.
    ~kamGAmplitudeRepository();

    virtual QString getNewItemPrefix() const;

    bool mayActivate(uint func, const SAMSequenceString &seq) const    ;
    
    virtual void deleteItems( 
        const SAMSequenceString& seq    ///< Names of items to delete.
    );

    int onCmdEdit();

protected:

    gfwManagerForm *managerForm;  // 112, 14 ///< Amplitude manager form.
    kamGRenameForm *renameForm;   ///< Amplitude rename form.
    kamGMergeForm *mergeForm;
    kamGAmplitudeCreateForm *createForm;   ///< Amplitude create form.
	kamGAmplitudeEditorForm *editorForm;
	//gfwCreateDB *editorForm;
};

#endif  // #ifdef kamGAmplitudeRepositoryh
