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
MASPSXFLAGS = --aspsx-version=2.21 --use-comm-section --max-comm-alignment=4 -G$(SDATA_G)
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
	@set -e; for p in game gamevs resources voice movie; do \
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
$(addprefix $(BUILD)/src/movie/,main.c.o play.c.o stream.c.o): src/movie/movie.h
$(BUILD)/src/movie/stream.c.o: EXPORT_SYMBOL := gMovieDisplay
$(BUILD)/src/disc_queue.c.o: EXPORT_SYMBOL := gReadUnknown
$(BUILD)/src/loader/dispatch.c.o: EXPORT_SYMBOL := gLoaderFrameCount

$(BUILD)/src/shared/disc_search.c.o: EXPORT_SYMBOL := gDirectoryFiles
$(BUILD)/src/shared/disc_directory.c.o: EXPORT_SYMBOL := gDiscDirectories

O1_UNITS := game/place_terrain game/heading_tape game/enemy_object game/projectile_object \
            game/flight_obstacles game/ammo_display game/flight_dynamics game/target_display \
            game/flight_camera game/mission_placement game/horizon_polys game/mission_lights \
            game/run_alt_ending game/init_ending_text game/draw_ending_text game/ending_digit \
            game/ending_number game/pilot_angle game/target_angle game/update_trail \
            game/ending_score game/crash_aircraft game/crash_wide_aircraft game/mission_completion \
            game/mission_failure game/wait_pilot_frame game/mission_two game/get_terrain_height \
            game/threat_display game/target_panel game/find_wingman game/grid_model_flags \
            game/play_positioned_sounds game/engine_sound game/project_objects game/link_player_model \
            game/draw_flight_models game/mission_action_one game/update_attachments game/active_flight \
            game/update_small_objects game/mission_behavior game/player_object game/choose_pilot_state \
            game/fire_pilot_weapons game/opponent_range game/find_aim_target game/unpack_flight \
            game/mission_transition tittle/sound_test tittle/menu_ports stop/menu_ports \
            shared/clear_sector tittle/print_hex tittle/unpack gamevs/free_object \
            gamevs/select_quad gamevs/nearest_threat gamevs/choose_vs_mesh gamevs/selection_effects \
            gamevs/versus_frame gamevs/active_flight gamevs/animate_fade gamevs/animate_tint \
            gamevs/vs_missile gamevs/selection_models gamevs/select_round gamevs/versus_controls \
            gamevs/draw_ratings gamevs/selection_state gamevs/animate_change gamevs/engine_sound \
            gamevs/prepare_view gamevs/init_vs_flight gamevs/threat_display gamevs/draw_objects \
            gamevs/world_sprites gamevs/unpack gamevs/unpack_chunk loader/read_pad \
            loader/relocate_files movie/decode_vlc movie/movie_dc movie/vlc_fallback \
            loader/index_files loader/project_actors gamevs/draw_horizon gamevs/draw_target \
            movie/pad_init movie/pad_changed movie/read_pad movie/pad_stop game/draw_horizon game/world_sprites \
            game/init_mission_world gamevs/init_versus_world game/map_models gamevs/map_models \
            game/clear_mission_state gamevs/clear_header game/mission_object game/init_wingman \
            game/pilot_limits game/view_angles game/check_terrain gamevs/check_obstacles \
            gamevs/compute_velocity game/draw_player_model game/init_flight_resources gamevs/init_flight_resources \
            game/stage_palettes game/flight_input gamevs/flight_input game/init_flight_pads \
            gamevs/init_flight_pads game/debug_steering gamevs/debug_steering game/link_mission_model \
            gamevs/link_mission_model game/link_missile_model gamevs/link_missile_model game/load_flight_resources \
            gamevs/load_flight_resources game/engine_voice gamevs/engine_voice gamevs/nearby_objects \
            gamevs/object_distances game/threat_warning game/hud_warnings gamevs/hud_warnings \
            gamevs/vs_stats gamevs/dispatch_objects gamevs/vs_projectile gamevs/vs_missile_hit \
            gamevs/vs_shot_hit game/missile_hit game/shot_hit game/spin_crash \
            game/crash_pilot game/run_action game/run_ranged_action game/aim_orbit \
            game/orbit_attack game/weave_pilot game/prepare_two game/track_bank_left \
            game/point_pilot game/follow_altitude game/choose_pursuit game/attack_pass \
            gamevs/timing_init gamevs/timing_sort gamevs/timing_mark gamevs/timing_finish \
            gamevs/timing_sync game/attack_damage game/damaged_object game/falling_target \
            game/move_linked gamevs/play_vs_slots game/init_linked \
            game/pitch_ladder game/target_hud gamevs/pitch_ladder gamevs/target_hud \
            game/hud_number game/closest_opponent gamevs/hud_number gamevs/closest_opponent \
            game/nearby_opponent game/free_opponent gamevs/place_terrain game/speed_tape \
            game/altitude_tape game/reticle_lines game/target_line gamevs/reticle_lines \
            gamevs/target_line game/debug_flight game/side_flight game/create_debris \
            game/scatter_debris game/cue_panel game/hud_marker gamevs/hud_marker \
            game/flight_hud gamevs/flight_hud game/hud_target gamevs/hud_target \
            game/health_panel gamevs/health_panel gamevs/speed_display gamevs/altitude_display \
            game/aim_warning game/hud_gauge gamevs/wide_hud_number game/alternate_control \
            game/alternate_speed gamevs/alternate_control gamevs/alternate_speed game/init_cue_panel \
            game/init_hud_gauge game/init_ammo_display game/init_hud_compass game/init_heading_tape \
            game/init_speed_tape game/init_altitude_tape game/init_flight_hud game/finish_flight \
            gamevs/finish_flight gamevs/init_hud_grid gamevs/init_speed_display gamevs/init_altitude_display \
            gamevs/init_hud_targets gamevs/init_flight_hud gamevs/head_on gamevs/check_opponent_angle \
            gamevs/reset_hud_marker game/reset_hud_markers game/flight_sound_alt game/nearest_enemy \
            game/update_sound_cue game/load_cue_text game/expand_cue_glyph game/prepare_tracking \
            game/turns game/turn_maneuver game/try_split_s game/try_immelmann \
            game/try_climb game/try_dive game/maneuver_four game/pilot_actions \
            game/pilot_roll_right game/climb_to_altitude game/level_pilot game/pilot_loop \
            game/pilot_roll_left game/dive_to_altitude game/pilot_dive game/pilot_climb \
            game/follow_pilot game/mission_seven game/rejoin_pair game/rejoin_escort \
            game/rejoin_route game/mission_three game/mission_five game/spin_down \
            game/mission_six game/aligned_opponent game/return_center game/aim_at_object \
            game/patrol_square game/head_on game/fly_waypoint game/start_pilot_turn \
            game/bank_toward game/bank_right game/finish_pilot_turn game/bank_left \
            game/track_bank_right game/target_turn game/update_tracking game/advance_pilot \
            game/linked_burst game/enemy_missile game/choose_action game/maneuver_three \
            game/timed_maneuver gamevs/effect_dispatch gamevs/small_dispatch game/main \
            gamevs/main gamevs/selection_hook gamevs/view_queue gamevs/volume \
            game/volume gamevs/view_select gamevs/clear_buffers game/warning_loop \
            game/volume_fade game/warning game/queue_scene game/pause_frame \
            game/screen game/tables gamevs/light_setup game/frame_update \
            game/frame_present game/ending game/ending_alt gamevs/select_screen \
            gamevs/round gamevs/round_screen game/mission_loop game/trail_warning \
            game/ending_fade game/ending_loop game/fade_loop gamevs/selection_hex \
            gamevs/selection_change gamevs/versus_effects gamevs/effect_layout gamevs/round_tiles \
            gamevs/model_texture gamevs/selection_tint \
            game/drop_special game/drop_timed game/linked_effect game/attack \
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
SCHEDULED_UNITS := movie/pad_init movie/pad_changed game/place_terrain game/mission_lights game/run_alt_ending game/draw_ending_text \
            game/mission_completion game/mission_failure game/wait_pilot_frame game/mission_two \
            game/get_terrain_height game/grid_model_flags game/unpack_flight gamevs/free_object \
            gamevs/nearest_threat gamevs/choose_vs_mesh gamevs/selection_effects gamevs/versus_frame \
            gamevs/active_flight gamevs/animate_fade gamevs/animate_tint gamevs/vs_missile \
            gamevs/animate_change gamevs/unpack_chunk loader/relocate_files movie/decode_vlc \
            movie/vlc_fallback loader/index_files loader/project_actors gamevs/draw_target \
            game/map_models game/init_wingman game/stage_palettes game/debug_steering \
            game/threat_warning gamevs/vs_stats gamevs/vs_projectile gamevs/vs_missile_hit \
            gamevs/vs_shot_hit game/missile_hit game/shot_hit game/spin_crash \
            game/crash_pilot game/run_action game/run_ranged_action game/aim_orbit \
            game/orbit_attack game/weave_pilot game/prepare_two game/track_bank_left \
            game/point_pilot game/follow_altitude game/choose_pursuit game/attack_pass \
            gamevs/timing_init gamevs/timing_mark gamevs/timing_finish gamevs/timing_sync \
            game/attack_damage game/damaged_object game/falling_target game/move_linked \
            gamevs/play_vs_slots game/init_linked \
            game/speed_tape game/altitude_tape game/reticle_lines gamevs/reticle_lines \
            game/debug_flight game/side_flight game/cue_panel game/hud_marker \
            game/hud_target game/health_panel gamevs/speed_display gamevs/altitude_display \
            game/aim_warning game/hud_gauge game/update_sound_cue game/turns \
            game/try_split_s game/try_immelmann game/try_climb game/try_dive \
            game/maneuver_four game/pilot_actions game/pilot_roll_right game/climb_to_altitude \
            game/level_pilot game/pilot_loop game/pilot_roll_left game/dive_to_altitude \
            game/pilot_dive game/pilot_climb game/follow_pilot game/mission_seven \
            game/rejoin_pair game/rejoin_escort game/rejoin_route game/mission_three \
            game/mission_five game/spin_down game/mission_six game/aligned_opponent \
            game/return_center game/aim_at_object game/patrol_square game/fly_waypoint \
            game/start_pilot_turn game/bank_toward game/bank_right game/finish_pilot_turn \
            game/bank_left game/track_bank_right game/update_tracking game/advance_pilot \
            game/linked_burst game/maneuver_three game/timed_maneuver game/warning_loop \
            game/volume_fade game/pause_frame game/ending game/ending_alt \
            game/trail_warning game/ending_fade gamevs/selection_change gamevs/effect_layout \
            gamevs/round_tiles gamevs/model_texture gamevs/selection_tint \
            game/drop_special game/drop_timed gamevs/trail_emitter game/guide_attack game/debris game/flight_normal game/init_grid gamevs/init_grid game/flight_ending game/restore_mission game/atlas_frame gamevs/atlas_frame game/burst_attack game/bomb_attack game/falling_object game/rotating_object game/turret game/update_shadow gamevs/update_shadow game/update_projectile game/sample_height gamevs/sample_height game/compute_velocity game/terrain_bounds shared/disc_update game/view_sound game/relocate_textures gamevs/relocate_textures game/spawn \
                   game/draw_text gamevs/draw_text game/save_mission game/release \
                   gamevs/release gamevs/controls shared/multiply game/flash \
                   gamevs/glow game/speed game/order game/bonus \
                   game/unlock game/threat game/count gamevs/spawn \
                   game/reset
