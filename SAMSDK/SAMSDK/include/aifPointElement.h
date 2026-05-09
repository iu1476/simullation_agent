/* -*- mode: c++ -*- */
#ifndef aifPointElement_h
#define aifPointElement_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifPointElement
//
// Description: Input file generation class for aifPointElement
//

// Includes

// Begin local includes
#include <akwKeyword.h>
#include <cowMapInt2ListInt.h>
#include <QString>


// Forward Declarations
class akwModelInfo;

// Class Definition
class aifPointElement: public akwKeyword
{
public:
    aifPointElement(const cowMapInt2ListInt& nodes, 
        int instId,
        bool ownerIsPart,
        const QString& elemLabel, 
        const QString& setName,
        akwModelInfo& mi);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:
    cowMapInt2ListInt nodeMap; 
    int ownerId; // 32
    bool ownerIsPart; // 36
    QString elemType; // 40, 5; 48, 6
    cowListInt elementIds; // 56, 14
    QString setName; // 88, 11; 96,
    const akwModelInfo &modelInfo; // 104


};

#endif /* aifPointElement_h */
