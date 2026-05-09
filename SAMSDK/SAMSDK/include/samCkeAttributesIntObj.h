#ifndef SAMCkeAttributesIntObj_h
#define SAMCkeAttributesIntObj_h

#include <omuAtom.h>
#include <ptsKAttributeTable.h>

void SAMCkeAttributesIntObjInitialize(int& count);
void SAMCkeAttributesIntObjFinalize(int& count);


void SAMCkeKefK_initialize();
void SAMCkeKefK_finalize();

template <typename T>
void SAMCkeRegisterColorAttribute(const char* atomName)
{
	omuAtom::CreateAtom(atomName);
	ptsKAttributeTable::Instance().RegisterAttributeColor(new T());
}
#endif // !samCkeAttributesIntObj_h
