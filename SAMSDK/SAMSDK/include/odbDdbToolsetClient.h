/* -*- mode: c++ -*- */
#ifndef odbDdbToolsetClient_h
#define odbDdbToolsetClient_h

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

class odbDdbToolsetClient : public  ddbDdbToolsetClient
{
public:
    odbDdbToolsetClient();
    virtual ~odbDdbToolsetClient();

    // Inherited methods
    virtual void RespondToOpenOdb(const QString& fileName);
    virtual void RespondToCloseOdb(const QString& fileName);
    virtual void RespondToUpdateOdb(const QString& fileName);

private:
};

#endif  // #ifdef odbDdbToolsetClient_h