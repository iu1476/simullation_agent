/* -*- mode: c++ -*- */
#ifndef basMdbSharedInfo_h
#define basMdbSharedInfo_h

//
// Begin Local Includes
//
//
#include <pytJournal.h>

//
// Class definition
//



class basMdbSharedInfo
{
public:

    // Constructors
    basMdbSharedInfo();
    basMdbSharedInfo(const QString& recName, const QString& jName);
    pytJournal& GetRecoverFile() { return recoverFile; }
    pytJournal& GetJournalFile() { return mdbJournal; }
    int GetNumb();
    int IncNumb();
    void IncCounter() { ++counter; }
    void Destroy();

private:
    // Destructor
    ~basMdbSharedInfo() {}

private:
    // Manage the MDB journal files.
    pytJournal  	recoverFile; // 0
    pytJournal  	mdbJournal; // 136
    int 			counter; // 272, 68
    static int		numb;
};

#endif  // #ifdef basMdbSharedInfo