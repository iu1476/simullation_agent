/* -*- mode: c++ -*- */
#ifndef utiTranslationMap_h
#define utiTranslationMap_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: utiTranslationMap.h
//
// Description:
//
//  This file contains the definition of the utiTranslationMap class.
//  The purpose of this file is to map an id to a translated string to be used for lookup
//

//
// Forward Definitions
//

//
// Begin local includes
//
#include <cowMapUint2String.h>
#include <cowListUint.h>
#include <cowListString.h>
#include <cowMapUtils.h>

// 
// Forward declarations
//

//
// Class definition
//

class utiTranslationMap
{
public:
    const QString& LabelString(uint id)const { return tranLabelMap.ConstGet(id); }
    const QString& DefaultLabelString(uint id)const { return defLabelMap.ConstGet(id); }
    utiTranslationMap() {}
    void Insert(uint id, const QString& transString, const QString& defString)
    {
        tranLabelMap.Insert(id, transString); defLabelMap.Insert(id, defString); keys.Append(id);
    }

    uint LabelKey(const QString& transString) const;
    uint DefaultLabelKey(const QString& str) const;

    cowListUint Keys() { return keys; }
    cowListString LabelStrings() { return cowMapUtils<uint, QString>::cowValues(tranLabelMap); }

protected:
    cowMapUint2String tranLabelMap;
    cowMapUint2String defLabelMap;
    cowListUint keys;
};

#endif