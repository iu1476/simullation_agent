/*   -*- mode: c++ -*-   */
#ifndef akwBuilderComponent_h
#define akwBuilderComponent_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: akwBuilderComponent.h
//
// Description:  Base class for builder components.  These components are held
//               and controlled by the primary builder class.
//

// Includes

// Begin local includes
#include <akwKeyword.h>
#include <cowArrayCOW.h>
#include <cowList.h>
#include <QString>

// Forward declarations
class akwModelInfo;
class akwModel;

// Class definition

class akwBuilderComponent
{
public:

    akwBuilderComponent(akwModelInfo& m);
    virtual ~akwBuilderComponent();

    virtual akwKeywordList ModelDefinition() const;
    virtual akwKeywordList PartDefinition(const QString&) const;
    virtual akwKeywordList InstanceDefinition(const QString&) const;
    virtual akwKeywordList AssemblyDefinition() const;
    virtual akwKeywordList StepDefinition(const QString& stepName, const QString& loadCase) const;
    akwKeywordList StepDefinition(const QString& stepName) const { return StepDefinition(stepName, QString()); }

    virtual void Build() = 0;
    virtual akwBuilderComponent* Copy() const = 0;

protected:

    void AddModelDefinition(const akwKeyword&);
    void AddPartDefinition(const QString& part, const akwKeyword&);
    void AddInstanceDefinition(const QString& inst, const akwKeyword&);
    void AddAssemblyDefinition(const akwKeyword&);
    void AddStepDefinition(const QString& step, const akwKeyword&);
    void AddStepDefinition(const QString& step, const akwKeyword&, const QString& loadCase);

    const akwModel& model;
    akwModelInfo& modelInfo;

private:

    akwKeywordList    modelDefinition;
    akwKeywordListMap partDefinition;
    akwKeywordListMap instanceDefinition;
    akwKeywordList assemblyDefinition;
    akwKeywordListMapMap stepDefinition;

};

// Macros
COWARRAYCOW2_DECL(akwBuilderComponent, cowVirtual);
COWLIST_ITER_DECL(akwBuilderComponentCOW, akwBuilderCompList);

#endif /* akwBuilderComponent_h */