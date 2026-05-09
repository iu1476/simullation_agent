#ifndef kfdKMappingPointSource_h
#define kfdKMappingPointSource_h

#include <kfdKMappingSource.h>

class kfdKMappingPointSource : public kfdKMappingSource
{
public:
	kfdKMappingPointSource(bool, aioofstream*);
	virtual ~kfdKMappingPointSource();
};

#endif // !kfdKMappingPointSource_h
