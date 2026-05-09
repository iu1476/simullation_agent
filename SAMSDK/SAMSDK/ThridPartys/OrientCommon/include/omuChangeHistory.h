/* -*- mode: c++ -*- */
#ifndef omuChangeHistory_h
#define omuChangeHistory_h

//Begin Local Includes
#include <cowListString.h>
#include <omuPrimTuple.h>
#include <omuListTuple.h>
#include <cowBtree.h>
#include <cowList.h>
#include <thrThreadSingleton.h>


//
// Forward Declarations
//
COWBTREE_DECL(cowListString, omuListTuple, omuChangeHistoryMap);

//
// Class definition
//

class omuChangeHistory : public thrThreadSingleton<omuChangeHistory>
{
    friend class thrThreadSingleton<omuChangeHistory>;
    friend class thrThrSingletonRegistry;
    omuChangeHistory() {}

public:

    // Add a new change to the history
    void addChange(omuPrimTuple changeData);
    bool addChange(const QString& Path, omuPrimTuple changeData);

    // Return the change map
    omuChangeHistoryMap getChangeMap() const { return changeHistory; }

    // Return the changes for one path
    omuListTuple getChangesByPath(const cowListString& path);

    // Clear the history list.
    void Clear() { changeHistory.Clear(); }

    QString preProcessPath(const QString& path) const;
    cowListString createPathList(const QString& path) const;

    static int Finalize();

private:
    // the list of commands.
    omuChangeHistoryMap changeHistory;

};

#endif