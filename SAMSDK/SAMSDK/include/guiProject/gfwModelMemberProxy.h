/* -*- mode: c++ -*- */
#ifndef gfwModelMemberProxy_h
#define gfwModelMemberProxy_h

//
// Begin Local Includes
//
#include <qryGMemberProxy.h>

class QString;

class gfwModelMemberProxy : public qryGMemberProxy
{

public:
    gfwModelMemberProxy();
    virtual ~gfwModelMemberProxy();

    // null argument means current part
    bool IsAssemblyLoaded(const QString& modelName);
};

#endif // gfwModelMemberProxy_h