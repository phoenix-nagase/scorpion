# Air Combat US programs
#   make setup DISC=/path/to/track01.bin   # extract (tools/extract.py)
#   make split                             # asm/ and the linker script
#   make                                   # build and verify
#   make progress
REGION      ?= usa
# The boot file's name, its entry point and the header's region string.
include config/$(REGION)/region.mk
LOAD_ADDR   := 0x80012000
SP_ADDR     := 0x801FFFF0
REGION_DEF  := -DREGION_$(shell echo $(REGION) | tr a-z A-Z)

PYTHON      := ./.venv/bin/python
CROSS       := mipsel-linux-gnu-
TOOLCHAIN   := tools/toolchain/gcc-2.6.3-psx
CPP         := $(TOOLCHAIN)/cpp
CC1         := $(TOOLCHAIN)/cc1
MASPSX_DIR  ?= tools/maspsx
MASPSX      := $(PYTHON) $(MASPSX_DIR)/maspsx.py

# The same options as [build] in stagecoach.toml: the tools compile a
# candidate with those.
SDATA_G     ?= 0
MASPSXFLAGS = --aspsx-version=2.21 -G$(SDATA_G)
CC1FLAGS    = -quiet -O0 -G$(SDATA_G)
CPPFLAGS    := -lang-c -undef -D__GNUC__=2 -D__GNUC_MINOR__=6 -Iinclude -Ibuild/$(REGION) $(REGION_DEF)
# A syntax-only pass with the host compiler first: cc1 2.6.3 crashes on an
# undeclared name where clang says what it is. SYNTAX_CHECK= skips it.
SYNTAX_CHECK = clang --target=mipsel-unknown-none-elf -std=gnu89 -fsyntax-only \
               -Iinclude -Ibuild/$(REGION) -D__GNUC__=2 -D__GNUC_MINOR__=6 $(REGION_DEF) -Wno-everything \
               -Werror=implicit-function-declaration -Werror=implicit-int \
               -Werror=incompatible-pointer-types -Werror=int-conversion

AS          := $(CROSS)as
LD          := $(CROSS)ld
OBJCOPY     := $(CROSS)objcopy
ASFLAGS      = -EL -march=r3000 -mabi=32 -I. -Iinclude -no-pad-sections -O0 -G0

CONFIG      := config/$(REGION)
BUILD       := build/$(REGION)
PROGRAMS    := main loader movie game gamevs stop missel tittle
SECONDARY   := $(filter-out main,$(PROGRAMS))
EXES        := $(BUILD)/$(VERSION) $(addprefix $(BUILD)/,$(addsuffix .exe,$(SECONDARY)))
HEADERS     := $(shell find include -name '*.h' 2>/dev/null)

# Keep input lists separate. The programs share addresses and symbol names.
OWNED_RODATA = $(foreach c,$(2),$(foreach s,rodata data sdata sbss bss,asm/$(REGION)/$(1)/data/$(basename $(notdir $(c))).$(s).s))
# A source common to several executables compiles once. Each link resolves
# its references against that program's symbol file.
SOURCES := $(shell $(PYTHON) tools/project.py sources --region $(REGION))
ifeq ($(strip $(SOURCES)),)
$(error Could not load source lists for $(REGION))
endif
define program_rules
C_$(1) := $(patsubst $(1):%,%,$(filter $(1):%.c,$(SOURCES)))
ASM_$(1) := $(shell find asm/$(REGION)/$(1) -name '*.s' -not -path '*/nonmatchings/*' 2>/dev/null | sort)
S_$(1) := $$(filter-out $$(call OWNED_RODATA,$(1),$$(C_$(1))),$$(ASM_$(1)))
OBJ_$(1) := $$(addprefix $(BUILD)/,$$(addsuffix .o,$$(S_$(1)) $$(C_$(1))))
$$(addprefix $(BUILD)/,$$(addsuffix .o,$$(C_$(1)))): $$(HEADERS) $(shell find asm/$(REGION)/$(1)/nonmatchings -name '*.s' 2>/dev/null)
$(BUILD)/$(1).undefined.ld: $(CONFIG)/undefined_funcs_auto$(2).txt $(CONFIG)/undefined_syms_auto$(2).txt
	@mkdir -p $$(@D)
	cat $$^ > $$@

$(BUILD)/$(1).elf: $$(OBJ_$(1)) $(BUILD)/$(1).undefined.ld $(CONFIG)/gp$(2).ld $(CONFIG)/$(1).ld
	$(LD) -EL --no-check-sections -T $(CONFIG)/gp$(2).ld -T $(BUILD)/$(1).undefined.ld \
	      -T $(CONFIG)/$(1).ld -Map $(BUILD)/$(1).map -o $$@ $$(OBJ_$(1))
endef
$(foreach p,$(PROGRAMS),$(eval $(call program_rules,$(p),$(if $(filter main,$(p)),,.$(p)))))

.PHONY: all setup split build verify clean distclean diff progress report test-gameplay
.DEFAULT_GOAL := all

# make 3.81 compares timestamps to the second: before a verified build,
# tools/stale.py removes what could be stale (not in a dry run).
ifneq ($(filter all verify,$(or $(MAKECMDGOALS),all)),)
ifeq ($(findstring n,$(firstword -$(MAKEFLAGS))),)
STALE := $(shell $(PYTHON) tools/stale.py $(REGION) >/dev/null || echo failed)
ifneq ($(STALE),)
$(error stale.py failed for $(REGION))
endif
endif
endif

all: verify

HOST_CC ?= cc
HOST_CFLAGS ?= -O2 -Wall -Wextra -Werror
test-gameplay:
	@mkdir -p $(BUILD)/tests
	@set -e; for p in game gamevs resources voice; do \
	    $(HOST_CC) -std=c11 -Iinclude $(HOST_CFLAGS) -UNDEBUG tests/$$p.c -o $(BUILD)/tests/$$p; \
	    $(BUILD)/tests/$$p; \
	done

setup:
	@test -n "$(DISC)" || { echo "usage: make setup DISC=/path/to/disc.bin"; exit 1; }
	$(PYTHON) tools/extract.py "$(DISC)"

