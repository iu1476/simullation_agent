/* -*- mode: c++ -*- */
#ifndef dgpKDisplayGroupInstanceCat_h
#define dgpKDisplayGroupInstanceCat_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <dgbKDisplayGroupInstanceCat.h>
#include <omuPrimType.h>

//
// SECTION: Forward Declarations
//
class dgpKScene;
class dgpKDisplayGroupInstance;
class dgbKDisplayGroup;

//
// SECTION: Class definition
//

class dgpKDisplayGroupInstanceCat : public dgbKDisplayGroupInstanceCat
{
public:
    dgpKDisplayGroupInstanceCat(dgpKScene*, omuObjectToDisplayTypeEnm);
    ~dgpKDisplayGroupInstanceCat();

    //
    // Get a display group by index
    //
    const dgpKDisplayGroupInstance* Retrieve(int id) const
    {
        return (const dgpKDisplayGroupInstance*)(dgbKDisplayGroupInstanceCat::Retrieve(id));
    }

    const dgpKDisplayGroupInstance* Retrieve(const QString& name) const
    {
        return (const dgpKDisplayGroupInstance*)(dgbKDisplayGroupInstanceCat::Retrieve(name));
    }

    dgpKDisplayGroupInstance* GetInstance(int id)
    {
        return (dgpKDisplayGroupInstance*)(dgbKDisplayGroupInstanceCat::GetInstance(id));
    }

    // Create Display Group.
    int Create(dgbKDisplayGroup* displayGroup);

    double GetTimeStamp() const;
    void Unload();

    virtual bool IsCompatible(expDgTypeEnm) const;
    virtual void ClearAll();

    virtual dgbKDisplayGroup* InitializeDG();

protected:
    void DGChanged();
    void DGDeleted(int id);

    QString ObserverName();

private:
    dgpKScene* scene; // 104, 13
    omuObjectToDisplayTypeEnm displayType; // 112, 28
};

#endif  // #ifdef dgpKDisplayGroupInstanceCat_h