#ifndef mdlExtensionSubject_T
#define mdlExtensionSubject_T

#include <mdlExtensionSubject.h>

#include <clsClassRegistrar.h>
#include <clsTypeAdapter.h>
#include <clsWriteVisitor.h>
#include <clsReadVisitor.h>

template <class T, class Table>
Table* mdlExtensionSubject<T, Table>::registrationTable = 0;

template <class T, class Table>
void mdlExtensionSubject<T, Table>::RegisterExtension(const QString& name, const mdlExtension& extension)
{
	registrationTable->Insert(name, extension);
}


template <class T, class Table>
void mdlExtensionSubject<T, Table>::UnRegisterExtension(const QString& name)
{
	registrationTable->Remove(name);
}

template <class T, class Table>
const mdlExtension& mdlExtensionSubject<T, Table>::ConstGetExtension(const QString& name) const
{
	return instanceTable.ConstGet(name, *registrationTable);
}

template <class T, class Table>
mdlExtension& mdlExtensionSubject<T, Table>::GetExtension(const QString& name)
{
	return instanceTable.Get(name, *registrationTable);
}

template <class T, class Table>
cowListString mdlExtensionSubject<T, Table>::RegisteredExtensionList()
{
	return registrationTable->Keys();
}

template <class T, class Table>
void mdlExtensionSubject<T, Table>::Initialize()
{
	if (!registrationTable)
	{
		registrationTable = new Table();
	}
}

template <class T, class Table>
void mdlExtensionSubject<T, Table>::Finalize()
{
	if (registrationTable)
	{
		delete registrationTable;
		registrationTable = 0;
	}
}

template <class T, class Table>
mdlExtensionSubject<T, Table>::mdlExtensionSubject(const clsReadVisitor& rv)
	: instanceTable(CLS_READ_OBJ(rv, instanceTable))
{

}

template <class T, class Table>
void mdlExtensionSubject<T, Table>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	CLS_WRITE_OBJ(wv, instanceTable, instanceTable);
}

template <class T, class Table>
void mdlExtensionSubject<T, Table>::InitializeMetadata(clsClassRegistrar& clsRegister)
{
	clsClassMetadata* md = new clsTypeAdapter< mdlExtensionSubject<T, Table> >(mdlExtensionSubject<T, Table>::DBClassName(), 874, typNONE);
	clsRegister.AddClassMD(md)
		.CLS_ATTR_OBJ(instanceTable, Table);
}

#endif