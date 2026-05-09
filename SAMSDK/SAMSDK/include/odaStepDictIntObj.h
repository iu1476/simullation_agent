/* -*- mode: c++ -*- */
#ifndef odaStepDictIntObj_h
#define odaStepDictIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes

#include <odbStepRepository.h>
#include <odaShortcut.h>

#include <omuDictIntObjInst.h>
// End Local Includes

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;

//
// SECTION: Class definition
//
class odaStepDictIntObj : public omuDictIntObjStrABC
{
public:
    odaStepDictIntObj(const odaShortcut &sc, odbStepRepository&);
    odaStepDictIntObj(const odaStepDictIntObj&  copy );
    ~odaStepDictIntObj();

    // used for dynamic typing.
    static const char *TypeName();

    //
    // Mapping (dictionary) Interface
    //
    int Length() const; // Get the length of the map
    // get a value based on the key
    omuPrimitive *Subscript(const QString &key) const; 

    // assign to a key in the dictionary
    int Assign(	const QString &key, omuPrimitive *value);
	
    // remove a key
    // i.e. del dictionary['key']
    int Remove(const QString &key);

    // Rename a key.
    omuPrimitive* ChangeKey(const QString& oldKey, const QString& newKey );

    cowListString Keys() const;

    virtual bool HasKey(const QString &key) const;

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;


    const omuShortcut &BaseShortcut() const { return shortcut;}

    // implement a dummy summary to force proxy firing
    virtual omuPrimitive* Summary() const;

private:
    QString odbName;
    odbStepRepository &map;
    odaShortcut shortcut;
    
};

#endif  // #ifdef odaStepDictIntObj_h
