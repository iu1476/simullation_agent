/* -*- mode: c++ -*- */
#ifndef kamCSpectrum_h         
#define kamCSpectrum_h
///////////////////////////////////////////////////////////////////////////////
//
//  File name: kamC_Spectrum.h
//
//  Description: This file contains the definition of 'kamC_Spectrum' class
//
    
// Includes

// Begin local includes 

#include <omuPrimEnum.h>
#include <cowCOW.h>

#include <kamCAmplitude.h>

#include <typtypeTag.h>
#include <idbUtils.h>

#include <clsxp2DArrayDouble.h>

// Forward declarations

class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

// Class definition

class kamCSpectrum: public kamCAmplitude
{
  public:
 
    kamCSpectrum();
   ~kamCSpectrum();

    enum SpectrumTypeEnm { DISPLACEMENT, VELOCITY, ACCELERATION, GRAVITY };

    virtual kamCAmplitude* Copy() const;
    virtual void AssertValid()  const;

    // Data member

    SpectrumTypeEnm type;
    double g;
    clsxp2DArrayDouble table;

    // Command strings

	static const char* constructorCmd();
	static const char* typeCmd();
	static const char* gCmd();
	static const char* tableCmd();

    // Default values

    static inline SpectrumTypeEnm spectrumTypeDef();
    static inline double gDef();

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    kamCSpectrum* DeepCopy() const
    { return (kamCSpectrum*)(this->kamCAmplitude::DeepCopy()); }


    // DDB persistence
    kamCSpectrum( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

// Provide a name for the class which maps enums to symbolic constants

typedef omuPrimEnum<kamCSpectrum::SpectrumTypeEnm,1> kamCSpectrumTypeConst;




inline kamCSpectrum::SpectrumTypeEnm kamCSpectrum::spectrumTypeDef() {
    return kamCSpectrum::DISPLACEMENT;
}
inline double kamCSpectrum::gDef()
{
	return 0.0;
}
#endif // kamCSpectrum_h