$(SCHEDULED_UNITS:%=$(BUILD)/src/%.c.o) \
$(BUILD)/src/game/controls.c.o $(BUILD)/src/game/drift.c.o \
$(BUILD)/src/gamevs/drift.c.o $(BUILD)/src/gamevs/flash.c.o $(BUILD)/src/gamevs/order.c.o: CC1FLAGS += -fschedule-insns2

O2_UNITS := missel/memory_heading missel/memory_rows missel/shop_text shared/counter_stop \
            shared/gs_map_model shared/gs_link_object4 shared/gs_light_mode shared/gs_view_clip \
            shared/gs_draw_env missel/stock_apply missel/bar_init shared/gs_rotated_sprite \
            missel/gs_transforms missel/gs_build_packets missel/read_selection_ports missel/stock_build \
            shared/font_select shared/font_flush shared/bank_open movie/play \
            movie/main shared/gte_flat3 shared/gte_grad3 shared/gte_flat4 \
            shared/gte_unlit4 shared/gte_clip shared/gte_shaded shared/gte_visible \
            shared/gte_emit shared/gte_texture3 shared/gte_texture4 shared/gte_quad \
            missel/gte_ft3 missel/gte_gt3 missel/gte_ft4 missel/gte_gt4 \
            missel/gte_f3 missel/gte_g3 missel/gte_f4 missel/gte_g4 \
            shared/gte_lit3 shared/gte_lit4 shared/gte_lit_tex3 shared/gte_lit_tex4 \
            missel/gte_lit3 missel/gte_lit4 missel/gte_lit_tex3 missel/gte_lit_tex4 \
            shared/gte_long shared/gs_split_f3 shared/gs_split_f4 shared/gs_split_g3 \
            shared/gs_split_g4 shared/gs_split_ft3 shared/gs_split_ft4 shared/gs_split_gt3 \
            shared/gs_split_gt4 shared/gte_color4 shared/gte_color_tex4 shared/sequence_parameter \
            shared/gs_sort_sprite shared/gte_normalize shared/gte_roots shared/gte_count \
            shared/gte_stack shared/gte_project_back shared/gte_flight_point shared/video_mode \
            shared/cd_dma_state shared/track_header shared/axis_pair movie/arith \
            movie/buffer_address missel/packet_address shared/runtime_hook shared/voice_hooks \
            shared/note_hook gamevs/object_noop gamevs/gun_result loader/actor_result \
            shared/note_bend \
            missel/shop_seek missel/shop_init missel/hangar_init missel/stock_ctl \
            missel/stock_price missel/stock_view missel/shop_alt missel/stock_init \
            missel/view_init missel/difficulty missel/bar_draw missel/memory_toggle \
            missel/memory_panel shared/gte_set shared/gte_get shared/gte_io \
            shared/project shared/gte_transform shared/gte_depth3 shared/gte_square \
            shared/gte_light shared/gte_depth shared/gte_cross shared/gte_matrix \
            shared/gte_blend shared/gte_interpolate shared/gte_apply shared/gte_scale \
            shared/gte_init shared/cordic shared/transpose shared/euler \
            shared/gte_accumulate shared/stereo shared/gte_batch \
            missel/shop_overlay missel/shop_crosshair missel/wheel_animation missel/shop_motion \
            missel/shop_child missel/shop_cursor missel/shop_labels missel/shop_reveal \
            missel/shop_hint missel/shop_banner missel/shop_panel missel/unpack \
            missel/relocate missel/load_model missel/upload_textures missel/map_popup \
            missel/map_wait missel/map_labels missel/map_pointer missel/shop_close \
            missel/map_callbacks missel/shop_callbacks missel/hangar_callbacks missel/file_sprites \
            missel/draw_font missel/wheel_open missel/wheel_blink missel/offer_alt \
            missel/offer missel/hangar_bars missel/hangar_arrows missel/shop_arrow \
            missel/hangar_move missel/hangar_step missel/stock_step missel/stock_trade \
            missel/stock_bars missel/stock_model missel/stock_actions missel/stock_prompt \
            missel/stock_full missel/shop_step missel/shop_script missel/shop_update \
            missel/map_choice missel/map_step missel/map_routes missel/stock_callbacks \
            missel/map_menu missel/map_reward missel/map_panel missel/map_focus \
            missel/map_control missel/map_sites missel/map_links missel/map_steps \
            missel/map_pulse missel/map_base missel/map_flight missel/map_init \
            missel/shop_plane missel/shop_input missel/shop_price missel/shop_icons \
            missel/hangar_plane missel/hangar_input missel/stock_count shared/root_counter \
            shared/reset_counter loader/flight loader/init loader/pad \
            shared/counter_irq shared/font_print loader/screens loader/panels \
            loader/landing loader/code_actors loader/queue_files movie/dct \
            movie/mdec shared/spu_split shared/sound_init shared/spu_mute \
            shared/default_noise shared/complete_bank shared/packed_note shared/packed_stop \
            shared/sequence_volume shared/sequence_close shared/open_seq shared/open_set \
            shared/seq_init shared/spu_allocate_at \
            shared/fade_in shared/fade_out shared/tempo_step shared/encode_envelope \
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
            shared/background \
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
	@$(PYTHON) scripts/text_padding.py

