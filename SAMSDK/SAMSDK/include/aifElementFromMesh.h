/*   -*- mode: c++ -*-   */
#ifndef aifElementFromMesh_h
#define aifElementFromMesh_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifElementFromMesh.h
//
// Description:  Converter for *Element
//

// Includes

// Begin local includes

#include <akwKeyword.h>

// Forward declarations
class akwModelInfo;
class bmeMesh;
class asoFPartInstance;
class QString;

// Class definition

class aifElementFromMesh: public akwKeyword
{
  public:

    aifElementFromMesh(const akwModelInfo&, int instId);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:
    int instId;
    const akwModelInfo& modelInfo;

    void AddKeyword(const QString& elType,
                    const akwKeyword& elKwd,
		    akwKeywordListMap& elemKwdMap)const;

    bmeMesh* CreateDisplayMesh(const asoFPartInstance* pi)const;
};

#endif /* aifElementFromMesh_h */
