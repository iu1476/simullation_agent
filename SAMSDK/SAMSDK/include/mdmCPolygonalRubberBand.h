/* -*- mode: c++ -*- */
#ifndef mdmCPolygonalRubberBand_h
#define mdmCPolygonalRubberBand_h


// Begin local includes

#include <mdmCRubberBandInfo.h>


// Class definition

class mdmCPolygonalRubberBand : public mdmCRubberBandInfo
{
public:

	// Constructor.
	mdmCPolygonalRubberBand() :
		m_points(), m_modifier(0),
		m_lastPointCommitted(false), m_committed(false) {}

	// Destructor.
	~mdmCPolygonalRubberBand();

	// Updates points on the rubber band using the given mouse information;
	// returns true if the mouse information is used in the process or false if
	// the mouse information is irrelevant.
	virtual bool Process(
		const mdmCMouseInfo& mouseInfo // Mouse information.
	);

	// Returns true if the rubber band is committed.
	virtual bool IsCommitted() const;

	// Returns the points of the rubber band.
	virtual g3dListPoint GetPoints() const;

	// Removes the last point of the rubber band.
	// Note: When the rubber band has more than two points, GetPoints() returns
	// points that form a closed loop by adding an extra point in the end
	// at the starting location. In that case, the last point really
	// refers to the point that is second to the last one.
	void RemoveLastPoint();

	// Removes all points of the rubber band;
	void RemoveAllPoints();

	// Returns the modifier state.
	virtual int GetModifier() const;

	// Returns a copy of the rubber band.
	virtual mdmCRubberBandInfo* Copy() const;

private:

	// Data members.
	g3dListPoint m_points; // 8 Points on the rubber band.
	int m_modifier; // 40, 10 Modifier for the rubber band.
	bool m_lastPointCommitted; // 44 true if the previous point has been committed to be a point on the final rubber band.
	bool m_committed; // 45 true if the rubber band is committed.
};


#endif // mdmCPolygonalRubberBand_h