# Secondary programs contain SDK division traps decoded as tge by splat.
# Accept that encoding for generated assembly only. Keep C on R3000.
$(BUILD)/asm/$(REGION)/main/%.s.o: AS_ARCH = -march=r3000
AS_ARCH = -march=mips2
$(BUILD)/%.s.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(filter-out -march=%,$(ASFLAGS)) $(AS_ARCH) -o $@ $<

EPILOGUE_UNITS := game/place_terrain game/heading_tape game/enemy_object game/projectile_object \
            game/flight_obstacles game/ammo_display game/flight_dynamics game/target_display \
            game/flight_camera game/mission_placement game/horizon_polys game/mission_lights \
            game/run_alt_ending game/init_ending_text game/draw_ending_text game/ending_number \
            game/pilot_angle game/target_angle game/ending_score game/crash_aircraft \
            game/crash_wide_aircraft game/mission_completion game/mission_failure game/wait_pilot_frame \
            game/mission_two game/get_terrain_height game/threat_display game/target_panel \
            game/grid_model_flags game/play_positioned_sounds game/engine_sound game/project_objects \
            game/link_player_model game/draw_flight_models game/mission_action_one game/update_attachments \
            game/active_flight game/update_small_objects game/player_object game/choose_pilot_state \
            game/fire_pilot_weapons game/opponent_range game/find_aim_target game/unpack_flight \
            game/mission_transition gamevs/free_object gamevs/select_quad gamevs/nearest_threat \
            gamevs/choose_vs_mesh gamevs/selection_effects gamevs/versus_frame gamevs/active_flight \
            gamevs/animate_fade gamevs/animate_tint gamevs/vs_missile gamevs/selection_models \
            gamevs/select_round gamevs/versus_controls gamevs/draw_ratings gamevs/selection_state \
            gamevs/animate_change gamevs/engine_sound gamevs/prepare_view gamevs/init_vs_flight \
            gamevs/threat_display gamevs/draw_objects gamevs/world_sprites gamevs/unpack \
            gamevs/unpack_chunk loader/read_pad loader/relocate_files movie/decode_vlc \
            movie/movie_dc gamevs/draw_horizon gamevs/draw_target shared/clear_sector \
            movie/buffer_address movie/pad_stop game/draw_horizon game/world_sprites \
            game/init_mission_world gamevs/init_versus_world game/map_models gamevs/map_models \
            game/mission_object game/init_wingman game/view_angles game/check_terrain \
            gamevs/check_obstacles gamevs/compute_velocity game/draw_player_model game/init_flight_resources \
            gamevs/init_flight_resources game/stage_palettes game/flight_input gamevs/flight_input \
            game/init_flight_pads gamevs/init_flight_pads game/debug_steering gamevs/debug_steering \
            game/link_mission_model gamevs/link_mission_model game/link_missile_model gamevs/link_missile_model \
            game/load_flight_resources gamevs/load_flight_resources game/engine_voice gamevs/engine_voice \
            gamevs/object_distances game/threat_warning game/hud_warnings gamevs/hud_warnings \
            gamevs/vs_stats gamevs/dispatch_objects gamevs/vs_projectile gamevs/vs_missile_hit \
            gamevs/vs_shot_hit game/missile_hit game/shot_hit game/spin_crash \
            game/crash_pilot game/run_action game/run_ranged_action game/aim_orbit \
            game/orbit_attack game/weave_pilot game/prepare_two game/track_bank_left \
            game/point_pilot game/follow_altitude game/choose_pursuit game/attack_pass \
            gamevs/timing_init gamevs/timing_sort gamevs/timing_mark gamevs/timing_finish \
            gamevs/timing_sync game/attack_damage game/damaged_object game/falling_target \
            game/move_linked gamevs/play_vs_slots game/init_linked \
            game/pitch_ladder game/target_hud gamevs/pitch_ladder gamevs/target_hud \
            game/hud_number game/closest_opponent gamevs/hud_number gamevs/closest_opponent \
            game/nearby_opponent game/free_opponent gamevs/place_terrain game/speed_tape \
            game/altitude_tape game/reticle_lines game/target_line gamevs/reticle_lines \
            gamevs/target_line game/debug_flight game/side_flight game/create_debris \
            game/scatter_debris game/cue_panel game/hud_marker gamevs/hud_marker \
            game/flight_hud gamevs/flight_hud game/hud_target gamevs/hud_target \
            game/health_panel gamevs/health_panel gamevs/speed_display gamevs/altitude_display \
            game/aim_warning game/hud_gauge gamevs/wide_hud_number game/alternate_control \
            gamevs/alternate_control game/init_cue_panel game/init_hud_gauge game/init_ammo_display \
            game/init_hud_compass game/init_heading_tape game/init_speed_tape game/init_altitude_tape \
            game/init_flight_hud game/finish_flight gamevs/finish_flight gamevs/init_hud_grid \
            gamevs/init_speed_display gamevs/init_altitude_display gamevs/init_hud_targets gamevs/init_flight_hud \
            gamevs/head_on gamevs/check_opponent_angle game/flight_sound_alt game/nearest_enemy \
            game/update_sound_cue game/load_cue_text game/expand_cue_glyph game/prepare_tracking \
            game/turns game/turn_maneuver game/try_split_s game/try_immelmann \
            game/try_climb game/try_dive game/maneuver_four game/pilot_actions \
            game/pilot_roll_right game/climb_to_altitude game/level_pilot game/pilot_loop \
            game/pilot_roll_left game/dive_to_altitude game/pilot_dive game/pilot_climb \
            game/follow_pilot game/mission_seven game/rejoin_pair game/rejoin_escort \
            game/rejoin_route game/mission_three game/mission_five game/spin_down \
            game/mission_six game/aligned_opponent game/return_center game/aim_at_object \
            game/patrol_square game/head_on game/fly_waypoint game/start_pilot_turn \
            game/bank_toward game/bank_right game/finish_pilot_turn game/bank_left \
            game/track_bank_right game/target_turn game/update_tracking game/advance_pilot \
            game/linked_burst game/enemy_missile game/choose_action game/maneuver_three \
            game/timed_maneuver gamevs/effect_dispatch gamevs/small_dispatch game/main \
            gamevs/main gamevs/selection_hook gamevs/view_queue gamevs/volume \
            game/volume gamevs/view_select gamevs/clear_buffers game/warning_loop \
            game/volume_fade game/warning game/queue_scene game/pause_frame \
            game/screen game/tables gamevs/light_setup game/frame_update \
            game/frame_present game/ending game/ending_alt gamevs/select_screen \
            gamevs/round gamevs/round_screen game/mission_loop game/trail_warning \
            game/ending_fade game/ending_loop game/fade_loop gamevs/selection_hex \
            gamevs/selection_change gamevs/versus_effects gamevs/effect_layout gamevs/round_tiles \
            gamevs/model_texture gamevs/selection_tint \
            game/drop_special game/drop_timed game/linked_effect game/attack gamevs/trail_emitter game/distances gamevs/opponent_distance gamevs/horizontal_distance game/aim_angles game/turret_angles gamevs/aim_angles game/relative_angle gamevs/relative_angle game/guide_attack game/attack_target game/reinforcement game/wing_motion game/missile game/guided_missile game/ground_unit game/effects game/objects game/debris game/mission_parameters game/player_flight gamevs/player_flight game/flight_normal game/flight_turn game/flight_hit gamevs/flight_normal gamevs/flight_turn gamevs/flight_hit game/init_grid gamevs/init_grid game/apply_turn game/flight_bounce gamevs/apply_turn gamevs/flight_bounce game/flight_control game/flight_ending gamevs/flight_control gamevs/flight_ending game/flight_recovery gamevs/flight_recovery game/crash_motion game/flight_crash gamevs/crash_motion gamevs/flight_crash gamevs/flight_start game/flight_angles gamevs/flight_angles game/roll_control gamevs/roll_control game/draw_hex game/column_labels game/memory_rows gamevs/draw_hex gamevs/column_labels gamevs/memory_rows game/draw_decimal gamevs/draw_decimal game/debug_blink game/button_label gamevs/debug_blink gamevs/button_label game/memory_view gamevs/memory_view game/pitch_control game/manual_control gamevs/pitch_control gamevs/manual_control game/gun_burst game/launch_missile gamevs/gun_burst gamevs/launch_missile game/bearing game/flight_sound game/aim_scan game/warning_tiles game/atlas_frame game/ending_input gamevs/bearing gamevs/flight_sound gamevs/aim_scan gamevs/warning_tiles gamevs/atlas_frame gamevs/ending_input game/launch_projectile gamevs/launch_projectile game/burst_attack game/bomb_attack game/timed_attack game/falling_object game/trail_object game/rotating_object game/turret game/update_shadow gamevs/update_shadow game/update_projectile game/compute_velocity shared/disc_seek shared/disc_prepare shared/disc_play shared/disc_update game/camera gamevs/camera game/object_flash game/create_flash \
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

