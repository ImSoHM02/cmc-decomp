#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igResource.h"
#include "alchemy/igMetaObject.h"
#include "game/stage.h"
#include "game/script.h"
#include "game/flags.h"
#include "alchemy/igTextureMatrixAttr.h"
#include "alchemy/igTextureMatrixStateAttr.h"
#include "alchemy/igLightingStateAttr.h"
#include "alchemy/igTextureStateAttr.h"

/* The stage (g_stage, 0x7634 bytes; game_objects_create creates it): 320 clips, 256 stage
 * entries and 256 links, and the scene objects it draws with. Also the table of memory
 * files at g_memory_files. Its types are in game/stage.h. Compiled as C++ (configure.py), so
 * functions that keep their func_XXXXXXXX names are declared extern "C". */

typedef struct UnkTime {
    f32 value;
} UnkTime;

/* What D_00470B30's slot 0x54 returns; only slots 0x58 and 0xD8 are used, the others are
 * placeholders. It is not an igVisualContext: its 0xD8 returns an igResult through a hidden
 * pointer (func_002ABC60), while igPsx2VisualContext's 0xD8 (func_001B3460) takes an index
 * and returns a word (units4). */
class UnkGfxContext : public igObject {
public:
    virtual void vfunc54();
    virtual igResult vfunc58(s32 arg);
    virtual void vfunc5C();
    virtual void vfunc60();
    virtual void vfunc64();
    virtual void vfunc68();
    virtual void vfunc6C();
    virtual void vfunc70();
    virtual void vfunc74();
    virtual void vfunc78();
    virtual void vfunc7C();
    virtual void vfunc80();
    virtual void vfunc84();
    virtual void vfunc88();
    virtual void vfunc8C();
    virtual void vfunc90();
    virtual void vfunc94();
    virtual void vfunc98();
    virtual void vfunc9C();
    virtual void vfuncA0();
    virtual void vfuncA4();
    virtual void vfuncA8();
    virtual void vfuncAC();
    virtual void vfuncB0();
    virtual void vfuncB4();
    virtual void vfuncB8();
    virtual void vfuncBC();
    virtual void vfuncC0();
    virtual void vfuncC4();
    virtual void vfuncC8();
    virtual void vfuncCC();
    virtual void vfuncD0();
    virtual void vfuncD4();
    virtual igResult vfuncD8(s32 arg);
};

/* The object at D_00470B30 and the chain to a drawable with a virtual setter at 0x5C
 * (func_002AF8A0). */
typedef struct UnkColorResult {
    s32 value;
} UnkColorResult;

class UnkDrawable {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual UnkColorResult unk5C(u32 color);
};

typedef struct UnkDrawableList {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ UnkDrawable **data;
} UnkDrawableList;

class UnkGfxManager : public igObject {
public:
    virtual UnkGfxContext *vfunc54();
    /* 0x08 */ UnkDrawableList *list;
};

extern "C" {

extern void *g_light_set;
extern const igVec4f D_00437420;
extern const UnkTime D_00415170;
extern igMetaObject *_Meta__12igMemoryFile;
extern igMetaObject *_Meta__6igFile;
extern UnkGfxManager *D_00470B30;

int strncmp(const char *a, const char *b, u32 n);
char *strncpy(char *dst, const char *src, u32 n);

void __destroy_arr(void *array, void *dtor, u32 size, u32 count);
void __construct_array(void *array, void *ctor, void *dtor, u32 size, u32 count);
igTextureStateAttr *instantiateFromPool__18igTextureStateAttrFP12igMemoryPool(s32 pool);
igTextureMatrixStateAttr *instantiateFromPool__24igTextureMatrixStateAttrFP12igMemoryPool(s32 pool);
igTextureMatrixAttr *instantiateFromPool__19igTextureMatrixAttrFP12igMemoryPool(s32 pool);
igLightingStateAttr *instantiateFromPool__19igLightingStateAttrFP12igMemoryPool(s32 pool);
StageRenderer *ig_queue_instantiate_from_pool(s32 pool);
void *operator_new(u32 size);
void func_0014F780(void *p);
void func_00151B50(const char *name, void *data, s32 size);
s32 ig_queue_start_service_thread(StageRenderer *renderer, void *func, s32 arg);
void func_00164CA0(StageRenderer *renderer);
void *func_001689F0(void *core, const char *name);
igTransform *ig_transform_instantiate_from_pool(s32 pool);
s32 fader_update(Fader *fader);
s32 func_002AF8A0(Stage *stage);
void camera_node_enable(CamNode *node, s32 on);
CamNodes *camera_nodes_init(CamNodes *mem);
CamNodes *camera_nodes_delete(CamNodes *slots, s32 flags);
CamNode *camera_nodes_get(CamNodes *slots, s32 index);
CamNode *camera_nodes_create(CamNodes *slots, s32 index);
void camera_nodes_select(CamNodes *slots, s32 index);
void func_003250B0(void *p);
void *__ct__11UnkLightSetFv(void *mem);
void __dt__11UnkLightSetFv(void *p, s32 flags);
void func_00332A90(void);
void func_00332AD0(void);
void clip_start(Clip *clip, s32 owner, u32 flags);
s32 clip_tick(Clip *clip, s32);
s32 clip_update(Clip *clip);
s32 clip_unlock(Clip *clip);
void clip_poll_load(Clip *clip);
u32 scene_is_built(StageEntry *entry);
s32 scene_queue_build(StageEntry *entry);
s32 scene_poll_build(StageEntry *entry);
s32 stage_entry_update(StageEntry *entry);
void *func_0033BCC0(StageLink *link, s32 flags);
s32 request_destroy_owned(StageLink *link);
void stage_loader_job_run(void);

s32 game_objects_create(void);
s32 game_objects_delete(void);
Stage *__ct__5StageFv(Stage *stage); /* the constructor called for its return value */
igMetaObject *memfile_get_meta(void);
igResult func_002ABC60(s32 arg);
void func_002ACC40(Stage *stage);
s32 stage_entry_remove(Stage *stage, s32 index);
s32 stage_find_entry(Stage *stage, StageEntry *entry);
s32 stage_find_id(Stage *stage, s32 id, s32 start);
s32 memfile_add(Stage *stage, const char *name, void *data, s32 size);
s32 memfile_free(Stage *stage, const char *name);
s32 memfile_close(Stage *stage, s32 index, s32 free);
void stage_update(Stage *stage);
u32 stage_find_clip(Stage *stage, s32 owner);
u32 func_002AC750(Stage *stage, s32 value);
s32 stage_start_clip(Stage *stage, s32 owner, u32 flags);
s32 stage_start_clip_data(Stage *stage, s32 owner, u32 flags, void *data, s32 size);
s32 stage_start_clip_list(Stage *stage, s32 owner, u32 flags, igActor *list, igObject *src);
s32 clip_load_data(Clip *clip, void *data, s32 size);
s32 clip_set_content_take_pumps(Clip *clip, igActor *list, igObject *src);
void func_00214590(void *item, igActor *list);
void stage_load_queued_clip(Stage *stage);
s32 stage_entry_create(Stage *stage, s32 slot, s32 owner, s32, s32, s32, u32 flags);
igRef<igTransform> *func_002AD030(igRef<igTransform> *ref, igTransform *object);
igRef<igAnimationModifier> *func_002AD0B0(igRef<igAnimationModifier> *ref, igAnimationModifier *object);
void *func_002AD130(void *box);
igRef<igTransform> *func_002AD170(igRef<igTransform> *ref);
igRef<igAnimationModifier> *func_002AD180(igRef<igAnimationModifier> *ref);
s32 stage_entry_create_short(Stage *stage, s32 slot, s32 owner, u32 flags);
s32 stage_entry_create_data(Stage *stage, s32 slot, s32 owner, u32 flags, void *data, s32 size);
s32 stage_entry_create_clip_list(Stage *stage, s32 slot, s32 owner, u32 flags, s32 source, igActor *list);
igRef<igActor> func_002AD8E0(Clip *clip);
igRef<igActor> refarray_get_owner(RefArray *array);
s32 stage_entry_create_list(Stage *stage, s32 slot, s32 owner, u32 flags, igActor *list);
s32 stage_entry_stop(Stage *stage, s32 slot);
void stage_entries_apply_tint(Stage *stage);
void stage_entries_apply_colors(Stage *stage);
void stage_entries_request_anim(Stage *stage, s32 index);
s32 stage_clips_loading(Stage *stage);
s32 file_load_start(s32 dest, s32 table, s32 index);
void *file_load_take(s32 handle);
s32 file_load_size(s32 handle);
s32 file_load_done(s32 handle);
void anim_stop_in_range(u32 start, u32 end);
void effect_list_remove_id(void *p, s32 slot);
void lightset_clear_anims(void *p);
void stage_entry_init(StageEntry *entry);
void scene_unlink(StageEntry *entry);
void entry_apply_tint(StageEntry *entry);
void entry_apply_colors(StageEntry *entry);
void entry_set_flags(StageEntry *entry, u32 mask, s32 on);
s32 actor_request_cancel(StageEntry *entry);
void actor_request_anim(StageEntry *entry, s32 index);
void entry_show(StageEntry *entry, s32 on);
void actor_remove_lights(StageEntry *entry);
StageLink *entryref_init(StageLink *link, s32 slot);
void func_0033BD10(StageLink *link);
extern void *g_effect_list;
extern void *_Meta__9igAttrSet;
s32 stage_entry_stop_chain(Stage *stage, s32 slot);
s32 stage_entry_create_parts(Stage *stage, s32 slot, s32 id, u32 flags, u8 *data);
s32 stage_entry_create_part(Stage *stage, s32 slot, s32 id, u32 flags, u8 *data, s32 arg5, s32 *index);
void clip_set_flags(Clip *clip, u32 flags);
s32 clip_get_wait(Clip *clip);
Clip *stage_get_clip(Stage *stage, s32 index);
s32 stage_entry_clip(StageEntry *entry);
StageEntry *stage_entry_next(StageEntry *entry);
StageEntry *stage_entry_get_next(StageEntry *entry);
void entry_set_object_matrix(StageEntry *entry, void *arg1, igMatrix44f *matrix);
igRef<igActor> func_002AE880(RefArray *array);
s32 func_002AE8B0(StageEntry *entry, s32 data);
void func_00161B00(void *list, igAnimationModifier *node);
s32 node_visit_tree(void *list, void *meta, void *callback, s32 arg);
void scene_node_set_depth_off(void);
void func_001D9B90(igMatrix44f *out, igMatrix44f *a, igMatrix44f *b);
void func_001DA4B0(igMatrix44f *m, f32 x, f32 y, f32 z);
void func_001DA850(igMatrix44f *m, igVec3f *axis, f32 angle);
void func_001DD370(igVec4f *out, const igVec4f *in, igMatrix44f *m);
void xform_reset(Pose *pose);
void xform_build_matrix(Pose *pose, igMatrix44f *out);
void xform_scale_to(Pose *pose, f32 *color, s32 time, s32 mode);
void *xform_move_to(Pose *pose, StageEntry *target, s32 time, s32 mode);
igVec4f *xform_get_angles(Pose *pose);
void xform_turn_to_angles(Pose *pose, igVec4f *angles, s32 time, s32 mode);
void xform_face_direction(Pose *pose, igVec4f *dir, s32 time, s32 mode);
void actor_set_blend(StageEntry *entry, u32 flags);
s32 actor_clip_owner(StageEntry *entry);
s32 actor_build_remap(StageEntry *entry, UnkTime *time, s32 count);
s32 actor_node_matrix(StageEntry *entry, igMatrix44f *out, s32 node);
s32 pose_follow(Pose *pose, StageEntry *src);
s32 entry_place_in_frame(StageEntry *entry, s32 slot);
s32 entry_place_between(StageEntry *entry, s32 pair);
s32 entry_place_at_camera(StageEntry *entry, s32 packed);
s32 entry_face_camera(StageEntry *entry);
f32 sqrtf(f32 x);
s32 entry_take_camera_heading(StageEntry *entry);
s32 entry_copy_node_matrix(StageEntry *entry, u32 pair);
s32 entry_copy_node_position(StageEntry *entry, s32 pair);
s32 entry_copy_node_position_heading(StageEntry *entry, s32 pair);
Fader *fader_construct(Fader *fader);
Fader *fader_delete(Fader *fader, s32 flags);
void fader_set_target(Fader *fader, s32 target);
void fader_start(Fader *fader);
s32 fader_spawn(Fader *fader);

/* Used by the fader and the slot functions at the end of the file. */
extern s64 D_004933A8;

u16 special_id_get(u16 id);
void special_id_set(u16 id, u16 slot);
void entry_chain_set_color(StageEntry *entry, u8 *color, s32 frames, s32 mode);
void entry_chain_set_alpha(StageEntry *entry, s32 alpha, s32 frames, s32 mode);
void actor_show_entry(StageEntry *entry, s32 target);
u16 entry_find_free_id(void);
u8 *func_002AFC00(u8 *obj);
igAnimationModifier *ig_animation_modifier_instantiate_from_pool(s32 pool);
s32 actor_remap_index(StageEntry *entry, void *value);

}

