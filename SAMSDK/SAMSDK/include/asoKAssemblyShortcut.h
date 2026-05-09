#ifndef asoKAssemblyShortcut_h
#define asoKAssemblyShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: asoK_AssemblyShortcut.h
//
// Description:  short cut to the Assembly.
//

// Begin Local Includes
#include <basIdDictionaryShortcut.h>
#include <asoKAssemblyRepository.h>

class ftrPrimaryObject;
class basNewModel;

// The shortcut to the assembly primary object can be found in the
// assembly repository
basID_DICTIONARY_SHORTCUT_DECL(asoKAssemblyRepository, ftrPrimaryObject, asoKAssemblyInReposShortcut);


// Also declare the shortcut to the assembly repository
basSHORTCUT_DECL(asoKAssemblyRepository, asoKAssemblyReposShortcut );

// the assembly repository can be found in the model
basMEMBER_SHORTCUT_DECL(basNewModel, asoKAssemblyRepository, asoKAssemblyReposInModelShortcut);

template <>
QString basIdDictionaryShortcut<asoKAssemblyRepository, ftrPrimaryObject>::Path() const;

template <>
QString basIdDictionaryShortcut<asoKAssemblyRepository, ftrPrimaryObject>::Name() const;

#endif
