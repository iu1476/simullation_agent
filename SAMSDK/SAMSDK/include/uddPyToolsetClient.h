/* -*- mode: c++ -*- */
#ifndef uddPyToolsetClient_h
#define uddPyToolsetClient_h

// Begin local includes
#include <QString>


// Class definition
class uddPyToolsetClient
{
public:
    uddPyToolsetClient();
    virtual ~uddPyToolsetClient();

    virtual void DecrefPyObject(void *) = 0;
    virtual void *CopyPyObject(void *) = 0;

    virtual void *RepositorySupport(const QString &) = 0;
    virtual void SerializeUserData(QString &, void *) = 0;
    virtual void SerializeAppData(QString &, void *) = 0;
    virtual void *DeserializeData(const QString &, const QString &) = 0;
private:

};

#endif