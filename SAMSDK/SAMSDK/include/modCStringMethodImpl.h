/* -*- mode: c++ -*- */
#ifndef modCStringMethodImpl_h
#define modCStringMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethodImpl.h>
#include <omuPrimString.h>
//
// Forward Declarations
//

//
// Class definition
//

class modCStringMethodImpl : public modCMethodImpl
{
public:
    // Constructors, Destructor
    modCStringMethodImpl(
        const QString& defaultValue,
        const QString& widgetAlias,
        int _low,
        int _high,
        bool _lowInclusive,
        bool _highInclusive,
        bool _emptyMb2ok = false,
        int  _numCol = 20
    );

    modCStringMethodImpl(
        const QString& defaultValue,
        const QString& widgetAlias,
        int _numCol = 20
    );

    modCStringMethodImpl(
        const QString& defaultValue,
        const QString& widgetAlias,
        double _low,
        double _high,
        bool _lowInclusive,
        bool _highInclusive,
        bool _emptyMb2ok = false,
        int  _numCol = 20
    );

    virtual ~modCStringMethodImpl();

    omuPrimString GetValue() { return value; };

    virtual void ResetData(const QString&) = 0;

protected:
    omuPrimString defaultValue; // 24
    omuPrimString value; // 72
    QString aliasName; // 120, 15; 128, 16
    double rlow; // 136, 17
    double rhigh; // 144, 18
    int ilow; // 152, 38
    int ihigh; // 156, 39
    int numCol; // 160, 40
    bool lowInclusive; // 164
    bool highInclusive; // 165
    bool irange; // 166
    bool emptyMb2ok; // 167
};

#endif  // #ifdef modCStringMethodImpl_h