$(BUILD)/src/bootmain.c.o $(BUILD)/src/disc_queue.c.o \
$(BUILD)/src/loader/dispatch.c.o $(BUILD)/src/loader/number.c.o $(BUILD)/src/loader/text.c.o: SDATA_G := 4
$(BUILD)/src/missel/menu_tasks.c.o $(BUILD)/src/missel/display.c.o: SDATA_G := 4
$(BUILD)/src/movie/stream.c.o: SDATA_G := 8

# The vector and arctangent divisions use trap instructions. Only the assembler
# needs MIPS II here. Keep cc1 on the R3000 target.
$(BUILD)/src/missel/vectors.c.o $(BUILD)/src/shared/fixed_atan2.c.o $(BUILD)/src/shared/stereo_note.c.o $(BUILD)/src/shared/gs_view.c.o $(BUILD)/src/shared/gs_light.c.o $(BUILD)/src/shared/track_meta.c.o $(BUILD)/src/shared/spu_control.c.o $(BUILD)/src/shared/sound_start.c.o $(BUILD)/src/shared/voice_assign.c.o $(BUILD)/src/shared/voice_play.c.o: MASPSXFLAGS := --aspsx-version=2.09 --expand-div -G0
$(BUILD)/src/missel/vectors.c.o $(BUILD)/src/shared/fixed_atan2.c.o $(BUILD)/src/shared/stereo_note.c.o $(BUILD)/src/shared/gs_view.c.o $(BUILD)/src/shared/gs_light.c.o $(BUILD)/src/shared/track_meta.c.o $(BUILD)/src/shared/spu_control.c.o $(BUILD)/src/shared/sound_start.c.o $(BUILD)/src/shared/voice_assign.c.o $(BUILD)/src/shared/voice_play.c.o: ASFLAGS := $(filter-out -march=%,$(ASFLAGS)) -march=mips2

# maspsx makes these uninitialized variables local. Export them for the
# assembly objects that still reference them.
$(BUILD)/src/loader/dispatch.c.o: EXPORT_SYMBOL := gLoaderFrameCount

$(BUILD)/src/shared/disc_search.c.o: EXPORT_SYMBOL := gDirectoryFiles
$(BUILD)/src/shared/disc_directory.c.o: EXPORT_SYMBOL := gDiscDirectories

O1_UNITS := game/drop_special game/drop_timed game/linked_effect game/attack \
            game/reset_attack_timer gamevs/trail_emitter game/distances gamevs/opponent_distance \
            gamevs/horizontal_distance game/aim_angles game/turret_angles gamevs/aim_angles \
            game/relative_angle gamevs/relative_angle game/guide_attack game/attack_target \
            game/reinforcement game/wing_motion game/missile game/guided_missile \
            game/ground_unit game/glow game/effects game/objects \
            game/debris game/select_maneuver game/mission_actions game/mission_parameters \
            game/player_flight gamevs/player_flight game/flight_normal game/flight_turn \
            game/flight_hit gamevs/flight_normal gamevs/flight_turn gamevs/flight_hit \
            game/init_grid gamevs/init_grid game/apply_turn game/flight_bounce \
            gamevs/apply_turn gamevs/flight_bounce game/flight_control game/flight_ending \
            gamevs/flight_control gamevs/flight_ending game/flight_recovery gamevs/flight_recovery \
            game/crash_motion game/flight_crash gamevs/crash_motion gamevs/flight_crash \
            game/stick_motion gamevs/stick_motion gamevs/flight_start game/flight_angles \
            gamevs/flight_angles game/level_pitch game/roll_control gamevs/level_pitch \
            gamevs/roll_control game/draw_hex game/column_labels game/memory_rows \
            gamevs/draw_hex gamevs/column_labels gamevs/memory_rows game/debug_text \
            game/draw_decimal gamevs/debug_text gamevs/draw_decimal game/restore_mission \
            game/debug_buttons game/debug_blink game/button_label gamevs/debug_buttons \
            gamevs/debug_blink gamevs/button_label game/memory_view gamevs/memory_view \
            game/pitch_control game/manual_control gamevs/pitch_control gamevs/manual_control \
            game/gun_burst game/launch_missile gamevs/gun_burst gamevs/launch_missile \
            game/bearing game/flight_sound game/aim_scan game/warning_tiles \
            game/atlas_frame game/ending_input gamevs/bearing gamevs/flight_sound \
            gamevs/aim_scan gamevs/warning_tiles gamevs/atlas_frame gamevs/ending_input \
            game/launch_projectile gamevs/launch_projectile game/burst_attack game/bomb_attack \
            game/check_health game/timed_attack game/falling_object game/trail_object \
            game/rotating_object game/turret game/update_shadow gamevs/update_shadow \
            game/update_projectile game/sample_height gamevs/sample_height game/compute_velocity \
            game/terrain_bounds tittle/scoreboard tittle/confirm tittle/scoremenu \
            shared/menu_tim shared/menu_update tittle/resources tittle/screen_init \
            tittle/characters tittle/character_init tittle/font_init tittle/score_entries \
            tittle/score_file tittle/binding_defaults tittle/binding_swap tittle/binding_remap \
            tittle/binding_remap_alt tittle/bindings tittle/bindings_alt tittle/binding_icons \
            tittle/binding_icons_alt tittle/text tittle/buttons stop/rows \
            stop/blit stop/scroll stop/script shared/menu_pan \
            stop/camera tittle/camera stop/resources stop/debug \
            stop/screen_init stop/main stop/frame stop/exit \
            stop/repeat stop/pad tittle/scroll tittle/binding_slots \
            tittle/score_script tittle/start_pad tittle/mode tittle/startup \
            tittle/settings tittle/reset tittle/main tittle/frame \
            tittle/dispatch tittle/debug tittle/windows tittle/draw_font \
            tittle/draw_glyphs tittle/bank tittle/draw_object tittle/print_stats \
            tittle/draw_stats tittle/calibration tittle/main_menu shared/disc_prepare \
            shared/disc_update \
            game/camera gamevs/camera game/object_flash game/create_flash \
            game/trails game/create_glow game/timed_effect gamevs/static_trail \
            gamevs/object_flash gamevs/create_flash gamevs/trails gamevs/create_glow \
            game/play_cues gamevs/play_cues game/effect_link game/cue_timer \
            game/view_sound game/fade_mix game/relocate_textures game/texture_pack \
            gamevs/fade_mix gamevs/relocate_textures gamevs/texture_pack game/resource_sum \
            game/transform game/hud_sprite gamevs/transform gamevs/hud_sprite \
            game/projectiles game/mission_setup game/markers game/labels \
            game/reticle game/grid gamevs/labels gamevs/reticle \
            game/aim_limits game/narrow_cone gamevs/narrow_cone game/object_header \
            game/range game/find_opponent game/maneuver game/tracking \
            game/stop_cues gamevs/stop_cues game/text_buffers game/radar \
            gamevs/text_buffers gamevs/radar game/spawn game/glyph_queue \
            game/load_texture gamevs/load_texture game/aim_ring game/draw_text \
            gamevs/aim_ring gamevs/draw_text game/init_ring gamevs/init_ring \
            game/special_object game/save_mission tittle/title_object tittle/lines_a \
            tittle/lines_b tittle/title_scripts tittle/sprites_a tittle/sprites_b \
            tittle/sprites_c tittle/sprites_d tittle/labels tittle/input \
            tittle/chains tittle/font tittle/score tittle/ops \
            shared/menu_playlist shared/menu_stop tittle/selection tittle/options \
            tittle/selection_alt tittle/options_alt \
            game/release shared/multiply gamevs/release gamevs/controls \
            game/flash gamevs/glow game/speed game/order \
            game/bonus game/unlock game/threat game/count \
            gamevs/spawn game/reset \
            game/view game/gun gamevs/view gamevs/gun \
            game/controls game/target game/drift gamevs/drift \
            gamevs/flash gamevs/order \
            tittle/menu_draw tittle/rows tittle/campaign gamevs/players \
            gamevs/tint gamevs/sprite_index \
            game/damping gamevs/damping tittle/script tittle/animation shared/disc_ready \
            shared/hud shared/sound_slots game/motion gamevs/motion tittle/save shared/pad \
            game/pools gamevs/pools tittle/pair tittle/pair_alt
