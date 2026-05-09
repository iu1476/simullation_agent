/* -*- mode: c++ -*- */
#ifndef sesKSessionState_h
#define sesKSessionState_h

// Begin Local Includes

#include <cowListString.h>
#include <cowListInt.h>
#include <mdlRepository.h>
#include <mdlExtension.h>
#include <mdlExtensionSubject.h>
#include <sesKExtensionTable.h>
#include <sesCVpContext.h>
#include <sesKViewportRepository.h>
#include <sesKUserData.h>
// Forward Declarations

class sesKSessionState;
// typedefs

MDLEXTENSIONSUBJECT_DECL(sesKSessionState, sesKExtensionTable, sesKSessionExtension);

// Class definition

class sesKSessionState : public sesKSessionExtension
{
public:

    friend class basBasis;
    friend class basModelDictIntObj;
    friend class basMdbIntObj;

    ///////////////////////////////////////////////////////////////////////
    // Access, Destructor
    static sesKSessionState* Instance();   // Get the singleton instance 
    ~sesKSessionState();

    ///////////////////////////////////////////////////////////////////////
    // called by intialize.c to delete singleton
    static void Finalize();


    ///////////////////////////////////////////////////////////////////////
    // Get methods for current viewport id
    int GetCurrentID() const { return currId; }
    QString GetCurrentName() const { return currName; }

    ///////////////////////////////////////////////////////////////////////
    // new vp will add context to the map and modify current id
    void NewVp(int _id);
    void ReplaceVp(int _id);
    void RemoveVp(int _id);

    bool ContextWasSet(const QString& vpName) const
    {
        return setList.IsMember(vpName);
    }
    void ResetContext(const QString& vpName)
    {
        if (ContextWasSet(vpName)) setList.RemoveMember(vpName);
    }

    ///////////////////////////////////////////////////////////////////////
    // method to return list of vp ids
    cowListInt VpIDs() const;
    cowListString VpNames() const;

    ///////////////////////////////////////////////////////////////////////
    // methods to get state values on current vp
    QString GetModelName() const;
    QString GetObjectName() const;
    QString GetPartName() const;
    QString GetXYPlotName() const;
    QString GetPrimaryObjectPath()const;
    const omuShortcut& GetPrimaryObject()const;
    omuPrimType  GetType() const;
    const sesCVpContext& ConstGetVpContext() const;

    ///////////////////////////////////////////////////////////////////////
    // methods to get state values on given vp
    QString GetModelName(int) const;
    QString GetObjectName(int) const;
    QString GetPartName(int) const;
    QString GetPrimaryObjectPath(int)const;
    const omuShortcut& GetPrimaryObject(int)const;
    omuPrimType GetType(int) const;
    const sesCVpContext& ConstGetVpContext(int) const;

    ///////////////////////////////////////////////////////////////////////
    // methods to get state values on given vp
    QString GetModelName(QString) const;
    QString GetObjectName(QString) const;
    QString GetPartName(QString) const;
    QString GetPrimaryObjectPath(QString)const;
    const omuShortcut& GetPrimaryObject(QString)const;
    omuPrimType GetType(QString) const;
    const sesCVpContext& ConstGetVpContext(const QString&) const;

    // Acessors for the Viewport Extentions
    inline sesKViewportRepository& GetViewports();
    inline const sesKViewportRepository& ConstGetViewports() const;
    inline void SetViewports(const sesKViewportRepository&);

    // Acessors for the Postings
    inline mdlRepository& GetPostings();
    inline const mdlRepository& ConstGetPostings() const;
    inline void SetPostings(const mdlRepository&);


    // Batch job queue methods

    inline mdlRepository& GetQueues();
    inline const mdlRepository& ConstGetQueues() const;
    inline void SetQueues(const mdlRepository&);


    // remote connections methods
    inline mdlRepository& GetRemoteConnections();
    inline const mdlRepository& ConstGetRemoteConnections() const;
    inline void SetRemoteConnections(const mdlRepository&);




    ///////////////////////////////////////////////////////////////////////
    // Set methods for current viewport id
    void SetCurrentID(int _id);
    void SetCurrentModel(const QString& mn);

    void SetPrimaryObject(int, const omuShortcut&);
    void SetPrimaryObject(const omuShortcut&);

