#ifndef __DEBUG_DEBUG_MODEL_H_
#define __DEBUG_DEBUG_MODEL_H_

#include "main/model/character_model.h"

/* hugeAnimStruct with the types of its characters, for the character viewer and the skin test. */
#define HUGE_ANIM_RECORD_T HandItemSet
#define HUGE_ANIM_OBJECT_T CharacterModel
#include "HugeAnimStruct.h"

/* The debug scenes keep a character's actor at +0x04, which CharacterModel has no name for. The
 * character viewer sets CharacterModel.actor as well, once the hands are linked. Reading it through
 * _004 changes the code. */
#define DEBUG_MODEL_ACTOR(model) ((&(model)->actor)[1])

#endif // !__DEBUG_DEBUG_MODEL_H_
