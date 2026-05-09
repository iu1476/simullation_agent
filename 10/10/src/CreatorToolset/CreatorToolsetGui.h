/* -*- mode: c++ -*- */
#ifndef CreatorToolsetGui_h
#define CreatorToolsetGui_h

//
// Includes
//

// Begin local includes

#include <SAMToolsetGui.h>
#include <omiSingleton.h>
#include <omiSingleton.T>

#include <mmgGRemoteModeInstaller.h>
#include <mmgGModeInstaller.h>
#include <mgnGModeFactory.h>
#include <omuPrimType.h>


class CreatorForm;

//
// Class definition
//

class CreatorToolsetGui : public SAMToolsetGui, public omiSingleton<CreatorToolsetGui>
{
    Q_OBJECT
    friend class omiSingleton<CreatorToolsetGui>;
public:

    // Constructor and destructor:
    CreatorToolsetGui();
    ~CreatorToolsetGui();

private:
    // Copy constructor and assignment operator
    CreatorToolsetGui(const CreatorToolsetGui&);

protected:
    /// Activates modes when switching into derived module.
    virtual void activate();

    /// Deactivates modes when switching out of derived module.
    virtual void deactivate();

    /// Creates the module's menu items.
    virtual void createMenuItems();

    /// Creates the module's toolbox.
    virtual void createToolboxItems();

private:
    CreatorForm* m_creatorForm;
    
private slots:
	void CreatorUi();
	void PullCAEParameters();
	void CallSolver();
	void UploadSolverResult();
	
};

#endif
