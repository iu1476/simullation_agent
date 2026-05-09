#ifndef ptoKPartShortcut_h
#define ptoKPartShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ptoK_PartShortcut.h
//
// Description:  short cut to the Part.
//

// Begin Local Includes
#include <basIdDictionaryShortcut.h>
#include <ptoKPartRepository.h>

class ftrPrimaryObject;
class basNewModel;

// The shortcut to the assembly primary object can be found in the
// assembly repository
basID_DICTIONARY_SHORTCUT_DECL(ptoKPartRepository, ftrPrimaryObject, ptoKPartInReposShortcut);


// Also declare the shortcut to the assembly repository
basSHORTCUT_DECL(ptoKPartRepository,ptoKPartReposShortcut);

// the assembly repository can be found in the model
basMEMBER_SHORTCUT_DECL(basNewModel, ptoKPartRepository, ptoKPartReposInModelShortcut);


#endif
