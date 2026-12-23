// Values of the particles that a crash makes, from the file of the effect parameters.
// File name: inferred (0x469bf0 reads the entries "Debris...", "Spark...", "SphereSpark..." and "Glass...").
#ifndef DEBRISPARTICLES_H
#define DEBRISPARTICLES_H

#include "Model.h"
#include "ParticleSystem.h"
#include "VectorMath.h"

void InitDebrisParticles();	// 0x00469bf0

// name: string - the names of the entries, except g_debrisBounds that is made from "DebrisBoundSize"
extern Bounds g_debrisBounds;			// 0x006c03a8
extern float g_debrisHitScale;			// 0x006c03d0
extern int g_debrisMinCountPerHit;		// 0x006c03d4
extern int g_debrisMaxCountPerHit;		// 0x006c03d8
extern Vector2 g_debrisSize;			// 0x006c03dc
extern int g_glassCount;				// 0x006c03e4
extern Vector2 g_glassSize;				// 0x006c03e8
extern Vector2 g_glassSpeed;			// 0x006c03f0
extern float g_glassSpread;				// 0x006c03f8
extern Vector3 g_glassAngleSpeed;		// 0x006c03fc
extern Vector2 g_glassLife;				// 0x006c0408
extern int g_sparkMaxIterations;		// 0x006c0410
extern float g_sparkScaleIterations;	// 0x006c0414
extern float g_sparkScaleHitIterations;	// 0x006c0418
extern float g_sparkRandomPos;			// 0x006c041c
extern Vector3 g_sparkNormalVelocityMul;	// 0x006c0420
extern Vector2 g_sparkNormalVelocity;	// 0x006c042c
extern Vector2 g_sparkUpVelocity;		// 0x006c0434
extern Vector2 g_sparkBackwards;		// 0x006c043c
extern float g_sparkFollow;				// 0x006c0444
extern Vector2 g_sparkSize;				// 0x006c0448
extern Vector2 g_sparkLife;				// 0x006c0450
extern float g_sparkGravity;			// 0x006c0458
extern float g_sphereSparkRandomLoc;	// 0x006c045c
extern float g_sphereSparkVelocity;		// 0x006c0460
extern Vector2 g_sphereSparkSize;		// 0x006c0464
extern Vector2 g_sphereSparkLife;		// 0x006c046c

#endif
