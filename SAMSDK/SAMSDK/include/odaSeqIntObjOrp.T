/* -*- mode: c++ -*- */
#ifndef odaSeqIntObjOrp_T
#define odaSeqIntObjOrp_T

#include <odaSeqIntObjOrp.h>
#include <odaDictionaryShortcutImpl.h>
#include <odaSequenceShortcutImpl.h>

#include <wipWIP.h>

template <class pyObj, class cppObj, class cppObjList>
odaSeqIntObjOrp<pyObj, cppObj, cppObjList>::odaSeqIntObjOrp(const odaShortcut& sc, const cppObjList& lst)
	:	omuSeqIntObj(sc),
		List(lst),
		shortcut(sc)
{
	DescribeType(TypeName());
}

template <class pyObj, class cppObj, class cppObjList>
odaSeqIntObjOrp<pyObj, cppObj, cppObjList>::odaSeqIntObjOrp(const odaSeqIntObjOrp& copy)
	:	omuSeqIntObj(copy),
		List(copy.List),
		shortcut(copy.shortcut)
{
	// do nothing
}

template <class pyObj, class cppObj, class cppObjList>
odaSeqIntObjOrp<pyObj, cppObj, cppObjList>::~odaSeqIntObjOrp()
{
	// do nothing
}

template <class pyObj, class cppObj, class cppObjList>
int odaSeqIntObjOrp<pyObj, cppObj, cppObjList>::Length() const
{
	return List.size();
}

template <class pyObj, class cppObj, class cppObjList>
omuPrimitive* odaSeqIntObjOrp<pyObj, cppObj, cppObjList>::Index(const int& index) const
{
	if (index >= List.size())
	{
		// todo
		return 0;
	}

	const cppObj& objRef = List.constGet(index);

	odaSequenceShortcutImpl impl(shortcut, index, "");
	odaShortcut sc(impl);
	return new pyObj(sc, objRef);
}

template <class pyObj, class cppObj, class cppObjList>
omuPrimitive* odaSeqIntObjOrp<pyObj, cppObj, cppObjList>::Slice(const int& lo, const int& hi) const
{
	if (lo < 0 || lo >= hi)
	{
		// todo
		return 0;
	}

	if (hi > List.size())
	{
		// todo
		return 0;
	}

	cppObjList lst;

	for (int i = lo; i < hi; ++i)
		lst.append(List.constGet(i));

	QString repoName = QString("[%1:%2]").arg(lo).arg(hi);

	odaDictionaryShortcutImpl impl(shortcut, repoName);
	odaShortcut sc(impl);

	return new odaSeqIntObjOrp<pyObj, cppObj, cppObjList>(sc, lst);

}

template <class pyObj, class cppObj, class cppObjList>
omuPrimitive* odaSeqIntObjOrp<pyObj, cppObj, cppObjList>::Repeat(const int& num)const
{
	wipWIP::Instance().Error(QT_TR_NOOP_UTF8("Repeat for an ODB Sequence is not supported."));
	return 0;
}

template <class pyObj, class cppObj, class cppObjList>
omuPrimitive* odaSeqIntObjOrp<pyObj, cppObj, cppObjList>::Concat(omuSeqIntObj* newSeq)const
{
	wipWIP::Instance().Error(QT_TR_NOOP_UTF8("Concat for an ODB Sequence is not supported."));
	return 0;
}

template <class pyObj, class cppObj, class cppObjList>
int odaSeqIntObjOrp<pyObj, cppObj, cppObjList>::Remove(const int& index)
{
	wipWIP::Instance().Error(QT_TR_NOOP_UTF8("Remove for an ODB Sequence is not supported."));
	return 0;
}

template <class pyObj, class cppObj, class cppObjList>
int odaSeqIntObjOrp<pyObj, cppObj, cppObjList>::RemoveSlice(const int& lo, const int& hi)
{
	wipWIP::Instance().Error(QT_TR_NOOP_UTF8("RemoveSlice for an ODB Sequence is not supported."));
	return 0;
}

template <class pyObj, class cppObj, class cppObjList>
omuPrimitive* odaSeqIntObjOrp<pyObj, cppObj, cppObjList>::Copy() const
{
	return new odaSeqIntObjOrp<pyObj, cppObj, cppObjList>(*this);
}

#endif  // #ifdef odaSeqIntObjOrp_T
