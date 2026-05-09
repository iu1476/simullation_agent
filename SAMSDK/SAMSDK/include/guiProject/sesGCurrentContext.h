/* -*- mode: c++ -*- */
#ifndef sesGCurrentContext_h
#define sesGCurrentContext_h


///////////////////////////////////////////////////////////////////////////////
//
// File Name: sesGCurrentContext.h
//
// Description:
//
//     This class is the base class for context objects that are used to
//     specify the target of a proxy.
//
//

// Begin local includes
#include <cowListString.h>
#include <cowCOW.h>
#include <qryGContext.h>
#include <sesGSessionProxy.h>

class sesGCurrentContext : public qryGContext 
{
public:
    sesGCurrentContext(const qryGContext& basePath, const QString& sessionStateVariable);

    sesGCurrentContext(const sesGCurrentContext&);

    sesGCurrentContext& operator=(const sesGCurrentContext&);

    virtual ~sesGCurrentContext();

    virtual void SetParent(qryGProxy*);

    virtual qryGContext& AddToPath(const QString&);
    virtual qryGContext& AddToPath(const qryGContext&);

    virtual void Clear();

    virtual qryGContext* Copy() const;

protected:
    virtual cowListString Path() const;

private:
    QString currentName; // 40, 5; 48, 6
    cowListString rest; // 56

    QString sessionStateVariable; // 88, 11; 96, 12 subscript or member the current whatnot

    qryGProxy* parentProxy;	// 104, 13 borrowed pointer, should be set to 0
                // on copy.

    sesGSessionProxy sesProxy; // 112
    static void SessionProxyNotifyCB(void*, bool);

    QString GetCurrentName() const;
    int reg; // 472, 118
};

#endif