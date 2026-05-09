// -*- mode: c++ -*-
#ifndef annCAnnotationIntObj_h
#define annCAnnotationIntObj_h

// Begin Local Includes
#include <omuMemberIntObj.h>
#include <annCAnnotation.h>
#include <annCAnnotationContainer.h>
#include <annCFetch.h>

// Forward declarations
class annCAnchor;

// This class is a base for annotation interface objects.
class annCAnnotationIntObj
    : public omuMemberIntObj
{
public:
    annCAnnotationIntObj();
    annCAnnotationIntObj( const omuShortcut &sc );
    virtual ~annCAnnotationIntObj();

    virtual omuPrimWrapper* ConstGetWrapper() const;

    // Method functions
    omuPrimitive* Translate(omuArguments&);

    omuPrimitive* BringToFront(omuArguments&);
    omuPrimitive* SendToBack(omuArguments&);
    omuPrimitive* BringForward(omuArguments&);
    omuPrimitive* SendBackward(omuArguments&);
    omuPrimitive* MoveBefore(omuArguments&);
    omuPrimitive* MoveAfter(omuArguments&);

    static const char *TypeName(void)
        { return annCAnnotation::copyCmd(); }

    virtual const annCAnnotation &ConstGet() const = 0;
    virtual annCAnnotation &Get() = 0;
    virtual const annCAnnotationContainer &ConstGetContainer() const = 0;
    virtual annCAnnotationContainer &GetContainer() = 0;
    virtual annCFetch Fetch() = 0;

    QString Name() const;
    virtual unsigned Id() const;
    virtual QString ContainerPath() const = 0;
    virtual QString DatabaseName() const = 0;

protected:
    void SetAnnotationMembers();
    static omuPrimitive *AnchorToPrim( const annCAnchor &anchor );

    static omuInterfaceObj::methodTable annotationMethods[];
    static omuInterfaceObj::memberTable annotationMembers[];
};

#endif