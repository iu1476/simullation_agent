/* -*- mode: c++ -*- */
#ifndef kamKSpectrumIntObj_h
#define kamKSpectrumIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
//  File name: kamK_SpectrumIntObj.h
//
//  Description: Python command interface for spectrum amplitudes.
//

// Includes

// Begin local includes 

#include <kamKAmplitudeIntObj.h>
#include <kamCSpectrum.h>

// Forward declarations

// Class definition

class kamKSpectrumIntObj: public kamKAmplitudeIntObj
{
  public:
    
    kamKSpectrumIntObj(const kamKAmplitudeShortcut&);
    virtual omuPrimitive* Copy() const;

    //  Method function

    omuPrimitive* SetParameters(omuArguments&);

    // Member functions
	omuPrimitive* GetType() const;
    omuPrimitive* GetG() const;
    omuPrimitive* GetTable() const;
    static const char* TypeName();
	static kamCSpectrum* ConstructObject(omuArguments& args, QString& name, bool usename = false);

  protected:

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[4];
};

#endif