PROLOGUE_UNITS := game/place_terrain game/mission_lights game/run_alt_ending game/draw_ending_text \
            game/mission_completion game/mission_failure game/wait_pilot_frame game/mission_two \
            game/get_terrain_height game/grid_model_flags game/unpack_flight gamevs/free_object \
            gamevs/select_quad gamevs/nearest_threat gamevs/choose_vs_mesh gamevs/selection_effects \
            gamevs/versus_frame gamevs/active_flight gamevs/animate_fade gamevs/animate_tint \
            gamevs/vs_missile gamevs/selection_models gamevs/select_round gamevs/versus_controls \
            gamevs/draw_ratings gamevs/selection_state gamevs/animate_change gamevs/engine_sound \
            gamevs/prepare_view gamevs/init_vs_flight gamevs/threat_display gamevs/draw_objects \
            gamevs/world_sprites gamevs/unpack gamevs/unpack_chunk loader/read_pad \
            loader/relocate_files movie/decode_vlc movie/movie_dc loader/index_files \
            gamevs/draw_horizon gamevs/draw_target game/draw_horizon game/world_sprites \
            game/map_models game/init_wingman game/stage_palettes game/debug_steering \
            game/threat_warning gamevs/vs_stats gamevs/dispatch_objects gamevs/vs_projectile \
            gamevs/vs_missile_hit gamevs/vs_shot_hit game/missile_hit game/shot_hit \
            game/spin_crash game/crash_pilot game/run_action game/run_ranged_action \
            game/aim_orbit game/orbit_attack game/weave_pilot game/prepare_two \
            game/track_bank_left game/point_pilot game/follow_altitude game/choose_pursuit \
            game/attack_pass gamevs/timing_init gamevs/timing_sort gamevs/timing_mark \
            gamevs/timing_finish gamevs/timing_sync game/attack_damage game/damaged_object \
            game/falling_target game/move_linked gamevs/play_vs_slots game/init_linked \
            gamevs/hud_number game/hud_target game/health_panel gamevs/speed_display \
            gamevs/altitude_display game/aim_warning game/hud_gauge game/update_sound_cue \
            game/prepare_tracking game/turns game/turn_maneuver game/try_split_s \
            game/try_immelmann game/try_climb game/try_dive game/maneuver_four \
            game/pilot_actions game/pilot_roll_right game/climb_to_altitude game/level_pilot \
            game/pilot_loop game/pilot_roll_left game/dive_to_altitude game/pilot_dive \
            game/pilot_climb game/follow_pilot game/mission_seven game/rejoin_pair \
            game/rejoin_escort game/rejoin_route game/mission_three game/mission_five \
            game/spin_down game/mission_six game/aligned_opponent game/return_center \
            game/aim_at_object game/patrol_square game/head_on game/fly_waypoint \
            game/start_pilot_turn game/bank_toward game/bank_right game/finish_pilot_turn \
            game/bank_left game/track_bank_right game/target_turn game/update_tracking \
            game/advance_pilot game/linked_burst game/enemy_missile game/choose_action \
            game/maneuver_three game/timed_maneuver gamevs/effect_dispatch gamevs/small_dispatch \
            game/drop_special game/drop_timed gamevs/trail_emitter game/guide_attack game/debris game/flight_normal game/flight_ending game/burst_attack game/bomb_attack game/falling_object game/rotating_object game/turret game/update_shadow gamevs/update_shadow game/update_projectile game/compute_velocity shared/gs_batch_color_ft3
