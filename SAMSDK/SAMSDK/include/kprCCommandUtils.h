/* -*- mode: c++ -*- */
#ifndef kprCCommandUtils_h
#define kprCCommandUtils_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kprCcommandUtils.h
// 
// Description: Utilities for conversion to and from omuCommand types
//


// Begin Local Includes
#include <cowList.h>
#include <cow2DArray.h>
/*todo
#include <kprCSteadyStateSubFreq.h>
*/
#include <kprCDirectDamping.h>
#include <kprCRayleighDamping.h>
#include <kprCStructuralDamping.h>
#include <kprCCompositeDamping.h>
#include <kprCDirectDampingByFrequency.h>
#include <kprCRayleighDampingByFreq.h>
#include <kprCStructDampingByFrequency.h>
#include <kprCSteadyStateDirectFrequency.h>
#include <kprCSteadyStateModalFrequency.h>
/*todo
#include <kprCRandomResponseFrequency.h>
#include <kprCResponseSpectrumComponent.h>
*/
#include <omuPrimUtils.h>

// Forward declarations

// Convert a 1d array of kprCXXXDampingComponent

omuPrimitive* omuReturnPrim(const kprCDirectDampingComponent&);
void omuGet(omuPrimTuple &args, kprCDirectDampingComponent&);
void omuGet(omuPrimTuple &args, kprCDirectDamping&);
void omuGet(omuArguments &args, kprCDirectDamping&, const QString&);

omuPrimitive* omuReturnPrim(const kprCCompositeDampingComponent&);
void omuGet(omuPrimTuple &args, kprCCompositeDampingComponent&);
void omuGet(omuPrimTuple &args, kprCCompositeDamping&);
void omuGet(omuArguments &args, kprCCompositeDamping&, const QString&);

omuPrimitive* omuReturnPrim(const kprCRayleighDampingComponent&);
void omuGet(omuPrimTuple &args, kprCRayleighDampingComponent&);
void omuGet(omuPrimTuple &args, kprCRayleighDamping&);
void omuGet(omuArguments &args, kprCRayleighDamping&, const QString&);

omuPrimitive* omuReturnPrim(const kprCStructuralDampingComponent&);
void omuGet(omuPrimTuple &args, kprCStructuralDampingComponent&);
void omuGet(omuPrimTuple &args, kprCStructuralDamping&);
void omuGet(omuArguments &args, kprCStructuralDamping&, const QString&);

// convert a 1d array of kprCXXXFrequency

omuPrimitive* omuReturnPrim(const kprCSteadyStateDirectFrequency&);
void omuGet(omuPrimTuple &args, kprCSteadyStateDirectFrequency&);
void omuGet(omuArguments &args, kprCSteadyStateDirectFrequency&, const QString&);

/*todo
omuPrimitive* omuReturnPrim(const kprCSteadyStateSubspaceFrequency&);
void omuGet(omuPrimTuple &args, kprCSteadyStateSubspaceFrequency&);
void omuGet(omuArguments &args, kprCSteadyStateSubspaceFrequency&, const QString&);
*/
omuPrimitive* omuReturnPrim(const kprCSteadyStateModalFrequency&);
void omuGet(omuPrimTuple &args, kprCSteadyStateModalFrequency&);
void omuGet(omuArguments &args, kprCSteadyStateModalFrequency&, const QString&);
/*todo
omuPrimitive* omuReturnPrim(const kprCRandomResponseFrequency&);
void omuGet(omuPrimTuple &args, kprCRandomResponseFrequency&);
void omuGet(omuArguments &args, kprCRandomResponseFrequency&, const QString&);

// convert a 1d array of kprCXXXComponent

omuPrimitive* omuReturnPrim(const kprCResponseSpectrumComponent&);
void omuGet(omuPrimTuple &args, kprCResponseSpectrumComponent&);
void omuGet(omuArguments &args, kprCResponseSpectrumComponent&, const QString&);
*/
// Convert a 1d array of kprCXXXDampingByFrequencyComponent

omuPrimitive* omuReturnPrim(const kprCDirectDampingByFrequencyComponent&);
void omuGet(omuPrimTuple &args, kprCDirectDampingByFrequencyComponent&);
void omuGet(omuPrimTuple &args, kprCDirectDampingByFrequency&);
void omuGet(omuArguments &args, kprCDirectDampingByFrequency&, const QString&);

omuPrimitive* omuReturnPrim(const kprCRayleighDampingByFrequencyComponent&);
void omuGet(omuPrimTuple &args, kprCRayleighDampingByFrequencyComponent&);
void omuGet(omuPrimTuple &args, kprCRayleighDampingByFrequency&);
void omuGet(omuArguments &args, kprCRayleighDampingByFrequency&, const QString&);

omuPrimitive* omuReturnPrim(const kprCStructuralDampingByFrequencyComponent&);
void omuGet(omuPrimTuple &args, kprCStructuralDampingByFrequencyComponent&);
void omuGet(omuPrimTuple &args, kprCStructuralDampingByFrequency&);
void omuGet(omuArguments &args, kprCStructuralDampingByFrequency&, const QString&);


#endif  // #ifdef kprCcommandUtils_h




