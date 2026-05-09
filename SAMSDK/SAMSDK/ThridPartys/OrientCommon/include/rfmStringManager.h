#ifndef rfmStringManager_h
#define rfmStringManager_h

#include <QString>

class rfmStringManager
{
public:
	rfmStringManager();
	virtual ~rfmStringManager();

public:
	virtual void Flush() = 0;
	virtual void Neuter(const char*, const QString&) = 0;
	virtual void Internalize(const char*, QString*, int) = 0;
	virtual void Externalize(char*, const QString*, int) = 0;
	virtual int ExternalStringSize() = 0;
};

#endif