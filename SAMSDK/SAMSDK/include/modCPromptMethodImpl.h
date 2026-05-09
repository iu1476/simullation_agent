/* -*- mode: c++ -*- */
#ifndef modCPromptMethodImpl_h
#define modCPromptMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethodImpl.h>
#include <QString>

//
// Forward Declarations
//

//
// Class definition
//

class modCPromptMethodImpl : public modCMethodImpl
{
public:
    // Constructors, Destructor

    modCPromptMethodImpl(
        const QString& _prompt,
        const QString& widgetAlias);
    ~modCPromptMethodImpl();

    virtual void ResetData(const QString&) = 0;

protected:
    QString promptString; // 24, 3; 32, 4
    QString aliasName; // 40, 5; 48, 6
};


#endif  // #ifdef modCPromptMethodImpl_h