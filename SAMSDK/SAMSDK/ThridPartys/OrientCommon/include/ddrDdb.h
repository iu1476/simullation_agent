#ifndef ddrDdb_h
#define ddrDdb_h

// Begin local includes
#include <ddrResultContainer.h>
#include <ddrUserDataContainer.h>
#include <ddrCustomDataContainer.h>
#include <ddrModelContainer.h>
#include <clsIntCOW.h>
#include <cowArrayCOW.h>
#include <clsUid.h>
#include <romTransporterBase.h>
#include <cowCountedHld.h>
#include <ddrProductAddOn.h>
#include <ddrProductAddOnList.h>

/*todo
#include <diaDiagnosticDataContainer.h>
*/

#include <typTypeTag.h>

typedef cowCountedHld<romTransporterBase> ddrTransporterPtr;

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;
class romTransporter;

class ddrDdb
{
public:
    ddrDdb(const QString& name, const QString& fileName, const QString& description = "");

    ddrDdb(const clsReadVisitor& rv);

    ~ddrDdb();

    inline ddrModelContainer& GetModels();
    inline const ddrModelContainer& ConstGetModels() const;
    void SetModels(const ddrModelContainer& models);

    void SetTransporter(romTransporter* tr);
    romTransporter* GetTransporter();

    inline ddrResultContainer& GetResults();
    inline const ddrResultContainer& ConstGetResults() const;
    void SetResults(const ddrResultContainer& results);

    inline ddrUserDataContainer& GetUserData();
    inline const ddrUserDataContainer& ConstGetUserData() const;
    inline const QString& ConstGetDescription() const;
    void SetUserData(const ddrUserDataContainer& useData);

    /*todo
    diaDiagnosticData& GetDiagnosticData();
    const diaDiagnosticData& ConstGetDiagnosticData() const;
    */

    inline ddrCustomDataContainer& GetCustomData();
    inline const ddrCustomDataContainer& ConstGetCustomData() const;

    virtual ddrDdb* Copy() const;

    void DBWrite(const clsWriteVisitor& wv) const;

    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);

    int ModifyTimeAsInt() const { return modifyTime; }
    int CreateTimeAsInt() const { return creationTime; }

    QString ModifyTime() const;
    QString CreateTime() const;

    QString AnalysisVersion() const { return analysisVersion; }
    ddrProductAddOnList ProductAddOns() const { return productAddOns; }
    QString AnalysisSequence() const { return sequenceData;}
    inline int GetDatabaseVersion() const;
    bool checkUpwardsCompatibility() const;
    bool checkWriteCompatibility() const;

    bool OnlyHasUserDefinedData() const { return onlyHasUserDefinedData; }

    void SetAnalysisVersion( const QString& analVer) { analysisVersion = analVer; }
    void SetProductAddOns( const ddrProductAddOnList& addOns) { productAddOns = addOns; }

    void SetSequenceData( const QString& seqData) {sequenceData = seqData;}
    void SetOnlyHasUserDefinedData( bool in ) { onlyHasUserDefinedData = in; }
    void SetDescription(const QString& d);

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    const QString& Name() const { return name; }
    const QString& FileName() const { return  fileName; }

    void SetUpdateTime( bool ut ) { updateTime = ut; }
    bool GetUpdateTime() const { return updateTime; }


private:
    ddrTransporterPtr pad; // 8, 1
    ddrModelContainer models; // 24
    ddrResultContainer results; // 104
    ddrUserDataContainer userData; // 176

    /*todo
    diaDiagnosticDataContainer diagnosticData;
    */

    QString name; // 328, 41; 336, 42
    QString fileName; // 344, 43; 352, 44

    int modifyTime; // 360, 90
    int creationTime; // 364, 91
    QString modTimeAsString; // 368, 46; 376, 47
    QString createTimeAsString; // 384, 48; 392, 49 
    QString analysisVersion; // 400, 50; 408, 51
    QString sequenceData; // 416, 52; 424, 53
    QString description; // 432, 54; 440, 55
    ddrProductAddOnList productAddOns; // 448

    ddrCustomDataContainer customData; // 488

    int ddbVersion; // 560, 140

    bool updateTime; // 564 used to prevent a save from changing modification time

    // used for ddb only has user-defined data(no valid model and results)
    bool onlyHasUserDefinedData; // 565
			
    clsUid m_ClsUid; // 568
};

COWARRAYCOW2_DECL(ddrDdb, cowVirtual);

inline ddrModelContainer& ddrDdb::GetModels()
{
    return models;
}

inline const ddrModelContainer& ddrDdb::ConstGetModels() const
{
    return models;
}

inline ddrResultContainer& ddrDdb::GetResults()
{
    return results;
}

inline const ddrResultContainer& ddrDdb::ConstGetResults() const
{
    return results;
}

inline void ddrDdb::SetResults(const ddrResultContainer& r)
{
    results = r;
}

inline ddrUserDataContainer& ddrDdb::GetUserData()
{
    return userData;
}

inline const ddrUserDataContainer& ddrDdb::ConstGetUserData() const
{
    return userData;
}

inline void ddrDdb::SetUserData(const ddrUserDataContainer& u)
{
    userData = u;
}

inline const QString& ddrDdb::ConstGetDescription() const
{
    return description;
}

inline void ddrDdb::SetDescription(const QString& d)
{
    description = d;
}

inline int ddrDdb::GetDatabaseVersion() const
{
    return ddbVersion;
}

inline ddrCustomDataContainer& ddrDdb::GetCustomData()
{
    return customData;
}

inline const ddrCustomDataContainer& ddrDdb::ConstGetCustomData() const
{
    return customData;
}

#endif
