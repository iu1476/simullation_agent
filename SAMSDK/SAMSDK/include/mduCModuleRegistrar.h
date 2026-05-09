#ifndef mduCModuleRegistrar_h
#define mduCModuleRegistrar_h

#include <omiSingleton.h>
#include <utlBtreeString2Ptr.h>

class mduCModuleRegistrar : public omiSingleton<mduCModuleRegistrar>
{
	friend class omiSingleton<mduCModuleRegistrar>;
	mduCModuleRegistrar();

public:
	~mduCModuleRegistrar();

	utlBtreeString2Ptr modules;

};

#endif