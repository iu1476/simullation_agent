#ifndef omuPrimBool_T
#define omuPrimBool_T

#include <omuPrimBool.h>
#include <omuPrimVisitor.h>
#include <omuTypeTable.h>

#include <omuPrimEnum.T>

#include <clsClassRegistrar.h>
#include <clsTypeAdapter.h>
#include <clsWriteVisitor.h>
#include <clsReadVisitor.h>

template <int Inst>
omuPrimBool<Inst>::~omuPrimBool()
{

}

template <int Inst>
omuPrimitive* omuPrimBool<Inst>::Copy() const
{
	return new omuPrimBool<Inst>(*this);
}

template <int Inst>
void omuPrimBool<Inst>::Accept(omuPrimVisitor* visitor)
{
	visitor->VisitPrimBool(this);
}

template <int Inst>
omuPrimBool<Inst>::omuPrimBool(const clsReadVisitor& rv)
	: omuPrimEnum<bool, Inst>(CLS_READ_BASE(rv)),
	m_ClsUid(rv.GetUid())
{

}

template <int Inst>
void omuPrimBool<Inst>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	CLS_WRITE_BASE(wv, omuPrimEnumBase);
}

#endif