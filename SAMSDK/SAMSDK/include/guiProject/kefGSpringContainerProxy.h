/* -*- mode: c++ -*- */
#ifndef kefGSpringContainerProxy_h
#define kefGSpringContainerProxy_h

///////////////////////////////////////////////////////////////////////////////
// File Name: kefGSpringContainerProxy.h
// Description:  Proxy for Spring container

// Includes

// Begin Local Includes
#include <qryGDictProxy.h>
#include <kefGSpringProxy.h>
#include <qryGContext.h>

// Forward declarations

// Class definition
class kefGSpringContainerProxy : public qryGDictProxy
{
public:
    kefGSpringContainerProxy(typTypeTag filter = 0);
    kefGSpringContainerProxy(const qryGContext& context, typTypeTag filter = 0);
    ~kefGSpringContainerProxy();

    virtual cowListString Keys();  // Filtered list of names
    virtual void SplitPath(QString& containerContext, QString& name) const;
    void SetAssemblyContext(bool withInstances);

    kefGSpringProxy* GetSpring(const QString&) const;

    /// Called when displayedObject changes
    static void ContextChangeCB(void* clientData, bool isDictValid);

    QString PrimaryObjectPath() const;

private:
	void idid();
    typTypeTag filter; // based on eoType
    bool displayPart;
    bool displayAssembly;
    QString primObjPath;

    void ResetProxy(bool showInstanceSprings = false);
};

#endif  // #ifdef kefGSpringContainerProxy_h