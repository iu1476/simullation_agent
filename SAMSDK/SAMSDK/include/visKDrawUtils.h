/* -*- mode: c++ -*- */
#ifndef visKDrawUtils_h
#define visKDrawUtils_h

//
// SECTION: System includes
//

//
// Begin local includes
//

//
// SECTION: Forward declarations
//
class gdrRenderer;
class shpShape;

//
// SECTION: Class definition
//

class visKDrawUtils
{
public:
	static bool IsValidScalar(const float scalar);

	static float ComputeTextScale(const gdrRenderer& renderer);

	static bool InsigRange(const float maxValue, const float minValue);

	static void CheckForInterrupt();

	static bool ShowShape(bool showSurfaces, const shpShape* shape);

private:
	visKDrawUtils();
	~visKDrawUtils();

	// Hide these for now
	visKDrawUtils(const visKDrawUtils&);
	visKDrawUtils& operator=(const visKDrawUtils&);
	int operator==(const visKDrawUtils&) const;
	int operator!=(const visKDrawUtils&) const;
};

#endif // #ifndef visKDrawUtils_h