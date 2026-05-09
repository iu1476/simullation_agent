#ifndef SAMToolsetInterface_h
#define SAMToolsetInterface_h

#include <SAMGuiObjectManager.h>
#include <SAMToolsetGui.h>
#include <cowListString.h>

#include <QtPlugin>

class SAMToolsetGuiInterface
{
public:
	virtual ~SAMToolsetGuiInterface() {};
	virtual void registerToolset() = 0;
};

#define SAMToolsetGuiPlugin_iid "SAM.Pre.ToolsetGuiPlguin"
Q_DECLARE_INTERFACE(SAMToolsetGuiInterface, SAMToolsetGuiPlugin_iid)

#endif