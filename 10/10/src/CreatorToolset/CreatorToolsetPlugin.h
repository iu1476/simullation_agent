#ifndef CreatorToolsetPlugin_h
#define CreatorToolsetPlugin_h

#include <QtPlugin>
#include <SAMToolsetGuiInterface.h>


class CreatorToolsetPlugin : public QObject, SAMToolsetGuiInterface
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID SAMToolsetGuiPlugin_iid)
	Q_INTERFACES(SAMToolsetGuiInterface)
public:
	CreatorToolsetPlugin();
	virtual ~CreatorToolsetPlugin();

public:
	virtual void registerToolset();
};


#endif
