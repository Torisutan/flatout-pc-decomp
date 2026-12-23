// Gauges and messages that a race draws over the picture of a player.
// File name: inferred (functions 0x44f730..0x450ef0, pictures of "data/global/overlay").
#ifndef PLAYERHUD_H
#define PLAYERHUD_H

class Material;
class Model;
struct ModelBuffer;
struct ModelUnk10;
class ObjectNode;

// name: inferred - places and sizes for a screen of 640 x 480, set in 0x44f730
extern float g_gaugesX;			// 0x006c0330, distance from the right end of the screen is 640 - x
extern float g_gaugesY;			// 0x006c0334
extern float g_needleX;			// 0x006c0338, from here to 0x6c035c measured from the corner of the gauges
extern float g_needleY;			// 0x006c033c
extern float g_speedX;			// 0x006c0340
extern float g_speedY;			// 0x006c0344
extern float g_speedUnitX;		// 0x006c0348
extern float g_speedUnitY;		// 0x006c034c
extern float g_gearX;			// 0x006c0350
extern float g_gearY;			// 0x006c0354
extern float g_nitroLightX;		// 0x006c0358
extern float g_nitroLightY;		// 0x006c035c

// name: inferred - the same for the picture behind the messages, already in pixels
extern float g_messageX;			// 0x006c0360
extern float g_messageY;			// 0x006c0364
extern float g_messageWidth;		// 0x006c0368
extern float g_messageHeight;		// 0x006c036c
extern float g_messageTextX;		// 0x006c0370
extern float g_messageTextY;		// 0x006c0374
extern float g_messageRight;		// 0x006c0378
extern float g_unk6C037C;			// 0x006c037c

extern float g_needleWidth;		// 0x006c0380
extern float g_needleLength;		// 0x006c0384
extern float g_needleTail;			// 0x006c0388, part of the length on the other side of the axis
extern float g_gaugeMaxRpm;		// 0x006c0398

// name: inferred - "overlayarrow.bgm", loaded in 0x44fc50
extern ModelBuffer *g_arrowBuffers;	// 0x006bffd8
extern ModelUnk10 *g_arrowUnk10;		// 0x006bffdc
extern Model *g_arrowModels;			// 0x006bffe0
extern ObjectNode *g_arrowNodes;		// 0x006bffe4
extern Material *g_arrowMaterial;		// 0x006bffe8

void LoadArrow();	// 0x0044fc50

#endif
