#ifndef rfmFileException_h
#define rfmFileException_h

// Begin local includes
#include <nexTextException.h>
// End local includes

class rfmFileException : public nexTextException
{
public:
	rfmFileException(const QString& text);
	virtual void Propagate() const;
};

class rfmFileReadOnlyExc : public rfmFileException
{
public:
	rfmFileReadOnlyExc(const QString& fileName);
	virtual void Propagate() const;
};

class rfmFileConnectExc : public rfmFileException
{
public:
	rfmFileConnectExc(const QString& url, const QString& text);
	virtual void Propagate() const;
};

class rfmFileFailExc : public rfmFileException
{
public:
	rfmFileFailExc(const QString& url, const QString& text);
	virtual void Propagate() const;
};

class rfmFileCacheExc : public rfmFileException
{
public:
	rfmFileCacheExc();
	virtual void Propagate() const;
};

class rfmFileBadParameterExc : public rfmFileException
{
public:
	rfmFileBadParameterExc(const char* method);
	virtual void Propagate() const;
};

class rfmFileNoSuchFile : public rfmFileException
{
public:
	rfmFileNoSuchFile(const QString& fileName);
	virtual void Propagate() const;
};

class rfmFileNotReadable : public rfmFileException
{
public:
	rfmFileNotReadable(const QString& fileName);
	virtual void Propagate() const;
};

#endif