O1_OBJECTS := $(O1_UNITS:%=$(BUILD)/src/%.c.o)
$(O1_OBJECTS): CC1FLAGS += -O1
SCHEDULED_UNITS := game/drop_special game/drop_timed gamevs/trail_emitter game/guide_attack game/debris game/flight_normal game/init_grid gamevs/init_grid game/flight_ending game/restore_mission game/atlas_frame gamevs/atlas_frame game/burst_attack game/bomb_attack game/falling_object game/rotating_object game/turret game/update_shadow gamevs/update_shadow game/update_projectile game/sample_height gamevs/sample_height game/compute_velocity game/terrain_bounds shared/disc_update game/view_sound game/relocate_textures gamevs/relocate_textures game/spawn \
                   game/draw_text gamevs/draw_text game/save_mission game/release \
                   gamevs/release gamevs/controls shared/multiply game/flash \
                   gamevs/glow game/speed game/order game/bonus \
                   game/unlock game/threat game/count gamevs/spawn \
                   game/reset
$(SCHEDULED_UNITS:%=$(BUILD)/src/%.c.o) \
$(BUILD)/src/game/controls.c.o $(BUILD)/src/game/drift.c.o \
$(BUILD)/src/gamevs/drift.c.o $(BUILD)/src/gamevs/flash.c.o $(BUILD)/src/gamevs/order.c.o: CC1FLAGS += -fschedule-insns2

