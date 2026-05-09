#ifndef rfmIOS_h
#define rfmIOS_h

#include <rfmIO.h>
class rfmStringManager;

class rfmIOS : public rfmIO
{
public:
	rfmIOS();
	virtual ~rfmIOS();

public:
	virtual rfmStringManager& StringManager() const = 0;

	virtual int ReadStringArray(QString*, int);
	virtual QString ReadString();

	virtual void WriteStringArray(const QString*, int);
	virtual void WriteString(const QString&);

};
#endif