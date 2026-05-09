/*   -*- mode: c++ -*-   */
#ifndef prbCEnums_h
#define prbCEnums_h

// Begin local includes

enum prbC_ProbeEntityEnm {
    prbC_NODE,
    prbC_ELEMENT
};

enum prbC_ClearRowsEnm {
    prbC_ALL,
    prbC_UNDEFINED
};

enum prbC_SortEnm
{
   prbC_Ascending,
   prbC_Descending    
};

enum prbC_FormatEnm
{
   prbC_Automatic,
   prbC_Decimal,
   prbC_Exponential,
   prbC_Engineering,
   prbC_Scientific
};

enum prbC_PageWidthEnm
{
   prbC_NoLimit,
   prbC_Specify
};

#endif // #ifdef prbCEnums_h