/* A clip is shown when flag 2 is set and flag 0x20 clear (six copies). */
static inline bool UnkStageClip_shown(Clip *clip) {
    u32 flags = clip->flags;
    return (flags & 2) && !(flags & 0x20);
}

/* The first slot from 16 with neither an entry nor a link, or 256 (five copies). */
static inline s32 UnkStage_freeSlot(Stage *stage) {
    s32 i;

    for (i = 16; i < 256; i++) {
        if (stage->entries[i] == NULL && g_stage->links[i] == NULL) {
            break;
        }
    }
    return i;
}

/* A new entry with its members constructed (five copies). */
static inline StageEntry *UnkStageEntry_new(void) {
    StageEntry *entry = (StageEntry *)operator_new(0x188);
    if (entry) {
        stage_entry_init(entry);
        func_002AD180(&entry->node);
        func_002AD170(&entry->object);
        func_002AD130(entry->box);
        func_002AD0B0(&entry->node, NULL);
        func_002AD030(&entry->object, NULL);
        entry->fader = NULL;
        entry->unk148 = 0xFF;
        entry->linkedSlots = NULL;
        entry->unk170 = 0;
        entry->unk184 = 0;
    }
    return entry;
}

/* Marks a new entry and records its slot (five copies). */
static inline void UnkStage_initEntry(Stage *stage, StageEntry *entry, u32 flags) {
    s32 i;

    entry->flags |= 1;
    entry->id = 0xFFFF;
    entry->clipSlot = 6;
    entry->flags = flags;
    entry->slot = 0xFFFF;
    for (i = 0; i < 256; i++) {
        if (stage->entries[i] == entry) {
            entry->slot = i;
        }
    }
}

/* The clip owned by `owner` that is in use and free to start, or 320: stage_find_clip, and
 * inlined at the start of stage_start_clip, stage_start_clip_data and stage_start_clip_list. */
static inline u32 UnkStage_findClip(Stage *stage, s32 owner) {
    u32 i;
    Clip *clip;

    if (owner == -1) {
        return 320;
    }
    for (i = 0; i < 320; i++) {
        if ((clip = &stage->clips[i]) && (clip->flags & 1) && owner == clip->owner && !(clip->flags & 0xC60) &&
            !(clip->flags & 0x8000000)) {
            return i;
        }
    }
    return i;
}

/* The game's object creation at boot: the stage, the camera slots and the object at
 * g_light_set. */
s32 game_objects_create(void) {
    Stage *stage;
    CamNodes *slots;
    void *p;

    stage = (Stage *)operator_new(0x7634);
    if (stage) {
        stage = __ct__5StageFv(stage);
    }
    g_stage = stage;
    slots = (CamNodes *)operator_new(0x1C);
    if (slots) {
        slots = camera_nodes_init(slots);
    }
    g_camera_nodes = slots;
    p = operator_new(0x218);
    if (p) {
        p = __ct__11UnkLightSetFv(p);
    }
    g_light_set = p;
    camera_nodes_create(g_camera_nodes, 0);
    camera_node_enable(camera_nodes_get(g_camera_nodes, 0), 1);
    camera_nodes_select(g_camera_nodes, 0);
    return 0;
}

