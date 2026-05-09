/* -*- mode: c++ -*- */
#ifndef engGSpringRepository_h
#define engGSpringRepository_h

// Includes

// Begin Local Includes
#include <gutNonPropRepository.h>
#include <gutNonPropManagerForm.h>
#include <kefGSpringContainerProxy.h>

class SAMGuiObjectManager;
class engGSpringCreateForm;
class engGSpringEditorForm;

class engGSpringRepository : public gutNonPropRepository
{
	Q_OBJECT

public:
	/// Constructor.
	engGSpringRepository(SAMGuiObjectManager *owner);
	/// Destructor.
	~engGSpringRepository();

	/// Returns 'Spring/Dashpot'
	QString getNewItemPrefix() const;

protected:
	kefGSpringContainerProxy proxy;

	gutNonPropManagerForm* managerForm;
	engGSpringCreateForm *createForm;
	engGSpringEditorForm *editorForm;
};

#endif  // 