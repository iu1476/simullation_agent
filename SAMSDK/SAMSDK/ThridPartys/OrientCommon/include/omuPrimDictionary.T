#ifndef omuPrimDictionary_T
#define omuPrimDictionary_T

#include <omuPrimDictionary.h>
#include <omuPrimNumber.h>
#include <omuPrimVisitor.h>
#include <omuPrimString.h>
#include <omuPrimTuple.h>
#include <omuPrimBoolean.h>
#include <omuPrimEnum.h>
#include <omuPrimBool.h>
#include <omuPrimComplex.h>
#include <omuPrimNone.h>
#include <omuPrimExpr.h>
#include <omuSymConst.h>
#include <omuPrimPath.h>
#include <omuTypeTable.h>

#include <clsClassRegistrar.h>
#include <clsTypeAdapter.h>
#include <clsWriteVisitor.h>
#include <clsReadVisitor.h>

template <class T>
omuPrimDictionary<T>::~omuPrimDictionary()
{

}

template <class T>
omuPrimDictionary<T>::omuPrimDictionary(char type, char represents)
	: omuPrimDictionaryBase(type, represents)
{

}



template <class T>
int omuPrimDictionary<T>::Get(int& value, const T& key) const
{
	if (!dict.IsMember(key))
		return 0;

	const omuPrimitive& primitive = dict.ConstGet(key).ConstGet();

	if (!primitive.IsType('i'))
		return 0;

	const omuPrimNumber& number = static_cast<const omuPrimNumber&>(primitive);
	value = number.AsInt();

	return 1;
}

template <class T>
int omuPrimDictionary<T>::Get(bool& value, const T& key)const
{
    if (!dict.IsMember(key))
        return 0;

    const omuPrimitive& primitive = dict.ConstGet(key).ConstGet();

	if (primitive.IsType('b'))
	{
		value = static_cast<const omuPrimBoolean&>(primitive);
		return 1;
	}

	if (primitive.IsType('i'))
	{
		int val = static_cast<const omuPrimNumber&>(primitive).AsInt();
		if (val == 0 || val == 1)
		{
			value = val;
			return 1;
		}
		return 0;
	}

    if (!primitive.IsType('c'))
        return 0;

	const QString& czVal = static_cast<const omuPrimEnumBase&>(primitive).GetString();

	if (czVal.compare("ON") == 0)
	{
		value = 1;
		return 1;
	}
	else if (czVal.compare("OFF") == 0)
	{
		value = 0;
		return 1;
	}

	return 0;
}

template <class T>
int omuPrimDictionary<T>::Get(uint& value, const  T& key)const
{
	if (!dict.IsMember(key))
		return 0;

	const omuPrimitive& primitive = dict.ConstGet(key).ConstGet();

	if (!primitive.IsType('f') && !primitive.IsType('i'))
		return 0;

	const omuPrimNumber& number = static_cast<const omuPrimNumber&>(primitive);
	value = number.AsUint();

	return 1;
}

template <class T>
int omuPrimDictionary<T>::Get(double& value, const  T& key)const
{
	if (!dict.IsMember(key))
		return 0;

	const omuPrimitive& primitive = dict.ConstGet(key).ConstGet();

	if (!primitive.IsType('f') && !primitive.IsType('i'))
		return 0;

	const omuPrimNumber& number = static_cast<const omuPrimNumber&>(primitive);
	value = number.AsDouble();

	return 1;
}

template <class T>
int omuPrimDictionary<T>::Get(const char*& value, const  T& key)const
{
	if (!dict.IsMember(key))
		return 0;

	const omuPrimitive& primitive = dict.ConstGet(key).ConstGet();

	if (!primitive.IsType('s'))
		return 0;

	const omuPrimString& str = static_cast<const omuPrimString&>(primitive);

	QByteArray arr = str.AsCharPtr().toUtf8();
	char* data = new char[arr.size() + 1];
	strcpy(data, arr.constData());

	value = data;

	return 1;
}
template <class T>
int omuPrimDictionary<T>::Get(QString& value, const  T& key)const
{
	if (!dict.IsMember(key))
		return 0;

	const omuPrimitive& primitive = dict.ConstGet(key).ConstGet();

	if (!primitive.IsType('s'))
		return 0;

	const omuPrimString& str = static_cast<const omuPrimString&>(primitive);
	value = str.AsCharPtr();

	return 1;
}

