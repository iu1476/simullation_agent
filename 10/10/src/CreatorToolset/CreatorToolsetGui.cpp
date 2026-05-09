#include "CreatorToolsetGui.h"

#include <SAMMenuPane.h>
#include <SAMMenuCommand.h>

#include "CreatorForm.h"

CreatorToolsetGui::CreatorToolsetGui()
    : SAMToolsetGui("CreatorToolset"),
      m_creatorForm(NULL)
{
    createMenuItems();
    createToolboxItems();
}

CreatorToolsetGui::~CreatorToolsetGui()
{
    // Clean up
    delete m_creatorForm;
}

void CreatorToolsetGui::activate()
{
    // Activate the toolset
    SAMToolsetGui::activate();
}

void CreatorToolsetGui::deactivate()
{
    // Deactivate the toolset
    SAMToolsetGui::deactivate();
}

void CreatorToolsetGui::createMenuItems()
{
    // Create menu items
    SAMMenu* creatorMenu = new SAMMenu(this, tr("&Creator"));
    
    // Main menu item
    SAMMenuCommand* creatorCmd = new SAMMenuCommand(this, creatorMenu, tr("&Creator Toolset"));
    creatorMenu->addAction(creatorCmd);
    connect(creatorCmd, SIGNAL(triggered(bool)), this, SLOT(CreatorUi()));
}

void CreatorToolsetGui::createToolboxItems()
{
    // Create toolbox items
    // todo
}

void CreatorToolsetGui::CreatorUi()
{
    // Show the main creator form
    if (!m_creatorForm) {
        m_creatorForm = new CreatorForm(NULL);
    }
    m_creatorForm->show();
}

void CreatorToolsetGui::PullCAEParameters()
{
    // Pull CAE parameters from SAM software
    if (!m_creatorForm) {
        m_creatorForm = new CreatorForm(NULL);
    }
    m_creatorForm->pullCAEParameters();
    m_creatorForm->show();
}

void CreatorToolsetGui::CallSolver()
{
    // Call the solver
    if (!m_creatorForm) {
        m_creatorForm = new CreatorForm(NULL);
    }
    m_creatorForm->callSolver();
    m_creatorForm->show();
}

void CreatorToolsetGui::UploadSolverResult()
{
    // Upload solver result to platform
    if (!m_creatorForm) {
        m_creatorForm = new CreatorForm(NULL);
    }
    m_creatorForm->uploadSolverResult();
    m_creatorForm->show();
}
