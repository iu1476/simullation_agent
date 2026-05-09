#ifndef kfdKMappingMeshSource_h
#define kfdKMappingMeshSource_h

#include <kfdKMappingSource.h>

class kfdKMappingMeshSource
{
public:
    kfdKMappingMeshSource();
    virtual ~kfdKMappingMeshSource();

public:
    virtual bool getUnsupportElemTypes(QString&);
    
};

#endif