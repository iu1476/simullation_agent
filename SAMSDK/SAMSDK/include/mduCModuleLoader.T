#ifndef mduCModuleLoader_T
#define mduCModuleLoader_T

#include <mduCModuleLoader.h>

template <class Primary, class Leaf>
mduCModule* mduCModuleLoader<Primary, Leaf>::getModule()
{
	return new Leaf;
}

#endif /*mduCModuleLoader_h*/