s32 game_objects_delete(void) {
    if (g_stage) {
        delete g_stage;
        g_stage = NULL;
    }
    if (g_camera_nodes) {
        camera_nodes_delete(g_camera_nodes, 1);
        g_camera_nodes = NULL;
    }
    if (g_light_set) {
        __dt__11UnkLightSetFv(g_light_set, 1);
        g_light_set = NULL;
    }
    return 0;
}

igMetaObject *memfile_get_meta(void) {
    return _Meta__12igMemoryFile;
}

/* The stage's constructor (the compiler builds the 320 clips and clears the references). */
#ifdef NON_MATCHING
Stage::Stage() {
    s32 i;

    pendingCount = 0;
    loadStep = 0;
    for (i = 0; i < 256; i++) {
        entries[i] = NULL;
        links[i] = NULL;
    }
    paused = 0;
    obj761C = instantiateFromPool__19igTextureMatrixAttrFP12igMemoryPool(0);
    obj7620 = instantiateFromPool__24igTextureMatrixStateAttrFP12igMemoryPool(0);
    obj761C->setCachedUnitID(0);
    obj7620->setEnabled(true);
    obj7620->setCachedUnitID(0);
    obj7628 = ig_transform_instantiate_from_pool(0);
    if (renderer) {
        igObjectRef::release(renderer);
    }
    renderer._ptr = ig_queue_instantiate_from_pool(0);
    renderer->vfunc70(0x60);
    renderer->vfunc78(0x60);
    renderer->vfunc54();
    unk7614 = ig_queue_start_service_thread(renderer, (void *)stage_loader_job_run, 0x20000);
    func_002ABC60(1);
    unk7618 = 0;
    if (ref762C) {
        igObjectRef::release(ref762C);
    }
    ref762C._ptr = instantiateFromPool__19igLightingStateAttrFP12igMemoryPool(0);
    ref762C->setEnabled(false);
    if (ref7630) {
        igObjectRef::release(ref7630);
    }
    ref7630._ptr = instantiateFromPool__18igTextureStateAttrFP12igMemoryPool(0);
    ref7630->setEnabled(false);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", __ct__5StageFv);
#endif

/* Calls virtual 0xD8 of the object that D_00470B30's virtual 0x54 returns, with `arg`; used by
 * the stage constructor (its role is not worked out). */
igResult func_002ABC60(s32 arg) {
    return D_00470B30->vfunc54()->vfuncD8(arg);
}

/* The stage's destructor (the compiler adds the members' destructors and the delete). */
Stage::~Stage() {
    s32 i;

    pendingCount = 0;
    loadStep = 0;
    for (i = 0; i < 256; i++) {
        stage_entry_remove(this, i);
    }
    func_002ACC40(this);
    for (i = 0; i < 320; i++) {
        Clip *clip = &clips[(u32)i];
        if (clip && clip->wait) {
            clip_tick(clip, 0);
        }
    }
    igObjectRef::release(obj761C);
    igObjectRef::release(obj7620);
    igObjectRef::release(obj7628);
    renderer->vfunc60(0, 1);
    D_00470B30->vfunc54()->vfunc58(unk7614);
    func_00164CA0(renderer);
    renderer = NULL;
    unk7614 = 0;
}

/* The slot of a stage entry, or -1. */
s32 stage_find_entry(Stage *stage, StageEntry *entry) {
    StageEntry **entries = stage->entries;
    s32 i;

    for (i = 0; i < 256; i++, entries++) {
        if (*entries == entry) {
            return i;
        }
    }
    return -1;
}

/* The first slot from `start` whose entry has the id, or -1. */
#ifdef NON_MATCHING
s32 stage_find_id(Stage *stage, s32 id, s32 start) {
    s32 i;

    if ((u16)id == 0xFFFF) {
        return -1;
    }
    for (i = start; i < 256; i++) {
        StageEntry *entry = stage->entries[i];
        if (entry && (u16)id == entry->id) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", stage_find_id);
#endif

/* Registers a memory file: its name, data and size; returns its slot, or -1. */
#ifdef NON_MATCHING
s32 memfile_add(Stage *stage, const char *name, void *data, s32 size) {
    s32 i;
    MemFile *file;

    for (i = 0; i < 32; i++) {
        if (strncmp(g_memory_files[i].name, name, 0x1F) == 0) {
            return i;
        }
    }
    for (i = 0; i < 32; i++) {
        if (g_memory_files[i].name[0] == 0) {
            break;
        }
    }
    if (i == 32) {
        return -1;
    }
    g_memory_files[i].data = data;
    file = &g_memory_files[i];
    strncpy(file->name, name, 0x1F);
    g_memory_files[i].name[0x1F] = 0;
    g_memory_files[i].proxy = _Meta__6igFile->_abstractProxy;
    func_00151B50(file->name, data, size);
    _Meta__6igFile->_abstractProxy = memfile_get_meta;
    g_memory_files[i].file = func_001689F0(D_00470910, file->name);
    file->loaded = 1;
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", memfile_add);
#endif

/* Frees the memory file of that name; returns its slot, or -1. */
s32 memfile_free(Stage *stage, const char *name) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (g_memory_files[i].name[0] != 0 && strncmp(g_memory_files[i].name, name, 0x1F) == 0) {
            MemFile *file = &g_memory_files[i];
            if (file->name[0] != 0) {
                file->name[0] = 0;
                if (g_memory_files[i].data) {
                    if (g_memory_files[i].data) {
                        func_0014F610(g_memory_files[i].data);
                    }
                }
                file->name[0] = 0;
            }
            return i;
        }
    }
    return -1;
}

/* Closes memory file `index` (freeing its data when asked) and restores igFile's proxy. */
s32 memfile_close(Stage *stage, s32 index, s32 free) {
    if (g_memory_files[index].name[0] != 0) {
        if (g_memory_files[index].loaded) {
            if (free) {
                if (g_memory_files[index].data) {
                    func_0014F610(g_memory_files[index].data);
                }
                g_memory_files[index].data = NULL;
            }
            _Meta__6igFile->_abstractProxy = g_memory_files[index].proxy;
            g_memory_files[index].loaded = 0;
        }
        return 1;
    }
    return 0;
}

/* The stage's update: clips, entries (faders, scene updates), links that finished, then the
 * entries waiting to be shown. */
#ifdef NON_MATCHING
void stage_update(Stage *stage) {
    igMatrix44f matrix;
    u8 removed;
    s32 i;
    StageEntry *entry;
    StageLink **link;

    func_002AF8A0(stage);
    removed = 0;
    for (i = 0; i < 320; i++) {
        if (clip_update(&stage->clips[i]) == 0) {
            break;
        }
    }
    for (i = 0; i < 320; i++) {
        clip_poll_load(&stage->clips[i]);
    }
    if (stage->paused) {
        return;
    }
    for (i = 0; i < 256; i++) {
        entry = stage->entryAt(i);
        if (entry) {
            if (scene_is_built(entry) == 0) {
                scene_poll_build(entry);
            }
            if (entry->fader) {
                fader_update(entry->fader);
            }
            if (entry->lists) {
                func_003250B0(entry->lists);
            }
        }
        link = &stage->links[i];
        if (*link && ((*link)->flags & 0x400) && request_destroy_owned(*link)) {
            clip_tick(&stage->clips[(*link)->clip], 1);
            func_0033BCC0(*link, 1);
            *link = NULL;
        }
    }
    for (i = 0; i < 256; i++) {
        entry = stage->entryAt(i);
        if (entry == NULL) {
            continue;
        }
        if (scene_is_built(entry) == 0 && !(entry->flags & 8)) {
            u8 shown = UnkStageClip_shown(&stage->clips[entry->clip]);
            if (!shown) {
                continue;
            }
            scene_queue_build(entry);
        }
        if (entry->prev == NULL && scene_is_built(entry) && !(entry->flags & 0x10000) &&
            stage_entry_update(entry) < 0 && !removed) {
            removed = stage_entry_remove(stage, i);
        }
    }
    for (i = 0; i < 256; i++) {
        entry = stage->entryAt(i);
        if (entry == NULL) {
            continue;
        }
        if (scene_is_built(entry) && entry->prev == NULL && (entry->flags & 0x10000) &&
            stage_entry_update(entry) < 0 && !removed) {
            removed = stage_entry_remove(stage, i);
        }
    }
    if (stage->pendingCount) {
        stage_load_queued_clip(stage);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", stage_update);
#endif

/* Copies a transform member by member (pose_follow, entry_place_in_frame). */
static inline void UnkTransform_copy(Transform *dst, Transform *src) {
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->pos.w = src->pos.w;
    dst->rot.x = src->rot.x;
    dst->rot.y = src->rot.y;
    dst->rot.z = src->rot.z;
    dst->rot.w = src->rot.w;
    dst->scale.x = src->scale.x;
    dst->scale.y = src->scale.y;
    dst->scale.z = src->scale.z;
    dst->scale.w = src->scale.w;
    dst->flags = src->flags;
}

/* Scales a vector to length 1 (twice in entry_place_at_camera). */
static inline void UnkVec3_normalize(igVec3f *v) {
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

/* A little-endian word of a packed clip set (four copies). */
static inline s32 UnkLE32(u8 *p) {
    return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
}

/* Stops the entry in `slot` (if any): its clip finishes at its next wait. Inlined at the end
 * of stage_entry_stop_chain and in fader_delete. */
static inline void UnkStage_stopEntry(Stage *stage, s32 slot) {
    StageEntry *entry;
    Clip *clip;

    if (slot >= 0) {
        entry = stage->entries[slot];
        if (entry) {
            entry_set_flags(entry, 0x10000000, 1);
            clip = &g_stage->clips[entry->clip];
            if (clip->wait == 1) {
                clip->flags |= 0x400;
            }
        }
    }
}

/* The clip owned by `owner` that is in use and free to play, or 320. */
u32 stage_find_clip(Stage *stage, s32 owner) {
    return UnkStage_findClip(stage, owner);
}

/* The first clip in use whose word at 0x04 is `value`, or 320. */
#ifdef NON_MATCHING
u32 func_002AC750(Stage *stage, s32 value) {
    u32 i;

    for (i = 0; i < 320; i++) {
        Clip *clip = &stage->clips[i];
        if (clip && (clip->flags & 1) && clip->ref04._ptr == (igObject *)value) {
            break;
        }
    }
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AC750);
#endif

/* Starts a clip for `owner`: its own clip if it has a free one, else the first unused clip;
 * queues it (up to 4). Returns the clip number, or -1. */
s32 stage_start_clip(Stage *stage, s32 owner, u32 flags) {
    u32 i = UnkStage_findClip(stage, owner);
    u32 j;

    if (i < 320 && !(flags & 0x8000000)) {
        Clip *found = &stage->clips[i];
        u32 clipFlags = found->flags;
        if (!(clipFlags & 0xC60) && !(clipFlags & 0x8000000)) {
            return i;
        }
    }
    for (j = 0; j < 320; j++) {
        Clip *free = &stage->clips[j];
        if (free == NULL || !(free->flags & 1)) {
            break;
        }
    }
    if (j >= 320) {
        return -1;
    }
    clip_start(&stage->clips[j], owner, flags);
    if (stage->pendingCount < 4) {
        stage->pending[stage->pendingCount++] = j;
    }
    return j;
}

/* stage_start_clip for a clip given as data and size (stage_entry_create_data): reuses the owner's free
 * clip unless flags has 0x8000000, else takes the first unused clip and queues its load;
 * returns the clip number. */
s32 stage_start_clip_data(Stage *stage, s32 owner, u32 flags, void *data, s32 size) {
    u32 i = UnkStage_findClip(stage, owner);
    u32 j;
    Clip *clip;

    if (i < 320 && !(flags & 0x8000000)) {
        Clip *found = &stage->clips[i];
        u32 clipFlags = found->flags;
        if (!(clipFlags & 0xC60) && !(clipFlags & 0x8000000)) {
            return i;
        }
    }
    for (j = 0; j < 320; j++) {
        Clip *free = &stage->clips[j];
        if (free == NULL || !(free->flags & 1)) {
            break;
        }
    }
    if (j >= 320) {
        return -1;
    }
    clip = &stage->clips[j];
    clip_start(clip, owner, flags);
    clip_load_data(clip, data, size);
    return j;
}

/* stage_start_clip for a clip given as an object list (stage_entry_create_clip_list, stage_entry_create_list); returns
 * the clip number. */
s32 stage_start_clip_list(Stage *stage, s32 owner, u32 flags, igActor *list, igObject *src) {
    u32 i = UnkStage_findClip(stage, owner);
    u32 j;
    s32 k;
    s32 n;
    Clip *clip;

    if (i < 320 && !(flags & 0x8000000)) {
        Clip *found = &stage->clips[i];
        u32 clipFlags = found->flags;
        if (!(clipFlags & 0xC60) && !(clipFlags & 0x8000000)) {
            return i;
        }
    }
    for (j = 0; j < 320; j++) {
        Clip *free = &stage->clips[j];
        if (free == NULL || !(free->flags & 1)) {
            break;
        }
    }
    if (j >= 320) {
        return -1;
    }
    clip = &stage->clips[j];
    clip_start(clip, owner, flags);
    clip_set_content_take_pumps(clip, list, src);
    n = list->getParentCount();
    for (k = 0; k < n; k++) {
        func_00214590(list->getParent(0), list);
    }
    return j;
}

/* Calls clip_unlock on every clip in use (flag 1); the stage destructor calls it before the
 * clips are destroyed. */
void func_002ACC40(Stage *stage) {
    s32 i;

    for (i = 0; i < 320; i++) {
        if (stage->clips[i].flags & 1) {
            clip_unlock(&stage->clips[i]);
        }
    }
}

/* Loads the first queued clip: step 0 starts the load of its owner's data, step 1 waits
 * for it, hands it to the clip and drops the clip from the queue. */
void stage_load_queued_clip(Stage *stage) {
    Clip *clip;
    void *data;
    s32 i;

    if (stage->pendingCount == 0) {
        return;
    }
    clip = &stage->clips[stage->pending[0]];
    switch (stage->loadStep) {
    case 0:
        stage->load = file_load_start(0, (clip->owner >> 16) & 0xFF, clip->owner & 0xFFFF);
        if (stage->load < 0) {
            return;
        }
        stage->loadStep++;
    case 1:
        if (file_load_done(stage->load) == 0) {
            return;
        }
        if (stage_clips_loading(g_stage)) {
            return;
        }
        data = file_load_take(stage->load);
        clip_load_data(clip, data, file_load_size(stage->load));
        clip->data = data;
        clip->flags |= 0x10;
        stage->loadStep = 0;
        stage->pendingCount--;
        for (i = 0; i < stage->pendingCount; i++) {
            stage->pending[i] = stage->pending[i + 1];
        }
        break;
    }
}

/* Creates a stage entry in `slot` (or the first free slot from 16 when negative) with a
 * clip for `owner`; returns the slot, or -1. */
#ifdef NON_MATCHING
s32 stage_entry_create(Stage *stage, s32 slot, s32 owner, s32, s32, s32, u32 flags) {
    StageEntry *entry;
    u8 shown;

    if (slot >= 0) {
        if (stage->entries[slot]) {
            return -1;
        }
    } else {
        slot = UnkStage_freeSlot(stage);
        if (slot == 256) {
            return -1;
        }
    }
    entry = UnkStageEntry_new();
    stage->entries[slot] = entry;
    entry->clip = stage_start_clip(stage, owner, flags & 0xC8000040);
    UnkStage_initEntry(stage, entry, flags);
    shown = UnkStageClip_shown(&g_stage->clips[entry->clip]);
    if (shown) {
        scene_queue_build(entry);
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", stage_entry_create);
#endif

/* Assigns an object to an igRef<igTransform> (out-of-line inline) and returns the reference. */
igRef<igTransform> *func_002AD030(igRef<igTransform> *ref, igTransform *object) {
    *ref = object;
    return ref;
}

/* Assigns a node to an igRef<igAnimationModifier> (out-of-line inline) and returns the reference. */
igRef<igAnimationModifier> *func_002AD0B0(igRef<igAnimationModifier> *ref, igAnimationModifier *object) {
    *ref = object;
    return ref;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AD130);

/* igRef<igTransform>'s empty constructor (out-of-line inline). */
igRef<igTransform> *func_002AD170(igRef<igTransform> *ref) {
    ref->_ptr = NULL;
    return ref;
}

/* igRef<igAnimationModifier>'s empty constructor (out-of-line inline). */
igRef<igAnimationModifier> *func_002AD180(igRef<igAnimationModifier> *ref) {
    ref->_ptr = NULL;
    return ref;
}

/* The same body as stage_entry_create without its three unused arguments: creates an entry in
 * `slot` (or the first free slot from 16) with a clip for `owner`; returns the slot, or -1. */
#ifdef NON_MATCHING
s32 stage_entry_create_short(Stage *stage, s32 slot, s32 owner, u32 flags) {
    StageEntry *entry;
    u8 shown;

    if (slot >= 0) {
        if (stage->entries[slot]) {
            return -1;
        }
    } else {
        slot = UnkStage_freeSlot(stage);
        if (slot == 256) {
            return -1;
        }
    }
    entry = UnkStageEntry_new();
    stage->entries[slot] = entry;
    entry->clip = stage_start_clip(stage, owner, flags & 0xC8000040);
    UnkStage_initEntry(stage, entry, flags);
    shown = UnkStageClip_shown(&g_stage->clips[entry->clip]);
    if (shown) {
        scene_queue_build(entry);
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", stage_entry_create_short);
#endif

/* Creates an entry in `slot` (or the first free slot from 16) whose clip is loaded from data
 * and size (stage_start_clip_data); returns the slot, or -1. */
#ifdef NON_MATCHING
s32 stage_entry_create_data(Stage *stage, s32 slot, s32 owner, u32 flags, void *data, s32 size) {
    StageEntry *entry;
    u8 shown;

    if (slot >= 0) {
        if (stage->entries[slot]) {
            return -1;
        }
    } else {
        slot = UnkStage_freeSlot(stage);
        if (slot == 256) {
            return -1;
        }
    }
    entry = UnkStageEntry_new();
    stage->entries[slot] = entry;
    entry->clip = stage_start_clip_data(stage, owner, flags & 0xC8000040, data, size);
    UnkStage_initEntry(stage, entry, flags);
    shown = UnkStageClip_shown(&g_stage->clips[entry->clip]);
    if (shown) {
        scene_queue_build(entry);
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", stage_entry_create_data);
#endif

/* As stage_entry_create_list, with the owner reference of clip `source`'s array. */
#ifdef NON_MATCHING
s32 stage_entry_create_clip_list(Stage *stage, s32 slot, s32 owner, u32 flags, s32 source, igActor *list) {
    StageEntry *entry;
    u8 shown;

    if (slot >= 0) {
        if (stage->entries[slot]) {
            return -1;
        }
    } else {
        slot = UnkStage_freeSlot(stage);
        if (slot == 256) {
            return -1;
        }
    }
    entry = UnkStageEntry_new();
    stage->entries[slot] = entry;
    entry->clip = stage_start_clip_list(stage, owner, flags & 0xC8000040, list,
                                func_002AD8E0(&stage->clips[source]));
    UnkStage_initEntry(stage, entry, flags);
    shown = UnkStageClip_shown(&g_stage->clips[entry->clip]);
    if (shown) {
        scene_queue_build(entry);
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", stage_entry_create_clip_list);
#endif

/* Returns a copy of the owner reference of a clip's reference array (through refarray_get_owner). */
igRef<igActor> func_002AD8E0(Clip *clip) {
    return refarray_get_owner(clip->refs);
}

/* Returns a copy of the owner reference of a clip's reference array. */
igRef<igActor> refarray_get_owner(RefArray *array) {
    return array->owner;
}

/* Creates an entry in `slot` (or the first free slot from 16) whose clip is built from an
 * object list (stage_start_clip_list); returns the slot, or -1. */
#ifdef NON_MATCHING
s32 stage_entry_create_list(Stage *stage, s32 slot, s32 owner, u32 flags, igActor *list) {
    StageEntry *entry;
    u8 shown;

    if (slot >= 0) {
        if (stage->entries[slot]) {
            return -1;
        }
    } else {
        slot = UnkStage_freeSlot(stage);
        if (slot == 256) {
            return -1;
        }
    }
    entry = UnkStageEntry_new();
    stage->entries[slot] = entry;
    entry->clip = stage_start_clip_list(stage, owner, flags & 0xC8000040, list, NULL);
    UnkStage_initEntry(stage, entry, flags);
    shown = UnkStageClip_shown(&g_stage->clips[entry->clip]);
    if (shown) {
        scene_queue_build(entry);
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", stage_entry_create_list);
#endif

/* Removes the entry in `slot`, leaving a link to its clip that plays out; 1 if removed. */
s32 stage_entry_remove(Stage *stage, s32 slot) {
    StageEntry *entry = stage->entries[slot];
    StageLink *link;

    if (entry) {
        if (entry->flags & 0x400) {
            return 0;
        }
        anim_stop_in_range((u32)entry, (u32)&entry->end);
        if (entry->lights) {
            lightset_clear_anims(entry->lights);
        }
        if (g_effect_list) {
            effect_list_remove_id(g_effect_list, slot);
        }
        actor_remove_lights(entry);
        entry_show(entry, 0);
        actor_request_cancel(entry);
        scene_unlink(entry);
        entry->flags |= 0x400;
        link = (StageLink *)operator_new(0x18);
        if (link) {
            link = entryref_init(link, slot);
        }
        stage->links[slot] = link;
        stage->entries[slot] = NULL;
        stage->links[slot]->flags |= 0x400;
        func_0033BD10(stage->links[slot]);
        return 1;
    }
    return 0;
}

s32 stage_entry_stop(Stage *stage, s32 slot) {
    StageEntry *entry;
    Clip *clip;

    if (slot < 0) {
        return 1;
    }
    entry = stage->entries[slot];
    if (entry) {
        entry_set_flags(entry, 0x10000000, 1);
        clip = &g_stage->clips[entry->clip];
        if (clip->wait == 1) {
            clip->flags |= 0x400;
        }
    }
    return 0;
}

/* A draw pass over the shown entries (flag 2, not 0x10000000) that have a track: entry_apply_tint
 * on each (game_draw_frame). */
void stage_entries_apply_tint(Stage *stage) {
    s32 i;

    for (i = 0; i < 256; i++) {
        StageEntry *entry = stage->entryAt(i);
        if (entry && (entry->flags & 2) && !(entry->flags & 0x10000000) && entry->track) {
            entry_apply_tint(entry);
        }
    }
}

/* A draw pass over the entries scene_is_built accepts (not 0x10000000) that have a track:
 * entry_apply_colors on each (game_draw_frame). */
void stage_entries_apply_colors(Stage *stage) {
    s32 i;

    for (i = 0; i < 256; i++) {
        StageEntry *entry = stage->entryAt(i);
        if (entry && scene_is_built(entry) && !(entry->flags & 0x10000000) && entry->track) {
            entry_apply_colors(entry);
        }
    }
}

/* A draw pass over the entries scene_is_built accepts that have a track: actor_request_anim(entry,
 * index) on each (game_draw_frame). */
void stage_entries_request_anim(Stage *stage, s32 index) {
    s32 i;

    for (i = 0; i < 256; i++) {
        StageEntry *entry = stage->entryAt(i);
        if (entry && scene_is_built(entry) && entry->track) {
            actor_request_anim(entry, index);
        }
    }
}

/* Creates one entry per part of a packed clip set: `data` holds pairs of little-endian
 * offsets (start and end of each part, relative to the pair), ended by a zero end; without
 * data, one entry per existing clip of the owner `id` (its top byte counts the parts). The
 * entries after the first are chained to it (0x124/0x128) and follow it (pose_follow).
 * Returns the first entry's slot, or -1. */
#ifdef NON_MATCHING
s32 stage_entry_create_parts(Stage *stage, s32 slot, s32 id, u32 flags, u8 *data) {
    u8 mid = (id >> 16) & 0xFF;
    u8 part = (id >> 24) & 0xFF;
    u32 lo = id & 0xFFFF;
    s32 first = -1;
    s32 offset = 0;
    u8 *start;
    u8 *end;
    s32 index;
    s32 len;
    StageEntry *last;
    StageEntry *entry;

    for (;;) {
        if (data) {
            u8 *p = data + offset;
            start = p + UnkLE32(p);
            len = UnkLE32(p + 4);
            end = p + len + 4;
            if (len == 0) {
                break;
            }
            if (start == end) {
                offset += 4;
                continue;
            }
        } else {
            start = NULL;
            end = NULL;
            if (UnkStage_findClip(g_stage, ((part << 24) | (mid << 16) | lo) & 0x7FFFFFFF) == 320) {
                break;
            }
        }
        index = stage_entry_create_data(g_stage, slot, ((part << 24) | (mid << 16) | lo) & 0x7FFFFFFF,
                              flags, start, end - start);
        part++;
        if (index < 0) {
            break;
        }
        if (first == -1) {
            first = index;
            slot = -1;
        } else {
            entry = stage->entries[index];
            last = stage->entries[first];
            while (last->next) {
                last = last->next;
            }
            last->next = entry;
            entry->prev = last;
            entry = stage->entries[index];
            entry->follow = pose_follow;
            entry->leader = stage->entries[first];
            entry->pose.t.flags |= 3;
        }
        offset += 4;
    }
    return first;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", stage_entry_create_parts);
#endif

/* Creates the entry for part `*index` of a packed clip set (see stage_entry_create_parts) and advances
 * `*index`; returns its slot, or -1. */
#ifdef NON_MATCHING
s32 stage_entry_create_part(Stage *stage, s32 slot, s32 id, u32 flags, u8 *data, s32 arg5, s32 *index) {
    u8 mid = (id >> 16) & 0xFF;
    u32 lo = id & 0xFFFF;
    u8 *start;
    u8 *end;
    s32 len;
    s32 result;

    for (;;) {
        if (data) {
            u8 *p = data + *index * 4;
            start = p + UnkLE32(p);
            len = UnkLE32(p + 4);
            end = p + len + 4;
            if (len == 0) {
                return -1;
            }
            if (start != end) {
                break;
            }
        } else {
            start = NULL;
            end = NULL;
            if (UnkStage_findClip(g_stage, ((*index << 24) | (mid << 16) | lo) & 0x7FFFFFFF) == 320) {
                return -1;
            }
            break;
        }
    }
    result = stage_entry_create_data(g_stage, slot, ((*index << 24) | (mid << 16) | lo) & 0x7FFFFFFF, flags,
                           start, end - start);
    if (result < 0) {
        return -1;
    }
    (*index)++;
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", stage_entry_create_part);
#endif

/* Stops the entry in `slot` and the chain of entries linked after it (0x128): their clips
 * finish at their next wait. */
#ifdef NON_MATCHING
s32 stage_entry_stop_chain(Stage *stage, s32 slot) {
    StageEntry *next;
    StageEntry *entry;
    Clip *clip;
    s32 i;
    s32 j;

    if (stage->entries[slot] == NULL) {
        return 1;
    }
    next = stage->entries[slot]->next;
    if (next) {
        for (i = 0; i < 256; i++) {
            if (stage->entries[i] == next) {
                break;
            }
        }
        if (i == 256) {
            i = -1;
        }
        entry = stage->entries[i];
        if (entry) {
            if (stage_entry_get_next(entry)) {
                j = stage_find_entry(stage, stage_entry_next(entry));
                entry = stage->entries[j];
                if (entry) {
                    if (stage_entry_next(entry)) {
                        stage_entry_stop_chain(stage, stage_find_entry(stage, stage_entry_next(entry)));
                    }
                    stage_entry_stop(stage, j);
                }
            }
        }
        if (i >= 0) {
            entry = stage->entries[i];
            if (entry) {
                entry_set_flags(entry, 0x10000000, 1);
                clip = stage_get_clip(g_stage, stage_entry_clip(entry));
                if (clip_get_wait(clip) == 1) {
                    clip_set_flags(clip, 0x400);
                }
            }
        }
    }
    UnkStage_stopEntry(stage, slot);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", stage_entry_stop_chain);
#endif

/* ORs flags into a clip's flags. */
void clip_set_flags(Clip *clip, u32 flags) {
    clip->flags |= flags;
}

/* Returns a clip's wait value (stage_entry_stop_chain sets flag 0x400 when it is 1). */
s32 clip_get_wait(Clip *clip) {
    return clip->wait;
}

/* Returns clip `index` of the stage. */
Clip *stage_get_clip(Stage *stage, s32 index) {
    return &stage->clips[index];
}

/* Returns the entry's clip number. */
s32 stage_entry_clip(StageEntry *entry) {
    return entry->clip;
}

/* Returns the entry chained after this one (0x128). */
StageEntry *stage_entry_next(StageEntry *entry) {
    return entry->next;
}

/* Returns the entry chained after this one (0x128); a twin of stage_entry_next that
 * stage_entry_stop_chain uses as its test. */
StageEntry *stage_entry_get_next(StageEntry *entry) {
    return entry->next;
}

/* Copies the pose of `src` (a stage entry) to `pose` when `src` has one; 1 if copied, -1 when
 * `src` has none, 0 when `src` is not on the stage. */
#ifdef NON_MATCHING
s32 pose_follow(Pose *pose, StageEntry *src) {
    Pose scratch; /* constructed, never used */
    s32 i;

    if (src == NULL) {
        return 0;
    }
    for (i = 0; i < 256; i++) {
        if (g_stage->entries[i] == src) {
            break;
        }
    }
    if (i == 256) {
        i = -1;
    }
    if (i < 0) {
        return 0;
    }
    if (!(src->pose.t.flags & 0xB)) {
        return -1;
    }
    UnkTransform_copy(&pose->t, &src->pose.t);
    func_001D9F90(&pose->m, &src->pose.m);
    xform_build_matrix(pose, &pose->m);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", pose_follow);
#endif

/* 1 if a clip in use is still loading (flag 4). */
s32 stage_clips_loading(Stage *stage) {
    s32 i;

    for (i = 0; i < 320; i++) {
        u32 flags = stage->clips[i].flags;
        if (flags & 1) {
            bool loading = (flags & 4) ? 1 : 0;
            if (loading) {
                return 1;
            }
        }
    }
    return 0;
}

/* Gives the entry its node and object (made on first use) and passes `arg2` to the object
 * (virtual 0x8C). */
#ifdef NON_MATCHING
void entry_set_object_matrix(StageEntry *entry, void *arg1, igMatrix44f *matrix) {
    igAnimationModifier *node;
    igTransform *object;
    s32 value;

    if (entry->node == NULL) {
        if (entry->node) {
            igObjectRef::release(entry->node);
        }
        entry->node._ptr = ig_animation_modifier_instantiate_from_pool(0);
        if (entry->object) {
            igObjectRef::release(entry->object);
        }
        entry->object._ptr = ig_transform_instantiate_from_pool(0);
        object = entry->object;
        value = actor_remap_index(entry, arg1);
        node = entry->node;
        node->_boneIndex = value;
        node->_transform = object;
        node->_type = igAnimationModifier::kPre;
        func_00161B00(entry->model->_modifierList, entry->node);
    }
    entry->object->setM(*matrix);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", entry_set_object_matrix);
#endif

/* Returns a copy of the owner reference of a reference array. */
igRef<igActor> func_002AE880(RefArray *array) {
    return array->owner;
}

/* Searches the entry's root node for an igAttrSet through node_visit_tree with the callback
 * scene_node_set_depth_off and its data (the meaning of the search is not worked out). */
s32 func_002AE8B0(StageEntry *entry, s32 data) {
    return node_visit_tree(entry->root, _Meta__9igAttrSet, (void *)scene_node_set_depth_off, data);
}

/* Puts `entry` in the frame of the entry in `slot`. */
s32 entry_place_in_frame(StageEntry *entry, s32 slot) {
    igMatrix44f matrix;
    Pose pose;
    StageEntry *other;
    f32 color[4];

    other = g_stage->entries[slot];
    if (other == NULL) {
        return 0;
    }
    if (!(other->pose.t.flags & 0xB) && !(entry->pose.t.flags & 0xB)) {
        return -1;
    }
    UnkTransform_copy(&pose.t, &other->pose.t);
    func_001D9F90(&pose.m, &other->pose.m);
    color[0] = 1.0f;
    color[1] = 1.0f;
    color[2] = 1.0f;
    color[3] = 1.0f;
    xform_scale_to(&pose, color, 0, 0);
    xform_build_matrix(&pose, &matrix);
    xform_build_matrix(&entry->pose, &entry->pose.m);
    func_001D9B90(&entry->pose.m, &entry->pose.m, &matrix);
    return 1;
}

/* Puts `entry` between two stage entries (slots in the low and high halves of `pair`),
 * facing from the first to the second. */
#ifdef NON_MATCHING
s32 entry_place_between(StageEntry *entry, s32 pair) {
    igMatrix44f matrix;
    Pose pose;
    igVec4f dir;
    StageEntry *a;
    StageEntry *b;

    a = g_stage->entries[(u16)(pair & 0xFFFF)];
    b = g_stage->entries[(u16)(pair >> 16)];
    if (a == NULL || b == NULL) {
        return 0;
    }
    if (!(a->pose.t.flags & 0xB) && !(b->pose.t.flags & 0xB) && !(entry->pose.t.flags & 0xB)) {
        return -1;
    }
    dir.x = b->pose.t.pos.x - a->pose.t.pos.x;
    dir.y = b->pose.t.pos.y - a->pose.t.pos.y;
    dir.z = b->pose.t.pos.z - a->pose.t.pos.z;
    dir.w = b->pose.t.pos.w - a->pose.t.pos.w;
    dir.y = 0;
    xform_reset(&pose);
    xform_move_to(&pose, a, 0, 0);
    xform_face_direction(&pose, &dir, 0, 0);
    xform_build_matrix(&pose, &matrix);
    xform_build_matrix(&entry->pose, &entry->pose.m);
    func_001D9B90(&entry->pose.m, &entry->pose.m, &matrix);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", entry_place_between);
#endif

/* Places `entry` in front of the camera: `packed` holds four signed bytes, the x, y and z
 * offsets in the camera's frame and a scale change in percent; the entry gets the camera's
 * matrix turned by pi, moved by the offset, with its axes scaled. */
#ifdef NON_MATCHING
s32 entry_place_at_camera(StageEntry *entry, s32 packed) {
    igMatrix44f matrix;
    igVec4f offset;
    igVec4f moved;
    igVec3f axis;
    igVec4f *row;
    f32 scale;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    s32 i;
    u16 lo;
    u16 hi;

    offset.x = 0;
    offset.y = 0;
    offset.z = 0;
    offset.w = 0;
    lo = packed & 0xFFFF;
    hi = (packed >> 16) & 0xFFFF;
    offset.x += (s8)(lo & 0xFF);
    offset.y += (s8)((lo >> 8) & 0xFF);
    offset.z += (s8)(hi & 0xFF);
    scale = 1.0f + (s8)((hi >> 8) & 0xFF) / 100.0f;
    func_001D9F90(&matrix, &camera_nodes_get(g_camera_nodes, g_camera_nodes->current)->cur.pose.m);
    row = (igVec4f *)matrix.m[3];
    x = row->x;
    y = row->y;
    z = row->z;
    w = row->w;
    func_001DD370(&offset, &offset, &matrix);
    row = (igVec4f *)matrix.m[1];
    axis.x = row->x;
    axis.y = row->y;
    axis.z = row->z;
    UnkVec3_normalize(&axis);
    func_001DA850(&matrix, &axis, 3.141592f);
    moved.x = offset.x + x;
    moved.y = offset.y + y;
    moved.z = offset.z + z;
    moved.w = offset.w + w;
    row = (igVec4f *)matrix.m[3];
    row->x = moved.x;
    row->y = moved.y;
    row->z = moved.z;
    row->w = moved.w;
    for (i = 0; i < 3; i++) {
        row = (igVec4f *)matrix.m[i];
        axis.x = row->x;
        axis.y = row->y;
        axis.z = row->z;
        UnkVec3_normalize(&axis);
        if (scale != 0.0f) {
            axis.x *= scale;
            axis.y *= scale;
            axis.z *= scale;
        }
        row->x = axis.x;
        row->y = axis.y;
        row->z = axis.z;
    }
    func_001D9F90(&entry->pose.m, &matrix);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", entry_place_at_camera);
#endif

/* Turns `entry` to face the camera. */
s32 entry_face_camera(StageEntry *entry) {
    igVec4f dir;
    igMatrix44f matrix;
    igVec3f axis;
    igVec4f *row;

    func_001D9F90(&matrix, &camera_nodes_get(g_camera_nodes, g_camera_nodes->current)->cur.pose.m);
    row = (igVec4f *)matrix.m[1];
    axis.x = row->x;
    axis.y = row->y;
    axis.z = row->z;
    func_001DA850(&matrix, &axis, 3.141592f);
    func_001DD370(&dir, &D_00437420, &matrix);
    xform_face_direction(&entry->pose, &dir, 0, 0);
    return 0;
}

/* Gives `entry` the camera's heading turned by pi. */
s32 entry_take_camera_heading(StageEntry *entry) {
    f32 heading = xform_get_angles(&g_camera->cur.pose)->y;
    igVec4f *src = xform_get_angles(&entry->pose);
    igVec4f angles;

    angles.x = src->x;
    angles.y = src->y;
    angles.z = src->z;
    angles.w = src->w;
    angles.y = 3.141592f + heading;
    xform_turn_to_angles(&entry->pose, &angles, 0, 0);
    return 0;
}

/* Copies node `pair >> 16` of the entry in slot `pair & 0xFFFF` into `entry`'s matrix. */
#ifdef NON_MATCHING
s32 entry_copy_node_matrix(StageEntry *entry, u32 pair) {
    StageEntry *src = g_stage->entries[pair & 0xFFFF];
    igMatrix44f matrix;

    actor_node_matrix(src, &matrix, (pair >> 16) & 0xFFFF);
    func_001D9F90(&entry->pose.m, &matrix);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", entry_copy_node_matrix);
#endif

/* As entry_copy_node_matrix, the position only. */
#ifdef NON_MATCHING
s32 entry_copy_node_position(StageEntry *entry, s32 pair) {
    StageEntry *src = g_stage->entries[pair & 0xFFFF];
    igMatrix44f matrix;
    f32 *row;
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    actor_node_matrix(src, &matrix, (pair >> 16) & 0xFFFF);
    row = matrix.m[3];
    x = row[0];
    y = row[1];
    z = row[2];
    w = row[3];
    entry->pose.m.m[3][0] = x;
    entry->pose.m.m[3][1] = y;
    entry->pose.m.m[3][2] = z;
    entry->pose.m.m[3][3] = w;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", entry_copy_node_position);
#endif

/* As entry_copy_node_matrix, the position, with the source entry's heading. */
#ifdef NON_MATCHING
s32 entry_copy_node_position_heading(StageEntry *entry, s32 pair) {
    StageEntry *src = g_stage->entries[pair & 0xFFFF];
    igMatrix44f matrix;
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    actor_node_matrix(src, &matrix, (pair >> 16) & 0xFFFF);
    x = matrix.m[3][0];
    y = matrix.m[3][1];
    z = matrix.m[3][2];
    w = matrix.m[3][3];
    func_001D9A20(&entry->pose.m);
    func_001DA4B0(&entry->pose.m, 0.0f, xform_get_angles(&src->pose)->y, 0.0f);
    entry->pose.m.m[3][0] = x;
    entry->pose.m.m[3][1] = y;
    entry->pose.m.m[3][2] = z;
    entry->pose.m.m[3][3] = w;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", entry_copy_node_position_heading);
#endif

/* Fader's constructor. */
Fader *fader_construct(Fader *fader) {
    fader->target = -1;
    fader->slots[0].entry = -1;
    fader->slots[1].entry = -1;
    fader->slots[2].entry = -1;
    fader->slots[3].entry = -1;
    fader->slots[4].entry = -1;
    fader->slots[5].entry = -1;
    fader->slots[6].entry = -1;
    fader->slots[7].entry = -1;
    fader->interval = 0;
    fader->duration = 0;
    fader->timer = 0;
    fader->on = 0;
    fader->count = 0;
    fader->head = 0;
    fader->tail = 0;
    return fader;
}

/* Fader's deleting destructor: stops every live copy. */
Fader *fader_delete(Fader *fader, s32 flags) {
    s32 i;

    if (fader) {
        for (i = 0; i < 8; i++) {
            FadeSlot *slot = &fader->slots[i];
            if (slot->entry >= 0) {
                UnkStage_stopEntry(g_stage, slot->entry);
                slot->entry = -1;
            }
        }
        if ((s16)flags > 0) {
            func_0014F780(fader);
        }
    }
    return fader;
}

/* Sets the fader's target entry slot. */
void fader_set_target(Fader *fader, s32 target) {
    fader->target = target;
}

/* Starts the fader: sets its on bit and clears its timer. */
void fader_start(Fader *fader) {
    fader->on = 1;
    fader->timer = 0;
}

/* Makes a new copy of the fader's target entry; returns its slot. */
s32 fader_spawn(Fader *fader) {
    s32 slot;
    StageEntry *target = g_stage->entries[fader->target];
    StageEntry *entry;
    UnkTime time;
    s32 owner = actor_clip_owner(target);
    igActor *list = target->model;

    slot = stage_entry_create_list(g_stage, -1, owner, 0x20000020, list);
    entry = g_stage->entries[slot];
    actor_set_blend(entry, 0x40000000);
    if (target->node) {
        time = D_00415170;
        if (entry->model) {
            if (actor_build_remap(entry, &time, 1) > 0) {
                igMatrix44f matrix(target->object->_m);
                entry_set_object_matrix(entry, NULL, &matrix);
            }
        }
    }
    return slot;
}

/* Misses on the div hazard nops and branch-likely choices (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Releases an entry: clears its 0x10000000 flag and marks its record (state 1) with 0x400. */
static inline void releaseEntry(s32 id) {
    if (id >= 0) {
        StageEntry *entry = g_stage->entries[id];

        if (entry != NULL) {
            Clip *record;

            entry_set_flags(entry, 0x10000000, 1);
            record = &g_stage->clips[entry->clip];
            if (record->wait == 1) {
                record->flags |= 0x400;
            }
        }
    }
}

s32 fader_update(Fader *fader) {
    s32 i;

    if (fader->on) {
        if (fader->timer > D_004933A8) {
            fader->timer -= D_004933A8;
        } else {
            s32 next;

            fader->timer = 0;
            next = (fader->tail + 1) % fader->count;
            if (next != fader->head) {
                FadeSlot *slot = &fader->slots[next];
                StageEntry *entry;
                StageEntry *target;

                if (slot->entry >= 0) {
                    releaseEntry(slot->entry);
                }
                slot->entry = fader_spawn(fader);
                fader->slots[next].alpha = 1.0f;
                entry = g_stage->entries[slot->entry];
                target = g_stage->entries[fader->target];
                if (entry != NULL && target != NULL) {
                    u8 color[4];

                    actor_show_entry(entry, fader->target);
                    entry_show(entry, 1);
                    xform_move_to(&entry->pose, target, 0, 0);
                    xform_turn_to_angles(&entry->pose, xform_get_angles(&target->pose), 0, 0);
                    xform_scale_to(&entry->pose, &target->pose.t.scale.x, 0, 0);
                    actor_set_blend(entry, 0x40000000);
                    color[0] = 0x40;
                    color[1] = 0x80;
                    color[2] = 0xFF;
                    color[3] = 128.0f;
                    entry_chain_set_color(entry, color, 0, 0);
                    fader->tail = next;
                }
            }
            fader->timer = fader->interval;
        }
    }

    for (i = fader->head;; i++) {
        s32 count = fader->count;
        FadeSlot *slot;

        i %= count;
        slot = &fader->slots[i];
        if (slot->entry >= 0) {
            StageEntry *entry = g_stage->entries[slot->entry];

            if (entry != NULL) {
                f32 step = 1.0f * D_004933A8;
                f32 alpha = slot->alpha - step / fader->duration;

                if (alpha <= 0.0f) {
                    fader->head = (fader->head + 1) % count;
                    releaseEntry(slot->entry);
                    slot->entry = -1;
                } else {
                    slot->alpha = alpha;
                    entry_chain_set_alpha(entry, (s32)(128.0f * alpha), 0, 0);
                }
            }
        }
        if (i == fader->tail) {
            break;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", fader_update);
#endif

/* Sets the color of the scene's first drawable from game flag 0x454. */
s32 func_002AF8A0(Stage *stage) {
    if (stage->unk7618) {
        if (flag_test(0x454)) {
            D_00470B30->list->data[0]->unk5C(0xCB7355);
        } else {
            D_00470B30->list->data[0]->unk5C(0x3F940A);
        }
    }
    return 0;
}

/* Misses on the loop induction variable and short-loop padding (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Returns the first id in 0xE000..0xEFFF that no entry uses, or 0xFFFF. */
u16 entry_find_free_id(void) {
    s32 id;
    s32 i;

    for (id = 0xE000; id < 0xF000; id++) {
        for (i = 0; i < 256; i++) {
            StageEntry *entry = g_stage->entries[i];

            if (entry != NULL && entry->id == id) {
                break;
            }
        }
        if (i == 256) {
            return id;
        }
    }
    return 0xFFFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", entry_find_free_id);
#endif

/* The game's compiler compares the u16 with slt and biases the switch with lui/ori/add;
 * 2.3-991202 uses sltu and two addi (mechanism 1, docs/hard-functions.md). */
#ifdef NON_MATCHING
/* The id of one of eight slots (0xF000-0xF007); other ids below 0xE000 pass through and
 * 0xE000-0xEFFF give 0xFFFF. */
u16 special_id_get(u16 id) {
    if (id < 0xE000) {
        return id;
    }
    if (id < 0xF000) {
        return 0xFFFF;
    }
    switch (id) {
    case 0xF000:
        return g_script_data.regs[0].w;
    case 0xF001:
        return g_script_data.regs[1].w;
    case 0xF002:
        return g_script_data.regs[2].w;
    case 0xF003:
        return g_script_data.regs[3].w;
    case 0xF004:
        return g_script_data.regs[4].w;
    case 0xF005:
        return g_script_data.regs[5].w;
    case 0xF006:
        return g_script_data.regs[6].w;
    case 0xF007:
        return g_script_data.regs[7].w;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", special_id_get);
#endif

/* Mechanism 1 as special_id_get. */
#ifdef NON_MATCHING
/* Stores an id of 0xE000-0xEFFF in one of the eight slots. */
void special_id_set(u16 id, u16 slot) {
    if (id >= 0xE000 && id < 0xF000) {
        switch (slot) {
        case 0xF000:
            g_script_data.regs[0].w = id;
            break;
        case 0xF001:
            g_script_data.regs[1].w = id;
            break;
        case 0xF002:
            g_script_data.regs[2].w = id;
            break;
        case 0xF003:
            g_script_data.regs[3].w = id;
            break;
        case 0xF004:
            g_script_data.regs[4].w = id;
            break;
        case 0xF005:
            g_script_data.regs[5].w = id;
            break;
        case 0xF006:
            g_script_data.regs[6].w = id;
            break;
        case 0xF007:
            g_script_data.regs[7].w = id;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", special_id_set);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2AB7A0", func_002AFB60);

/* A memory file slot's deleting destructor (memfile_free's release of the slot). */
extern "C" MemFile *func_002AFB80(MemFile *file, s32 flags) {
    if (file != NULL) {
        if (file->name[0] != 0) {
            file->name[0] = 0;
            if (file->data) {
                if (file->data) {
                    func_0014F610(file->data);
                }
            }
            file->name[0] = 0;
        }
        if ((s16)flags > 0) {
            func_0014F780(file);
        }
    }
    return file;
}

/* Clears the byte at `obj` and returns it (an inline constructor left out of line). */
u8 *func_002AFC00(u8 *obj) {
    *obj = 0;
    return obj;
}
