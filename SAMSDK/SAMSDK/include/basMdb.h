/* -*- mode: c++ -*- */
#ifndef basMdb_h
#define basMdb_h
//
// Forward Declarations
//

class basMdb;
class basBasis;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Begin local includes
#include <basModCounter.h>
#include <basModelRepos.h>
#include <basUserData.h>
#include <basRepository.h>
#include <basExtensionTable.h>
#include <clsUid.h>

MDLEXTENSIONSUBJECT_DECL(basMdb, basExtensionTable, basMdbExtension);

class basMdb : public basMdbExtension
{
// Class Interface:
public:

    // Constructors, Destructor
    basMdb();

    // Acessors for the Models
    inline basModelMap& GetModels();
    inline const basModelMap& ConstGetModels() const;
    inline void SetModels(const basModelMap& map);

    // Acessors for the Jobs
    inline static void RegisterJobs(const mdlRepository& jobs);
    inline mdlRepository& GetJobs();
    inline const mdlRepository& ConstGetJobs() const;
    inline void SetJobs(const mdlRepository&);
    inline static void UnRegisterJobs();

    // Acessors for the userData
    static void RegisterUserData(const basUserData& userData);
    inline basUserData& GetUserData();
    inline const basUserData& ConstGetUserData() const;
    inline void SetUserData(const basUserData&);
    static void UnRegisterUserData();

    inline double ConstGetModCount() const;
    inline void UpdateModCount();

    bool ConstGetVerifyMdbCalled() const { return verifyMdbCalled; }
    void SetVerifyMdbCalled(const bool& v) { verifyMdbCalled = v; }

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    int GetLastModelID() const;
    void IncrementModelIDCounter();
public:

    // Messaging/Database interface
    static void CowDtor(clsIntCOW*);
    basMdb(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    basReposADO models; // 72
    // Added this for two purposes:
    //   1. optimize Write; if mdb unchanged, don't write
    //   2. detect if nested fetch & replace was called
    basModCounter modCount; // 112
    bool verifyMdbCalled; // 136
    int modelIDCounter; // 140, 35;

private:

    clsUid m_ClsUid;
};

inline double basMdb::ConstGetModCount() const
{
    return modCount.ConstGetModCount();
}

inline void basMdb::UpdateModCount()
{
    modCount.UpdateModCount();
}

//
// Inlines
//

inline basModelMap& basMdb::GetModels()
{
    return dynamic_cast<basModelMap&>(models.Get());
}

inline const basModelMap& basMdb::ConstGetModels() const
{
    return (basModelMap&)(models.ConstGet());
}

inline void basMdb::SetModels(const basModelMap& map)
{
    models = new basModelMap(map);
}

//
//  Acessor Functions for the Jobs.
//
inline void basMdb::RegisterJobs(const mdlRepository& jobs)
{
    // Register the jobs extension with the mdb.
    basMdbExtension::RegisterExtension("jobs", jobs);
}



inline mdlRepository& basMdb::GetJobs()
{
    return dynamic_cast<mdlRepository&>(basMdbExtension::GetExtension("jobs"));
}

inline const mdlRepository& basMdb::ConstGetJobs() const
{
    return dynamic_cast<const mdlRepository&>(basMdbExtension::ConstGetExtension("jobs"));
}

inline void basMdb::SetJobs(const mdlRepository& repos)
{
    basMdbExtension::SetExtension("jobs", repos);
}

inline void basMdb::UnRegisterJobs()
{
    // Remove the Jobs extension from the MDB
    basMdbExtension::UnRegisterExtension("jobs");
}

//
//  Acessor Functions for the userData.
//
inline void basMdb::RegisterUserData(const basUserData& userData)
{
    // Register the userData extension with the mdb.
    basMdbExtension::RegisterExtension("customData", userData);
}

inline basUserData& basMdb::GetUserData()
{
    
    return dynamic_cast<basUserData&>(basMdbExtension::GetExtension("customData"));
}

inline const basUserData& basMdb::ConstGetUserData() const
{
    return dynamic_cast<const basUserData&>(basMdbExtension::ConstGetExtension("customData"));
}

inline void basMdb::SetUserData(const basUserData& userData)
{
    basMdbExtension::SetExtension("customData", userData);
}

inline void basMdb::UnRegisterUserData()
{
    // Remove the userData extension from the mdb
    basMdbExtension::UnRegisterExtension("customData");
}


#endif  // #ifdef basMdb_h

