#ifndef engGInertiaRepository_h
#define engGInertiaRepository_h

// Includes

// Begin Local Includes
#include <gutNonPropRepository.h>
#include <gutNonPropManagerForm.h>
#include <kefGInertiaContainerProxy.h>


class SAMGuiObjectManager;
class engGInertiaCreateForm;
class engGInertiaEditorForm;


class engGInertiaRepository : public gutNonPropRepository
{
	Q_OBJECT

public:
	/// Constructor.
	engGInertiaRepository(SAMGuiObjectManager *owner);

	/// Destructor.
	~engGInertiaRepository();

	/// Returns 'Inertia'
	QString getNewItemPrefix() const;

protected:

	kefGInertiaContainerProxy proxy;

	gutNonPropManagerForm* managerForm;
	engGInertiaCreateForm *createForm;
	engGInertiaEditorForm *editorForm;
};

#endif  // #ifdef engG_InertiaRepository_h