$(PROLOGUE_UNITS:%=$(BUILD)/src/%.c.o): scripts/prologue.py
$(PROLOGUE_UNITS:%=$(BUILD)/src/%.c.o): SHARE_PROLOGUE := 1
ifneq ($(filter -DREGION_EUR -DREGION_JPN,$(REGION_DEF)),)
$(BUILD)/src/game/init_flight_hud.c.o: SHARE_PROLOGUE := 1
endif

$(BUILD)/src/missel/task_transform.c.o: tools/gpextern.py
$(BUILD)/src/missel/task_transform.c.o: SDATA_G := 8
$(BUILD)/src/missel/task_transform.c.o: GP_EXTERNS := gSelectionProjectionInput gSelectionProjectionAngles

$(BUILD)/src/missel/task_bodies.c.o: tools/gpextern.py
$(BUILD)/src/missel/task_bodies.c.o: SDATA_G := 4
$(BUILD)/src/missel/task_bodies.c.o: GP_EXTERNS := gSelectionZeroPoint

EXPAND_UNITS := game/place_terrain game/heading_tape game/enemy_object game/projectile_object \
            game/flight_obstacles game/ammo_display game/flight_dynamics game/target_display \
            game/flight_camera game/mission_placement game/ending_number game/ending_score \
            game/crash_aircraft game/crash_wide_aircraft game/threat_display game/play_positioned_sounds \
            game/engine_sound game/project_objects game/draw_flight_models game/mission_action_one \
            game/update_attachments game/fire_pilot_weapons gamevs/active_flight gamevs/vs_missile \
            gamevs/select_round gamevs/engine_sound gamevs/prepare_view gamevs/init_vs_flight \
            gamevs/threat_display gamevs/draw_objects gamevs/world_sprites gamevs/draw_horizon \
            gamevs/draw_target game/draw_horizon game/world_sprites \
            game/mission_object game/view_angles game/check_terrain gamevs/check_obstacles \
            gamevs/compute_velocity game/draw_player_model game/stage_palettes game/flight_input \
            gamevs/flight_input game/hud_warnings gamevs/hud_warnings gamevs/vs_missile_hit \
            gamevs/vs_shot_hit game/missile_hit game/shot_hit game/spin_crash \
            game/crash_pilot game/run_action game/run_ranged_action game/weave_pilot \
            game/track_bank_left game/point_pilot game/follow_altitude game/choose_pursuit \
            game/attack_pass gamevs/timing_mark gamevs/timing_finish gamevs/timing_sync \
            game/attack_damage game/damaged_object game/falling_target game/move_linked \
            gamevs/play_vs_slots \
            game/pitch_ladder gamevs/pitch_ladder game/hud_number gamevs/hud_number \
            gamevs/place_terrain game/speed_tape game/altitude_tape game/target_line \
            gamevs/target_line game/create_debris game/scatter_debris game/flight_hud \
            gamevs/flight_hud game/hud_target gamevs/hud_target game/health_panel \
            gamevs/health_panel gamevs/speed_display gamevs/altitude_display game/aim_warning \
            game/hud_gauge gamevs/wide_hud_number game/alternate_control gamevs/alternate_control \
            game/alternate_speed gamevs/alternate_speed game/follow_pilot game/fly_waypoint \
            game/bank_right game/finish_pilot_turn game/bank_left game/track_bank_right \
            game/target_turn game/update_tracking game/linked_burst game/enemy_missile \
            game/choose_action game/maneuver_three game/timed_maneuver \
            stop/script shared/gs_init_graph tittle/binding_remap shared/sequence_fade gamevs/trail_emitter game/aim_angles game/turret_angles gamevs/aim_angles game/relative_angle gamevs/relative_angle game/guide_attack game/attack_target game/flight_turn game/flight_hit gamevs/flight_turn gamevs/flight_hit game/apply_turn game/flight_bounce gamevs/apply_turn gamevs/flight_bounce game/flight_control gamevs/flight_control game/flight_recovery gamevs/flight_recovery game/crash_motion game/flight_crash gamevs/flight_crash game/stick_motion gamevs/stick_motion gamevs/flight_start game/flight_angles gamevs/flight_angles game/level_pitch game/roll_control gamevs/level_pitch gamevs/roll_control game/draw_decimal gamevs/draw_decimal game/memory_view gamevs/memory_view game/pitch_control game/manual_control gamevs/pitch_control gamevs/manual_control game/gun_burst game/launch_missile gamevs/gun_burst gamevs/launch_missile game/bearing game/warning_tiles gamevs/bearing gamevs/warning_tiles game/bomb_attack game/trail_object game/rotating_object game/compute_velocity game/terrain_bounds shared/disc_play
