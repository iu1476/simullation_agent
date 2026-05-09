/* -*-  mode:C++  -*- */
#ifndef kamGAmplitudeEditorForm_h
#define kamGAmplitudeEditorForm_h

// Begin local includes

#include <gfwEditorForm.h>
#include <typTypeTag.h>

class SAMGuiObjectManager;
class kamGAmplitudeContainerProxy;

class kamGAmplitudeEditorForm : public gfwEditorForm
{
    Q_OBJECT
public:
    // Constructor and destructor:
    kamGAmplitudeEditorForm(SAMGuiObjectManager* owner);
    ~kamGAmplitudeEditorForm();

    /// Message handler for deactivating the mode.
    void onCmdDeactivate(QObject*, uint, void*);

protected:
    /// Returns the first dialog to be posted.
    virtual SAMDialog* getFirstDialog();

private:
	//kamGAmplitudeContainerProxy* amplitudeContainerProxy;

    typTypeTag amplitudeType;

public slots:
	int onCmdActivate(QObject* sender, uint sel, void* ptr)override;
};
#endif