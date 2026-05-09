/* -*- mode: c++ -*- */
#ifndef annKAnnotationRef_h
#define annKAnnotationRef_h

// Begin local includes
#include <annCAnnotationIntObj.h>
#include <omuPrimitiveCowList.h>
#include <cowList.h>

// Forward declarations
///////////////////////////////////////////////////////////////
// This class is a reference to an annotation stored in a database.
// Annotation images are used to specify what should be drawn in viewports.

class annKAnnotationRef
{
public:

    annKAnnotationRef();
    annKAnnotationRef(const annCAnnotationIntObj& originalObject);

    bool IsValid() const;
    annCAnnotationIntObj& Get();
    const annCAnnotationIntObj& ConstGet() const;

    bool IsReference(const QString& container, unsigned id) const;

    bool operator == (const annKAnnotationRef& other) const;
    bool operator != (const annKAnnotationRef& other) const { return !(*this == other); }

    // Static members
    static const char* annotationsToPlotCmd();
    static const char* plotAnnotationCmd();
    static const char* hideAnnotationCmd();
    static const char* annotationCmd();
    static const char* indexCmd();
    static const char* otherCmd();

private:

    unsigned m_id; // 0
    omuPrimitiveCOW m_originalObject; // 8

    friend int BtreeCompare(const annKAnnotationRef& a, const annKAnnotationRef& b);
};

COWLIST_ITER_DECL(annKAnnotationRef, annKListAnnotationRef);

#endif