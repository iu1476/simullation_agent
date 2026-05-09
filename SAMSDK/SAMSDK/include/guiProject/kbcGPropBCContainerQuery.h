/* -*- mode: c++ -*- */
#ifndef kbcGPropBCContainerQuery_h
#define kbcGPropBCContainerQuery_h

// Includes

// Begin Local Includes

#include <kbcGPropBCContainerProxy.h>

// Forward declarations

// Class definition

class kbcGPropBCContainerQuery
{
public:

	static void Finalize();

	void Register(QryCBProc, void*);
	void UnRegister(QryCBProc, void*);

	static kbcGPropBCContainerProxy* Proxy();

protected:

	kbcGPropBCContainerQuery();
	~kbcGPropBCContainerQuery();

private:

	static kbcGPropBCContainerQuery* theInstance;
	kbcGPropBCContainerProxy* containerProxy;
};

#endif  // #ifdef kbcGPropBCContainerQuery_h