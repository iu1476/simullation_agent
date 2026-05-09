#ifndef guiActor_h
#define guiActor_h

#include <omiSingletonExplicit.h>
#include <ipcActor.h>

#include <guiStartupProcessor.h>

class mmgGModeManagerRole;
class mduGSwitchModuleProcessor;
class cnvGCanvasRole;

class guiActor
	:	public ipcActor,
		public omiSingletonExplicit<guiActor>
{
	friend ipcActor* guiInit(const ipcSocket&);
	guiActor(const ipcSocket& sock);

public:
	~guiActor();

public:
	virtual bool inGui();
	virtual void initialize();

	virtual int completeStartup();

	static int TerminateCallback(void*);
	static int TerminateDropCallback(const QString&);

private:
	cnvGCanvasRole* canvasRole; // 312, 39
	mmgGModeManagerRole* modeManagerRole; // 320, 40
	mduGSwitchModuleProcessor* switchModuleProcessor; // 328, 41
	guiStartupProcessor startupProcessor; // 336
};

#endif