template <class T>
int omuPrimDictionary<T>::Get(omiComplex& value, const  T& key)const
{
	if (!dict.IsMember(key))
		return 0;

	const omuPrimitive& primitive = dict.ConstGet(key).ConstGet();

	if (!primitive.IsType('x'))
		return 0;

	value = static_cast<const omuPrimComplex&>(primitive).GetValue();

	return 1;
}


template <class T>
int omuPrimDictionary<T>::Get(omuPrimTuple& value, const  T& key)const
{
	if (!dict.IsMember(key))
		return 0;

	const omuPrimitive& primitive = dict.ConstGet(key).ConstGet();

	if (!primitive.IsType('('))
		return 0;

	value = static_cast<const omuPrimTuple&>(primitive);

	return 1;
}


template <class T>
int omuPrimDictionary<T>::Get(omuPrimEnumBase& value, const  T& key)const
{
	if (!dict.IsMember(key))
		return 0;

	const omuPrimitive& primitive = dict.ConstGet(key).ConstGet();

	if (primitive.IsType('c'))
	{
		const omuPrimEnumBase& enumbase = static_cast<const omuPrimEnumBase&>(primitive);
		return value.SetValue(enumbase.GetString());
	}

	if (primitive.IsType('i'))
	{
		const omuPrimNumber& number = static_cast<const omuPrimNumber&>(primitive);
		int val = number.AsInt();
		if (val <= 1)
		{
			if (value.IsA(omuPrimBool<2>::TypeId()))
				return static_cast<omuPrimBool<2>&>(value).SetValue(val != 0);
		}
	}
	else if (primitive.IsType('b'))
	{
		if (value.IsA(omuPrimBool<2>::TypeId()))
			return static_cast<omuPrimBool<2>&>(value).SetValue(bool(static_cast<const omuPrimBoolean&>(primitive)));
	}
	return 0;
}

template <class T>
int omuPrimDictionary<T>::Get(omuPrimNone& value, const  T& key)const
{
	if (!dict.IsMember(key))
		return 0;

	const omuPrimitive& primitive = dict.ConstGet(key).ConstGet();

	if (!primitive.IsType('n'))
		return 0;

	value = static_cast<const omuPrimNone&>(primitive);
	value.Set();

	return 1;
}

template <class T>
int omuPrimDictionary<T>::Get(omuPrimIntDictionary& value, const T& key)const
{
	if (!dict.IsMember(key))
		return 0;

	const omuPrimitive& item = dict.ConstGet(key).ConstGet();

	if (!item.IsType('{'))
		return 0;

	value = (const omuPrimIntDictionary&)item;

	return 1;
}

template <class T>
int omuPrimDictionary<T>::Get(omuPrimStrDictionary& value, const  T& key)const
{
	if (!dict.IsMember(key))
		return 0;

	const omuPrimitive& item = dict.ConstGet(key).ConstGet();

	if (!item.IsType('{'))
		return 0;

	value = (const omuPrimStrDictionary&)item;

	return 1;
}

template <class T>
int omuPrimDictionary<T>::Get(const omuInterfaceObj*&value, const  T& key)const
{
	if (!dict.IsMember(key))
		return 0;

	const omuPrimitive& primitive = dict.ConstGet(key).ConstGet();

	if (!primitive.IsType('<'))
		return 0;

	value = (const omuInterfaceObj*)&primitive;

	return 1;
}

