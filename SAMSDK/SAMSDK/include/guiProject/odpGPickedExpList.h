/* -*- mode: c++ -*- */
#ifndef odpGPickedExpList_h
#define odpGPickedExpList_h

// Begin local includes
#include <omuPrimList.h>

class odpGPickedExpLL
{
public:
    odpGPickedExpLL();
    ~odpGPickedExpLL();
    odpGPickedExpLL* nextLL; // 0
    odpGPickedExpLL* lastLL; // 8, 1
    omuPrimList primList; // 16
};

class odpGPickedExpList
{
public:
    odpGPickedExpList();
    ~odpGPickedExpList();

    void ClearList();
    void AddExpression(int iRow);
    void DeleteExpression(int iRow);
    omuPrimList* GetExpression(int iRow);
    odpGPickedExpLL* GetLL(int iRow);
    void SetLabelExpression(int iRow,
        const char* piName, const char* labels);

    static int CountPartExpressionIds(omuPrimList* exp);
    static int CountOdbExpressionIds(omuPrimList* exp);
    static QString PickExpAsString(omuPrimList* exp);
    static QString LabelExpAsString(omuPrimList* exp);

private:

    int numExp; // 0
    odpGPickedExpLL* rootExp; // 8, 1
    odpGPickedExpLL* lastExp; // 16, 2
};

#endif  // #ifdef odpGPickedExpList_h