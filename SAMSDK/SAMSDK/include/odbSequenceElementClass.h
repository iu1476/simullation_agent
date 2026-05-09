/* -*- mode: c++ -*- */
#ifndef odbSequenceElementClass_h
#define odbSequenceElementClass_h

// Begin local includes
#include <odbElementClass.h>
#include <odbSequence.h>
#include <cowList.h>
// End local includes

COWLIST_DECL(odbElementClass, odbListElementClass);
ODBSEQUENCE_DECL(odbElementClass, odbListElementClass, odbSequenceElementClass);

#endif // #ifndef odbSequenceElementClass_h
