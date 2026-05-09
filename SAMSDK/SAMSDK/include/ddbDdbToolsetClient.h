/* -*- mode: c++ -*- */
#ifndef ddbDdbToolsetClient_h
#define ddbDdbToolsetClient_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <BasicConstants.h>
#include <QString>

//
// SECTION: Class definition
//

class ddbDdbToolsetClient
{
public:
    ddbDdbToolsetClient();
    virtual ~ddbDdbToolsetClient();

    // Used to keep track of individual clients in a client list.
    void SetClientId( const uint  id ) { clientId = id; }
    uint ClientId() const { return  clientId; }

    // Methods called by ddbDdbToolset to notify clients of database
    // activity
    virtual void RespondToOpenOdb( const QString& fileName ) = 0;
    virtual void RespondToCloseOdb( const QString& fileName ) = 0;
    virtual void RespondToUpdateOdb( const QString& fileName ) = 0;
    virtual void UpdateScene();
    virtual void UpdateSceneForDatum( bool edit, const QString &name );
    virtual void UpdateSceneForDeleteDatum(const QString& name );
    virtual void UpdateModelForFieldOutput(const QString &);

    bool IsViewer() const { return isViewer; }
    
protected:
    bool isViewer;
    
private:
    uint  clientId;
};

#endif  // #ifdef ddbDdbToolsetClient_h
