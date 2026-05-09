/*   -*- mode: c++ -*-   */
#ifndef aifSurfaceInteraction_h
#define aifSurfaceInteraction_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifSurfaceInteraction.h
//
// Description:  Class for printing v5 surface interaction option
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>
#include <akwModelInfo.h>
// TODO
//#include <kinCGeometricProperties.h>

// Forward declarations

// Class definition

class aifSurfaceInteraction: public akwKeyword
{
  public:

    aifSurfaceInteraction(const QString&,
                           const akwModelInfo&,
			   double contactArea,
			   double padThickness);


    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

    const QString name;
    const akwModelInfo &modelInfo;
    double contactArea;
    double padThickness;
};

#endif /* aifSurfaceInteraction_h */
