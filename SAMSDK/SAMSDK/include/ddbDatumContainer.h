/* -*- mode: c++ -*- */
#ifndef ddbDatumContainer_h
#define ddbDatumContainer_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddbDatumContainer.h
//
// Description:  Datum Container object on ddb
//
// Includes

// Begin local includes

#include <ddbDatum.h>
#include <odiKDatumContainerShortcut.h>

// Forward declarations
class ddbDatumContainerIT;

// Class definition

class ddbDatumContainer
{
public:

    ddbDatumContainer(const odiKDatumContainerShortcut& sc);
    ddbDatum operator[](const QString&) const;
    ddbDatum get(const QString&) const;
    void insert(const QString&, const ddbDatum&);
    void remove(const QString&);
    int size() const;
    bool isEmpty() const;
    bool isMember(const QString&) const;

    ddbDatumContainerIT createIterator() const;

    odiKDatumContainerShortcut Shortcut() const { return shortcut; }

private:
    odiKDatumContainerShortcut shortcut;
};

class ddbDatumContainerIT
{
public:
    ddbDatumContainerIT(const dtuDatumContainer& datumCont,
        const odiKDatumContainerShortcut& shortcut);

    void first();
    void next();
    bool isDone();

    const QString& currentKey() const;
    ddbDatum currentValue() const;

private:
    dtuDatumContainerIT iter;
    odiKDatumContainerShortcut shortcut;
};

#endif // ddbDatumConatiner_h