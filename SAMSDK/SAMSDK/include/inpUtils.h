/*   -*- mode: c++ -*-   */
#ifndef inpUtils_h
#define inpUtils_h
// Includes

// Begin local includes

#include <inpData.h>
#include <inpMOmiSet.h>
#include <cowListString.h>
#include <cowListInt.h>

// Forwards
class inpKeyword;

// Class definition

struct inpIntListListStringPair
{
	cowListInt ids;
	cowListString messages;
};

struct inpUtils
{
	static cowListString SplitScopedSet(const QString& setName);
	static bool IsScopedSetName(const cowListString& setPath);
	static bool IsScopedSetId(const cowListString& setPath);
	static bool IsSetName(const QString& setName);
	static bool IsId(const QString& setName);
	static QString MessageInKeyword(const inpKeyword& keyword,
		const QString& body);
	static QString MessageInKeyword(const inpKeyword& keyword,
		const QString& body,
		const cowListInt& badItems);
	static QString MessageInKeyword(const inpKeyword& keyword,
		const QString& body,
		const cowListString& items);
	static QString MessageWithItems(const QString& title,
		const cowListString& badItems);
	static QString MessageWithItems(const QString& title,
		const cowListInt& badItems);
	static QString FormTitleForMessage(const inpKeyword& keyword);
	static cowListString GenerateScopedIds(
		const inpDataArray& data,
		const QString& keywordName,
		cowListString& errors);
	static inpMOmiSet GenerateSetIds(
		const inpDataArray& data,
		const QString& keywordName,
		cowListString& errors);
	static inpMOmiSet GenerateSetRow(
		const cowListInt& row,
		const QString& keywordName,
		cowListString& errors);
	static cowListString GenerateUnsortedScopedIds(
		const inpDataArray& data,
		const QString& keywordName,
		cowListString& errors);
	static cowListInt GenerateUnsortedSetIds(
		const inpDataArray& data,
		const QString& keywordName,
		cowListString& errors);
	static cowListInt GenerateUnsortedSetRow(
		const cowListInt& row,
		const QString& keywordName,
		cowListString& errors);
	static bool IsAnalyticalSurfaceType(const QString&);
	static QString CreateFlattenedName(
		const QString&,
		const QString&);
	static QString CreateFlattenedName(
		const QString&,
		const QString&,
		const QString&);
	static QString RemovePeriod(const QString& data);
	static bool HasNameUnquotedPeriod(const QString& name);
	static QString RemoveUnquotedPeriod(const QString& name);
	static QString ReplaceUnquotedPeriodWithUnderscore(const QString& name);
	static QString TakeOutSpacesOutsideQuoted(const char*);
	static QString TakeOutSpacesAndUpperOutsideQuoted(const char*);
};

#endif /* inp_Utils_h */