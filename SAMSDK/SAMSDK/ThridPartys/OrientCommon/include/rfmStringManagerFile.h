#ifndef rfmStringManagerFile_h
#define rfmStringManagerFile_h

#include <rfmContainers.h>
#include <rfmStringManager.h>
#include <rfmSpaceRepr.h>

class rfmStringManagerFile : public rfmStringManager
{
public:
	rfmStringManagerFile();
	virtual ~rfmStringManagerFile();

public:
	void Open(rfmSpaceRepr* space);
public:
	virtual void Flush();
	virtual void Neuter(const char*, const QString&);
	virtual void Internalize(const char*, QString*, int);
	virtual void Externalize(char*, const QString*, int);
	virtual int ExternalStringSize();

private:
	void Load();

	size_t String(const QString&);
	const QString& String(size_t);

private:
	rfmSpaceReprTP m_SpaceRepr;
	size_t m_CurrentOffset;
	rfmMapString2FileOffset m_String2FileOffsetMap;
	rfmMapFileOffset2String m_FileOffset2StringMap;
};

#endif