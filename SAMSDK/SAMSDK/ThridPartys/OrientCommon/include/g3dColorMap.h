/* -*- mode: c++ -*- */
#ifndef g3dColorMap_h
#define g3dColorMap_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <cowMap.h>
#include <omiSingleton.h>
#include <cowListString.h>
#include <g3dColor.h>

//
// SECTION: Forward Declarations
//
COWMAP_ITER_DECL(QString, g3dColor, g3dColorDict);

//
// SECTION: Class definition
//

class g3dColorMap : public omiSingleton<g3dColorMap>
{
private:
    friend class omiSingleton<g3dColorMap>;
    g3dColorMap();
public:
    ~g3dColorMap();

    g3dColor ConstGet(const QString& colorName) const;
    bool IsUserColor(const QString& colorName) const;
    bool IsDefaultColor(const QString& colorName) const;
    bool IsMember(const QString& colorName) const;
    bool AddByRGB(const QString& colorName, float red, float green, float blue);
    bool AddDefaultColor(const QString& colorName, float red, float green, float blue);
    bool Remove(const QString& colorName);
    int  Length();
    cowListString Keys();

private:
    g3dColorDict defaultDict, userDict;

    // No copy semantics
    g3dColorMap(const g3dColorMap&);
    g3dColorMap& operator=(const g3dColorMap&);

    // Initialize default dictionary
    void  InitDefaultDict();
};

#endif  // #ifdef g3dColorMap_h