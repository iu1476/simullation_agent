/*   -*- mode: c++ -*-   */
#ifndef aifContactDamping_h
#define aifContactDamping_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifContactDamping.h
//
// Description:  Class for printing v5 *Surface Behavior card
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <akwModelInfo.h>
#include <kinCIPContainer.h>

// Forward declarations

// Class definition

class aifContactDamping: public akwKeyword
{
  public:

    aifContactDamping(const kinCInteractionProperty &,
                       const akwModelInfo &);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

    const kinCInteractionPropertyCOW propertyCOW;

    const akwModelInfo &modelInfo;
};

#endif /* aifContactDamping_h */
