// File name: inferred, see CollisionSpace.h.
#include "CollisionSpace.h"
#include "VectorTools.h"
#include "DynamicObject.h"
#include <malloc.h>

// FUNCTION: FLATOUT 0x004aa7f0
// name: inferred - constructor, 0x4ad3a0 calls it first
CollisionSpace::CollisionSpace() : m_pool(sizeof(ShapePair), 2048, POOL_SAME)
{
	m_firstEnds[0] = NULL;
	m_firstEnds[1] = NULL;
	m_startEnds[0] = NULL;
	m_startEnds[1] = NULL;
	m_matrix.SetIdentity();
}

// FUNCTION: FLATOUT 0x004aa860
// name: inferred - destructor, 0x4ad4f0 calls it last
CollisionSpace::~CollisionSpace()
{
	m_pool.FreeBlocks();
}

// FOLDED: FLATOUT 0x00413f80 ?SetMatrix@CollisionSpace@@QAEXABUMatrix@@@Z
// name: inferred - the place of the track in the world, 0x44ad00 and 0x465320 call the copy of Matrix::operator= for it
void CollisionSpace::SetMatrix(const Matrix &matrix)
{
	m_matrix = matrix;
}

// FUNCTION: FLATOUT 0x004aa870
// name: inferred - tells whether a body of the categories is where the box is
int CollisionSpace::IsOccupied(const CenterBox &box, const Matrix &matrix, int categories, int group)
{
	Matrix product;
	product.SetProduct(matrix, m_matrix);
	CenterBox bounds;
	bounds.SetTransformed(product, box.m_center, box.m_halfSize);
	FixedBox fixed;
	fixed.m_x.m_center = ToFixed(bounds.m_center.x);
	fixed.m_y.m_center = ToFixed(bounds.m_center.y);
	fixed.m_z.m_center = ToFixed(bounds.m_center.z);
	fixed.m_x.m_halfSize = ToFixed(bounds.m_halfSize.x);
	fixed.m_y.m_halfSize = ToFixed(bounds.m_halfSize.y);
	fixed.m_z.m_halfSize = ToFixed(bounds.m_halfSize.z);
	int lowX = fixed.m_x.m_center - fixed.m_x.m_halfSize;
	int lowZ = fixed.m_z.m_center - fixed.m_z.m_halfSize;
	ShapeEnd *end = FindEnd(m_startEnds[0], lowX, 0);
	int last = fixed.m_x.m_center + fixed.m_x.m_halfSize + 8192;
	for (; end && end->m_value <= last; end = end->m_next)
	{
		const CollisionShape *shape = end->GetShape();
		if ((fixed.Test(shape->m_box) & 0x80000000) && (shape->m_category & categories) && (!group || group != shape->m_group))
		{
			RigidBody *body = shape->m_body;
			if (body && body->m_box.Overlaps(body->m_matrix, box, matrix))
				return 1;
		}
	}
	end = FindEnd(m_startEnds[1], lowZ, 1);
	last = fixed.m_z.m_center + fixed.m_z.m_halfSize + 8192;
	for (; end && end->m_value <= last; end = end->m_next)
	{
		const CollisionShape *shape = end->GetShape();
		if ((fixed.Test(shape->m_box) & 0x80000000) && (shape->m_category & categories) && (!group || group != shape->m_group))
		{
			RigidBody *body = shape->m_body;
			if (body && body->m_box.Overlaps(body->m_matrix, box, matrix))
				return 1;
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004aaae0
// name: inferred - end next to the value, the search begins at the given end or at the first one
ShapeEnd *CollisionSpace::FindEnd(ShapeEnd *start, int value, int axis)
{
	if (!m_firstEnds[axis])
		return NULL;
	if (!start)
		start = m_firstEnds[axis];
	if (start->m_value <= value)
	{
		while (start->m_next && start->m_value < value)
			start = start->m_next;
	}
	else
	{
		while (start->m_previous && start->m_value > value)
			start = start->m_previous;
	}
	return start;
}

// FUNCTION: FLATOUT 0x004aab40
// name: inferred - computes the box of the body and adds its shape, 0x4ad590 calls it
void CollisionSpace::AddBody(RigidBody *body)
{
	Matrix matrix;
	matrix.SetProduct(body->m_matrix, m_matrix);
	CenterBox box;
	box.SetTransformed(matrix, body->m_box.m_center, body->m_box.m_halfSize);
	AddShape(&body->m_shape, box);
}

// FUNCTION: FLATOUT 0x004aab90
// name: inferred - puts the four ends into the lists and makes pairs with all shapes that overlap
void CollisionSpace::AddShape(CollisionShape *shape, const CenterBox &box)
{
	shape->m_box.m_x.m_center = ToFixed(box.m_center.x);
	shape->m_box.m_y.m_center = ToFixed(box.m_center.y);
	shape->m_box.m_z.m_center = ToFixed(box.m_center.z);
	shape->m_box.m_x.m_halfSize = ToFixed(box.m_halfSize.x);
	shape->m_box.m_y.m_halfSize = ToFixed(box.m_halfSize.y);
	shape->m_box.m_z.m_halfSize = ToFixed(box.m_halfSize.z);
	shape->m_ends[0].m_value = shape->m_box.m_x.m_center - shape->m_box.m_x.m_halfSize;
	shape->m_ends[0].m_shape = (unsigned int)shape;
	shape->m_ends[1].m_value = shape->m_box.m_x.m_center + shape->m_box.m_x.m_halfSize;
	shape->m_ends[1].m_shape = (unsigned int)shape | ShapeEnd::HIGH;
	shape->m_ends[2].m_value = shape->m_box.m_z.m_center - shape->m_box.m_z.m_halfSize;
	shape->m_ends[2].m_shape = (unsigned int)shape;
	shape->m_ends[3].m_value = shape->m_box.m_z.m_center + shape->m_box.m_z.m_halfSize;
	shape->m_ends[3].m_shape = (unsigned int)shape | ShapeEnd::HIGH;
	InsertEnd(m_startEnds[0], &shape->m_ends[0], 0);
	InsertEnd(&shape->m_ends[0], &shape->m_ends[1], 0);
	InsertEnd(m_startEnds[1], &shape->m_ends[2], 1);
	InsertEnd(&shape->m_ends[2], &shape->m_ends[3], 1);
	int last = shape->m_ends[1].m_value + 8192;
	m_startEnds[0] = &shape->m_ends[0];
	m_startEnds[1] = &shape->m_ends[2];
	ShapeEnd *end;
	for (end = shape->m_ends[0].m_next; end && end->m_value <= last; end = end->m_next)
	{
		if (end != &shape->m_ends[1])
		{
			CollisionShape *other = end->GetShape();
			if ((shape->m_box.TestAbove(other->m_box) & 0x80000000) && shape->CanCollide(other))
				AddPair(shape, other);
		}
	}
	last = shape->m_ends[3].m_value + 8192;
	for (end = shape->m_ends[2].m_next; end && end->m_value <= last; end = end->m_next)
	{
		if (end != &shape->m_ends[3])
		{
			CollisionShape *other = end->GetShape();
			if ((shape->m_box.TestAbove(other->m_box) & 0x80000000) && shape->CanCollide(other))
				AddPair(shape, other);
		}
	}
}

// FUNCTION: FLATOUT 0x004aada0
// name: inferred - takes the ends out of the lists and gives all pairs of the shape back
void CollisionSpace::RemoveShape(CollisionShape *shape)
{
	m_startEnds[0] = NULL;
	m_startEnds[1] = NULL;
	RemoveEnd(&shape->m_ends[0], 0);
	RemoveEnd(&shape->m_ends[1], 0);
	RemoveEnd(&shape->m_ends[2], 1);
	RemoveEnd(&shape->m_ends[3], 1);
	for (ShapeLink *link = shape->m_links; link; link = link->m_next)
	{
		ShapePair *pair = ShapePair::FromLink(link);
		CollisionShape *other = link->GetOther();
		ShapeLink *otherLink = &pair->m_links[0];
		if (link == otherLink)
			otherLink = &pair->m_links[1];
		if (otherLink->m_next)
			otherLink->m_next->m_previous = otherLink->m_previous;
		if (otherLink->m_previous)
			otherLink->m_previous->m_next = otherLink->m_next;
		else
			other->m_links = otherLink->m_next;
		other->m_numLinks--;
		m_pool.Put(pair);
	}
	shape->m_numLinks = 0;
	shape->m_links = NULL;
}

// FUNCTION: FLATOUT 0x004aae60
// name: inferred - computes the box of the body again, 0x4ad790 calls it when the body was moved
void CollisionSpace::MoveBody(RigidBody *body)
{
	Matrix matrix;
	matrix.SetProduct(body->m_matrix, m_matrix);
	CenterBox box;
	box.SetTransformed(matrix, body->m_box.m_center, body->m_box.m_halfSize);
	MoveShape(&body->m_shape, box);
}

// FUNCTION: FLATOUT 0x004aaeb0
// name: inferred - the end in front moves first, so that no end passes the other one of the shape
void CollisionSpace::MoveShape(CollisionShape *shape, const CenterBox &box)
{
	FixedBox old = shape->m_box;
	shape->m_box.m_x.m_center = ToFixed(box.m_center.x);
	shape->m_box.m_y.m_center = ToFixed(box.m_center.y);
	shape->m_box.m_z.m_center = ToFixed(box.m_center.z);
	shape->m_box.m_x.m_halfSize = ToFixed(box.m_halfSize.x);
	shape->m_box.m_y.m_halfSize = ToFixed(box.m_halfSize.y);
	shape->m_box.m_z.m_halfSize = ToFixed(box.m_halfSize.z);
	if (shape->m_box.m_x.m_center < old.m_x.m_center)
	{
		MoveLowEnd(&shape->m_ends[0], shape->m_box.m_x.m_center - shape->m_box.m_x.m_halfSize, 0);
		MoveHighEnd(&shape->m_ends[1], shape->m_box.m_x.m_center + shape->m_box.m_x.m_halfSize, 0);
	}
	else
	{
		MoveHighEnd(&shape->m_ends[1], shape->m_box.m_x.m_center + shape->m_box.m_x.m_halfSize, 0);
		MoveLowEnd(&shape->m_ends[0], shape->m_box.m_x.m_center - shape->m_box.m_x.m_halfSize, 0);
	}
	if (shape->m_box.m_z.m_center < old.m_z.m_center)
	{
		MoveLowEnd(&shape->m_ends[2], shape->m_box.m_z.m_center - shape->m_box.m_z.m_halfSize, 1);
		MoveHighEnd(&shape->m_ends[3], shape->m_box.m_z.m_center + shape->m_box.m_z.m_halfSize, 1);
	}
	else
	{
		MoveHighEnd(&shape->m_ends[3], shape->m_box.m_z.m_center + shape->m_box.m_z.m_halfSize, 1);
		MoveLowEnd(&shape->m_ends[2], shape->m_box.m_z.m_center - shape->m_box.m_z.m_halfSize, 1);
	}
}

// FUNCTION: FLATOUT 0x004ab010
// name: inferred - MoveBody for a list, all boxes are computed before the first end moves
void CollisionSpace::MoveBodies(LinkedList<RigidBody *> &bodies)
{
	struct Position
	{
		int m_x;
		int m_z;
	};
	Position *positions = (Position *)_alloca(bodies.m_count * sizeof(Position));
	Position *position = positions;
	ListNode<RigidBody *> *node;
	for (node = bodies.m_next; node != &bodies; node = node->m_next)
	{
		RigidBody *body = node->m_item;
		position->m_x = body->m_shape.m_box.m_x.m_center;
		position->m_z = body->m_shape.m_box.m_z.m_center;
		position++;
		Matrix matrix;
		matrix.SetProduct(body->m_matrix, m_matrix);
		CenterBox box;
		box.SetTransformed(matrix, body->m_box.m_center, body->m_box.m_halfSize);
		body->m_shape.m_box.m_x.m_center = ToFixed(box.m_center.x);
		body->m_shape.m_box.m_y.m_center = ToFixed(box.m_center.y);
		body->m_shape.m_box.m_z.m_center = ToFixed(box.m_center.z);
		body->m_shape.m_box.m_x.m_halfSize = ToFixed(box.m_halfSize.x);
		body->m_shape.m_box.m_y.m_halfSize = ToFixed(box.m_halfSize.y);
		body->m_shape.m_box.m_z.m_halfSize = ToFixed(box.m_halfSize.z);
	}
	int i = 0;
	for (node = bodies.m_next; node != &bodies; node = node->m_next)
	{
		CollisionShape *shape = &node->m_item->m_shape;
		if (shape->m_box.m_x.m_center < positions[i].m_x)
		{
			MoveLowEnd(&shape->m_ends[0], shape->m_box.m_x.m_center - shape->m_box.m_x.m_halfSize, 0);
			MoveHighEnd(&shape->m_ends[1], shape->m_box.m_x.m_center + shape->m_box.m_x.m_halfSize, 0);
		}
		else
		{
			MoveHighEnd(&shape->m_ends[1], shape->m_box.m_x.m_center + shape->m_box.m_x.m_halfSize, 0);
			MoveLowEnd(&shape->m_ends[0], shape->m_box.m_x.m_center - shape->m_box.m_x.m_halfSize, 0);
		}
		if (shape->m_box.m_z.m_center < positions[i].m_z)
		{
			MoveLowEnd(&shape->m_ends[2], shape->m_box.m_z.m_center - shape->m_box.m_z.m_halfSize, 1);
			MoveHighEnd(&shape->m_ends[3], shape->m_box.m_z.m_center + shape->m_box.m_z.m_halfSize, 1);
		}
		else
		{
			MoveHighEnd(&shape->m_ends[3], shape->m_box.m_z.m_center + shape->m_box.m_z.m_halfSize, 1);
			MoveLowEnd(&shape->m_ends[2], shape->m_box.m_z.m_center - shape->m_box.m_z.m_halfSize, 1);
		}
		i++;
	}
}

// FUNCTION: FLATOUT 0x004ab250
// name: inferred - on the way down the high ends of others begin to overlap, on the way up they stop
void CollisionSpace::MoveLowEnd(ShapeEnd *end, int value, int axis)
{
	if (value < end->m_value)
	{
		ShapeEnd *place = end->m_previous;
		if (place)
		{
			CollisionShape *shape = end->GetShape();
			while (place && place->m_value > value)
			{
				if (place->IsHigh())
				{
					if (shape->IsNear(place->GetShape(), axis ^ 1) && shape->CanCollide(place->GetShape()))
						AddPair(shape, place->GetShape());
				}
				place = place->m_previous;
			}
			end->m_previous->m_next = end->m_next;
			end->m_next->m_previous = end->m_previous;
			if (!place)
			{
				ShapeEnd *first = m_firstEnds[axis];
				m_firstEnds[axis] = end;
				end->m_previous = NULL;
				end->m_next = first;
				first->m_previous = end;
			}
			else
			{
				end->m_previous = place;
				end->m_next = place->m_next;
				place->m_next->m_previous = end;
				place->m_next = end;
			}
		}
	}
	else
	{
		ShapeEnd *place = end->m_next;
		CollisionShape *shape = end->GetShape();
		while (place->m_value < value)
		{
			if (place->IsHigh())
			{
				if (shape->CanCollide(place->GetShape()))
					RemovePair(shape, place->GetShape());
			}
			place = place->m_next;
		}
		if (end->m_previous)
			end->m_previous->m_next = end->m_next;
		else
			m_firstEnds[axis] = end->m_next;
		end->m_next->m_previous = end->m_previous;
		end->m_previous = place->m_previous;
		end->m_next = place;
		if (place->m_previous)
			place->m_previous->m_next = end;
		else
			m_firstEnds[axis] = end;
		place->m_previous = end;
	}
	end->m_value = value;
}

// FUNCTION: FLATOUT 0x004ab3f0
// name: inferred - on the way down the low ends of others stop to overlap, on the way up they begin
void CollisionSpace::MoveHighEnd(ShapeEnd *end, int value, int axis)
{
	if (value < end->m_value)
	{
		ShapeEnd *place = end->m_previous;
		CollisionShape *shape = end->GetShape();
		while (place->m_value > value)
		{
			if (!place->IsHigh())
			{
				if (shape->CanCollide(place->GetShape()))
					RemovePair(shape, place->GetShape());
			}
			place = place->m_previous;
		}
		end->m_previous->m_next = end->m_next;
		if (end->m_next)
			end->m_next->m_previous = end->m_previous;
		end->m_previous = place;
		end->m_next = place->m_next;
		if (place->m_next)
			place->m_next->m_previous = end;
		place->m_next = end;
	}
	else
	{
		ShapeEnd *place = end->m_next;
		if (place)
		{
			CollisionShape *shape = end->GetShape();
			while (place->m_next && place->m_value < value)
			{
				if (!place->IsHigh())
				{
					if (shape->IsNear(place->GetShape(), axis ^ 1) && shape->CanCollide(place->GetShape()))
						AddPair(shape, place->GetShape());
				}
				place = place->m_next;
			}
			end->m_previous->m_next = end->m_next;
			end->m_next->m_previous = end->m_previous;
			if (place->m_value < value)
			{
				end->m_previous = place;
				end->m_next = NULL;
				place->m_next = end;
			}
			else
			{
				end->m_previous = place->m_previous;
				end->m_next = place;
				place->m_previous->m_next = end;
				place->m_previous = end;
			}
		}
	}
	end->m_value = value;
}

// FUNCTION: FLATOUT 0x004ab570
// name: inferred - puts the end at its place in the sorted list
void CollisionSpace::InsertEnd(ShapeEnd *start, ShapeEnd *end, int axis)
{
	if (!m_firstEnds[axis])
	{
		m_firstEnds[axis] = end;
		end->m_previous = NULL;
		end->m_next = NULL;
		return;
	}
	if (!start)
		start = m_firstEnds[axis];
	int value = end->m_value;
	if (start->m_value <= value)
	{
		while (start->m_next && start->m_value < value)
			start = start->m_next;
	}
	else
	{
		while (start->m_previous && start->m_value > value)
			start = start->m_previous;
	}
	if (start->m_value >= value)
	{
		end->m_previous = start->m_previous;
		end->m_next = start;
		if (!start->m_previous)
			m_firstEnds[axis] = end;
		else
			start->m_previous->m_next = end;
		start->m_previous = end;
	}
	else
	{
		end->m_previous = start;
		end->m_next = start->m_next;
		if (start->m_next)
			start->m_next->m_previous = end;
		start->m_next = end;
	}
}

// FUNCTION: FLATOUT 0x004ab620
// name: inferred - takes the end out of the list
void CollisionSpace::RemoveEnd(ShapeEnd *end, int axis)
{
	ShapeEnd *previous = end->m_previous;
	ShapeEnd *next = end->m_next;
	if (!previous)
		m_firstEnds[axis] = next;
	else
		previous->m_next = next;
	if (next)
		next->m_previous = previous;
	end->m_previous = NULL;
	end->m_next = NULL;
}

// FUNCTION: FLATOUT 0x004ab650
// name: inferred - links two shapes unless they are linked, the shorter list is searched
void CollisionSpace::AddPair(CollisionShape *a, CollisionShape *b)
{
	if (a->m_numLinks > b->m_numLinks)
	{
		CollisionShape *shape = a;
		a = b;
		b = shape;
	}
	ShapePair *pair;
	ShapeLink *link = a->m_links;
	if (link && link->GetOther() <= b)
	{
		while (link->m_next && link->m_next->GetOther() <= b)
			link = link->m_next;
		if (link->GetOther() == b)
			return;
		pair = (ShapePair *)m_pool.Take();
		pair->m_links[0].m_next = link->m_next;
		pair->m_links[0].m_previous = link;
		if (link->m_next)
			link->m_next->m_previous = &pair->m_links[0];
		link->m_next = &pair->m_links[0];
	}
	else
	{
		pair = (ShapePair *)m_pool.Take();
		pair->m_links[0].m_next = link;
		pair->m_links[0].m_previous = NULL;
		if (link)
			link->m_previous = &pair->m_links[0];
		a->m_links = &pair->m_links[0];
	}
	a->m_numLinks++;
	link = b->m_links;
	if (link && link->GetOther() <= a)
	{
		while (link->m_next && link->m_next->GetOther() <= a)
			link = link->m_next;
		pair->m_links[1].m_next = link->m_next;
		pair->m_links[1].m_previous = link;
		if (link->m_next)
			link->m_next->m_previous = &pair->m_links[1];
		link->m_next = &pair->m_links[1];
	}
	else
	{
		pair->m_links[1].m_next = link;
		pair->m_links[1].m_previous = NULL;
		if (link)
			link->m_previous = &pair->m_links[1];
		b->m_links = &pair->m_links[1];
	}
	b->m_numLinks++;
	pair->m_isTested = 0;
	pair->m_links[0].m_other = (unsigned int)b;
	pair->m_links[1].m_other = (unsigned int)a | 1;
}

// FUNCTION: FLATOUT 0x004ab7a0
// name: inferred - takes the pair of two shapes out of both lists
void CollisionSpace::RemovePair(CollisionShape *a, CollisionShape *b)
{
	if (a->m_numLinks > b->m_numLinks)
	{
		CollisionShape *shape = a;
		a = b;
		b = shape;
	}
	for (ShapeLink *link = a->m_links; link; link = link->m_next)
	{
		CollisionShape *other = link->GetOther();
		if (other > b)
			return;
		if (other == b)
		{
			if (link->m_next)
				link->m_next->m_previous = link->m_previous;
			if (link->m_previous)
				link->m_previous->m_next = link->m_next;
			else
				a->m_links = link->m_next;
			ShapePair *pair = ShapePair::FromLink(link);
			ShapeLink *otherLink = &pair->m_links[0] == link ? &pair->m_links[1] : &pair->m_links[0];
			if (otherLink->m_next)
				otherLink->m_next->m_previous = otherLink->m_previous;
			if (otherLink->m_previous)
				otherLink->m_previous->m_next = otherLink->m_next;
			else
				b->m_links = otherLink->m_next;
			m_pool.Put(pair);
			a->m_numLinks--;
			b->m_numLinks--;
			return;
		}
	}
}

// FUNCTION: FLATOUT 0x004b45e0
// name: inferred - the box along the axes around a turned box
void CenterBox::SetTransformed(const Matrix &matrix, const Vector3 &center, const Vector3 &halfSize)
{
	TransformPoint(m_center, center, matrix);
	Vector3 x(AbsoluteValue(halfSize.x * matrix.m[0][0]), AbsoluteValue(halfSize.x * matrix.m[0][1]), AbsoluteValue(halfSize.x * matrix.m[0][2]));
	Vector3 y(AbsoluteValue(halfSize.y * matrix.m[1][0]), AbsoluteValue(halfSize.y * matrix.m[1][1]), AbsoluteValue(halfSize.y * matrix.m[1][2]));
	Vector3 z(AbsoluteValue(halfSize.z * matrix.m[2][0]), AbsoluteValue(halfSize.z * matrix.m[2][1]), AbsoluteValue(halfSize.z * matrix.m[2][2]));
	m_halfSize.x = x.x + y.x + z.x;
	m_halfSize.y = x.y + y.y + z.y;
	m_halfSize.z = x.z + y.z + z.z;
}

// FUNCTION: FLATOUT 0x004b4740
// name: inferred - exact test of two turned boxes: the axes of both, then the nine products of them; a member, since it clears the stack itself
bool CenterBox::Overlaps(const Matrix &matrix, const CenterBox &box, const Matrix &boxMatrix) const
{
	Matrix r;
	r.SetRelative(matrix, boxMatrix);
	Matrix abs;
	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 3; j++)
			abs.m[i][j] = fabsf(r.m[i][j]) + 0.000001f;
	float x = m_center.x * r.m[0][0] + m_center.y * r.m[1][0] + m_center.z * r.m[2][0] + r.m[3][0] - box.m_center.x;
	if (IsBeyond(m_halfSize.x * abs.m[0][0] + m_halfSize.y * abs.m[1][0] + m_halfSize.z * abs.m[2][0] + box.m_halfSize.x, x))
		return false;
	float y = m_center.x * r.m[0][1] + m_center.y * r.m[1][1] + m_center.z * r.m[2][1] + r.m[3][1] - box.m_center.y;
	if (IsBeyond(m_halfSize.x * abs.m[0][1] + m_halfSize.y * abs.m[1][1] + m_halfSize.z * abs.m[2][1] + box.m_halfSize.y, y))
		return false;
	float z = m_center.x * r.m[0][2] + m_center.y * r.m[1][2] + m_center.z * r.m[2][2] + r.m[3][2] - box.m_center.z;
	if (IsBeyond(m_halfSize.x * abs.m[0][2] + m_halfSize.y * abs.m[1][2] + m_halfSize.z * abs.m[2][2] + box.m_halfSize.z, z))
		return false;
	float distance;
	distance = x * r.m[0][0] + y * r.m[0][1] + z * r.m[0][2];
	if (IsBeyond(box.m_halfSize.x * abs.m[0][0] + box.m_halfSize.y * abs.m[0][1] + box.m_halfSize.z * abs.m[0][2] + m_halfSize.x, distance))
		return false;
	distance = x * r.m[1][0] + y * r.m[1][1] + z * r.m[1][2];
	if (IsBeyond(box.m_halfSize.x * abs.m[1][0] + box.m_halfSize.y * abs.m[1][1] + box.m_halfSize.z * abs.m[1][2] + m_halfSize.y, distance))
		return false;
	distance = x * r.m[2][0] + y * r.m[2][1] + z * r.m[2][2];
	if (IsBeyond(box.m_halfSize.x * abs.m[2][0] + box.m_halfSize.y * abs.m[2][1] + box.m_halfSize.z * abs.m[2][2] + m_halfSize.z, distance))
		return false;
	distance = z * r.m[0][1] - y * r.m[0][2];
	if (IsBeyond(m_halfSize.y * abs.m[2][0] + m_halfSize.z * abs.m[1][0] + box.m_halfSize.y * abs.m[0][2] + box.m_halfSize.z * abs.m[0][1], distance))
		return false;
	distance = z * r.m[1][1] - y * r.m[1][2];
	if (IsBeyond(m_halfSize.x * abs.m[2][0] + m_halfSize.z * abs.m[0][0] + box.m_halfSize.y * abs.m[1][2] + box.m_halfSize.z * abs.m[1][1], distance))
		return false;
	distance = z * r.m[2][1] - y * r.m[2][2];
	if (IsBeyond(m_halfSize.x * abs.m[1][0] + m_halfSize.y * abs.m[0][0] + box.m_halfSize.y * abs.m[2][2] + box.m_halfSize.z * abs.m[2][1], distance))
		return false;
	distance = x * r.m[0][2] - z * r.m[0][0];
	if (IsBeyond(m_halfSize.y * abs.m[2][1] + m_halfSize.z * abs.m[1][1] + box.m_halfSize.x * abs.m[0][2] + box.m_halfSize.z * abs.m[0][0], distance))
		return false;
	distance = x * r.m[1][2] - z * r.m[1][0];
	if (IsBeyond(m_halfSize.x * abs.m[2][1] + m_halfSize.z * abs.m[0][1] + box.m_halfSize.x * abs.m[1][2] + box.m_halfSize.z * abs.m[1][0], distance))
		return false;
	distance = x * r.m[2][2] - z * r.m[2][0];
	if (IsBeyond(m_halfSize.x * abs.m[1][1] + m_halfSize.y * abs.m[0][1] + box.m_halfSize.x * abs.m[2][2] + box.m_halfSize.z * abs.m[2][0], distance))
		return false;
	distance = y * r.m[0][0] - x * r.m[0][1];
	if (IsBeyond(m_halfSize.y * abs.m[2][2] + m_halfSize.z * abs.m[1][2] + box.m_halfSize.x * abs.m[0][1] + box.m_halfSize.y * abs.m[0][0], distance))
		return false;
	distance = y * r.m[1][0] - x * r.m[1][1];
	if (IsBeyond(m_halfSize.x * abs.m[2][2] + m_halfSize.z * abs.m[0][2] + box.m_halfSize.x * abs.m[1][1] + box.m_halfSize.y * abs.m[1][0], distance))
		return false;
	distance = y * r.m[2][0] - x * r.m[2][1];
	if (IsBeyond(m_halfSize.x * abs.m[1][2] + m_halfSize.y * abs.m[0][2] + box.m_halfSize.x * abs.m[2][1] + box.m_halfSize.y * abs.m[2][0], distance))
		return false;
	return true;
}
