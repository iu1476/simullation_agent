// -*- Mode: C++ -*-
#ifndef fspFontFactory_h
#define fspFontFactory_h
// Begin local includes
#include <fspFontDescription.h>
#include <cowBtree.h>
#include <cowCountedHld.h>

class fspTextFont;

// This simple class is a base interface for classes
// that create instances of a font. 
class fspFontFactory
{
public:
    virtual ~fspFontFactory() { }

public:

    // Creates a new instance of a font and assigns it the given description.
    virtual fspTextFont *NewFont( const fspFontDescription &desc ) = 0;

    // Returns a human-legible description of this factory.
    virtual QString Description() = 0;

    // Flags for the Transform function.
    enum FontTransformation 
    {
        NO_CHANGE = 0x00,
        BOLD      = 0x01,
        ITALIC    = 0x02
    };

    // Transforms this factory into a factory for the original font
    // modified by the given style. The style can be a combination 
    // of the FontTransformation flags. This function returns NULL if
    // the transformation is not possible.
    virtual fspFontFactory *Transform(uint style);
};

COWCOUNTEDHLD_DECL(fspFontFactory, fspFontFactoryPtr);
COWBTREE_DECL(fspFontDescription, fspFontFactoryPtr, fspBtreeFontDescription2Factory);

#endif
