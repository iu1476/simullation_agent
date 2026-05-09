/* -*- mode: c++ -*- */
#ifndef smgCutDict_h
#define smgCutDict_h

//
// Begin Local Includes
//

#include <smgCut.h>

#include <cowMap.h>
#include <cowListString.h>

//
// SECTION: Forward Declarations
//

// Dictionary type defs
typedef smgCut* smgCutP;
COWMAP_ITER_DECL(QString, smgCutP, smgCutMap);

//
// SECTION: Class definition
//

class smgCutDict
{
public:

    // Add Cut
    smgCut* Add(const QString& cutName, smgCut* cut);

    // Get a cut by index
    smgCut* Retrieve(const QString& cutName);
    const smgCut* ConstRetrieve(const QString& cutName) const;

    // Get a cut name
    QString GetName(const smgCut* cut) const;
    //
    // Update the cut
    bool Update(const QString& cutName, smgCut* cut);

    // Delete a cut
    bool Delete(const QString& cutName);

    // Rename a cut
    void Rename(const QString& oldCutName, const QString& newCutName);

    // Check for membership of cut
    bool IsMember(const QString& cutName) const { return  map.IsMember(cutName); }

    bool Contains(const cowListString&) const;

    // Return  characteristics of dictionary
    uint Size() const;
    cowListString Keys();

    smgCutDict();
    ~smgCutDict();

private:
    smgCutMap map; // 0

};

#endif  // #ifdef smgCutDict_h