    void SetPrimaryObjectPath(int, const QString&);
    void SetPrimaryObjectPath(const QString&);

    void SetPrimaryObjFromSC(int);
    void SetPrimaryObjFromSC();

    ///////////////////////////////////////////////////////////////////////
    // Context changed methods for all vps
    void DeletePart(const QString& part, const QString& model);
    void CloseOdb(const QString& odb);
    void RemoveXYPlot(const QString& xyPlot);
    void RenamePart(const QString& oldKey, const QString& newKey, const QString& model);
    inline void RegisterUserData(const sesKUserData& userData);
    inline sesKUserData& GetUserData();
    inline const sesKUserData& ConstGetUserData() const;
    inline void SetUserData(const sesKUserData& userData);
    inline void UnRegisterUserData();


private:


    static sesKSessionState* TheInstance; // singleton
    sesKSessionState();                   // Constructor
    int           currId; // 56, 14
    QString    currName; // 64,8;72,9
    QString    currModelName; // 80, 10
    sesCVpContextMap vpCtxMap;	  // map of vp context // 96
    sesCVpContext preVpCtx;	  // holds state until 1st vp created // 120

    sesKViewportRepository viewports;   // the extention portion of viewp.  736
    mdlRepositoryCOW postings;	         // the postings inc viewps. 760
    mdlRepositoryCOW queues; // 776
    mdlRepositoryCOW remoteConnections; // 792

    cowListString  setList;   // keep track if vp had somehing set 808
    //modify vp context methods
    sesCVpContext& GetVpContext();

    sesCVpContext& GetVpContext(int id);

    sesCVpContext& GetVpContext(const QString& VpName);
    const sesCVpContext& GetVpContext(const QString& VpName) const;

    omuShortcut dummySC; // 840
};

//
// Inlines
//

inline mdlRepository& sesKSessionState::GetPostings()
{
    return postings.Get();
}

inline const mdlRepository& sesKSessionState::ConstGetPostings() const
{
    return postings.ConstGet();
}

inline void sesKSessionState::SetPostings(const mdlRepository& repos)
{
    postings = mdlRepositoryCOW((mdlRepository*)repos.Copy());
}

// Batch job queue functions

inline mdlRepository& sesKSessionState::GetQueues()
{
    return queues.Get();
}

inline const mdlRepository& sesKSessionState::ConstGetQueues() const
{
    return queues.ConstGet();
}

inline void sesKSessionState::SetQueues(const mdlRepository& repos)
{
    queues = mdlRepositoryCOW((mdlRepository*)repos.Copy());
}


// remote connections functions

inline mdlRepository& sesKSessionState::GetRemoteConnections()
{
    return remoteConnections.Get();
}

inline const mdlRepository& sesKSessionState::ConstGetRemoteConnections() const
{
    return remoteConnections.ConstGet();
}

inline void sesKSessionState::SetRemoteConnections(const mdlRepository& repos)
{
    remoteConnections = mdlRepositoryCOW((mdlRepository*)repos.Copy());
}

inline sesKViewportRepository& sesKSessionState::GetViewports()
{
    return viewports;

}

inline const sesKViewportRepository& sesKSessionState::ConstGetViewports() const
{
    return viewports;
}

inline void sesKSessionState::SetViewports(const sesKViewportRepository& repos)
{
    viewports = repos;
}


//
//  Acessor Functions for the userData.
//
inline void sesKSessionState::RegisterUserData(const sesKUserData& userData)
{
    // Register the userData extension with the mdb.
    sesKSessionExtension::RegisterExtension("customData", userData);
}



inline sesKUserData& sesKSessionState::GetUserData()
{
    return (sesKUserData&)sesKSessionExtension::GetExtension("customData");
}

inline const sesKUserData& sesKSessionState::ConstGetUserData() const
{
    return (const sesKUserData&)sesKSessionExtension::ConstGetExtension("customData");
}

inline void sesKSessionState::SetUserData(const sesKUserData& userData)
{
    sesKSessionExtension::SetExtension("customData", userData);
}

inline void sesKSessionState::UnRegisterUserData()
{
    // Remove the userData extension from the mdb
    sesKSessionExtension::UnRegisterExtension("customData");
}

#endif  // #ifdef sesKSessionState_h