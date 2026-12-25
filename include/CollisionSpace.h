// First stage of the collision test: bodies whose boxes overlap seen from above.
// File name: inferred (0x4aa7f0..0x4ab860 are neighbours and share these types).
#ifndef COLLISIONSPACE_H
#define COLLISIONSPACE_H

#include "LinkedList.h"
#include "Memory.h"
#include "VectorMath.h"
#include <stddef.h>

struct CollisionShape;
struct ContactPoint;
class RigidBody;

// name: inferred - box along the axes, 0x4b45e0 puts it around a turned box
struct CenterBox
{
	void SetTransformed(const Matrix &matrix, const Vector3 &center, const Vector3 &halfSize);	// 0x004b45e0
	bool Overlaps(const Matrix &matrix, const CenterBox &box, const Matrix &boxMatrix) const;	// 0x004b4740
	int Collide(const CenterBox &box, RigidBody *a, RigidBody *b, ContactPoint *contacts, int maxContacts) const;	// 0x004aea90

	Vector3 m_center;	// +0x00
	Vector3 m_halfSize;	// +0x0C
};

// name: inferred - whole number for a coordinate, expanded in 0x4aa870, 0x4aab90, 0x4aaeb0 and 0x4ab010
inline int ToFixed(float value)
{
	return (int)(value * 1024.0f);
}

// name: inferred - compares the number without its sign as an integer, expanded 15 times in 0x4b4740
inline bool IsBeyond(const float &limit, const float &distance)
{
	return (*(int *)&distance & 0x7FFFFFFF) > *(int *)&limit;
}

// name: inferred - part of an axis that a box covers
struct Interval
{
	// name: inferred - greater than 0 when there is room between the two
	int GetGap(const Interval &other) const { return abs(m_center - other.m_center) - other.m_halfSize - m_halfSize; }

	int m_center;	// +0x00
	int m_halfSize;	// +0x04
};

// name: inferred - a CenterBox in 1/1024 of a unit, 0x4ab250 and 0x4ab3f0 go through it with the number of the axis
struct FixedBox
{
	// name: inferred - expanded in 0x4aab90 and 0x4aa870, negative when the boxes overlap along the axes
	int TestAbove(const FixedBox &box) const
	{
		int gapZ = m_z.GetGap(box.m_z);
		int gapX = m_x.GetGap(box.m_x);
		return (gapZ - 1) & (gapX - 1);
	}
	int Test(const FixedBox &box) const { return m_z.GetGap(box.m_z) & m_y.GetGap(box.m_y) & m_x.GetGap(box.m_x); }

	Interval m_x;	// +0x00
	Interval m_y;	// +0x08
	Interval m_z;	// +0x10
};

// name: inferred - one end of the interval of a shape, in the sorted list of its axis
struct ShapeEnd
{
	enum
	{
		HIGH = 1		// name: inferred - bit of m_shape, 0x4aab90 sets it for the second and fourth end
	};

	int IsHigh() const { return m_shape & HIGH; }
	CollisionShape *GetShape() const { return (CollisionShape *)(m_shape & ~3); }

	int m_value;			// +0x0
	ShapeEnd *m_previous;	// +0x4
	ShapeEnd *m_next;		// +0x8
	unsigned int m_shape;	// +0xC, address of the shape and the bit
};

// name: inferred - entry in the list of a shape, sorted by the address of the other shape
struct ShapeLink
{
	CollisionShape *GetOther() const { return (CollisionShape *)(m_other & ~1); }

	unsigned int m_other;	// +0x0, address of the other shape, the lowest bit is the index of the link in the pair
	ShapeLink *m_next;		// +0x4
	ShapeLink *m_previous;	// +0x8
};

// name: inferred - two shapes that overlap
struct ShapePair
{
	// name: inferred - expanded in 0x4aada0, 0x4ab7a0 and 0x4ad880
	static ShapePair *FromLink(ShapeLink *link)
	{
		return (ShapePair *)((char *)(link - (link->m_other & 1)) - offsetof(ShapePair, m_links));
	}

	int m_isTested;			// +0x00, set by 0x4ad880
	ShapeLink m_links[2];	// +0x04
};

// name: inferred - what the space knows of a body, 0x4ab860 clears it
struct CollisionShape
{
	// name: inferred - expanded in 0x4aab90, 0x4ab250 and 0x4ab3f0, shapes of one group pass through each other
	int CanCollide(const CollisionShape *other) const
	{
		if (m_group && m_group == other->m_group)
			return 0;
		return (other->m_category & m_mask) | (other->m_mask & m_category);
	}

	// name: inferred - expanded in 0x4ab250 and 0x4ab3f0, the boxes overlap along one axis: 0 is x, 1 is z
	bool IsNear(const CollisionShape *other, int axis) const
	{
		const int *box = &m_box.m_x.m_center;
		const int *otherBox = &other->m_box.m_x.m_center;
		int i = axis * 4;
		return abs(box[i] - otherBox[i]) <= box[i + 1] + otherBox[i + 1];
	}

	// name: inferred - expanded in 0x4ab860, which clears m_body here and sets it right behind
	void Clear()
	{
		m_links = NULL;
		m_numLinks = 0;
		m_category = 0;
		m_mask = 0;
		m_group = 0;
		m_body = NULL;
	}

	ShapeEnd m_ends[4];		// +0x00, low and high end along x and along z
	FixedBox m_box;			// +0x40
	ShapeLink *m_links;		// +0x58
	int m_numLinks;			// +0x5C
	int m_category;			// +0x60
	int m_mask;				// +0x64, categories that it touches
	int m_group;			// +0x68, 0x4ad560 gives a car a new one
	RigidBody *m_body;		// +0x6C
};

// name: inferred - keeps the ends of all shapes sorted, 0x4aa860 gives the memory of its pool back
class CollisionSpace
{
public:
	CollisionSpace();
	~CollisionSpace();
	void SetMatrix(const Matrix &matrix);

	int IsOccupied(const CenterBox &box, const Matrix &matrix, int categories, int group);
	void AddBody(RigidBody *body);
	// name: inferred - expanded in 0x414580 and 0x415580 before the bodies of the driver are added, they are next to the car
	void SetStartShape(CollisionShape *shape)
	{
		m_startEnds[0] = &shape->m_ends[0];
		m_startEnds[1] = &shape->m_ends[2];
	}
	void MoveBody(RigidBody *body);
	void MoveBodies(LinkedList<RigidBody *> &bodies);
	void AddShape(CollisionShape *shape, const CenterBox &box);
	void MoveShape(CollisionShape *shape, const CenterBox &box);
	void RemoveShape(CollisionShape *shape);

private:
	ShapeEnd *FindEnd(ShapeEnd *start, int value, int axis);
	void InsertEnd(ShapeEnd *start, ShapeEnd *end, int axis);
	void RemoveEnd(ShapeEnd *end, int axis);
	void MoveLowEnd(ShapeEnd *end, int value, int axis);
	void MoveHighEnd(ShapeEnd *end, int value, int axis);
	void AddPair(CollisionShape *a, CollisionShape *b);
	void RemovePair(CollisionShape *a, CollisionShape *b);

public:
	Matrix m_matrix;			// +0x00
	ShapeEnd *m_firstEnds[2];	// +0x40
	ShapeEnd *m_startEnds[2];	// +0x48, where the search for the place of the next shape begins
	MemoryPool m_pool;			// +0x50, of ShapePair
};

#endif
