/* -*- mode: c++ -*- */
#ifndef odaDictIntObj_T
#define odaDictIntObj_T

#include <odaDictIntObj.h>
#include <odaDictionaryShortcutImpl.h>

#include <omuKeyErrorException.h>
#include <omuPrimString.h>
#include <omuPrimUtils.h>

#include <wipWIP.h>

template <class pyObj, class cppObj, class cppObjContainer>
odaDictIntObj<pyObj, cppObj, cppObjContainer>::odaDictIntObj(const odaShortcut& sc, cppObjContainer& cont)
	:	omuDictIntObjStrABC(sc),
		_map(cont),
		shortcut(sc)
{
	DescribeType("Repository");
}

template <class pyObj, class cppObj, class cppObjContainer>
odaDictIntObj<pyObj, cppObj, cppObjContainer>::odaDictIntObj(const odaDictIntObj& copy)
	:	omuDictIntObjStrABC(copy),
		_map(copy._map),
		shortcut(copy.shortcut)
{
	// do nothing
}

template <class pyObj, class cppObj, class cppObjContainer>
odaDictIntObj<pyObj, cppObj, cppObjContainer>::~odaDictIntObj()
{
	// do nothing
}

template <class pyObj, class cppObj, class cppObjContainer>
const char* odaDictIntObj<pyObj, cppObj, cppObjContainer>::TypeName()
{
	return "Repository";
}

template <class pyObj, class cppObj, class cppObjContainer>
int odaDictIntObj<pyObj, cppObj, cppObjContainer>::Length() const
{
	return _map.size();
}


template <class pyObj, class cppObj, class cppObjContainer>
omuPrimitive* odaDictIntObj<pyObj, cppObj, cppObjContainer>::Subscript(const QString& key) const
{
	if (_map.isMember(key))
	{
		cppObj& objRef = _map.get(key);
		odaDictionaryShortcutImpl impl(shortcut, key, "");
		odaShortcut sc(impl);
		return new pyObj(sc, objRef);
	}
	else
	{
		omuKeyErrorException exc(key);
		SAM_THROW(exc);
		return 0;
	}
}

template <class pyObj, class cppObj, class cppObjContainer>
int odaDictIntObj<pyObj, cppObj, cppObjContainer>::Assign(const QString& key, omuPrimitive* value)
{
	wipWIP::Instance().Error(QT_TR_NOOP_UTF8("Assignment to an ODB dictionary is not supported."));
	return 0;
}

template <class pyObj, class cppObj, class cppObjContainer>
int odaDictIntObj<pyObj, cppObj, cppObjContainer>::Remove(const QString& key)
{
	wipWIP::Instance().Error(QT_TR_NOOP_UTF8("Remove from an ODB dictionary is not supported."));
	return 0;
}

template <class pyObj, class cppObj, class cppObjContainer>
omuPrimitive* odaDictIntObj<pyObj, cppObj, cppObjContainer>::ChangeKey(const QString& oldKey, const QString& newKey)
{
	wipWIP::Instance().Error(QT_TR_NOOP_UTF8("ChangeKey on an ODB dictionary is not supported."));
	return 0;
}

template <class pyObj, class cppObj, class cppObjContainer>
cowListString odaDictIntObj<pyObj, cppObj, cppObjContainer>::Keys() const
{
	cowListString result;
	odbRepositoryIterator<QString, cppObj> iter(_map);
	iter.first();
	while (!iter.isDone())
	{
		result.Append(iter.currentKey());
		iter.next();
	}
	return result;
}

template <class pyObj, class cppObj, class cppObjContainer>
bool odaDictIntObj<pyObj, cppObj, cppObjContainer>::HasKey(const QString& key) const
{
	return _map.isMember(key);
}

template <class pyObj, class cppObj, class cppObjContainer>
omuPrimitive* odaDictIntObj<pyObj, cppObj, cppObjContainer>::Copy() const
{
	return new odaDictIntObj<pyObj, cppObj, cppObjContainer>(*this);
}

template <class pyObj, class cppObj, class cppObjContainer>
omuPrimitive* odaDictIntObj<pyObj, cppObj, cppObjContainer>::Summary() const
{
	if (_map.size() <= 0)
	{
		return new omuPrimString("EMPTY SUMMARY");
	}
	else
	{
		cow2DArrayString arr(_map.size(), 3);
		int idx = 0;
		odbRepositoryIterator<QString, cppObj> iter(_map);
		iter.first();
		while (!iter.isDone())
		{
			arr.Get(idx, 0) = iter.currentKey();
			arr.Get(idx, 1) = "";
			arr.Get(idx, 2) = "";
			++idx;

			iter.next();
		}
		return omuReturnPrim<QString>(arr);
	}
}

template <class pyObj, class cppObj, class cppObjContainer>
QString odaDictIntObj<pyObj, cppObj, cppObjContainer>::CommandPath(
	const QString& path,
	const QString& method,
	omuArguments& args
) const
{
	if (!QString::compare(method, "has_key")
		|| !QString::compare(method, "items")
		|| !QString::compare(method, "keys")
		|| !QString::compare(method, "values")
		|| !QString::compare(method, "_summary")
		|| !QString::compare(method, "_summaryRow"))
	{
		return "";
	}
	else
	{
		return path;
	}
}

#endif  // #ifdef odaDictIntObj_T
