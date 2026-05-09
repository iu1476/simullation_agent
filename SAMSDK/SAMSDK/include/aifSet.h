/*   -*- mode: c++ -*-   */
#ifndef aifSet_h
#define aifSet_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifSet.h
//
// Description:  Common code for set related info
//

// Includes

// Begin local includes
#include <cowMapInt2ListInt.h>
#include <cowMapInt2ArrayString.h>
#include <cowMapString2String.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <cowMapUint2Uint.h>

// Forward declarations

class akwModelInfo;
class QString;
class QTextStream;
class rgnKRegion;
class omiBlkBitVect;

// Class definition

class aifSet
{
public:

    aifSet();

    enum SetType { NSET, ELSET };

    void Write(QTextStream& output,
        cowMapInt2ListInt setMap,
        QString keyword,
        const akwModelInfo& m,
        aifSet::SetType) const;

    void Write(QTextStream& output,
        const cowListInt&,
        QString keyword,
        const akwModelInfo& m,
        aifSet::SetType) const;

    void Write(QTextStream& output,
        const omiBlkBitVect&,
        int offset) const;

    cowMapString2String WriteSurfaceElsets(QTextStream& output,
        const QString& scopeName,
        const QString& surfaceName,
        const cowMapInt2ListInt& eMap,
        const cowMapInt2ArrayString& fMap,
        const akwModelInfo& mInfo) const;
    void WriteSurface(QTextStream& output, const QString& surfaceName,
        const cowMapInt2ListInt& eMap, const cowMapInt2ArrayString& fMap,
        const QString& keyword, const akwModelInfo& mInfo) const;

    void UseScopedSet(bool b) { isScopedAssySet = b; }

    cowMapString2String
        Elset2FaceMap(const cowMapInt2ArrayString& faceMap,
            const QString& setName) const;

    void WriteList(QTextStream&, const omiBlkBitVect&,
        int offset) const;
    void WriteSurfaceList(QTextStream&, const omiBlkBitVect&, int offset,
        const QString& instKwd, const QString& faceId) const;
    //void WriteList(QTextStream&, cowListInt setIds,
    //int offset) const;


private:

    bool isScopedAssySet;

    // void Sort(cowListInt& setIds,
//               bool removeDups) const;

    void WriteArithSeq(QTextStream&, const omiBlkBitVect&,
        int offset, int seqInc) const;

    void CreateElementLabelBitVect(cowListInt& setIds,
        omiBlkBitVect& elementVect) const;
public:
    static int IsArithmeticSeqInc(const omiBlkBitVect&);
    static int CompareInts(const void* a, const void* b);
    static int MaxWidth(const omiBlkBitVect&);
    //static int MaxWidth(const cowListInt& ids);
};

#endif /* aifSet_h */
