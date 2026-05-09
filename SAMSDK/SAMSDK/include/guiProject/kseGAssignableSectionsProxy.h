/* -*- mode: c++ -*- */
#ifndef kseGAssignableSectionsProxy_h
#define kseGAssignableSectionsProxy_h

// Includes

// Begin Local Includes

#include <kseGPropSectionContainerProxy.h>

// Forward declarations

// Class definition

class kseGAssignableSectionsProxy : public kseGPropSectionContainerProxy
{
public:

    kseGAssignableSectionsProxy(
        int space,
        int analysis,
        int regionType
    );

    virtual cowListString Keys();  // Filtered list of names

    void ResetProxy(int space,
        int analysis,
        int regionType);

private:

    int space; // 704, 176
    int analysis;  // 708, 177
    int regionType;  // 712, 178

};

#endif  // #ifdef kseGAssignableSectionsProxy_h