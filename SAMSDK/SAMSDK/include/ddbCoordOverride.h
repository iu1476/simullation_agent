#ifndef ddbCoordOverride_h
#define ddbCoordOverride_h

//
// Begin local includes
//
#include <resCoordOverrideShortcut.h>
#include <QString>

//
//
//
class ddbVectorFloat;
class ddbAssembly;
class ddbPartInstance;

//
//
//

class ddbCoordOverride
{
public:
    ddbCoordOverride(const resCoordOverrideShortcut& shortcut);
    ddbCoordOverride();

    void allocate(resFieldDataFloat& coord) const;

    void setCoordinates(const resFieldDataFloat& coord);

    bool hasData() const;

    float getCoord(int rowIndex, int compIndex) const;
    const float* getCoord(int rowIndex) const;

    ddbVectorFloat  asVector() const;

    ddbPartInstance getPartInstance() const;
    ddbAssembly getAssembly() const;

    void importCoords();

    QString getName() const;

    resCoordOverrideShortcut Shortcut() const { return shortcut; }

private:
    resCoordOverrideShortcut shortcut;
};

#endif