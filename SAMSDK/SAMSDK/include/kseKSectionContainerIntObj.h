/* -*- mode: c++ -*- */
#ifndef kseKSectionContainerIntObj_h
#define kseKSectionContainerIntObj_h

// Includes

// Begin Local Includes

#include <kutEOContainerIntObj.h>
#include <kseCSectionContainer.h>

// Forward declarations 

// Class definition

basDICTIONARY_SHORTCUT_DECL(kseCSectionContainer, kseCSection, kseKSectionInSectionContainerShortcut);
KUTEO_CONTAINER_INT_OBJ_DECL(kseCSectionContainer, kseKSectionContainerBaseIntObj);

class kseKSectionContainerIntObj : public kseKSectionContainerBaseIntObj
{
public:
    kseKSectionContainerIntObj(const basShortcut<kseCSectionContainer>&);

    virtual int Remove(const QString& key);
    virtual omuPrimitive* ChangeKey(const QString& fromName,
        const QString& toName);
    virtual cowListString Keys() const;
    virtual omuPrimitive* Copy() const;

private:
    void UpdateDisplay() const;
};

#endif  // #ifdef kseKSectionContainerIntObj_h