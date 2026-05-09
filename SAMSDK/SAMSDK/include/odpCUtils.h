/* -*- mode: c++ -*- */
#ifndef odpCUtils_h
#define odpCUtils_h

//
// SECTION: System includes
//
class omiBlkBitVect;

//
// Begin local includes
//
#include <omiSingleton.h>

#include <QString>
#include <cowListInt.h>
#include <omuPrimTuple.h>
#include <utlBtreeString2ListInt.h>

//
// Forward declarations
//

// 
// Class declaration
//
class odpCUtils : public omiSingleton<odpCUtils>
{
    friend class omiSingleton<odpCUtils>;

public:
    ~odpCUtils();

    uint UpdateMaxObjectCount() { return maxObjectCount++; }
    uint MaxObjectCount() { return maxObjectCount; }
    void ResetMaxObjectCount() { maxObjectCount = 0; }
    bool ApproximateEqual(float original, float newValue);

    //
    // This method returns the default font used in all option contexts.
    const char* DefaultFont() { return "-*-courier-medium-r-*-*-*-120-*-*-*-*-iso8859-1"; }

    static int ParseExpressionInterval(
        const QString& exp,
        int& val1,
        int& val2, 
        int& interval
    );
    static int CountIdsInExpression(const QString& exp)
    {
        int i, j, k; return ParseExpressionInterval(exp, i, j, k);
    }

    bool IsIntegerNumber(QString& label);

    static void ExpandLabelToList(
        QString& label, 
        cowListInt& labelList,
        int maxLabel = 0
    );
    
    static void ExpandTupleToMap(
        omuPrimTuple & itemTuple,
        utlBtreeString2ListInt & labelList
    );

private:
    uint maxObjectCount; // 0
    odpCUtils();
};

#endif  // #ifdef odpCUtils_h