template <class T>
int omuPrimDictionary<T>::Get(cowListInt& value, const T& key)const
{
	omuPrimTuple tuple;
	if (Get(tuple, key))
	{
		value = tuple.AsListInt();
		return 1;
	}
	return 0;
}

template <class T>
int omuPrimDictionary<T>::Get(cowListFloat& value, const T& key)const
{
	omuPrimTuple tuple;
	if (Get(tuple, key))
	{
		value = tuple.AsListFloat();
		return 1;
	}
	return 0;
}

template <class T>
int omuPrimDictionary<T>::Get(cowListString& value, const T& key)const
{
	omuPrimTuple tuple;
	if (Get(tuple, key))
	{
		value = tuple.AsListString();
		return 1;
	}
	return 0;
}

template <class T>
int omuPrimDictionary<T>::Get(cowListDouble& value, const T& key)const
{
	omuPrimTuple tuple;
	if (Get(tuple, key))
	{
		value = tuple.AsListDouble();
		return 1;
	}
	return 0;
}

template <class T>
int omuPrimDictionary<T>::Get(cowMapString2Float& value, const T& key)const
{
	omuPrimTuple tuple;
	if (Get(tuple, key))
	{
		value = tuple.AsMapString2Float();
		return 1;
	}
	return 0;
}


template <class T>
const omuPrimitive& omuPrimDictionary<T>::Get(const T& key)const
{
	if (!IsMember(key))
		assert(0);

	return dict.ConstGet(key).ConstGet();
}

template <class T>
void omuPrimDictionary<T>::Put(int value, const  T& key)
{
	omuPrimNumber prim(value);
	omuPrimitiveCOW cow(prim);
	if (dict.IsMember(key))
		dict.Get(key) = cow;
	else
		dict.InsertUnlessMember(key, cow);
}

template <class T>
void omuPrimDictionary<T>::Put(bool value, const  T& key)
{
	omuPrimBoolean prim(value);
	omuPrimitiveCOW cow(prim);
	if (dict.IsMember(key))
		dict.Get(key) = cow;
	else
		dict.InsertUnlessMember(key, cow);
}

template <class T>
void omuPrimDictionary<T>::Put(uint value, const  T& key)
{
	omuPrimNumber prim(value);
	omuPrimitiveCOW cow(prim);
	if (dict.IsMember(key))
		dict.Get(key) = cow;
	else
		dict.InsertUnlessMember(key, cow);
}

template <class T>
void omuPrimDictionary<T>::Put(double value, const  T& key)
{
	omuPrimNumber prim(value);
	omuPrimitiveCOW cow(prim);
	if (dict.IsMember(key))
		dict.Get(key) = cow;
	else
		dict.InsertUnlessMember(key, cow);
}

template <class T>
void omuPrimDictionary<T>::Put(const char* value, const  T& key)
{
	omuPrimString prim(value);
	omuPrimitiveCOW cow(prim);

	if (dict.IsMember(key))
		dict.Get(key) = cow;
	else
		dict.InsertUnlessMember(key, cow);
}

template <class T>
void omuPrimDictionary<T>::Put(const QString& value, const T& key)
{
	omuPrimString prim(value);
	omuPrimitiveCOW cow(prim);

	if (dict.IsMember(key))
		dict.Get(key) = cow;
	else
		dict.InsertUnlessMember(key, cow);
}

template <class T>
void omuPrimDictionary<T>::Put(const omiComplex& value, const  T& key)
{
	omuPrimComplex prim(value);
	omuPrimitiveCOW cow(prim);
	if (dict.IsMember(key))
		dict.Get(key) = cow;
	else
		dict.InsertUnlessMember(key, cow);
}

template <class T>
void omuPrimDictionary<T>::Put(const omuPrimPath& value, const  T& key)
{
	omuPrimitiveCOW cow(value);

	if (dict.IsMember(key))
		dict.Get(key) = cow;
	else
		dict.InsertUnlessMember(key, cow);
}

