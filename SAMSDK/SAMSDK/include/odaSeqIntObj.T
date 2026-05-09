/* -*- mode: c++ -*- */
#ifndef odaSeqIntObj_T
#define odaSeqIntObj_T

#include <odaSeqIntObj.h>
#include <odaSequenceShortcutImpl.h>

#include <wipWIP.h>

template <class pyObj, class cppObj, class cppObjList>
odaSeqIntObj<pyObj, cppObj, cppObjList>::odaSeqIntObj(const odaShortcut& sc, const cppObjList& lst)
	:	_list(lst),
		shortcut(sc)
{
	DescribeType(TypeName());
}

template <class pyObj, class cppObj, class cppObjList>
odaSeqIntObj<pyObj, cppObj, cppObjList>::odaSeqIntObj(const odaSeqIntObj& copy)
	:	omuSeqIntObj(copy),
		_list(copy._list),
		shortcut(copy.shortcut)
{
	// do nothing
}

template <class pyObj, class cppObj, class cppObjList>
odaSeqIntObj<pyObj, cppObj, cppObjList>::~odaSeqIntObj()
{
	// do nothing
}

template <class pyObj, class cppObj, class cppObjList>
int odaSeqIntObj<pyObj, cppObj, cppObjList>::Length() const
{
	return _list.size();
}

template <class pyObj, class cppObj, class cppObjList>
omuPrimitive* odaSeqIntObj<pyObj, cppObj, cppObjList>::Index(const int& index) const
{
	if (index >= _list.size())
	{
		// todo
		return 0;
	}

	odaSequenceShortcutImpl impl(shortcut, index);
	odaShortcut sc(impl);

	return new pyObj(sc, _list.constGet(index));
}

template <class pyObj, class cppObj, class cppObjList>
omuPrimitive* odaSeqIntObj<pyObj, cppObj, cppObjList>::Slice(const int& lo, const int& hi) const
{
	wipWIP::Instance().Error(QT_TR_NOOP_UTF8("Slice for an ODB Sequence is not supported."));
	return 0;
}

template <class pyObj, class cppObj, class cppObjList>
omuPrimitive* odaSeqIntObj<pyObj, cppObj, cppObjList>::Repeat(const int& num)const
{
	wipWIP::Instance().Error(QT_TR_NOOP_UTF8("Repeat for an ODB Sequence is not supported."));
	return 0;
}

template <class pyObj, class cppObj, class cppObjList>
omuPrimitive* odaSeqIntObj<pyObj, cppObj, cppObjList>::Concat(omuSeqIntObj* newSeq)const
{
	wipWIP::Instance().Error(QT_TR_NOOP_UTF8("Concat for an ODB Sequence is not supported."));
	return 0;
}

template <class pyObj, class cppObj, class cppObjList>
int odaSeqIntObj<pyObj, cppObj, cppObjList>::Remove(const int& index)
{
	wipWIP::Instance().Error(QT_TR_NOOP_UTF8("Remove for an ODB Sequence is not supported."));
	return 0;
}

template <class pyObj, class cppObj, class cppObjList>
int odaSeqIntObj<pyObj, cppObj, cppObjList>::RemoveSlice(const int& lo, const int& hi)
{
	wipWIP::Instance().Error(QT_TR_NOOP_UTF8("RemoveSlice for an ODB Sequence is not supported."));
	return 0;
}

template <class pyObj, class cppObj, class cppObjList>
omuPrimitive* odaSeqIntObj<pyObj, cppObj, cppObjList>::Copy() const
{
	return new odaSeqIntObj<pyObj, cppObj, cppObjList>(*this);
}


#endif  // #ifdef odaSeqIntObj_T