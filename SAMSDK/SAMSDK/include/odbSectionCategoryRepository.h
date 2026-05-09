/* -*- mode: c++ -*- */
#ifndef odbSectionCategoryRepository_h
#define odbSectionCategoryRepository_h

// Begin local includes
#include <odbTypes.h>
#include <odbSectionCategory.h>
#include <odbRepository.h>
#include <cowCOW.h>

ODBNEWCONTAINER_DECL(QString, odbSectionCategory, odbSectionCategoryRepository);

class odbSectionCategoryRepository : public odbSectionCategoryRepositoryIMPL
{

public:
    odbSectionCategoryRepository();
    odbSectionCategory& SectionCategory(
        const QString& name,
        const QString& description
    );

};

COWCOW_DECL(odbSectionCategoryRepository);

#endif // #ifndef odbSectionCategoryRepository_h