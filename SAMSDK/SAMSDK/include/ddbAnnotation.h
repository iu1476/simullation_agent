/* -*- mode: c++ -*- */
#ifndef ddbAnnotation_h
#define ddbAnnotation_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <BasicConstants.h>
#include <uddAnnotationShortcut.h>
#include <annCAnnotation.h>
#include <cowListListFloat.h>
#include <cowArrayCOW.h>
#include <ddbStateVariableEnums.h>

//  
// Class: ddbAnnotation
// 

class ddbAnnotation
{
public:
    ddbAnnotation(const uddAnnotationOdbShortcut&, unsigned id);
    virtual ~ddbAnnotation();
    virtual ddbAnnotation* Copy() const { return new ddbAnnotation(*this); }
    ddbAnnotationTypeEnm getAnnotationType() const;

    // Access methods

    // Helper function
    const annCAnnotation& constAnnotation() const;
    annCAnnotation& Annotation();

    // Helper function
    void  setAnnotation(const annCAnnotation& annotation);

    uddAnnotationOdbShortcut Shortcut() const { return shortcut; }
    unsigned Id() const { return id; }

    bool operator== (ddbAnnotation& rhs);
    bool operator!= (ddbAnnotation& rhs);


protected:
    uddAnnotationOdbShortcut shortcut;
    unsigned id;
};

// Define class handler
COWARRAYCOW2_DECL(ddbAnnotation, cowVirtual);

#endif