#ifndef __GAME_BALL_COLLISION_PRIMITIVES_H_
#define __GAME_BALL_COLLISION_PRIMITIVES_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "Dolphin/mtx.h"

typedef struct _VecSrcDst {
    Vec src, dst;
} VecSrcDst;

typedef struct _CollisionStruct {
    Vec position, normal;
} CollisionStruct;

typedef struct _AABB_Box {
    Vec a, b;
} AABB_Box;

typedef struct _CollisionBox {
    AABB_Box* boundingBox;
    struct _TriangleGroup* triangleGroups[];
} CollisionBox;

typedef struct _StadiumDetails {
    /*0x000*/ void* textures; // TextureBody array of the stadium file
    artificial_padding(0, 0x70a, void*);
    /*0x70A*/ s16 numCollisionBoxes;
    /*0x70C*/ CollisionBox* pCollisionBoxes;
    artificial_padding(0x70c, 0x778, CollisionBox*);
    /*0x778*/ CollisionBox* pCollisionBoxes_778;
    /*0x77C*/ s16 numCollisionBoxes_77C;
} StadiumDetails; // size: 0x780

typedef struct _TriangleCollisionStruct {
    /*0x00*/ Mtx mtx1;
    /*0x30*/ Mtx mtx2;
    /*0x60*/ Vec normal;
    /*0x6C*/ f32 distance; // length of the tested segment; not read
    /*0x70*/ f32 collisionDistance; // to the nearest hit so far
    /*0x74*/ E(u16, BALL_COLLISION_TYPE) collisionType;
} TriangleCollisionStruct; // size: 0x78

typedef struct _CollisionTriangle{
    /*0x00*/ Vec trianglePoint;
    /*0x0C*/ E(u16, BALL_COLLISION_TYPE) collisionType;
    // pad 2 bytes
} CollisionTriangle; // size:0x10

typedef struct _TriangleGroup {
    /*0x00*/ u8 _0;
    /*0x01*/ bool isTriangleList;
    /*0x02*/ u16 count;
    /*0x04*/ CollisionTriangle tris[];
} TriangleGroup; // size: at least 4, expandable

extern StadiumDetails g_StadiumDetails; 

typedef enum _BALL_COLLISION_TYPE {
    BALL_COLLISION_TYPE_NONE,
    BALL_COLLISION_TYPE_GRASS,
    BALL_COLLISION_TYPE_WALL,
    BALL_COLLISION_TYPE_STRUCTURE,
    BALL_COLLISION_TYPE_FOUL_LINE,
    BALL_COLLISION_TYPE_UNCLIMBABLE_WALL,
    BALL_COLLISION_TYPE_DIRT,
    BALL_COLLISION_TYPE_PIT_WALL,
    BALL_COLLISION_TYPE_PIT,
    BALL_COLLISION_TYPE_ROUGH_TERRAIN,
    BALL_COLLISION_TYPE_WATER,
    BALL_COLLISION_TYPE_CHOMP_HAZARD,
    // Stadium objects. The kind is the collision code with the foul bit (0x80) removed.
    BALL_COLLISION_TYPE_WALL_OBJECT = 0x20,            // acts as a wall: fair or foul call, then auto catch
    BALL_COLLISION_TYPE_GRASS_LIKE_OBJECT = 0x22,      // bounces and rolls with a burst, like grass
    BALL_COLLISION_TYPE_STRUCTURE_LIKE_OBJECT = 0x23,  // acts as a structure in the air
    BALL_COLLISION_TYPE_FOUL = 0x80,
} BALL_COLLISION_TYPE;

// Low seven bits of a collision code: the collision kind.
#define BALL_COLLISION_KIND_MASK 0x7F
// Toy field pads: collision kinds from TOY_FIELD_PAD_KIND_FIRST up to, not including, TOY_FIELD_PAD_KIND_END.
#define TOY_FIELD_PAD_KIND_FIRST 0x70
#define TOY_FIELD_PAD_KIND_END 0x79

// checkCollision collisionCheckType
typedef enum _COLLISION_CHECK_TYPE {
    COLLISION_CHECK_BOUNDING_BOXES,           // 0: bounding boxes only, no stadium hazards
    COLLISION_CHECK_HAZARDS_AND_BOXES,        // 1
    COLLISION_CHECK_HAZARDS_AND_BOXES_IGNORE_FOUL, // 2: a foul hit on a hazard is dropped (toy field, ball coords)
    COLLISION_CHECK_HAZARDS_ONLY,             // 3: no bounding boxes
} COLLISION_CHECK_TYPE;

BALL_COLLISION_TYPE checkCollision(VecSrcDst* inVec, CollisionStruct* outCollision, int collisionCheckType, BOOL useBallCoords);
BALL_COLLISION_TYPE checkStatiumHazardCollisions(VecSrcDst* inVec, CollisionStruct* outCollision, int* hitObject);
BALL_COLLISION_TYPE didCollideWithBoundingBoxes(VecSrcDst* inVec, CollisionStruct* outCollision, CollisionBox* boxes,
                                                s16 boxCount);
BOOL checkTriangleCollisions(TriangleCollisionStruct* collisionData, TriangleGroup* triangleGroup);

BALL_COLLISION_TYPE checkStadiumBoundingBoxCollision(VecSrcDst* inVec, CollisionStruct* outCollision);

#endif // !__GAME_BALL_COLLISION_PRIMITIVES_H_