O2_UNITS := shared/fade_in shared/fade_out shared/tempo_step shared/encode_envelope \
            shared/stop_voice shared/stereo_note shared/voice_attributes shared/track_event \
            shared/spu_transfer_mode shared/spu_reset_dma shared/track_control shared/sequence_hold \
            shared/stream_transfer shared/spu_input_volume shared/sequence_fade shared/sequence_playback \
            shared/track_meta shared/tone_parameter shared/track_volume shared/voice_choose \
            shared/noise_voice shared/sound_registers shared/voice_init shared/voice_bend \
            shared/spu_control shared/sound_tick_mode shared/program_voice_pitch shared/sequence_note_off \
            shared/program_voice_off shared/sound_start shared/noise_key shared/voice_sample \
            shared/sample_key shared/voice_play shared/voice_assign shared/sequence_note_start \
            shared/reverb_clear shared/reverb_apply shared/spu_malloc shared/voice_flush \
            shared/pad_state missel/scoreboard missel/scoremenu missel/score_entries \
            missel/score_file missel/text missel/font_init missel/font \
            missel/audio_options missel/finish missel/prompt missel/reset_campaign \
            missel/advance missel/step missel/view missel/update \
            missel/flip missel/render missel/main missel/setup \
            missel/characters missel/draw_characters missel/labels missel/draw_labels \
            missel/reset_objects shared/card_save shared/card_events shared/card_files \
            missel/glyph_upload missel/glyph_layout missel/audio missel/task_sort \
            missel/task_update missel/task_queue missel/task_init missel/task_transform \
            missel/task_bodies missel/task_draw missel/map_icons missel/price_panel \
            missel/offer_panel missel/wheel_icons shared/rotation_lookup shared/rotation_zyx \
            shared/rotation_axes shared/gs_apply_rotation shared/gs_apply_rotation_std shared/gs_ot_work \
            shared/gs_sort_box shared/gs_init_node shared/gs_node_stack shared/gs_reset \
            shared/gs_color_transform shared/gs_sort_line shared/gs_compose shared/gs_triangles \
            shared/gs_link_model shared/gs_buffer_setup shared/gs_clear shared/gs_view \
            shared/gs_prepare_view shared/gs_screen_transform shared/gs_world_transform shared/gs_set_view2 \
            shared/gs_link_object shared/gs_init_scale shared/gs_set_scale shared/gs_set_offset \
            shared/gs_active_buffer shared/gs_single shared/gs_light shared/gs_init_graph \
            shared/gs_draw_offset shared/gs_swap shared/gs_sort_polygon shared/gs_link_primitive \
            shared/gs_sort_model_batch shared/gs_sort_node_batch shared/gs_trig shared/gs_trig_std \
            shared/gs_axis_rotation shared/gs_axis_frame shared/gs_near_identity shared/stream_ready \
            shared/debug_font shared/disc_seek shared/disc_play shared/gs_batch_color_ft3 \
            loader/glyphs loader/hex loader/button loader/images \
            loader/actor_tasks loader/actor loader/requests loader/resources \
            shared/sound_bank_complete loader/choose_files loader/border loader/fly \
            loader/scroll loader/player loader/target loader/bonus \
            loader/flight_init \
            shared/voice_volume shared/voice_clear shared/voice_silence shared/voice_reset \
            shared/sound_select shared/sound_levels shared/sound_envelope shared/sequence_tick \
            shared/spu_state shared/spu_reverb_params shared/track_delta shared/track_pause \
            shared/sequence_table shared/spu_init shared/spu_coalesce shared/sequence_note \
            shared/sequence_bend shared/voice_pitch shared/sound_reverb shared/master_volume \
            shared/bank_transfer shared/manual_note_off shared/manual_bend missel/demo \
            missel/nodes missel/alloc missel/groups missel/score \
            shared/cd_begin shared/disc_path shared/disc_entries shared/gpu_display_start \
            shared/model_primitive shared/gpu_reset shared/model_decode shared/fixed_atan2 \
            shared/gs_dispatch shared/gs_sort shared/gs_linked shared/gs_divide_f3 \
            shared/gs_divide_f4 shared/gs_divide_g3 shared/gs_divide_g4 shared/gs_divide_ft3 \
            shared/gs_divide_ft4 shared/gs_divide_gt3 shared/gs_divide_gt4 shared/gs_batch_f3 \
            shared/gs_batch_f4 shared/gs_batch_g3 shared/gs_batch_g4 shared/gs_batch_ft4 \
            shared/gs_batch_gt3 shared/gs_batch_gt4 shared/gs_batch_ft3 \
            shared/cd_drive shared/cd_events shared/cd_retry shared/cd_sector_ready \
            shared/cd_request shared/model_open shared/model_read shared/texture_upload \
            shared/gpu_defaults shared/rotation shared/gpu_put shared/gpu_display \
            shared/gpu_set shared/gpu_clear shared/gpu_load shared/gpu_store \
            shared/gpu_forward shared/sequence_mode shared/sequence_reset shared/sequence_stop \
            shared/spu_driver shared/sound_bank shared/sound_tone shared/sound_attributes \
            shared/sound_mix shared/sequence_rewind shared/sequence_play shared/spu_transfer \
            shared/spu_registers shared/spu_memory shared/spu_blocks shared/spu_status \
            shared/spu_write shared/cd_send shared/cd_service shared/interrupt \
            shared/dma_interrupt shared/trig shared/fixed_log shared/fixed_atan \
            shared/spu_manual shared/spu_callback shared/spu_tx shared/spu_dma \
            shared/spu_common shared/spu_configure shared/fixed_sqrt shared/sequence_advance \
            shared/cd_wait shared/cd_mix shared/cd_check shared/cd_dma \
            shared/dma_init shared/vblank shared/vsync shared/gpu_otc \
            shared/gpu_driver shared/sound_tick shared/sound_open shared/sound_program \
            shared/sequence_tone shared/sequence_control shared/sequence_delta game/wait \
            shared/gpu_draw shared/gpu_encoders missel/vectors missel/object \
            missel/background \
            shared/cd_init shared/disc_sector shared/disc_name shared/stream_ring \
            shared/stream_mode shared/stream_range shared/gpu_page shared/gpu_debug \
            shared/gpu_prim shared/gpu_environments shared/gpu_queue shared/gpu_order \
            shared/gpu_images shared/texture shared/gpu_reverse missel/widget \
            missel/menu_tasks shared/disc_search shared/disc_directory shared/stream_dma \
            shared/stream_release shared/stream_get shared/stream_clear missel/campaign \
            missel/display missel/lights missel/scene \
            shared/callback shared/stream_copy shared/clear_interrupt shared/clear_dma shared/clear_vblank \
            loader/dispatch loader/number loader/text \
            shared/save_compare missel/save missel/selection movie/stream \
            shared/clut shared/cd_api shared/cd_control shared/cd_read shared/cd_stream shared/cd_pos
O2_OBJECTS := $(O2_UNITS:%=$(BUILD)/src/%.c.o)
$(O2_OBJECTS): CC1FLAGS += -O2

# Run splat serially because it writes shared include files.
split:
	@set -e; for p in $(PROGRAMS); do \
	    rm -rf asm/$(REGION)/$$p $(CONFIG)/$$p.ld; \
	    $(PYTHON) -m splat split $(CONFIG)/$$p.yaml; \
	done

# Secondary programs contain SDK division traps decoded as tge by splat.
# Accept that encoding for generated assembly only. Keep C on R3000.
$(BUILD)/asm/$(REGION)/main/%.s.o: AS_ARCH = -march=r3000
AS_ARCH = -march=mips2
$(BUILD)/%.s.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(filter-out -march=%,$(ASFLAGS)) $(AS_ARCH) -o $@ $<

