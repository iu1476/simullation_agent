/*   -*- mode: c++ -*-   */
#ifndef aifBoundarySubmodelList_h
#define aifBoundarySubmodelList_h

///////////////////////////////////////////////////////////////////////////////
//
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <cowMapString2ListString.h>

// Forward declarations
class aif_Boundary;

// Class definition

class aifBoundarySubmodelList 
{
  public:

    aifBoundarySubmodelList();
    
    void Append(const QString& step, 
                const QString& name, 
                const aif_Boundary& bc);

  akwKeywordList Keywords(const QString& ) const;

  private:

  akwKeywordListMap step2KwdMap;
  cowMapString2ListString step2Names;
    

};

#endif /* aif_BoundarySubmodelList_h */
