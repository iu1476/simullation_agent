#ifndef rfmSpaceReprFile_h
#define rfmSpaceReprFile_h

#include <rfmSpaceRepr.h>

class rfmDatabaseRepr;

class rfmSpaceReprFile : public rfmSpaceRepr
{
public:
	rfmSpaceReprFile(rfmDatabaseRepr&, int quantum = -1);
	rfmSpaceReprFile(rfmDatabaseRepr&, const rfmHandle& handle, int quantum = -1);
	virtual ~rfmSpaceReprFile();

public:
	virtual bool ReadOnly() const;
	virtual size_t Length() const;
	virtual void Seek(size_t);
	virtual size_t Location() const;
	virtual void Flush();
	virtual size_t Extend(size_t);

	virtual int Read(char*, int);
	virtual int Write(const char*, int);

public:
	virtual rfmStringManager& StringManager() const;

public:
	virtual rfmHandle Handle() const;
	virtual size_t Allocation() const;
	virtual void Truncate(size_t length);

private:
	rfmDatabaseRepr& m_DatabaseRepr;
	rfmHandle m_Handle;
	QByteArray m_Key;
	QByteArray m_Buffer;
	size_t m_Location;
	size_t m_Length;
};

#endif