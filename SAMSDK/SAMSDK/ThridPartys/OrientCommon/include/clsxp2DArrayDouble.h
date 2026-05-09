#ifndef clsxp2DArrayDouble_h
#define clsxp2DArrayDouble_h

// Begin local includes

#include <cow2DArrayDouble.h>
#include <clsTypeTable.h>
#include <clsUid.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;


class clsxp2DArrayDouble : public cow2DArrayDouble
{
public:
    inline clsxp2DArrayDouble(int r, int c) : cow2DArrayDouble(r, c) {};

    ~clsxp2DArrayDouble();

    clsxp2DArrayDouble& operator=(const cow2DArrayDouble& rhs);

    clsxp2DArrayDouble(const clsReadVisitor& rv, clsUid* externalUid = NULL);
    void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsUid m_ClsUid;
    clsUid* m_ExternalUid;
};

clsxp2DArrayDouble clsxp2DArrayDoubleFromCow(const cow2DArrayDouble& cow);

#define CLS_ATTR_xp2DArrayDouble(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColList2DDoubleT)
#define CLS_ATTR_xp2DArrayDouble_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColList2DDoubleT)

#endif
