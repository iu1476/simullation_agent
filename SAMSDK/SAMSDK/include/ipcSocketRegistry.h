#ifndef ipcSocketRegistry_h
#define ipcSocketRegistry_h

#include <omiSingleton.h>
#include <cowMapInt2Int.h>

class ipcSocketRegistry : public omiSingleton<ipcSocketRegistry>
{
	friend class omiSingleton<ipcSocketRegistry>;

public:
	~ipcSocketRegistry();

private:
	ipcSocketRegistry();

public:
	cowMapInt2Int sockets;
};


#endif