EPILOGUE_UNITS := game/drop_special game/drop_timed game/linked_effect game/attack gamevs/trail_emitter game/distances gamevs/opponent_distance gamevs/horizontal_distance game/aim_angles game/turret_angles gamevs/aim_angles game/relative_angle gamevs/relative_angle game/guide_attack game/attack_target game/reinforcement game/wing_motion game/missile game/guided_missile game/ground_unit game/effects game/objects game/debris game/mission_parameters game/player_flight gamevs/player_flight game/flight_normal game/flight_turn game/flight_hit gamevs/flight_normal gamevs/flight_turn gamevs/flight_hit game/init_grid gamevs/init_grid game/apply_turn game/flight_bounce gamevs/apply_turn gamevs/flight_bounce game/flight_control game/flight_ending gamevs/flight_control gamevs/flight_ending game/flight_recovery gamevs/flight_recovery game/crash_motion game/flight_crash gamevs/crash_motion gamevs/flight_crash gamevs/flight_start game/flight_angles gamevs/flight_angles game/roll_control gamevs/roll_control game/draw_hex game/column_labels game/memory_rows gamevs/draw_hex gamevs/column_labels gamevs/memory_rows game/draw_decimal gamevs/draw_decimal game/debug_blink game/button_label gamevs/debug_blink gamevs/button_label game/memory_view gamevs/memory_view game/pitch_control game/manual_control gamevs/pitch_control gamevs/manual_control game/gun_burst game/launch_missile gamevs/gun_burst gamevs/launch_missile game/bearing game/flight_sound game/aim_scan game/warning_tiles game/atlas_frame game/ending_input gamevs/bearing gamevs/flight_sound gamevs/aim_scan gamevs/warning_tiles gamevs/atlas_frame gamevs/ending_input game/launch_projectile gamevs/launch_projectile game/burst_attack game/bomb_attack game/timed_attack game/falling_object game/trail_object game/rotating_object game/turret game/update_shadow gamevs/update_shadow game/update_projectile game/compute_velocity shared/disc_seek shared/disc_prepare shared/disc_play shared/disc_update game/camera gamevs/camera game/object_flash game/create_flash \
                  game/trails game/create_glow game/timed_effect gamevs/static_trail \
                  gamevs/object_flash gamevs/create_flash gamevs/trails gamevs/create_glow \
                  game/play_cues gamevs/play_cues game/effect_link game/view_sound \
                  game/relocate_textures game/texture_pack gamevs/relocate_textures gamevs/texture_pack \
                  game/resource_sum game/transform game/hud_sprite gamevs/transform \
                  gamevs/hud_sprite game/projectiles game/mission_setup game/markers \
                  game/labels game/reticle game/grid gamevs/labels \
                  gamevs/reticle game/aim_limits game/narrow_cone gamevs/narrow_cone \
                  game/find_opponent game/maneuver game/tracking game/stop_cues \
                  gamevs/stop_cues game/text_buffers game/radar gamevs/text_buffers \
                  gamevs/radar game/glyph_queue game/load_texture gamevs/load_texture \
                  game/aim_ring game/draw_text gamevs/aim_ring gamevs/draw_text \
                  game/init_ring gamevs/init_ring game/special_object
$(EPILOGUE_UNITS:%=$(BUILD)/src/%.c.o): scripts/epilogue.py
$(EPILOGUE_UNITS:%=$(BUILD)/src/%.c.o): SCHEDULE_RETURN := 1

TAIL_UNITS := shared/fade_in shared/fade_out shared/tempo_step shared/voice_attributes
$(TAIL_UNITS:%=$(BUILD)/src/%.c.o): scripts/tails.py
$(TAIL_UNITS:%=$(BUILD)/src/%.c.o): SHARE_TAIL := 1
$(TAIL_UNITS:%=$(BUILD)/src/%.c.o): MASPSXFLAGS += --expand-div

PROLOGUE_UNITS := game/drop_special game/drop_timed gamevs/trail_emitter game/guide_attack game/debris game/flight_normal game/flight_ending game/burst_attack game/bomb_attack game/falling_object game/rotating_object game/turret game/update_shadow gamevs/update_shadow game/update_projectile game/compute_velocity shared/gs_batch_color_ft3
$(PROLOGUE_UNITS:%=$(BUILD)/src/%.c.o): scripts/prologue.py
$(PROLOGUE_UNITS:%=$(BUILD)/src/%.c.o): SHARE_PROLOGUE := 1

$(BUILD)/src/missel/scoremenu.c.o: tools/gpextern.py
$(BUILD)/src/missel/scoremenu.c.o: SDATA_G := 4
$(BUILD)/src/missel/scoremenu.c.o: GP_EXTERNS := gScoreConfirmationChoice gScoreConfirmation gScoreSlot gScoreCount gScoreSaveState

$(BUILD)/src/missel/score_file.c.o: tools/gpextern.py
$(BUILD)/src/missel/score_file.c.o: SDATA_G := 4
$(BUILD)/src/missel/score_file.c.o: GP_EXTERNS := gScoreWaitState gScoreWaitFrames gScoreFileState gScoreCount gScoreSlot gScoreRunDelay

$(BUILD)/src/missel/font.c.o: tools/gpextern.py
$(BUILD)/src/missel/font.c.o: SDATA_G := 4
$(BUILD)/src/missel/font.c.o: GP_EXTERNS := gTitleFontPage gTitleFontClutX gTitleFontClutY gTitleFontWidth gTitleFontHeight gTitleFontScale gTitleFontU gTitleFontV gTitleFontRotation gTitleFontColor

$(BUILD)/src/missel/audio_options.c.o: tools/gpextern.py
$(BUILD)/src/missel/audio_options.c.o: SDATA_G := 4
$(BUILD)/src/missel/audio_options.c.o: GP_EXTERNS := gSelectionNewAircraft gSelectionNewWingmen

$(BUILD)/src/missel/finish.c.o: tools/gpextern.py
$(BUILD)/src/missel/finish.c.o: SDATA_G := 4
$(BUILD)/src/missel/finish.c.o: GP_EXTERNS := gSelectionExitTimer gSelectionNextMode gSelectionNextScreen

$(BUILD)/src/missel/reset_campaign.c.o: tools/gpextern.py
$(BUILD)/src/missel/reset_campaign.c.o: SDATA_G := 4
$(BUILD)/src/missel/reset_campaign.c.o: GP_EXTERNS := gSelectionNewAircraft gSelectionNewWingmen

$(BUILD)/src/missel/advance.c.o: tools/gpextern.py
$(BUILD)/src/missel/advance.c.o: SDATA_G := 4
$(BUILD)/src/missel/advance.c.o: GP_EXTERNS := gSelectionNewAircraft gSelectionNewWingmen

$(BUILD)/src/missel/step.c.o: tools/gpextern.py
$(BUILD)/src/missel/step.c.o: SDATA_G := 4
$(BUILD)/src/missel/step.c.o: GP_EXTERNS := gSelectionNextMode gSelectionNextScreen gSelectionPadDelay gSelectionResetPad gSelectionStartDelay gSelectionStep

$(BUILD)/src/missel/update.c.o: tools/gpextern.py
$(BUILD)/src/missel/update.c.o: SDATA_G := 4
$(BUILD)/src/missel/update.c.o: GP_EXTERNS := gSelectionPaused

$(BUILD)/src/missel/flip.c.o: tools/gpextern.py
$(BUILD)/src/missel/flip.c.o: SDATA_G := 4
$(BUILD)/src/missel/flip.c.o: GP_EXTERNS := gSelectionFrames gSelectionTimeCount

