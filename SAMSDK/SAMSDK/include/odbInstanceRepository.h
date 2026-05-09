/* -*- mode: c++ -*- */
#ifndef odbInstanceRepository_h
#define odbInstanceRepository_h

// Begin local includes
#include <odbInstance.h>
#include <odbRepository.h>
#include <odbMeshList.h>
#include <odbTypes.h>
#include <cowCOW.h>

class ddbModel;
COWCOW_DECL(ddbModel);

class odbPart;

ODBNEWCONTAINER_DECL(QString, odbInstance, odbInstanceRepository);

class odbInstanceRepository : public odbInstanceRepositoryIMPL
{

public:
    odbInstanceRepository();
    odbInstanceRepository(const ddbModel& ddb);
    bool isMember(const QString& name) const { return odbInstanceRepositoryIMPL::isMember(name); }
    int size() const { return odbInstanceRepositoryIMPL::size(); }
    odbInstance& Instance(const QString& name,
        const odbPart& part,
        const odbSequenceSequenceFloat& transForm =
        odbSequenceSequenceFloat());

private:
    ddbModelCOW m_modelCOW;
    odbMeshList m_meshList;

public:
    const odbMeshList& meshList() const;
    odbMeshList& getMeshList();

};

COWCOW_DECL(odbInstanceRepository);

#endif // #ifndef odbInstanceRepository_h