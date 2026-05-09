#ifndef fspFontFactoryFile_h
#define fspFontFactoryFile_h

#include <fspFontFactory.h>

class fspFontFactoryFile : public fspFontFactory
{
public:
	fspFontFactoryFile(const QString&, uint, uint);
    virtual ~fspFontFactoryFile();
public:
    virtual fspTextFont* NewFont(const fspFontDescription& desc);

    virtual QString Description();

    virtual fspFontFactory* Transform(uint style);

private:
    QString m_FileName; // 8, 1; 16, 2
    uint m_FaceIndex; // 24, 6
    uint m_Style; // 28, 7
};

#endif