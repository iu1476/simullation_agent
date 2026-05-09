#ifndef engGSpringToolsetGui_h
#define engGSpringToolsetGui_h

// Begin Local Includes

#include <SAMToolsetGui.h>
#include <omiSingleton.h>
#include <mmgGRemoteModeInstaller.h>

// Forward declaration

class SAMMenu;
class SAMModuleGui;
class gutNonPropagatingFragment;
class engGSpringRepository;

class engGSpringToolsetGui : public SAMToolsetGui, public omiSingleton<engGSpringToolsetGui>
{
	friend class omiSingleton<engGSpringToolsetGui>;

public:
	~engGSpringToolsetGui();

	virtual void activate();
	virtual void deactivate();

	/// Creates the toolset's menu items.
	SAMMenu* createMenuItems(SAMModuleGui* module, SAMMenu* parent);

	void createAssemblyBranches(const QString& moduleName, bool primary);
	void createPartBranches(const QString& moduleName, bool primary);

private:
	engGSpringRepository* SpringRepository; // 280, 35
	engGSpringToolsetGui();

	// Data Members:
	gutNonPropagatingFragment* partSpringBranch; // 288, 36
	gutNonPropagatingFragment* assySpringBranch; // 296, 37
};

#endif  // #ifdef engGSpringToolsetGui_h