$(EXPAND_UNITS:%=$(BUILD)/src/%.c.o): MASPSXFLAGS += --expand-div

COMMON_G4 := shared/gs_map_model shared/gs_link_object4 shared/gs_light_mode shared/gs_view_clip \
            shared/gs_draw_env shared/gs_rotated_sprite missel/memory_heading missel/memory_rows \
            missel/shop_text missel/stock_apply missel/bar_init missel/gs_transforms \
            missel/gs_build_packets missel/read_selection_ports missel/stock_build missel/packet_address \
            missel/shop_seek missel/shop_init missel/hangar_init missel/stock_ctl \
            missel/stock_price missel/stock_view missel/shop_alt missel/stock_init \
            missel/view_init missel/difficulty missel/bar_draw missel/memory_toggle \
            missel/shop_overlay missel/shop_crosshair missel/wheel_animation missel/shop_motion \
            missel/shop_child missel/shop_cursor missel/shop_labels missel/shop_reveal \
            missel/shop_hint missel/shop_banner missel/shop_panel missel/unpack \
            missel/relocate missel/load_model missel/upload_textures missel/map_popup \
            missel/map_wait missel/map_labels missel/map_pointer missel/shop_close \
            missel/map_callbacks missel/shop_callbacks missel/hangar_callbacks missel/file_sprites \
            missel/draw_font missel/wheel_open missel/wheel_blink missel/offer_alt \
            missel/offer missel/hangar_bars missel/hangar_arrows missel/shop_arrow \
            missel/hangar_move missel/hangar_step missel/stock_step missel/stock_trade \
            missel/stock_bars missel/stock_model missel/stock_actions missel/stock_prompt \
            missel/stock_full missel/shop_step missel/shop_script missel/shop_update \
            missel/map_choice missel/map_step missel/map_routes missel/stock_callbacks \
            missel/map_menu missel/map_reward missel/map_panel missel/map_focus \
            missel/map_control missel/map_sites missel/map_links missel/map_steps \
            missel/map_pulse missel/map_base missel/map_flight missel/map_init \
            missel/shop_plane missel/shop_input missel/shop_price missel/shop_icons \
            missel/hangar_plane missel/hangar_input missel/stock_count \
            missel/scoremenu missel/score_file missel/font \
             missel/audio_options missel/finish missel/reset_campaign \
             missel/advance missel/step missel/update \
             missel/flip missel/render missel/main \
             missel/setup missel/labels missel/draw_labels \
             missel/reset_objects missel/glyph_upload missel/audio \
             missel/task_sort missel/task_update missel/task_queue \
             missel/task_draw missel/map_icons missel/offer_panel \
             missel/wheel_icons
$(COMMON_G4:%=$(BUILD)/src/%.c.o): SDATA_G := 4

COMMON_G8 := loader/index_files loader/project_actors movie/play movie/main \
            loader/init loader/screens loader/panels loader/landing \
            loader/code_actors loader/queue_files \
            shared/card_save shared/card_events shared/card_files \
             shared/gs_triangles shared/gs_clear shared/gs_init_scale \
             shared/gs_set_scale shared/gs_set_offset shared/gs_active_buffer \
             shared/gs_init_graph shared/gs_draw_offset shared/gs_swap \
             shared/gs_sort_model_batch shared/gs_sort_node_batch loader/actor_tasks \
             loader/actor loader/requests loader/resources \
             loader/choose_files loader/fly loader/scroll \
             loader/player loader/target loader/bonus \
             loader/flight_init
$(COMMON_G8:%=$(BUILD)/src/%.c.o): SDATA_G := 8

$(BUILD)/src/movie/play.c.o: tools/gpextern.py
$(BUILD)/src/movie/play.c.o: GP_EXTERNS := gMoviePosition gMovieOutput gMovieFrameLimit gMovieStatus

# These objects own storage at fixed offsets in their local BSS.
LOCAL_BSS := game/frame_update gamevs/clear_buffers gamevs/select_screen missel/scene tittle/frame tittle/characters \
             movie/main movie/stream disc_queue loader/dispatch shared/disc_directory shared/disc_search
$(LOCAL_BSS:%=$(BUILD)/src/%.c.o): MASPSXFLAGS = --aspsx-version=2.21 -G$(SDATA_G)

$(BUILD)/src/shared/root_counter.c.o: MASPSXFLAGS := --aspsx-version=2.60 -G0
$(BUILD)/src/shared/reset_counter.c.o: MASPSXFLAGS := --aspsx-version=2.60 -G0
$(BUILD)/src/shared/counter_irq.c.o: MASPSXFLAGS := --aspsx-version=2.60 -G0
$(BUILD)/src/loader/flight.c.o: tools/gpextern.py
$(BUILD)/src/loader/flight.c.o: SDATA_G := 8
$(BUILD)/src/loader/flight.c.o: GP_EXTERNS := gFlightStep gFlightPreviousScore gFlightTimer gFlightSpinnerTask gLoaderExiting gLoaderScore gLoaderDirection gPlayerFlying gLoaderSpeed gPlayerX gPlayerY gTargetActive gTargetX gTargetY

$(BUILD)/src/loader/flight.c.o: MASPSXFLAGS = --aspsx-version=2.09 --expand-div -G$(SDATA_G)
$(BUILD)/src/loader/flight.c.o: ASFLAGS := $(filter-out -march=%,$(ASFLAGS)) -march=mips2

$(BUILD)/src/shared/seq_init.c.o: MASPSXFLAGS = --aspsx-version=2.09 --expand-div -G$(SDATA_G)
$(BUILD)/src/shared/seq_init.c.o: ASFLAGS := $(filter-out -march=%,$(ASFLAGS)) -march=mips2

