/* -*- mode: c++ -*- */
#ifndef sesGSessionState_h
#define sesGSessionState_h

//
// Begin Local Includes
//

#include <sesGSessionProxy.h>
#include <cowListString.h>
#include <cowListInt.h>
#include <sesGObjectToDisplayProxy.h>
#include <sesGVpContext.h>
#include <sesCPostIdMap.h>

// The following declaration is for an additional cow list since we chose
// to use the cowKeys and cowValues methods in a class template rather then
// as function templates.
COWLIST_DECL(sesGVpContext, sesGVpContextLST);

//
// Class definition
//

class sesGSessionState
{
    friend class cnvGCanvasRole;
    friend class sesGObjectToDisplayProxy;

    // Class Interface:
public:
    static sesGSessionState* Instance();

    static void Finalize();

    cowListString VpNames() const;
    //
    // Current context information.
    //
    int GetCurrentViewportID() const { return currentVpid; }

    // The Object to display proxy gives access to the latests
    // context information.
    sesGObjectToDisplayProxy& GetObjectToDisplayProxy();

    QString GetCurrentViewportName() const { return currentVpName; }

    QString GetJobCwd() const { return jobCwd; }

    // methods on the session proxy
    // there is a single session proxy controlled by the session state

    void Register(
        QryCBProc _proc,              // client notification method
        void* _self		      // client this ptr data
    );

    void
        UnRegister(
            QryCBProc _proc,              // client notification method
            void* _self		      // client this ptr data
        );

    // The context bar helps the session state maintain the model state.
    // The model state is purely a GUI side state.
    void SetCurrentModel(const QString&);

    //  add viewports on construction and remove on destruction
    void AddViewport(const QString& vp);

    void RemoveViewport(const QString& vp);

    QString CurrentModule() const;
    void SetCurrentModule(const QString&);

    //Add display types supported by new modules
    void SetModuleDisplayTypes(const QString& mn, cowListInt dispTypes);


    //vp context accessor methods
    const sesGVpContext& ConstGetVpContext() const
    {
        return vpMap.ConstGet(currentVpName);
    }

    const sesGVpContext& ConstGetVpContext(int id) const
    {
        return vpMap.ConstGet(sesCPostIdMap::Instance().GetPostName(id));
    }

    const sesGVpContext& ConstGetVpContext(const QString& VpName) const
    {
        return vpMap.ConstGet(VpName);
    }




protected:

    // Set the current viewport id. should only be called by the
    // canvas.
    //
    void SetCurrentViewportID(int id);

    friend class sesGCurrentContext;
    QString GetCurrentNamedState(const QString&);

private:
    // Constructors, Destructor

    sesGSessionState();
    ~sesGSessionState();

    // Data Members:  
private:
    int                   currentVpid; // 0, 0
    QString            currentVpName; // 8, 1; 16, 2
    QString            jobCwd; // 24, 3; 32, 8
    sesGSessionProxy     sesProxy; // 40
    sesGObjectToDisplayProxy* dispObjProxy; // 400, 50 pointer, because the
    // constructor needs a constructed session state
    sesGVpContextMap     vpMap; // 408
    cowListString        multiAdd; // 432

    //modify vp context methods
    sesGVpContext& GetVpContext()
    {
        return vpMap.Get(currentVpName);
    }

    sesGVpContext& GetVpContext(int id)
    {
        return vpMap.Get(sesCPostIdMap::Instance().GetPostName(id));
    }

    sesGVpContext& GetVpContext(const QString& VpName)
    {
        return vpMap.Get(VpName);
    }


};


#endif  // #ifdef sesGSessionState_h