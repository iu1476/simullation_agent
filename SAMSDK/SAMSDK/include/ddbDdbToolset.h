/* -*- mode: c++ -*- */
#ifndef ddbDdbToolset_h
#define ddbDdbToolset_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//

#include <odiKModelShortcut.h>
#include <ddbModel.h>
#include <thrThreadSingleton.h>

//
// SECTION: Forward Declarations
//
class ddbDdbToolsetClient;
class ddbDdb;

typedef ddbDdbToolsetClient* ddbDdbToolsetClientP;
#include <cowList.h>
COWLIST_ITER_DECL(ddbDdbToolsetClientP, ddbDdbToolsetClientList);

//
// SECTION: Class definition
//

class ddbDdbToolset : public thrThreadSingleton<ddbDdbToolset>
{
    friend class thrThreadSingleton<ddbDdbToolset>;
    friend class thrThrSingletonRegistry;

public:
    ~ddbDdbToolset();

    // Add/remove clients. Return code indicates success/failure.
    bool AddClient(ddbDdbToolsetClient* client);
    ddbDdbToolsetClient* GetClient(uint clientIndex);
    bool RemoveClient(ddbDdbToolsetClient* client);
    void RemoveAllClients();

    ddbDdb OpenOdb(const QString& fileName, bool readOnly, bool respond = true);
    ddbDdb OpenH5(const QString& name,
        const QString& path,
        const QString& description,
        bool respond);

    void CloseOdb(const QString& fileName);

    // Return status indicates whether the ODB contents have changed.
    // Returns true if it has changed.
    bool UpdateOdb(const QString& fileName, bool isViewer = false);
    void UpdateScene();
    void UpdateSceneForDatum(bool edit, const QString& name);
    void UpdateSceneForDeleteDatum(const QString& name);

    void UpdateModelForFieldOutput(const QString&);

    // Method used for snapping.
    bool  IsUpToDate(const QString& fileName);

    // Returns true if the database version is less than or equal to the 
    // database version corresponding to this release
    bool  VerifyFileVersion(const QString& fileName);

    static int Finalize();

private:
    // List of toolset clients
    ddbDdbToolsetClientList clientList; // 0
    uint nextClientReference; // 32, 8

    // Hide this.
    ddbDdbToolset();
};

#endif  // #ifdef ddbDdbToolset_h