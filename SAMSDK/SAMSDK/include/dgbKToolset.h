/* -*- mode: c++ -*- */
#ifndef dgbKToolset_h
#define dgbKToolset_h

//
// Begin Local Includes
//
#include <omuPrimType.h>
#include <cowList.h>
#include <omiSingleton.h>
#include <dgbKModeFactory.h>

//
// SECTION: Forward Declarations
//

class dgbKSessionFragment;
class dgbKToolsetClient;
class dgbKViewFragment;

typedef dgbKToolsetClient* dgbKToolsetClientP;
COWLIST_ITER_DECL(dgbKToolsetClientP, dgbKToolsetClientList);

//
// SECTION: Class definition
//

class dgbKToolset : public omiSingleton<dgbKToolset>
{
    friend class omiSingleton<dgbKToolset>;
    dgbKToolset();

public:
    virtual ~dgbKToolset();

    // Add/remove clients. Return code indicates success/failure.
    bool AddClient(dgbKToolsetClient* client);

    dgbKToolsetClient* GetClient(omuObjectToDisplayTypeEnm type);
    bool RemoveClient(omuObjectToDisplayTypeEnm type);

    void Clear(omuObjectToDisplayTypeEnm type);

private:
    void RemoveAllClients();

    // Mode factory
    dgbKModeFactory modeFactory; // 8, 1

    // List of toolset clients
    dgbKToolsetClientList clientList; // 16
    dgbKSessionFragment* sessionFrag; // 48, 6
    dgbKViewFragment* viewFrag; // 56, 7
};

#endif  // #ifdef dgbKToolset_h