#ifndef clsxp1DArrayListString_h
#define clsxp1DArrayListString_h

// Begin local includes

#include <cowListString.h>

#include <clsTypeTable.h>
#include <clsUid.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

class clsxp1DArrayListString : public cowListString
{
public:
  inline clsxp1DArrayListString() : m_ExternalUid(NULL) {};
  inline clsxp1DArrayListString(int sz) : cowListString(cowEstimateLength, sz), m_ExternalUid(NULL) {};

  // These constructors should be used when writing temporary objects, that have
  // their UIDs stored in the owner class.
  clsxp1DArrayListString( const clsUid &uid )
      : m_ClsUid(uid), m_ExternalUid( const_cast<clsUid*>(&uid) ) {};
  clsxp1DArrayListString( const clsUid &uid, int sz)
      : cowListString(cowEstimateLength, sz), m_ClsUid(uid), m_ExternalUid( const_cast<clsUid*>(&uid) ) {};
  clsxp1DArrayListString( const clsUid &uid, const cowListString &lst )
      : cowListString(lst), m_ClsUid(uid), m_ExternalUid( const_cast<clsUid*>(&uid) ) {}

  ~clsxp1DArrayListString();

  clsxp1DArrayListString& operator=(const cowListString& rhs);

  clsxp1DArrayListString(const clsReadVisitor& rv, clsUid *externalUid = NULL);
  void DBWrite(const clsWriteVisitor& wv) const;

private:
  clsUid m_ClsUid;
  clsUid *m_ExternalUid;
};

inline bool operator==(const clsxp1DArrayListString& a, const clsxp1DArrayListString& b) { return a.IsEqual(b); };
inline bool operator!=(const clsxp1DArrayListString& a, const clsxp1DArrayListString& b) { return !(a.IsEqual(b)); };

clsxp1DArrayListString clsxp1DArrayListStringFromCow(const cowListString& cow);

#define CLS_ATTR_xp1DArrayListString(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColListStringT)
#define CLS_ATTR_xp1DArrayListString_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColListStringT)

#endif
