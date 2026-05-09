/*   -*- mode: c++ -*-   */
#ifndef aifContactPropertyAssignments_h
#define aifContactPropertyAssignments_h


// Includes


// Begin local includes
#include <akwKeyword.h>
#include <kinCInteraction.h>


// Forward declarations
class akwModelInfo;
class QString;
class kinCInteraction;


// Class definition
class aifContactPropertyAssignments: public akwKeyword
{
  public:

    aifContactPropertyAssignments(const kinCInteraction&,
                                   const QString& itnName,
                                   const QString& stepName,
                                   const akwModelInfo&,
				   bool modProps=false);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

    void WriteDomains(QTextStream&, bool incl) const;

    const QString itnName;
    const QString stepName;
    bool modProps;
    kinCInteractionCOW interactionCOW;
    const akwModelInfo& modelInfo;
    QString GetSurfaceName(const rgnCRegion& surf) const;
};

#endif
