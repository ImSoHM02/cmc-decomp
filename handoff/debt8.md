# debt8: shared prototypes and types (S11), the SDK header

S11 counts, main at 53f0affa -> this branch merged with it: total 358 -> 321, functions declared
in several units 337 -> 304, types defined twice 7 -> 5, local prototypes of header functions
14 -> 12. Every commit byte-identical with objdiff scores unchanged; linkcheck clean.

New header include/sdk/sdk.h (ruling cdraft41): SifDmaData, CdReadMode, CdFile (moved from
fileload.h) and the SIF, disc, fio, sceSdRemote and FlushCache prototypes, written from the
calls. sceCdRead's mode stays `void *`: game_2AFC10 passes &g_file_loader, whose first bytes
(0, 1, 0: unk000, D_00486FD1, D_00486FD2) are a CdReadMode, a field for a type lane.

Kept, with evidence: battle_obj_create's u8/u16 view in game_2E7D50 and game_2F8650; with the
definition's s32 form script_op_obj_create differs by 152 bytes (needs a Fakematches row).
game_2A7270 keeps image2d_bank_create: its guarded draft declares g_image2d_bank as void *.

Open: camera_node_set_points (both sides guarded drafts), math_angles_to_direction (igVec3f in
the definition, igVec4f in callers), entry_link_* (callers pass StageEntry.unk120, a type-lane
field), file_load_start/take, actor_set_card, xform_*, stage_lights_set/attach/detach_node
(callers pass views), __nw__FUi/__dl__FPv (7 units; no runtime header yet), the Ps2 views.
