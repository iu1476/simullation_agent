/*   -*- mode: c++ -*-   */
#ifndef aifContact_h
#define aifContact_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifContact.h
//
// Description:  Class for printing *Contact 
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kinCInteraction.h>

// Forward declarations
class akwModelInfo;
class kinCContactExp;

class QString;

// Class definition

class aifContact: public akwKeyword
{
  public:

    aifContact(
	const QString& name, const kinCContactExp&, 
	const QString& stepName, const akwModelInfo&);

    aifContact(const akwModelInfo&);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

    void WriteDomains(QTextStream&, bool incl) const;

    const QString name, stepName;
    kinCInteractionCOW interactionCOW;
    const akwModelInfo& modelInfo;
};

#endif /* aifContact_h */
