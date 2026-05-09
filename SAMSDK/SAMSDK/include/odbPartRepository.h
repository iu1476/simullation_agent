/* -*- mode: c++ -*- */
#ifndef odbPartRepository_h
#define odbPartRepository_h

// Begin local includes
#include <odbPart.h>
#include <odbRepository.h>
#include <cowCOW.h>

class ddbModel;
COWCOW_DECL(ddbModel);


ODBNEWCONTAINER_DECL(QString, odbPart, odbPartRepository);

class odbPartRepository : public odbPartRepositoryIMPL
{

public:
    odbPartRepository();
    odbPartRepository(const ddbModel& ddb);

    odbPart& Part(
        const QString& name,
        odbEnum::odbDimensionEnum space,
        odbEnum::odbPartTypeEnum type
    );
private:
    ddbModelCOW m_modelCOW; // 816
};

COWCOW_DECL(odbPartRepository);

typedef odbPartRepository odbDiscretePartRepository; // for backward compatibility

#endif // #ifndef odbPartRepository_h