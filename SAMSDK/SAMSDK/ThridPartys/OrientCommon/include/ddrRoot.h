#ifndef ddrRoot_h
#define ddrRoot_h

#include <time.h>

// Begin local includes
#include <ddrDdbContainer.h>
#include <cowMap.h>
#include <clsClassRegistrar.h>
#include <cowMapString2String.h>
#include <thrThreadSingleton.h>

struct ddrOpenCountEntry
{
    int numOpen;
    bool readOnly;
};

COWMAP_ITER_DECL(QString, ddrOpenCountEntry, ddrOpenCountMap);

// Class definition
class ddrRoot : public thrThreadSingleton<ddrRoot>
{
private:
    ddrRoot();
    friend class thrThreadSingleton<ddrRoot>;
    friend class thrThrSingletonRegistry;

public:
    static int Finalize();

    const ddrDdbContainer& Fetch();

    const QString& OpenDdb(const QString& fileName, bool readOnly, const QString& alternatePersistentName = QString());
    const QString& OpenH5(const QString& name, const QString& fileName, const QString& description = "");

    void CreateDdb(const QString& fileName, const QString& desc);

    void SaveDdb(const QString& fileName, bool updateTime = true);

    bool IsMember(const QString& fileName);

    const QString& GetFileName(const QString& persName) const;
    const QString& GetPersistentName(const QString& fileName) const;

    void Replace(const ddrDdbContainer& ddbContainer);

    void CloseDdb(const QString& fileName);

    //  Set the registrara with a const pointer to the registrar
    //  which can used to provide a const accessor for the registrar
    //  for read purposes only.
    void SetRegistrar(const clsClassRegistrar* rg) { reg = rg; }
    const clsClassRegistrar* GetClassRegistrar(void) const { return reg; }
    bool RegistrarInitialized() { return (!reg == 0); }

    // Method for verifying that the given filename has the same
    // creation date.
    // DNOTE: *Only* works with DDB. Use ddbOdbUtils for ODB format.

    bool VerifyCreationDate(const QString& file);
    time_t ReadCreationDate(const QString& file);

    ~ddrRoot();

private:

    ddrDdbContainer ddbCont; // 0
    const clsClassRegistrar* reg; // 24, 3
    cowMapString2String nameFilter; // 32
    ddrOpenCountMap openCount; // 56

    ddrRoot(const ddrRoot&);
    ddrRoot& operator=(const ddrRoot&);
};

#endif