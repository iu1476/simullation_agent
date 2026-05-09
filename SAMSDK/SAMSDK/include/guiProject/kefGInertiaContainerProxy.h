/* -*- mode: c++ -*- */
#ifndef kefGInertiaContainerProxy_h
#define kefGInertiaContainerProxy_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kefGInertiaContainerProxy.h
// 
// Description:  Proxy for Inertia container
//

// Includes

// Begin Local Includes

#include <qryGDictProxy.h>
#include <kefGInertiaProxy.h>
#include <qryGContext.h>

// Forward declarations

// Class definition

class kefGInertiaContainerProxy : public qryGDictProxy
{
public:

    kefGInertiaContainerProxy(typTypeTag filter = 0);
    kefGInertiaContainerProxy(const qryGContext& context, typTypeTag filter = 0);
    ~kefGInertiaContainerProxy();

    virtual cowListString Keys();  // Filtered list of names
    virtual void SplitPath(QString& containerContext, QString& name) const;

    kefGInertiaProxy* GetInertia(const QString&) const;

    /// Called when displayedObject changes
    static void ContextChangeCB(void* clientData, bool isDictValid);

    QString PrimaryObjectPath() const;

private:

    typTypeTag filter; // 704, 176 based on eoType
    bool displayPart; // 708
    bool displayAssembly; // 709
    QString primObjPath; // 712, 89; 720, 90

    void ResetProxy();
};

#endif  // #ifdef kefGInertiaContainerProxy_h