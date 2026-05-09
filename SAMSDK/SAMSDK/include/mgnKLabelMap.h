/*   -*- mode: c++ -*-   */
#ifndef mgnKLabelMap_h
#define mgnKLabelMap_h

// This class is used to retrieve strings for i18n.
// The default (English) strings are defined in the .C file, together with
// a resource name and identifier tag.

// Includes

// Begin local includes
#include <QString>

enum mgnKErrorEnum
{
    mgnK_RR_NO_ERROR = 500,
    mgnK_REMESHING_RULE_REGION_INVALID,
    mgnK_RR_ERROR_NO_PARTS_IN_ASSY,
    mgnK_NO_RR_IN_PART_CONTEXT,
    mgnK_RR_ERROR_UNSPECIFIED,
    mgnK_RR_NO_MIXED_SHELLS_SOLIDS,
    mgnK_RR_NO_BEAMS_ALLOWED,
    mgnK_RR_INVALID_MESH_TECH,
    mgnK_RR_ASSY_HAS_ORPHAN,
    mgnK_RR_LAST_ERROR
};


class mgnKLabelMap
{
public:
    static QString LabelString(const QString& id);
    static QString LabelString(mgnKErrorEnum id);
};

#endif  // mgnKLabelMap_h