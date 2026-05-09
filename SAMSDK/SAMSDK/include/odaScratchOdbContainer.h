
/* -*- mode: c++ -*- */
#ifndef odaScratchOdbContainer_h
#define odaScratchOdbContainer_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omiSingleton.h>
#include <QString>
#include <cowMapString2String.h>
#include <odbOdbRepository.h>
#include <ddbDdbToolsetClient.h>

//
// End Local Includes

//
// SECTION: Class definition for odaScratchODB
//

class odaScratchOdbToolsetClient : public ddbDdbToolsetClient
{
public:
    odaScratchOdbToolsetClient();
    virtual ~odaScratchOdbToolsetClient();

    // Inherited methods
    virtual void  RespondToOpenOdb(const QString& fileName);
    virtual void  RespondToCloseOdb(const QString& fileName);
    virtual void  RespondToUpdateOdb(const QString& fileName);

private:
};


class odaScratchOdbContainer : 
    public odbOdbMap, 
    public omiSingleton<odaScratchOdbContainer>
{
    friend class omiSingleton<odaScratchOdbContainer>;

public:
    odaScratchOdbContainer();
    ~odaScratchOdbContainer();
    void Insert(const QString& name);
    void Remove(const QString& name);
    bool IsScratchOdb(const odbOdb& odb);
    bool IsScratchOdbPath(const QString& path);
    const QString& ContainerKeyFromOdb(const odbOdb& odb) const;

private:
    odaScratchOdbToolsetClient toolsetClient; // 728, 91
    cowMapString2String pathToKey; // 744

};

#endif // #ifndef odaScratchOdbContainer_h