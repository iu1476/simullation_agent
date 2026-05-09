#ifndef clsxp1DArrayListDouble_h
#define clsxp1DArrayListDouble_h

// Begin local includes

#include <cowListDouble.h>
#include <clsTypeTable.h>
#include <clsUid.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

class clsxp1DArrayListDouble : public cowListDouble
{
public:
  inline clsxp1DArrayListDouble() : m_ExternalUid(NULL) {};
  inline clsxp1DArrayListDouble(int sz) : cowListDouble(cowEstimateLength, sz), m_ExternalUid(NULL) {};

  // These constructors should be used when writing temporary objects, that have
  // their UIDs stored in the owner class.
  clsxp1DArrayListDouble( const clsUid &uid )
      : m_ClsUid(uid), m_ExternalUid( const_cast<clsUid*>(&uid) ) {};
  clsxp1DArrayListDouble( const clsUid &uid, int sz)
      : cowListDouble(cowEstimateLength, sz), m_ClsUid(uid), m_ExternalUid( const_cast<clsUid*>(&uid) ) {};
  clsxp1DArrayListDouble( const clsUid &uid, const cowListDouble &lst )
      : cowListDouble(lst), m_ClsUid(uid), m_ExternalUid( const_cast<clsUid*>(&uid) ) {}

  ~clsxp1DArrayListDouble();

  clsxp1DArrayListDouble& operator=(const cowListDouble& rhs);

  clsxp1DArrayListDouble(const clsReadVisitor& rv, clsUid *externalUid = NULL);
  void DBWrite(const clsWriteVisitor& wv) const;

private:
  clsUid m_ClsUid;
  clsUid *m_ExternalUid;
};

inline bool operator==(const clsxp1DArrayListDouble& a, const clsxp1DArrayListDouble& b) { return a.IsEqual(b); };
inline bool operator!=(const clsxp1DArrayListDouble& a, const clsxp1DArrayListDouble& b) { return !(a.IsEqual(b)); };

clsxp1DArrayListDouble clsxp1DArrayListDoubleFromCow(const cowListDouble& cow);

#define CLS_ATTR_xp1DArrayListDouble(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColListDoubleT)
#define CLS_ATTR_xp1DArrayListDouble_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColListDoubleT)

#endif