$(BUILD)/src/missel/memory_panel.c.o: tools/gpextern.py
$(BUILD)/src/missel/memory_panel.c.o: SDATA_G := 8
$(BUILD)/src/missel/memory_panel.c.o: GP_EXTERNS := gMemoryRepeat gMemoryModes gMemoryBases gMemoryAddresses gMemoryRows gMemoryColumns

$(filter $(BUILD)/src/gamevs/timing_%.c.o,$(O1_OBJECTS)): src/gamevs/vs_timing.h
$(filter $(BUILD)/src/shared/gte_%.c.o,$(O2_OBJECTS)): include/gte_io.h include/gte_macros.inc
$(BUILD)/src/shared/project.c.o: include/gte_io.h include/gte_macros.inc

$(BUILD)/src/missel/stock_price.c.o: CC1FLAGS += -fno-cse-follow-jumps

$(BUILD)/src/shared/counter_stop.c.o: MASPSXFLAGS := --aspsx-version=2.60 -G0
$(BUILD)/src/shared/track_header.c.o: MASPSXFLAGS = --aspsx-version=2.09 --expand-div -G$(SDATA_G)
$(BUILD)/src/shared/track_header.c.o: ASFLAGS := $(filter-out -march=%,$(ASFLAGS)) -march=mips2

PACKET_OBJECTS := $(addprefix $(BUILD)/src/,$(addsuffix .c.o, shared/gte_flat3 shared/gte_grad3 shared/gte_flat4 shared/gte_unlit4 \
        shared/gte_clip shared/gte_shaded shared/gte_visible shared/gte_emit \
        shared/gte_texture3 shared/gte_texture4 shared/gte_quad missel/gte_ft3 \
        missel/gte_gt3 missel/gte_ft4 missel/gte_gt4 missel/gte_f3 \
        missel/gte_g3 missel/gte_f4 missel/gte_g4 shared/gte_lit3 \
        shared/gte_lit4 shared/gte_lit_tex3 shared/gte_lit_tex4 missel/gte_lit3 \
        missel/gte_lit4 missel/gte_lit_tex3 missel/gte_lit_tex4 shared/gte_long \
        shared/gs_split_f3 shared/gs_split_f4 shared/gs_split_g3 shared/gs_split_g4 \
        shared/gs_split_ft3 shared/gs_split_ft4 shared/gs_split_gt3 shared/gs_split_gt4 \
        shared/gte_color4 shared/gte_color_tex4 shared/gs_sort_sprite shared/gte_normalize \
        shared/gte_roots shared/gte_stack shared/gte_project_back shared/axis_pair))
$(PACKET_OBJECTS): scripts/packet.py src/shared/gte_packet.h include/gte_macros.inc
$(PACKET_OBJECTS): CC1FLAGS += -fno-schedule-insns -fno-schedule-insns2
$(PACKET_OBJECTS): SCHEDULE_PACKET := 1

SLOT_OBJECTS := $(addprefix $(BUILD)/src/,$(addsuffix .c.o, game/place_terrain game/heading_tape game/projectile_object game/ammo_display \
        game/flight_dynamics game/flight_camera game/mission_placement game/mission_completion \
        game/get_terrain_height game/wait_pilot_frame game/mission_two game/engine_sound \
        game/link_player_model game/unpack_flight tittle/print_hex shared/sequence_parameter \
        gamevs/world_sprites gamevs/unpack gamevs/draw_horizon game/draw_horizon \
        game/world_sprites movie/read_pad))
$(SLOT_OBJECTS): scripts/slot.py
$(SLOT_OBJECTS): SCHEDULE_SLOT := 1

SPRITE_OBJECTS := $(addprefix $(BUILD)/src/,$(addsuffix .c.o, shared/gs_rotated_sprite missel/gs_build_packets))
$(SPRITE_OBJECTS): scripts/sprite.py
$(SPRITE_OBJECTS): SCHEDULE_SPRITE := 1

TRACK_OBJECTS := $(addprefix $(BUILD)/src/,$(addsuffix .c.o, shared/track_header))
$(TRACK_OBJECTS): scripts/track.py
$(TRACK_OBJECTS): SCHEDULE_TRACK := 1

$(addprefix $(BUILD)/src/,$(addsuffix .c.o, $(foreach dir,shared missel,$(addprefix $(dir)/gte_lit,3 4 _tex3 _tex4)))): CC1FLAGS += -fno-delayed-branch
$(BUILD)/src/shared/gte_visible.c.o $(BUILD)/src/shared/gte_emit.c.o $(BUILD)/src/shared/gte_quad.c.o: CC1FLAGS += -fno-delayed-branch
$(BUILD)/src/missel/shop_text.c.o: CC1FLAGS += -fno-cse-skip-blocks
$(BUILD)/src/tittle/menu_ports.c.o $(BUILD)/src/stop/menu_ports.c.o: src/shared/menu_ports.h

$(BUILD)/src/shared/gs_view_clip.c.o: CC1FLAGS += -mips2
SPLIT_POLYGONS := $(addprefix $(BUILD)/src/,$(addsuffix .c.o, shared/gs_split_f3 shared/gs_split_f4 shared/gs_split_g3 shared/gs_split_g4 shared/gs_split_ft3 shared/gs_split_ft4 shared/gs_split_gt3 shared/gs_split_gt4))
$(SPLIT_POLYGONS): CC1FLAGS += -fno-delayed-branch
$(SPLIT_POLYGONS): src/shared/gs_divide.h src/shared/gs_split.h

$(BUILD)/src/tittle/print_hex.c.o: SLOT_OPTIONS := --space-pairs

$(BUILD)/src/shared/gte_roots.c.o: CC1FLAGS += -fno-delayed-branch
$(BUILD)/src/shared/gs_sort_sprite.c.o: src/shared/gs_ordering.h

$(BUILD)/src/game/frame_present.c.o $(BUILD)/src/game/pause_frame.c.o $(BUILD)/src/game/mission_transition.c.o: src/game/frame_timing.h
$(BUILD)/src/game/screen.c.o $(BUILD)/src/gamevs/select_screen.c.o $(BUILD)/src/gamevs/round_screen.c.o: src/shared/gs_display.h
$(BUILD)/src/stop/rows.c.o: src/stop/lines.h
$(BUILD)/src/stop/scroll.c.o: src/stop/opcodes.h
$(BUILD)/src/movie/buffer_address.c.o: RETURN_OPTIONS := --address

$(BUILD)/src/movie/pad_stop.c.o: RETURN_OPTIONS := --top-link

