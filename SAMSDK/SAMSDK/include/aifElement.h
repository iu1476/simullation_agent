/*   -*- mode: c++ -*-   */
#ifndef aifElement_h
#define aifElement_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifElement.h
//
// Description:  Converter for *Element
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <akwModelInfo.h>
#include <bmeMesh.h>
#include <cowListInt.h>
#include <cow2DArrayInt.h>

// Forward declarations
class bmeElementClass;

// Class definition

class aifElement: public akwKeyword
{
  public:

    // For regular elements
    aifElement(const akwModelInfo& modelInfo, const bmeElementClass*,
                const bmeMesh* mesh, int instId);

    // For point section elements
    aifElement(int elementShift, int nodeShift, const bmeElementClass*,
                const QString& setName);

    // For user elements
    aifElement(int elementShift, int nodeShift, const QString &uel,
		const QString& setName);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;



  protected:

    const int elementOffset;
    const int nodeOffset;
    const bmeElementClass* elementClass;
    const bmeMesh* mesh;
    const QString elset;
    bool userElement;
    bool writeKwd;
    const QString elemTypeLabel;
    bool useNodeLabels, useElemLabels, hasNodeLabels, hasElemLabels;


    void WriteConnectivity(QTextStream&,const cow2DArrayInt& connectivity) const;

    int NodeLabel(int nodeNum) const;
    int ElementLabel(int elemNum) const;

};

#endif /* aifElement_h */