$(BUILD)/src/missel/render.c.o: tools/gpextern.py
$(BUILD)/src/missel/render.c.o: SDATA_G := 4
$(BUILD)/src/missel/render.c.o: GP_EXTERNS := gSelectionTimeCount

$(BUILD)/src/missel/main.c.o: tools/gpextern.py
$(BUILD)/src/missel/main.c.o: SDATA_G := 4
$(BUILD)/src/missel/main.c.o: GP_EXTERNS := gSelectionDone gSelectionDrawEnd gSelectionDrawStart gSelectionFrameFlag

$(BUILD)/src/missel/setup.c.o: tools/gpextern.py
$(BUILD)/src/missel/setup.c.o: SDATA_G := 4
$(BUILD)/src/missel/setup.c.o: GP_EXTERNS := gSelectionPadLock

$(BUILD)/src/missel/labels.c.o: tools/gpextern.py
$(BUILD)/src/missel/labels.c.o: SDATA_G := 4
$(BUILD)/src/missel/labels.c.o: GP_EXTERNS := gSelectionLabelBuffer

$(BUILD)/src/missel/draw_labels.c.o: tools/gpextern.py
$(BUILD)/src/missel/draw_labels.c.o: SDATA_G := 4
$(BUILD)/src/missel/draw_labels.c.o: GP_EXTERNS := gSelectionLabelBuffer

$(BUILD)/src/missel/reset_objects.c.o: tools/gpextern.py
$(BUILD)/src/missel/reset_objects.c.o: SDATA_G := 4
$(BUILD)/src/missel/reset_objects.c.o: GP_EXTERNS := gSelectionObjectCount gSelectionTaskCount

$(BUILD)/src/shared/card_save.c.o: tools/gpextern.py
$(BUILD)/src/shared/card_save.c.o: SDATA_G := 8
$(BUILD)/src/shared/card_save.c.o: GP_EXTERNS := gSaveCardPort

$(BUILD)/src/shared/card_events.c.o: tools/gpextern.py
$(BUILD)/src/shared/card_events.c.o: SDATA_G := 8
$(BUILD)/src/shared/card_events.c.o: GP_EXTERNS := gCardLoaded gCardLoaded2 gCardLoadResult gCardFile gCardResult gCardPending gCardDoneEvent gCardErrorEvent gCardTimeoutEvent gCardChangedEvent gCardHwDoneEvent gCardHwErrorEvent gCardHwTimeoutEvent gCardHwChangedEvent

$(BUILD)/src/shared/card_files.c.o: tools/gpextern.py
$(BUILD)/src/shared/card_files.c.o: SDATA_G := 8
$(BUILD)/src/shared/card_files.c.o: GP_EXTERNS := gCardLoadResult gCardFile gCardResult

$(BUILD)/src/missel/glyph_upload.c.o: tools/gpextern.py
$(BUILD)/src/missel/glyph_upload.c.o: SDATA_G := 4
$(BUILD)/src/missel/glyph_upload.c.o: GP_EXTERNS := gSelectionLabelBuffer

$(BUILD)/src/missel/audio.c.o: tools/gpextern.py
$(BUILD)/src/missel/audio.c.o: SDATA_G := 4
$(BUILD)/src/missel/audio.c.o: GP_EXTERNS := gSelectionDiscTrack gSelectionMixLL gSelectionMono gSelectionMusicArgument gSelectionMusicCdMode gSelectionMusicCommand gSelectionMusicCurrent gSelectionMusicEnded gSelectionMusicFlag gSelectionMusicIndex gSelectionMusicMode gSelectionMusicRequest gSelectionMusicRetry gSelectionMusicStep gSelectionMusicSubstep gSelectionMutedLL gSelectionTrackCount gSelectionTrackInfo

$(BUILD)/src/missel/task_sort.c.o: tools/gpextern.py
$(BUILD)/src/missel/task_sort.c.o: SDATA_G := 4
$(BUILD)/src/missel/task_sort.c.o: GP_EXTERNS := gSelectionTaskCount

$(BUILD)/src/missel/task_update.c.o: tools/gpextern.py
$(BUILD)/src/missel/task_update.c.o: SDATA_G := 4
$(BUILD)/src/missel/task_update.c.o: GP_EXTERNS := gSelectionTaskCount

$(BUILD)/src/missel/task_queue.c.o: tools/gpextern.py
$(BUILD)/src/missel/task_queue.c.o: SDATA_G := 4
$(BUILD)/src/missel/task_queue.c.o: GP_EXTERNS := gSelectionObjectCount gSelectionTaskCount

$(BUILD)/src/missel/task_transform.c.o: tools/gpextern.py
$(BUILD)/src/missel/task_transform.c.o: SDATA_G := 8
$(BUILD)/src/missel/task_transform.c.o: GP_EXTERNS := gSelectionProjectionInput gSelectionProjectionAngles

$(BUILD)/src/missel/task_bodies.c.o: tools/gpextern.py
$(BUILD)/src/missel/task_bodies.c.o: SDATA_G := 4
$(BUILD)/src/missel/task_bodies.c.o: GP_EXTERNS := gSelectionZeroPoint

$(BUILD)/src/missel/task_draw.c.o: tools/gpextern.py
$(BUILD)/src/missel/task_draw.c.o: SDATA_G := 4
$(BUILD)/src/missel/task_draw.c.o: GP_EXTERNS := gSelectionObjectCount gSelectionModelScratch

$(BUILD)/src/missel/map_icons.c.o: tools/gpextern.py
$(BUILD)/src/missel/map_icons.c.o: SDATA_G := 4
$(BUILD)/src/missel/map_icons.c.o: GP_EXTERNS := gSelectionMapArrowId gSelectionMapBaseId gSelectionMapCursor gSelectionMapCursorId gSelectionMapLinkId gSelectionMapMarkerId gSelectionMapSiteId

$(BUILD)/src/missel/offer_panel.c.o: tools/gpextern.py
$(BUILD)/src/missel/offer_panel.c.o: SDATA_G := 4
$(BUILD)/src/missel/offer_panel.c.o: GP_EXTERNS := gSelectionOfferAltId gSelectionOfferId

