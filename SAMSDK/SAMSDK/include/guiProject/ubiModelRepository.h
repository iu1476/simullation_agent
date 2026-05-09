/* -*- mode: c++ -*- */
#ifndef ubiModelRepository_h
#define ubiModelRepository_h

// Includes

// Begin Local Includes
#include <gfwRepository.h>
#include <sesGModelContainerProxy.h>

class gfwEditorForm;
class gfwCreateForm;
class ubiModelCopyForm;
class gfwRenameForm;
class gfwManagerForm;
class SAMForm;
class SAMGuiObjectManager;
class ModelCopyForm;


class ubiModelRepository : public gfwRepository
{
    Q_OBJECT

public:
    enum 
    {
        // New management functions
        ID_EDIT_KEYWORDS = gfwRepository::ID_LAST_FUNC,
        ID_CREATE_NO_FORM_CANCEL,
        ID_RENAME_NO_FORM_CANCEL,
        ID_COPY_NO_FORM_CANCEL,
        ID_COPY_OBJECTS,
        ID_LAST_FUNC,

        // Message IDs
        ID_HANDLE_CREATE = gfwRepository::ID_LAST,
        ID_HANDLE_RENAME,
        ID_HANDLE_COPY,
        ID_HANDLE_EDIT_KEYWORDS,
        ID_HANDLE_MODEL_DELETE,
        ID_LAST
    };

public:
    /// Constructor.
    ubiModelRepository(SAMGuiObjectManager *owner );

    /// Destructor.
    ~ubiModelRepository();


public slots:
    void onCmdHandleEditKeywords();
    int onCmdHandleCreate(QObject*, uint, void*);
    void onCmdHandleRename();
    void onCmdHandleCopy();
    void onCmdHandleModelDelete();
	int onCmdHandleDelete(QObject*, uint, void*)override;

protected:
    
    sesGModelContainerProxy proxy; // 112

    gfwManagerForm   *managerForm;    ///< 816, 102 Model manager form.
    SAMForm           *createEditorForm; ///< Editor in model create form.
    SAMForm           *editorForm;     ///< Model editor form.
     ubiModelCopyForm *copyForm;       ///< Model copy form.
    //ModelCopyForm* copyForm;       ///< Model copy form.
    gfwRenameForm    *renameForm;     ///< Model rename form.

    
};

#endif  // #ifdef ubiModelRepository_h
