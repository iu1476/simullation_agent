/* -*- mode: c++ -*- */
#ifndef nexCmdException_T
#define nexCmdException_T

//
// Includes
//

// Begin local includes

#include <nexCmdException.h>
#include <clsClassRegistrar.h>
#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>


//
// Class definition
//

template <class P, int Inst>
nexCmdException<P, Inst>::~nexCmdException()
{
    // do nothing
}

template <class P, int Inst>
QString nexCmdException<P, Inst>::JournalMessage() const
{
    return QString("%1").arg(m_Value);
}

template <class P, int Inst>
void nexCmdException<P, Inst>::Propagate() const
{
    nexCmdException<P, Inst> exc(*this);
    SAM_RETHROW exc;
}

template <class P, int Inst>
nexException* nexCmdException<P, Inst>::Copy() const
{
    return new nexCmdException<P, Inst>(*this);
}

template <class P, int Inst>
nexCmdException<P, Inst>::nexCmdException(const clsReadVisitor& rv)
	:	nexCommandException(CLS_READ_BASE(rv)),
		m_Value(CLS_READ_STRING(rv, m_Value)),
		m_ClsUid(rv.GetUid())
{
    // do nothing
}

template <class P, int Inst>
void nexCmdException<P, Inst>::DBWrite(const clsWriteVisitor& wv) const
{
    CLS_WRITE_CHECK(wv);
    CLS_WRITE_BASE(wv, nexCommandException);
    CLS_WRITE_PRIM(wv, m_Value);
}

#include <clsTypeAdapter.T>

#endif  // #ifdef nexCmdException_T