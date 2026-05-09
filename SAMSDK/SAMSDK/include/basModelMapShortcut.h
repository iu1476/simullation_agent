/*   -*- mode: c++ -*-   */
#ifndef basModelMapShortcut_h
#define basModelMapShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: bas_ModelMapShortcut.h
//
// Description:  short cut to the model map in the basis.
//

// Begin Local Includes
#include <basIdDictionaryShortcut.h>
#include <basModelRepos.h>

basSHORTCUT_DECL(basModelMap, basModelMapShortcut);


//
// Define shortcuts to the model in the model map.
//
basID_DICTIONARY_SHORTCUT_DECL(basModelMap,basNewModel,basNewModelInModelMapShortcut);



//
// This is the terminal shortcut since the model map is in the mdb.
//
class basModelMapShortcutImpl: public basShortcutImpl<basModelMap>
{
  public:

    basModelMapShortcutImpl(){};

    virtual basModelMap& Get(basMdb&) const;
    virtual const basModelMap& ConstGet(const basMdb&) const;
    virtual omuShortcutImpl* Copy() const;

    // Return the name of the object, see the bas_Shortcut for description
    virtual QString Name() const;
    // Return the path of the object, see the bas_Shortcut for description
    virtual QString Path() const;

    // true if the object is in a model
    // false if the object is not a model object.
    virtual bool InModel() const;

    // if the object is in the model return a shortcut to that model,
    virtual basNewModelShortcut ModelShortcut() const;
};

#endif
