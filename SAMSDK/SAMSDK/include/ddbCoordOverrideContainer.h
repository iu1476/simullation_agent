#ifndef ddbCoordOverrideContainer_h
#define ddbCoordOverrideContainer_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddbCoordOverrideContainer.h
//
// Description:  CoordOverride container  object on ddb
//
// Includes

// Begin local includes
#include <ddbCoordOverride.h>
#include <resCoordOverrideContShortcut.h>
#include <resCoordOverrideContainer.h>

// Forward declarations
class ddbCoordOverrideContainerIT;

// Class definition

class ddbCoordOverrideContainer
{
public:

     ddbCoordOverrideContainer(resCoordOverrideContainerShortcut sc);

     ddbCoordOverride get(const QString&) const;
     void insert(const QString&, const ddbCoordOverride&);

     int size() const;
     bool isEmpty() const;
     void flush() const;
     void release() const;
     void release(const QString& key) const;

     ddbCoordOverrideContainerIT createIterator() const;

     resCoordOverrideContainerShortcut Shortcut() const { return shortcut; }
private:
     resCoordOverrideContainerShortcut shortcut;
};

class ddbCoordOverrideContainerIT
{
public:
     ddbCoordOverrideContainerIT(const resCoordOverrideContainer& fieldCont,
				  const resCoordOverrideContainerShortcut& container);
     void first();
     void next();

     bool isDone() const;

     ddbCoordOverride currentValue() const;
     const QString& currentKey() const;
private:
     resCoordOverrideContainerIT iter;
     resCoordOverrideContainerShortcut shortcut;
     
     // Disable
     ddbCoordOverrideContainerIT& operator=(const ddbCoordOverrideContainerIT& copy);
};

#endif 
