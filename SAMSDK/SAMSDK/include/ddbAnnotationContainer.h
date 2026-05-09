#ifndef ddbAnnotationContainer_h
#define ddbAnnotationContainer_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddbAnnotationContainer.h
//
// Description:  Root uddults object on ddb
//
// Includes

// Begin local includes

#include <annCAnnotation.h>
#include <uddAnnotationShortcut.h>
#include <annCAnnotationContainer.h>
/*todo
#include <ddbText.h>
#include <ddbArrow.h>
*/
#include <cowListString.h>
#include <cow2DArrayString.h>
#include <ddbAnnotation.h>

// Forward declarations
class ddbAnnotationContainerIT;

// Class definition

class ddbAnnotationContainer
{
public:
    ddbAnnotationContainer(const uddAnnotationContainerOdbShortcut&);

    ddbAnnotation operator[](const QString&) const;
    ddbAnnotation operator[](unsigned id) const;
    void insert(const QString&, const ddbAnnotation&);
    void remove(const QString&);

    ddbAnnotation CreateAnnotationInContainer(const QString& name, const annCAnnotation& annotation);
    /*todo
    ddbArrow CreateArrowInContainer(const QString& name);
    ddbText CreateTextInContainer(const QString& name);
    */
    void bringToFront(const QString& name);
    void sendToBack(const QString& name);
    void bringForward(const QString& name);
    void sendBackward(const QString& name);
    void moveBefore(const QString& name, const QString& other);
    void moveAfter(const QString& name, const QString& other);

    int size() const;
    bool isEmpty() const;
    bool isMember(const QString& name) const;
    bool isMember(unsigned id) const;

    unsigned getId(const QString& name) const;
    QString getName(unsigned id) const;

    cowListString keys() const;
    cow2DArrayString summary() const;

    ddbAnnotationContainerIT createIterator() const;

    uddAnnotationContainerOdbShortcut Shortcut() const { return shortcut; }

private:
    uddAnnotationContainerOdbShortcut shortcut;
};

class ddbAnnotationContainerIT
{
public:
    ddbAnnotationContainerIT(const annCAnnotationContainer& cont,
        const uddAnnotationContainerOdbShortcut& sc);

    inline void first();
    inline void next();
    inline bool isDone();

    inline QString currentKey() const;
    inline ddbAnnotation currentValue() const;

private:
    annCAnnotationContainerIT iter;
    uddAnnotationContainerOdbShortcut shortcut;
};

inline
void ddbAnnotationContainerIT::first()
{
    iter.First();
}

inline
void ddbAnnotationContainerIT::next()
{
    iter.Next();
}

inline
bool ddbAnnotationContainerIT::isDone()
{
    return iter.IsDone();
}

inline
QString ddbAnnotationContainerIT::currentKey() const
{
    return iter.CurrentKey();
}

inline
ddbAnnotation ddbAnnotationContainerIT::currentValue() const
{
    return ddbAnnotation(
        uddAnnotationInAnnotationContainerOdbShortcut(shortcut, iter.CurrentId()),
        iter.CurrentId());
}


#endif 