#ifndef kfdKMappingSource_h
#define kfdKMappingSource_h

#include <QString>
#include <kfdCMappedField.h>

class aioofstream;

class kfdKMappingSource
{
public:
    kfdKMappingSource(bool, aioofstream*);
    virtual ~kfdKMappingSource();

public:
    virtual bool getUnsupportElemTypes(QString&);
    virtual void createSourceData(const kfdCMappedField&, const QString&) = 0;
    // todo, updateSourceData;
    virtual bool ExtrudeTo3D(double) = 0;

private:
    bool m_output;
    aioofstream* m_outputStream;
};

#endif