/* -*- mode: c++ -*- */
#ifndef annKAnnotationRefContainer_h
#define annKAnnotationRefContainer_h

// Begin local includes
#include <annKAnnotationRef.h>
#include <mdlExtension.h>
#include <cowList.h>

// Forward declarations

class annKAnnotationRefContainerIT;

///////////////////////////////////////////////////////////////
// This class is a container of annotation images.
// Lists of annotation images are used to specify what should be
// drawn in viewports and in what order.

class annKAnnotationRefContainer
    : public mdlExtension
{
    friend class annKAnnotationRefContainerIT;
public:

    annKAnnotationRefContainer();

    virtual mdlExtension* Copy() const;

    int Size() const;
    bool IsEmpty() const { return Size() == 0; }

    annKAnnotationRef& Get(int i);
    const annKAnnotationRef& ConstGet(int i) const;

    void Insert(int i, const annKAnnotationRef& ann);
    void Remove(int i);

    bool IsMember(const annKAnnotationRef& ann) const;
    int Position(const annKAnnotationRef& ann) const;

    bool HasReference(const QString& container, unsigned id) const;
    void RemoveReference(const QString& container, unsigned id);

private:
    annKListAnnotationRef m_list;
};


class annKAnnotationRefContainerIT
    : public annKListAnnotationRefIT
{
public:
    annKAnnotationRefContainerIT(const annKAnnotationRefContainer& cont)
        : annKListAnnotationRefIT(cont.m_list)
    {

    }
};

#endif