$(BUILD)/src/missel/wheel_icons.c.o: tools/gpextern.py
$(BUILD)/src/missel/wheel_icons.c.o: SDATA_G := 4
$(BUILD)/src/missel/wheel_icons.c.o: GP_EXTERNS := gSelectionWheelIconId gSelectionWheelId

$(BUILD)/src/shared/gs_triangles.c.o: tools/gpextern.py
$(BUILD)/src/shared/gs_triangles.c.o: SDATA_G := 8
$(BUILD)/src/shared/gs_triangles.c.o: GP_EXTERNS := gGsPacket

$(BUILD)/src/shared/gs_clear.c.o: tools/gpextern.py
$(BUILD)/src/shared/gs_clear.c.o: SDATA_G := 8
$(BUILD)/src/shared/gs_clear.c.o: GP_EXTERNS := gGsBufferIndex

$(BUILD)/src/shared/gs_init_scale.c.o: tools/gpextern.py
$(BUILD)/src/shared/gs_init_scale.c.o: SDATA_G := 8
$(BUILD)/src/shared/gs_init_scale.c.o: GP_EXTERNS := gGsScreenWidth gGsScreenHeight gGsViewOffset gGsFogEnabled gGsViewScale

$(BUILD)/src/shared/gs_set_scale.c.o: tools/gpextern.py
$(BUILD)/src/shared/gs_set_scale.c.o: SDATA_G := 8
$(BUILD)/src/shared/gs_set_scale.c.o: GP_EXTERNS := gGsViewScale

$(BUILD)/src/shared/gs_set_offset.c.o: tools/gpextern.py
$(BUILD)/src/shared/gs_set_offset.c.o: SDATA_G := 8
$(BUILD)/src/shared/gs_set_offset.c.o: GP_EXTERNS := gGsViewOffset

$(BUILD)/src/shared/gs_active_buffer.c.o: tools/gpextern.py
$(BUILD)/src/shared/gs_active_buffer.c.o: SDATA_G := 8
$(BUILD)/src/shared/gs_active_buffer.c.o: GP_EXTERNS := gGsBufferIndex

$(BUILD)/src/shared/gs_init_graph.c.o: tools/gpextern.py
$(BUILD)/src/shared/gs_init_graph.c.o: SDATA_G := 8
$(BUILD)/src/shared/gs_init_graph.c.o: GP_EXTERNS := gGsBufferIndex gGsUseDrawOffset gGsClipBaseX gGsClipBaseY gGsCenter gGsClipX

$(BUILD)/src/shared/gs_draw_offset.c.o: tools/gpextern.py
$(BUILD)/src/shared/gs_draw_offset.c.o: SDATA_G := 8
$(BUILD)/src/shared/gs_draw_offset.c.o: GP_EXTERNS := gGsBufferIndex gGsCenter gGsUseDrawOffset gGsOffsetX gGsOffsetY

$(BUILD)/src/shared/gs_swap.c.o: tools/gpextern.py
$(BUILD)/src/shared/gs_swap.c.o: SDATA_G := 8
$(BUILD)/src/shared/gs_swap.c.o: GP_EXTERNS := gGsBufferIndex

$(BUILD)/src/shared/gs_sort_model_batch.c.o: tools/gpextern.py
$(BUILD)/src/shared/gs_sort_model_batch.c.o: SDATA_G := 8
$(BUILD)/src/shared/gs_sort_model_batch.c.o: GP_EXTERNS := gGsRenderMode gGsLightMode gGsFogMode gGsLightOff gGsFlag7 gGsFlag8 gGsSubdivision gGsBlendMode gGsFlag30 gGsHidden gGsRenderer gGsPacket

$(BUILD)/src/shared/gs_sort_node_batch.c.o: tools/gpextern.py
$(BUILD)/src/shared/gs_sort_node_batch.c.o: SDATA_G := 8
$(BUILD)/src/shared/gs_sort_node_batch.c.o: GP_EXTERNS := gGsRenderMode gGsLightMode gGsFogMode gGsLightOff gGsFlag7 gGsFlag8 gGsSubdivision gGsBlendMode gGsFlag30 gGsHidden gGsRenderer gGsPacket

$(BUILD)/src/loader/actor_tasks.c.o: tools/gpextern.py
$(BUILD)/src/loader/actor_tasks.c.o: SDATA_G := 8
$(BUILD)/src/loader/actor_tasks.c.o: GP_EXTERNS := gLoaderActiveCount gLoaderVisibleCount

$(BUILD)/src/loader/actor.c.o: tools/gpextern.py
$(BUILD)/src/loader/actor.c.o: SDATA_G := 8
$(BUILD)/src/loader/actor.c.o: GP_EXTERNS := gLoaderActiveCount gLoaderVisibleCount

$(BUILD)/src/loader/requests.c.o: tools/gpextern.py
$(BUILD)/src/loader/requests.c.o: SDATA_G := 8
$(BUILD)/src/loader/requests.c.o: GP_EXTERNS := gErrorCountdown gFileIndex gLoaderProcessIndex gLoaderProcessState gReadResult gReadState gRequestCount gRequestIndex gRetryRead

$(BUILD)/src/loader/resources.c.o: tools/gpextern.py
$(BUILD)/src/loader/resources.c.o: SDATA_G := 8
$(BUILD)/src/loader/resources.c.o: GP_EXTERNS := gLoaderBankStep gLoaderBusy gLoaderFilesRead gLoaderStep gLoaderBatchSize gLoaderBatch gLoaderRequests gLoaderAppend

$(BUILD)/src/loader/choose_files.c.o: tools/gpextern.py
$(BUILD)/src/loader/choose_files.c.o: SDATA_G := 8
$(BUILD)/src/loader/choose_files.c.o: GP_EXTERNS := gLoaderFilesChosen

$(BUILD)/src/loader/fly.c.o: tools/gpextern.py
$(BUILD)/src/loader/fly.c.o: SDATA_G := 8
$(BUILD)/src/loader/fly.c.o: GP_EXTERNS := gLoaderDirection gLoaderExiting gLoaderSpeed

$(BUILD)/src/loader/scroll.c.o: tools/gpextern.py
$(BUILD)/src/loader/scroll.c.o: SDATA_G := 8
$(BUILD)/src/loader/scroll.c.o: GP_EXTERNS := gLoaderExiting

