/*   -*- mode: c++ -*-   */
#ifndef inpOrganizerVisitor_h
#define inpOrganizerVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: inpOrganizerVisitor.h
//
// Description:  Reorganize keywords into keywords and their sub-options
//

// Begin local includes
#include <inpKeyword.h>
#include <inpVisitor.h>
#include <cowListListInt.h>

// Class definition
class inpOrganizerVisitor : public inpVisitor
{
public:
    inpOrganizerVisitor(bool featureEnhanced);
    virtual ~inpOrganizerVisitor();

    virtual void DefaultAction(inpKeyword&);
    virtual void VisitStep(inpKeyword&);

    inpKeywordList Keywords();

protected:

    void MisplacedKeywordError(const inpKeyword& keyword);
    void SetParentKeyOfSuboptions(inpKeyword& keyword);
    static bool CanPopKeyword(const inpKeyword& popped,
        const inpKeyword& keyword);

    bool m_partsAssembly;
    inpKeywordList m_keywords;
    cowListListInt m_suboptions;
};

#endif /* inpOrganizerVisitor_h */