/*   -*- mode: c++ -*-   */
#ifndef visCFieldReportEnums_h
#define visCFieldReportEnums_h

enum visCSortEnum
{
   visC_Ascending = 0,
   visC_Descending    
};

enum visCAlignEnum 
{
   visC_Center = 0,
   visC_XTitle,
   visC_YTitle,
   visC_XLabel,
   visC_YLabel
};


enum visCColumnLayoutEnum
{
   visC_SingleTable = 0,
   visC_SeparateTables
};

enum visCReportFormatEnum
{
  visC_NORMAL_ANNOTATED,
  visC_COMMA_SEPARATED_VALUES
};

enum visCReportCsysEnum
{
  visC_REPORT_GLOBAL,
  visC_REPORT_LOCAL
};

enum visCPageWidthEnum
{
   visC_NoLimit = 0,
   visC_Specify
};


#endif /* visC_FieldReportEnums_h */

