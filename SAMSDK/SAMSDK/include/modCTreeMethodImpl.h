/* -*- mode: c++ -*- */
#ifndef modCTreeMethodImpl_h
#define modCTreeMethodImpl_h

//
// Begin Local Includes
//
#include <modCMethodImpl.h>
#include <modCListPath.h>
#include <cowListString.h> 

//
// Class definition
//

class modCTreeMethodImpl : public modCMethodImpl
{
public:
    modCTreeMethodImpl(
        const QString& treeAlias,
        const cowListString& patterns
    );

    ~modCTreeMethodImpl();

    modCListPath GetValue() const;

protected:
    QString treeAlias; // 24, 8; 32, 4
    cowListString patterns; // 40
    modCListPath choice; // 72
};

#endif  // #ifdef modCTreeMethodImpl_h
