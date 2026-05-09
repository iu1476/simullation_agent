/*   -*- mode: c++ -*-   */
#ifndef aifDsload_h
#define aifDsload_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: aifDsload
//
// Description: V5 input file generation of *DSLOAD
//

// Includes

// Begin local includes

#include <akwKeyword.h>

#include <mdlPropAttributeState.h>
#include <mdlPropagationStatus.h>
#include <akwModelInfo.h>
#include <dtmCDatumRef.h>

// Forward declarations

class QTextStream;
class QString;
class kloCLoad;
class gslModelSegment;

// Class definition

class aifDsload: public akwKeyword
{
  public:
    aifDsload( const  kloCLoad &,
                const QString &stepName,
                bool opEqualsMod,
                const QString &setName,
                const akwModelInfo &mi,
                const bool, const int,
                double _scaleFactor = 1., 
                QString eoName="",
        		QString rName="");

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:
    void WriteDsloadForPressure( QTextStream & ) const;
    void WriteDsloadForSurfaceTraction( QTextStream & ) const;
    void WriteDsloadForShellEdgeLoad( QTextStream & ) const;
    void WriteDsloadForSubmodelStressBased( QTextStream & ) const;

    void WriteDsloadCard( QTextStream &,
			  int loadCase,
			  bool writeFollower=false,
			  bool resultant=false,
			  QString userCsys="",
			  dtmCDatumRef dr=dtmCDatumRef(),
			  double angle=0,
			  int axis=1
			  ) const;
    void WriteBaseData( QTextStream &,
			const double magnitude,
			const QString &label,
			const bool addLineBreak = true,
			const bool writeIfZero = true) const;

    void WriteHydrostaticData( QTextStream &,
			       const double hZero,
			       const double hReference ) const;

    void WriteDirectionVectorData( QTextStream &,
			       const gslModelSegment& directionVector
			       ) const;


    const kloCLoad &load;
    QString stepName, amplitude, setName, refSetName;
    bool opEqualsNew;
    double scaleFactor, submodelScale;
    bool deactivate;
    bool optional;
    bool loadSubmodel;
    QString loadName, globalStep;
    const akwModelInfo &mInfo;
    bool mbCyclicMode;
    int mnCyclicMode;
};

#endif /* aifDsload_h */