$(BUILD)/src/loader/player.c.o: tools/gpextern.py
$(BUILD)/src/loader/player.c.o: SDATA_G := 8
$(BUILD)/src/loader/player.c.o: GP_EXTERNS := gLoaderExiting gPlayerFlying gPlayerX gPlayerY gTargetActive gTargetX gTargetY

$(BUILD)/src/loader/target.c.o: tools/gpextern.py
$(BUILD)/src/loader/target.c.o: SDATA_G := 8
$(BUILD)/src/loader/target.c.o: GP_EXTERNS := gLoaderDirection gLoaderExiting gLoaderScore gLoaderSpeed gPlayerFlying gPlayerX gPlayerY

$(BUILD)/src/loader/bonus.c.o: tools/gpextern.py
$(BUILD)/src/loader/bonus.c.o: SDATA_G := 8
$(BUILD)/src/loader/bonus.c.o: GP_EXTERNS := gLoaderDirection gLoaderExiting gLoaderScore gLoaderSpeed gPlayerFlying gPlayerX gPlayerY gTargetActive

$(BUILD)/src/loader/flight_init.c.o: tools/gpextern.py
$(BUILD)/src/loader/flight_init.c.o: SDATA_G := 8
$(BUILD)/src/loader/flight_init.c.o: GP_EXTERNS := gFlightBonusTask gFlightBorderTask gFlightFlierTask gFlightPlayerTask gFlightScrollTask gFlightSpinnerTask gFlightTargetTask gLoaderAdvanced

EXPAND_UNITS := stop/script shared/gs_init_graph tittle/binding_remap shared/sequence_fade gamevs/trail_emitter game/aim_angles game/turret_angles gamevs/aim_angles game/relative_angle gamevs/relative_angle game/guide_attack game/attack_target game/flight_turn game/flight_hit gamevs/flight_turn gamevs/flight_hit game/apply_turn game/flight_bounce gamevs/apply_turn gamevs/flight_bounce game/flight_control gamevs/flight_control game/flight_recovery gamevs/flight_recovery game/crash_motion game/flight_crash gamevs/flight_crash game/stick_motion gamevs/stick_motion gamevs/flight_start game/flight_angles gamevs/flight_angles game/level_pitch game/roll_control gamevs/level_pitch gamevs/roll_control game/draw_decimal gamevs/draw_decimal game/memory_view gamevs/memory_view game/pitch_control game/manual_control gamevs/pitch_control gamevs/manual_control game/gun_burst game/launch_missile gamevs/gun_burst gamevs/launch_missile game/bearing game/warning_tiles gamevs/bearing gamevs/warning_tiles game/bomb_attack game/trail_object game/rotating_object game/compute_velocity game/terrain_bounds shared/disc_play
$(EXPAND_UNITS:%=$(BUILD)/src/%.c.o): MASPSXFLAGS += --expand-div

# cpp -> cc1 -> maspsx (Sony's ASPSX) -> gas.
$(BUILD)/%.c.o: %.c
	@mkdir -p $(dir $@)
	@$(if $(SYNTAX_CHECK),$(SYNTAX_CHECK) $<)
	$(CPP) $(CPPFLAGS) $< $(BUILD)/$*.i
	$(CC1) $(CC1FLAGS) $(BUILD)/$*.i -o $(BUILD)/$*.s
	@if [ "$(SDATA_G)" != 0 ] && [ "$(lastword $(filter -O%,$(CC1FLAGS)))" != "-O0" ]; then \
	    $(PYTHON) tools/ungpopt.py $(BUILD)/$*.s $(BUILD)/$*.s.tmp && \
	    mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s; fi
	$(if $(SCHEDULE_RETURN),$(PYTHON) scripts/epilogue.py < $(BUILD)/$*.s > $(BUILD)/$*.s.tmp && mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s)
	$(if $(SHARE_TAIL),$(PYTHON) scripts/tails.py < $(BUILD)/$*.s > $(BUILD)/$*.s.tmp && mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s)
	$(if $(SHARE_PROLOGUE),$(PYTHON) scripts/prologue.py < $(BUILD)/$*.s > $(BUILD)/$*.s.tmp && mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s)
	$(MASPSX) $(MASPSXFLAGS) < $(BUILD)/$*.s > $(BUILD)/$*.masm
	$(if $(GP_EXTERNS),$(PYTHON) tools/gpextern.py -G$(SDATA_G) $(GP_EXTERNS) < $(BUILD)/$*.masm > $(BUILD)/$*.gp && mv $(BUILD)/$*.gp $(BUILD)/$*.masm)
	$(AS) $(ASFLAGS) -o $@ $(BUILD)/$*.masm
	$(if $(EXPORT_SYMBOL),$(OBJCOPY) --globalize-symbol=$(EXPORT_SYMBOL) $@)

.PRECIOUS: $(BUILD)/%.text
$(BUILD)/%.text: $(BUILD)/%.elf
	$(OBJCOPY) -O binary $< $@
	$(PYTHON) tools/padimage.py $@

$(BUILD)/$(VERSION): $(BUILD)/main.text tools/mkexe.py tools/psxexe.py $(CONFIG)/region.mk
	$(PYTHON) tools/mkexe.py $< $@ --entry $(ENTRY) --addr $(LOAD_ADDR) \
	          --sp $(SP_ADDR) --region $(REGION_TAG)

$(BUILD)/%.exe: $(BUILD)/%.text scripts/wrap.py tools/mkexe.py tools/psxexe.py stagecoach.toml $(CONFIG)/region.mk
	$(PYTHON) scripts/wrap.py $< $@ $(REGION_TAG) $(SP_ADDR)

build: $(EXES)

verify: build
	@$(PYTHON) tools/verify.py $(REGION) --require-all

progress:
	@$(PYTHON) tools/progress.py $(REGION)

report: verify
	@$(PYTHON) tools/objdiff_report.py $(REGION) -o progress/$(VERSION).json
	@$(PYTHON) scripts/tracker.py
	@$(PYTHON) tools/progress.py $(REGION) --readme

diff: build
	@$(PYTHON) tools/verify.py $(REGION) --require-all --verbose

clean:
	rm -rf build

distclean: clean
	rm -rf asm $(addprefix $(CONFIG)/,$(addsuffix .ld,$(PROGRAMS))) $(CONFIG)/undefined_*_auto*.txt
