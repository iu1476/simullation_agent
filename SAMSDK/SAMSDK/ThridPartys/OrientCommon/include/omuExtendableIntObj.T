#ifndef omuExtendableIntObj_T
#define omuExtendableIntObj_T

#include <omuExtendableIntObj.h>

template <class InterfaceObj>
omuExtendableIntObj<InterfaceObj>::omuExtendableIntObj()
	: omuInterfaceObj()
{
	omuInterfaceObj::DescribeType(name, (const omuInterfaceObj::methodTable* const)methods, (const omuInterfaceObj::memberTable* const)members);
}

template <class InterfaceObj>
omuExtendableIntObj<InterfaceObj>::omuExtendableIntObj(const omuShortcut& sc)
	: omuInterfaceObj(sc)
{
	omuInterfaceObj::DescribeType(name, (const omuInterfaceObj::methodTable* const)methods, (const omuInterfaceObj::memberTable* const)members);
}

template <class InterfaceObj>
const char* omuExtendableIntObj<InterfaceObj>::TypeName()
{
	return name;
}

template <class InterfaceObj>
bool omuExtendableIntObj<InterfaceObj>::IsMethod(const char* methodName) const
{
	if (omuInterfaceObj::IsMethod(methodName))
		return true;

	omuListInterfaceObjIT iter = RegistryIterator();
	iter.First();
	while (!iter.IsDone())
	{
		if (iter.CurrentItem()->IsMethod(methodName))
			return true;
		iter.Next();
	}

	return false;
}

template <class InterfaceObj>
omuPrimitive* omuExtendableIntObj<InterfaceObj>::CallMethod(const char* path, const char* methodName, omuArguments& args) const
{
	if (omuInterfaceObj::IsMethod(methodName))
		return omuInterfaceObj::CallMethod(path, methodName, args);

	omuListInterfaceObjIT iter = RegistryIterator();
	iter.First();
	while (!iter.IsDone())
	{
		if (iter.CurrentItem()->IsMethod(methodName))
		{
			PushState(const_cast<omuInterfaceObj*>(iter.CurrentItem()));
			return iter.CurrentItem()->CallMethod(path, methodName, args);
		}

		iter.Next();
	}
	return 0;
}

template <class InterfaceObj>
omuPrimitive* omuExtendableIntObj<InterfaceObj>::GetMember(const char* memberName) const
{
	omuPrimitive* result = omuInterfaceObj::GetMember(memberName);
	if (!result)
	{
		omuListInterfaceObjIT iter = RegistryIterator();
		iter.First();
		while (!iter.IsDone())
		{
			PushState(const_cast<omuInterfaceObj*>(iter.CurrentItem()));
			result = iter.CurrentItem()->GetMember(memberName);
			if (result)
				break;

			iter.Next();
		}
	}
	return result;
}

template <class InterfaceObj>
omuPrimitive* omuExtendableIntObj<InterfaceObj>::SetMember(const char* memberName, omuArguments& args) const
{
	omuPrimitive* result = omuInterfaceObj::SetMember(memberName, args);
	if (!result)
	{
		omuListInterfaceObjIT iter = RegistryIterator();
		iter.First();
		while (!iter.IsDone())
		{
			result = iter.CurrentItem()->SetMember(memberName, args);
			if (result)
				return result;

			iter.Next();
		}
	}
	return result;
}

template <class InterfaceObj>
void omuExtendableIntObj<InterfaceObj>::DeleteMember(const QString& memberName) const
{
	// todo
}

template <class InterfaceObj>
omuPrimitive* omuExtendableIntObj<InterfaceObj>::Copy() const
{
	omuExtendableIntObj<InterfaceObj>* primitive = new omuExtendableIntObj<InterfaceObj>(*this);
	return primitive;
}

template <class InterfaceObj>
cowListString omuExtendableIntObj<InterfaceObj>::MemberList() const
{
	cowListString members = omuInterfaceObj::MemberList();

	omuListInterfaceObjIT iter = RegistryIterator();
	iter.First();
	while (!iter.IsDone())
	{
		members.Concatenate(iter.CurrentItem()->MemberList());
		iter.Next();
	}
	return members;
}

template <class InterfaceObj>
cowListString omuExtendableIntObj<InterfaceObj>::MethodList() const
{
	cowListString methods = omuInterfaceObj::MethodList();

	omuListInterfaceObjIT iter = RegistryIterator();
	iter.First();
	while (!iter.IsDone())
	{
		const omuInterfaceObjP& objPtr = iter.CurrentItem();
		PushState(const_cast<omuInterfaceObj*>(objPtr));
		methods.Concatenate(objPtr->MethodList());
		iter.Next();
	}
	return methods;
}

template <class InterfaceObj>
void omuExtendableIntObj<InterfaceObj>::RegisterFragment(const omuFragment<InterfaceObj>* newFragement)
{
	omuExtendableIntObj<InterfaceObj>::Registry::Instance().list.Prepend((const omuInterfaceObj*)newFragement);
}

// allow fragments to modify command path for queries
template <class InterfaceObj>
QString omuExtendableIntObj<InterfaceObj>::CommandPath(const QString& path, const QString& method, omuArguments& args) const
{
	QByteArray arr = method.toUtf8();

	if (omuInterfaceObj::IsMethod(arr.constData()))
		return omuInterfaceObj::CommandPath(path, method, args);

	omuListInterfaceObjIT iter = RegistryIterator();
	iter.First();
	while (!iter.IsDone())
	{
		if (iter.CurrentItem()->IsMethod(arr.constData()))
			return iter.CurrentItem()->CommandPath(path, method, args);
		iter.Next();
	}
	return "";
}

template <class InterfaceObj>
omuListInterfaceObjIT omuExtendableIntObj<InterfaceObj>::RegistryIterator() const
{
	omuListInterfaceObjIT iterator(omuExtendableIntObj<InterfaceObj>::Registry::Instance().list);
	return iterator;
}

// Should the given method be journaled?
template <class InterfaceObj>
bool omuExtendableIntObj<InterfaceObj>::ShouldJournal(const QString& method) const
{
	if (omuInterfaceObj::ShouldJournal(method))
	{
		QByteArray arr = method.toUtf8();

		if (omuInterfaceObj::IsMethod(arr.constData()))
		{
			return true;
		}
		else
		{
			omuListInterfaceObjIT iter = RegistryIterator();
			iter.First();
			while (!iter.IsDone())
			{
				if (iter.CurrentItem()->ShouldJournal(method) && iter.CurrentItem()->IsMethod(arr.constData()))
					return true;

				iter.Next();
			}
		}
	}
	return false;
}

template <class InterfaceObj>
inline omuPrimitive* omuExtendableIntObj<InterfaceObj>::FallThru(const char*) const
{
	return 0;
}
#endif
