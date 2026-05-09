/*   -*- mode: c++ -*-   */
#ifndef aifStep_h
#define aifStep_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifStep.h
//
// Description:  Converter for *Step
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kprCAnalysisStep.h>

// Forward declarations

// Class definition

class aifStep: public akwKeyword
{
  public:

    aifStep(const kprCAnalysisStep&, bool nlgeomPrevious, QString name);
    
    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;



  private:

    // Print functions

    void PrintNlgeom(QTextStream&, bool current, bool previous) const;
    void PrintMonotonic(QTextStream&, bool current, bool def) const;
    void PrintExtrapolate(QTextStream&, 
                          kprCStep::ExtrapolationEnm current, 
                          kprCStep::ExtrapolationEnm def) const;
    void PrintLoadAmplitude(QTextStream&, 
			    kprCStep::AmplitudeEnm current, 
			    kprCStep::AmplitudeEnm def,
			    kprCStep::ResponseEnm response,
                            bool isQuasiStaticAppliction=false) const;
    void PrintNumInc(QTextStream&, int current, int def) const;

    // Data members

    bool previousNlgeom;
    const kprCAnalysisStep& step;
    QString stepName;
};

#endif /* aifStep_h */
