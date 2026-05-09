#ifndef omuPrimEnum_T
#define omuPrimEnum_T

#include <omuPrimEnum.h>
#include <omuPrimVisitor.h>
#include <omuPrimNumber.h>

template <class Enum, int Inst>
omuPrimEnum<Enum, Inst>::omuPrimEnum(Enum val)
	: omuPrimEnumBase()
{
	int i = 0;
	while (table[i].name)
	{
		if (Enum(table[i].value) == val)
		{
			value = val;
			stringValue = table[i].name;
			break;
		}
		++i;
	}
}

template <class Enum, int Inst>
omuPrimEnum<Enum, Inst>::omuPrimEnum(const omuPrimEnumBase& val)
	: omuPrimEnumBase()
{
	SetValue(val.GetString());
}

template <class Enum, int Inst>
omuPrimEnum<Enum, Inst>::omuPrimEnum(const char* str)
	: omuPrimEnumBase()
{
	SetValue(str);
}

template <class Enum, int Inst>
omuPrimEnum<Enum, Inst>::omuPrimEnum(const QString& str)
	: omuPrimEnumBase()
{
	SetValue(str);
}

template <class Enum, int Inst>
omuPrimEnum<Enum, Inst>::omuPrimEnum(const clsReadVisitor& rv)
	: omuPrimEnumBase(rv)
{
	SetValue(stringValue);
}

template <class Enum, int Inst>
omuPrimEnum<Enum, Inst>::~omuPrimEnum()
{
	// todo
}


template <class Enum, int Inst>
bool omuPrimEnum<Enum, Inst>::SetValue(const QString& name)
{
	int i = 0;
	while (true)
	{
		if (table[i].name)
		{
			if (QString::compare(table[i].name, name) == 0)
				break;
		}
		else
			return false;
		++i;
	}
	stringValue = table[i].name;
	value = Enum(table[i].value);
	return true;
}

template <class Enum, int Inst>
bool omuPrimEnum<Enum, Inst>::SetValue(const char* name)
{
	int i = 0;
	while (true)
	{
		if (table[i].name)
		{
			if (strcmp(table[i].name, name) == 0)
				break;
		}
		else
			return false;
		++i;
	}
	stringValue = table[i].name;
	value = Enum(table[i].value);
	return true;
}

template <class Enum, int Inst>
bool omuPrimEnum<Enum, Inst>::SetValue(Enum val)
{
	int i = 0;

	while (Enum(table[i].value) != val)
	{
		if (!table[i].name)
			return false;
		++i;
	}

	stringValue = table[i].name;
	value = val;

	return true;
}

template <class Enum, int Inst>
bool omuPrimEnum<Enum, Inst>::operator==(const omuPrimitive& p) const
{
	return omuPrimEnumBase::operator==(p);
}

template <class Enum, int Inst>
omuPrimitive* omuPrimEnum<Enum, Inst>::Copy() const
{
	omuPrimEnum<Enum, Inst>* result = new omuPrimEnum<Enum, Inst>(*this);
	return result;
}

template <class Enum, int Inst>
cowMapString2Uint omuPrimEnum<Enum, Inst>::PermissibleValues() const
{
	cowMapString2Uint a;

	const omuPrimEnumBase::PrimEnumTableEl* tableItem = &(table[0]);
	while (tableItem->name)
	{
		a.Insert(tableItem->name, tableItem->value);
		++tableItem;
	}
	return a;
}

template <class Enum, int Inst>
const char* omuPrimEnum<Enum, Inst>::Name(int index)
{
	return table[index].name;
}

template <class Enum, int Inst>
Enum omuPrimEnum<Enum, Inst>::Value(int index)
{
	return Enum(table[index].value);
}

#endif