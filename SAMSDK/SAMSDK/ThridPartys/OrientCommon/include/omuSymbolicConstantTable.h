/* -*- mode: c++ -*- */

#ifndef omuSymbolicConstantTable_h
#define omuSymbolicConstantTable_h

//
//Begin Local Includes
//
#include <omiSingleton.h>
#include <QStringList>
#include <QList>
#include <omuSymbolicConstantData.h>

typedef QList<omuSymbolicConstantData> cowListSCD;


class omuSymbolicConstantTable 
    : public omiSingleton<omuSymbolicConstantTable> 
{
private:
    friend class omiSingleton<omuSymbolicConstantTable>;
    friend class omuSymbolicConstantData;
  
    omuSymbolicConstantTable();
    
    QStringList   idMap; // list of strings
    // also keep list of SCD to determine the type (SC or Bool)
    cowListSCD    scdMap; // list of SCD 
  
    unsigned int AddString(QString key);
    unsigned int AddSCD(omuSymbolicConstantData scd);

    unsigned int GetId(QString key) const;
    const QString &GetString(unsigned int id) const;

public:
    // Export the cache for debugging. As a list, and as a string.
    const cowListSCD &GetCache() const { return scdMap; }
    QString AsString() const;    
};
    
#endif // omu_SymbolicConstantTable_h