template <class T>
void omuPrimDictionary<T>::Put(const omuPrimExpr& value, const  T& key)
{
	omuPrimitiveCOW cow(value);

	if (dict.IsMember(key))
		dict.Get(key) = cow;
	else
		dict.InsertUnlessMember(key, cow);
}

template <class T>
void omuPrimDictionary<T>::Put(const omuPrimTuple& value, const  T& key)
{
	if (dict.IsMember(key))
	{
		dict.Get(key) = value;
	}
	else
	{
		dict.InsertUnlessMember(key, value);
	}
}


template <class T>
void omuPrimDictionary<T>::Put(const omuPrimEnumBase& value, const  T& key)
{
	if (dict.IsMember(key))
	{
		dict.Get(key) = value;
	}
	else
	{
		dict.InsertUnlessMember(key, value);
	}
}

template <class T>
void omuPrimDictionary<T>::Put(const omuPrimNone& value, const  T& key)
{
	if (dict.IsMember(key))
	{
		dict.Get(key) = value;
	}
	else
	{
		dict.InsertUnlessMember(key, value);
	}
}


template <class T>
void omuPrimDictionary<T>::Put(const omuPrimIntDictionary& value, const  T& key)
{
	if (dict.IsMember(key))
	{
		dict.Get(key) = value;
	}
	else
	{
		dict.InsertUnlessMember(key, value);
	}
}

template <class T>
void omuPrimDictionary<T>::Put(const omuPrimStrDictionary& value, const  T& key)
{
	if (dict.IsMember(key))
	{
		dict.Get(key) = value;
	}
	else
	{
		dict.InsertUnlessMember(key, value);
	}
}

template <class T>
void omuPrimDictionary<T>::Put(const cowListString& value, const T& key)
{
	omuPrimTuple* tuple = new omuPrimTuple(value);
	if (dict.IsMember(key))
	{
		dict.Get(key) = tuple;
	}
	else
	{
		dict.InsertUnlessMember(key, tuple);
	}
}

template <class T>
void omuPrimDictionary<T>::Put(const omuPrimitive& value, const  T& key)
{
	omuPrimitiveCOW cow(value);

	if (dict.IsMember(key))
		dict.Get(key) = cow;
	else
		dict.InsertUnlessMember(key, cow);
}

template <class T>
QString omuPrimDictionary<T>::AsString(int depth) const
{
	QString result;
	result.append("{");

	cowBtreeIterator<T, omuPrimitiveCOW> iter(dict);
	iter.First();

	while (!iter.IsDone())
	{
		result.append(QString("\"%1\":%2").arg(iter.CurrentKey()).arg(iter.CurrentValue().ConstGet().AsString()));
		result.append(",");
		iter.Next();
	}

	result.append("}");

	return result;
}

template <class T>
QString omuPrimDictionary<T>::AsRepr() const
{
	// todo
	return "";
}

template <class T>
bool omuPrimDictionary<T>::operator==(const omuPrimitive& rhs) const
{
	if (!rhs.IsType(type))
		return false;

	// todo 

	return true;
}

template <class T>
omuPrimitive* omuPrimDictionary<T>::Copy() const
{
	omuPrimDictionary<T>* newDict = new omuPrimDictionary<T>(*this);
	return newDict;
}

template <class T>
omuPrimDictionary<T>::omuPrimDictionary(const clsReadVisitor& visitor)
	:	omuPrimDictionaryBase(CLS_READ_BASE(visitor)),
		dict(CLS_READ_OBJ(visitor, dict)),
		m_ClsUid(visitor.GetUid())

{

}

template <class T>
void omuPrimDictionary<T>::DBWrite(const clsWriteVisitor& visitor) const
{
	CLS_WRITE_CHECK(visitor);
	CLS_WRITE_BASE(visitor, omuPrimDictionaryBase);
	CLS_WRITE_OBJ(visitor, dict, dict);
}

#endif