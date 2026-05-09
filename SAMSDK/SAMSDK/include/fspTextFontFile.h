#ifndef fspTextFontFile_h
#define fspTextFontFile_h

#include <fspTextFont.h>

class fspTextFontFile : public fspTextFont
{
public:
	fspTextFontFile(const fspFontDescription& desc);
	virtual ~fspTextFontFile();

public:
	virtual bool LoadFontImpl(const char*, int) = 0;

public:
	bool LoadFont(const char*, int);
	bool GetFontFile(QString&, int&) const;

private:
	QString m_FileName; // 88, 11; 96, 12
	int m_FaceIndex; // 104, 26 
	bool m_FileLoaded; // 108
};

#endif