PAD_SETUP := $(addprefix $(BUILD)/src/movie/,$(addsuffix .c.o,pad_init pad_changed))
$(PAD_SETUP): scripts/pad.py scripts/slot.py
$(PAD_SETUP): SCHEDULE_PAD := 1
$(PAD_SETUP): MASPSXFLAGS := --aspsx-version=2.50 -G0

MOVIE_PAD_OBJECTS := $(addprefix $(BUILD)/src/,$(addsuffix .c.o, movie/read_pad))
$(MOVIE_PAD_OBJECTS): SLOT_OPTIONS := --short-jumps
$(MOVIE_PAD_OBJECTS): MASPSXFLAGS := --aspsx-version=2.50 -G0

# cpp -> cc1 -> maspsx (Sony's ASPSX) -> gas.
$(BUILD)/%.c.o: %.c
	@mkdir -p $(dir $@)
	@$(if $(SYNTAX_CHECK),$(SYNTAX_CHECK) $<)
	$(CPP) $(CPPFLAGS) $< $(BUILD)/$*.i
	$(CC1) $(CC1FLAGS) $(BUILD)/$*.i -o $(BUILD)/$*.s
	@if [ "$(SDATA_G)" != 0 ] && [ "$(lastword $(filter -O%,$(CC1FLAGS)))" != "-O0" ]; then \
	    $(PYTHON) tools/ungpopt.py $(BUILD)/$*.s $(BUILD)/$*.s.tmp && \
	    mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s; fi
	$(if $(SCHEDULE_RETURN),$(PYTHON) scripts/epilogue.py $(RETURN_OPTIONS) < $(BUILD)/$*.s > $(BUILD)/$*.s.tmp && mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s)
	$(if $(SHARE_TAIL),$(PYTHON) scripts/tails.py < $(BUILD)/$*.s > $(BUILD)/$*.s.tmp && mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s)
	$(if $(SHARE_PROLOGUE),$(PYTHON) scripts/prologue.py < $(BUILD)/$*.s > $(BUILD)/$*.s.tmp && mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s)
	$(if $(SCHEDULE_PACKET),$(PYTHON) scripts/packet.py < $(BUILD)/$*.s > $(BUILD)/$*.s.tmp && mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s)
	$(if $(SCHEDULE_PAD),$(PYTHON) scripts/pad.py < $(BUILD)/$*.s > $(BUILD)/$*.s.tmp && mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s)
	$(if $(SCHEDULE_SLOT),$(PYTHON) scripts/slot.py $(SLOT_OPTIONS) < $(BUILD)/$*.s > $(BUILD)/$*.s.tmp && mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s)
	$(if $(SCHEDULE_SPRITE),$(PYTHON) scripts/sprite.py < $(BUILD)/$*.s > $(BUILD)/$*.s.tmp && mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s)
	$(if $(SCHEDULE_TRACK),$(PYTHON) scripts/track.py < $(BUILD)/$*.s > $(BUILD)/$*.s.tmp && mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s)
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
	@$(PYTHON) scripts/check_bss.py $(CROSS)nm $(REGION) $(PROGRAMS)

progress:
	@$(PYTHON) tools/progress.py $(REGION)

report: verify
	@$(PYTHON) tools/objdiff_report.py $(REGION) -o progress/$(VERSION).json
	@$(PYTHON) tools/progress.py $(REGION) --readme
	@$(PYTHON) scripts/tracker.py --readme

diff: build
	@$(PYTHON) tools/verify.py $(REGION) --require-all --verbose

clean:
	rm -rf build

distclean: clean
	rm -rf asm $(addprefix $(CONFIG)/,$(addsuffix .ld,$(PROGRAMS))) $(CONFIG)/undefined_*_auto*.txt

# Partial regional checks. Keep the US tracker independent of these targets.
.PHONY: verify-eur-dispatch verify-jpn-frame test-redux
verify-eur-dispatch: $(BUILD)/main.text disc/eur/X/PSX.EXE
	@mkdir -p build/eur/X
	$(PYTHON) tools/mkexe.py $< build/eur/X/PSX.EXE --entry $(ENTRY) \
	    --addr $(LOAD_ADDR) --sp $(SP_ADDR) --region SCES
	cmp build/eur/X/PSX.EXE disc/eur/X/PSX.EXE

verify-jpn-frame: src/frame.c disc/jpn/main.text
	@mkdir -p build/jpn
	$(CPP) $(filter-out $(REGION_DEF) -Ibuild/usa,$(CPPFLAGS)) -Ibuild/jpn -DREGION_JPN $< build/jpn/frame.i
	$(CC1) $(CC1FLAGS) build/jpn/frame.i -o build/jpn/frame.s
	$(PYTHON) scripts/epilogue.py < build/jpn/frame.s > build/jpn/frame.scheduled
	$(MASPSX) $(MASPSXFLAGS) < build/jpn/frame.scheduled > build/jpn/frame.masm
	$(AS) $(ASFLAGS) -o build/jpn/frame.o build/jpn/frame.masm
	$(LD) -EL -T config/jpn/frame.ld.in build/jpn/frame.o -o build/jpn/frame.elf
	$(OBJCOPY) -O binary -j .text build/jpn/frame.elf build/jpn/frame.text
	dd if=disc/jpn/main.text of=build/jpn/frame.expected bs=1 skip=$$((0x80013A88 - 0x80012000)) count=$$((0x8C))
	cmp build/jpn/frame.text build/jpn/frame.expected

test-redux: $(BUILD)/$(VERSION)
	$(PYTHON) tools/redux.py $< --until 0x80013B04

.PHONY: verify-jpn-boot verify-eur-launcher
verify-jpn-boot: verify
	$(PYTHON) regional/jpn/main/verify.py

verify-eur-launcher:
	$(PYTHON) regional/eur/launcher/verify.py

.PHONY: verify-eur
verify-eur: verify
	$(MAKE) verify-eur-dispatch
	$(PYTHON) regional/secondary.py eur loader --launcher
	$(PYTHON) regional/eur/launcher/build.py
	$(PYTHON) regional/eur/build.py

.PHONY: verify-jpn
verify-jpn: verify-jpn-boot
	@set -e; for program in loader movie game gamevs stop missel tittle; do \
		$(PYTHON) regional/secondary.py jpn $$program; \
	done
	$(PYTHON) regional/secondary.py jpn game --wide
	$(PYTHON) regional/secondary.py jpn stop --wide
	@set -e; for group in sdk menus playback versus flight gpu sound geometry selection title storage; do \
		$(PYTHON) regional/jpn/$$group/verify.py; \
	done
	$(PYTHON) regional/jpn/report.py
