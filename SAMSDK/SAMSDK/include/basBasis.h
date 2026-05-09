#ifndef basBasis_h
#define basBasis_h

//
// Forward Declarations
//

class basBasis;
class romTransporter;
//
// Includes
//

// Begin local includes
#include <basMdbCOWObj.h>
#include <romWIPInterface.h>

//
// Class definitions
//

class basWIPForDdbIO : public romWIPInterface
{
public:
    basWIPForDdbIO() {};
    virtual ~basWIPForDdbIO();

    virtual void Start();
    virtual void End();
};

// 
// All catalogs have been killed, so I added the database interface from
// the deceased omg_CatalogManager here. -umn 4/28/97
//

class basBasis
{
private:
    basBasis();
    ~basBasis();

public:

    // Get the singleton instance of the Basis
    static basBasis* Instance(); 
    static void Finalize();

//
// Member functions
//
    const basMdb& Fetch();

    const basMdb& GetMdb();

    // Replace and check for occurrence of
    // [Fetch]*[Fetch][Fetch][Replace][Replace] pattern
    void Replace(const basMdb& root);
    // The following is an unchecked Replace, in that it does not
    // check for the occurrence of a 
    // [Fetch]*[Fetch][Fetch][Replace][Replace] pattern. Use of
    // this method requires approval from Rob, Dennis or Uttam.
    void UncheckedReplace(const basMdb& root);
    //
    // Database Methods from deceased omg_CatalogManager
    //
    void  SetDdbVersion(int ver) { ddbVersion = ver; }
    int  GetDdbVersion() const { return ddbVersion; }
    // Create a new mdb but no db file
    void NewMdb();

    // Open an existing db file
    void OpenMdb(const QString& fileName);

    // Close the already opened db file
    void CloseMdb();

    // Open an existing ddb (table-based mdb) file
    void OpenDdb(const QString& fileName);

    // Save to the already opened ddb file
    void SaveDdb();

    // Save to a ddb file
    void SaveDdbAs(const QString& fileName);

    // Close the already opened ddb file
    void CloseDdb();

    // Clear out exclusive cows from the ddb cow barn
    void CleanDdbCows();

    // flag indicating TMDB in use because pas created
    bool tmdbIsOpen() const { return pad != 0; }
private:

    static basBasis *theBasis;
    int ddbVersion; // 0, 0
    romTransporter* pad; // 8, 1
    romTransporter* auxPad; // 16, 2
    // the Basis is not to be treated as a value object!
    basBasis(const basBasis&);
    basBasis& operator=(const basBasis&);

    // until the Basis and database supports multiple databases
    // we will just have the mdb here. Should be
    // cow_Map<String, bas_MdbCOW> mdbRepos;
    //
    basMdbCOW mdb; // 24

    basMdbCOW auxMdb; // 40

    // modification number of last Replace; from basMdb
    double lastReplaceModCount; // 56, 7

    // modification number of last Write; from bas_Mdb
    double lastWriteModCount; // 64, 8

    basWIPForDdbIO m_wip; // 72, 9
};

#endif  // #ifdef bas_Basis_h
