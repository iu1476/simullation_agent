#include "CreatorToolsetPlugin.h"
#include "CreatorToolsetGui.h"

#include <SAMApp.h>
#include <SAMMainWindow.h>
#include <SAMModuleGui.h>

CreatorToolsetPlugin::CreatorToolsetPlugin()
{

}

CreatorToolsetPlugin::~CreatorToolsetPlugin()
{

}

void CreatorToolsetPlugin::registerToolset()
{
	SAMApp* app = SAMApp::getSAMApp();
	SAMMainWindow* mw = app->getSAMMainWindow();
	if (mw->getModule("Part"))
	{
		mw->getModule("Part")->registerToolset(&CreatorToolsetGui::Instance(), GUI_IN_MENUBAR | GUI_IN_TOOLBAR);
	}
}
