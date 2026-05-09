/* -*- mode: c++ -*- */
#ifndef modCToolsetMethodImpl_h
#define modCToolsetMethodImpl_h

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

class modCToolsetMethodImpl : public modCMethodImpl
{
public:
    // Constructors, Destructor

    modCToolsetMethodImpl(const QString& info);

    ~modCToolsetMethodImpl();

    void SetToolsetName(const QString& name) { toolsetName = name; }

    virtual modCToolsetMethodImpl* Copy() const = 0;

protected:
    QString toolsetName; // 24, 3; 32, 4

};


#endif  // #ifdef modCToolsetMethodImpl_h