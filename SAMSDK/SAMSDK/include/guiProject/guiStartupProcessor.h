#ifndef guiStartupProcessor_h
#define guiStartupProcessor_h

#include <cmdGCommandDoneCB.h>
#include <SAMCmdLineOptions.h>

class gfwContextSwitchModule;

class guiStartupProcessor : public cmdGCommandDoneCB
{
public:
	guiStartupProcessor(const SAMCmdLineOptions&);

	virtual ~guiStartupProcessor();

	virtual void cmdContinue();

public:
	int CompleteStartup();

public:
	void Startup();

public:
	static void loadDoneProc(void*, bool);

private:
	// todo, bool, 32
	int mode; // 36, 9
	SAMCmdLineOptions options; // 40
	// todo

	gfwContextSwitchModule* gfwModuleSwitcher; // 944, 118
};

#endif