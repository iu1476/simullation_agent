/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: odpKDdbToolsetClient.h
// 
// Description:
//

#ifndef odpKDdbToolsetClient_h
#define odpKDdbToolsetClient_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <ddbDdbToolsetClient.h>

//
// SECTION: Forward Declarations
//

//
// SECTION: Class definition
//

class odpKDdbToolsetClient : public ddbDdbToolsetClient
{
public:
    odpKDdbToolsetClient();
    virtual ~odpKDdbToolsetClient();

    // Inherited methods
    virtual void  RespondToOpenOdb( const QString& fileName );
    virtual void  RespondToCloseOdb( const QString& fileName );
    virtual void  RespondToUpdateOdb( const QString& fileName );
    virtual void  UpdateScene();
    virtual void  UpdateSceneForDatum( bool edit, const QString &name );
    virtual void  UpdateSceneForDeleteDatum( const QString& name );
    virtual void  UpdateModelForFieldOutput( const QString & );

private:
};

#endif  // #ifdef odpKDdbToolsetClient_h
