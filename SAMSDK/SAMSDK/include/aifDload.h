/*   -*- mode: c++ -*-   */
#ifndef aifDload_h
#define aifDload_h

///////////////////////////////////////////////////////////////////////////////
// Class: aifDload
// Description: V5 input file generation of *DLOAD

// Includes

// Begin local includes
#include <akwKeyword.h>
#include <mdlPropAttributeState.h>
#include <mdlPropagationStatus.h>
#include <rgnCSpaceDimBits.h>
#include <cowMapInt2ListInt.h>
#include <cowMapInt2ArrayString.h>
#include <omuTablePtr.h>

// Forward declarations
class QTextStream;
class QString;
class kloCLoad;
class kloCPipePressure;
class kloCPipePressureState;
class kloCRotationalBodyForce;
class kloCRotationalBodyForceState;
class akwModelInfo;
class kloCCoriolisForce;
class kloCCoriolisForceState;
class kfdCExpressionField;
class dtmCDatumRef;
class gslModelSegment;

// Class definition
class aifDload: public akwKeyword
{
public:
    aifDload( const kloCLoad &, const QString &stepName,bool opEqNew,
               const QString &setName, rgnCSpaceBits space, const akwModelInfo &mi,
               const bool, const int, 
               double _scaleFactor = 1., const QString &_name=QString() );

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:
    void WriteDloadForPipePressure( QTextStream & ) const;
    void WriteDloadForLineLoad( QTextStream & ) const;
    void WriteDloadForBodyForce( QTextStream & ) const;
    void WriteDloadForGravity( QTextStream & ) const;
    void WriteDloadForPressure( QTextStream &) const;
    void WriteDloadForRotBodyForce(QTextStream & ) const;
    void WriteRotBodyForceData( QTextStream &) const;
    void WriteDloadForCoriolisForce(QTextStream & ) const;
    void WriteDloadForShellEdgeLoad( QTextStream &) const;
    void WriteDloadForSurfaceTraction( QTextStream &) const;


    void WriteCoriolisForceData( QTextStream &) const;
    void WritePipePressureData( QTextStream &, const kloCPipePressure &,
				const kloCPipePressureState & ) const;

    void WriteExpressionFieldData( QTextStream &out, const omuTablePtr *points,
            const cowMapInt2ListInt &elemMap, const cowMapInt2ArrayString &faceMap,
            const kfdCExpressionField &field, const double &magnitude,
            const QString &labelPrefix, const double data1=0., const double data2=0.,
            const double data3=0.,
            const double smallReal=-1.) const; // -1 means ignore (magnitude left unchanged)

    void WriteDloadCard( QTextStream &, const int loadCase ) const;
    void WriteDloadCard(QTextStream &outStrm,const int &loadCase,
                const bool &writeFollowerNo, const bool &resultant,
                const QString &userCsys, const dtmCDatumRef &localCsys,
                const double &angle, const int &axis ) const;

    void WriteBaseData( QTextStream &, const double magnitude, const QString &label,
            const bool addLineBreak = true, const bool writeIfZero = true ) const;
    void WriteBaseData( QTextStream &, const QString elemId, const double magnitude,
                        const QString &label, const bool addLineBreak = true,
                        const bool writeIfZero = true ) const;
    void WriteDirectionVectorData( QTextStream& output,
                            const gslModelSegment& directionVector ) const;

    double FindSmallestReal(double magnitude) const;

    const kloCLoad &load;
    QString stepName, setName, amplitude, loadName;
    bool opEqualsNew;
    double scaleFactor;
    bool deactivate;
    bool optional;
    rgnCSpaceBits regionSpace;
    const akwModelInfo &modelInfo;
    bool mbCyclicMode;
    int mnCyclicMode;
};

#endif /* aifDload_h */
