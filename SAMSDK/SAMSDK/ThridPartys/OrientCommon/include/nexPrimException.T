#ifndef nexPrimException_T
#define nexPrimException_T

#include <nexPrimException.h>

template <class P, int Inst>
nexPrimException<P, Inst>::~nexPrimException()
{
	// do nothing
}

template <class P, int Inst>
QString nexPrimException<P, Inst>::AsString() const
{
	return QString("%1").arg(m_Value);
}

template <class P, int Inst>
void nexPrimException<P, Inst>::Propagate() const
{
	throw *this;
}

template <class P, int Inst>
nexException* nexPrimException<P, Inst>::Copy() const
{
	return new nexPrimException<P, Inst>(*this);
}

template <class P, int Inst>
typTypeTag nexPrimException<P, Inst>::DynTypeId() const
{
	return nexPrimException<P, Inst>::TypeId();
}

template <class P, int Inst>
nexPrimException<P, Inst>::nexPrimException(const clsReadVisitor& rv)
{
	// todo
}

template <class P, int Inst>
void nexPrimException<P, Inst>::DBWrite(const clsWriteVisitor& wv) const
{
	// todo
}

template <class P, int Inst>
void nexPrimException<P, Inst>::InitializeMetadata(clsClassRegistrar&)
{
	// todo
}



#endif // !nexPrimException_T
