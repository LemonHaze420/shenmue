set(_shenmue_dc_executable shenmue2_dc)
set(_shenmue_dc_core shenmue2_dc_core)
set(_shenmue_dc_linker "${PROJECT_SOURCE_DIR}/src/platform/dc/shenmue2.ld")

add_library(shenmue2_dc_core OBJECT
  src/s2/hlib.cpp src/s2/pak_dc.cpp src/s2/character_table_dc.cpp src/s2/character_dc.cpp src/s2/map_characters_dc.cpp src/s2/audio_partition_dc.cpp src/s2/event_overlay.cpp src/s2/input_dc.cpp src/s2/pad_control_dc.cpp src/s2/pre_pad_control_dc.cpp src/platform/dc/input.cpp src/s2/frame_dc.cpp src/s2/screen_film.cpp src/s2/system_modules_dc.cpp
  src/s2/scene_path.cpp src/s2/scene_text_heap.cpp src/platform/dc/disc.cpp src/platform/dc/simm.cpp src/s2/directory_cache.cpp src/s2/file_loader_dc.cpp src/s2/disc_number_dc.cpp src/s2/area_table_dc.cpp
  src/s2/full_map_menu.cpp
  src/s2/legacy_collection.cpp
  src/s2/face_mouth_dc.cpp
  src/s2/face_mouth_shapes_dc.cpp
  src/s2/hand_staging_dc.cpp
  src/s2/copy_dc.S src/s2/arcade_imports_dc.S
  src/s2/hand_skin_dc.S
  src/s2/cloth_dc.S
  src/s2/handcuffs.cpp src/s2/telephone_cord.cpp
  src/s2/character_transparency_dc.cpp
  src/platform/dc/mt7_vertex_colours.S
 src/s2/button_mediation_dc.cpp
 src/s2/help_icon_dc.cpp
 src/s2/flag_sequence_dc.cpp src/s2/flag.cpp
  src/s2/world_render.cpp src/s2/character.cpp src/s2/object_draw_dc.cpp
  src/s2/motion_lookup_dc.S
  src/s2/field_visibility_dc.S
  src/s2/player_probe_dc.S
  src/s2/field_depth_dc.cpp src/s2/prop_draw_dc.cpp src/s2/map_draw_dc.cpp src/s2/map_command_cells_dc.cpp
  src/s2/map_load_dc.cpp
 src/s2/modifier_volume_dc.cpp src/s2/modifier_vertices_dc.cpp
 src/s2/modifier_triangles_dc.cpp src/common/matrix_inverse_dc.cpp
  src/s2/scenario_scnt.cpp
  src/s2/search_state_dc.cpp
 src/s2/search_prop_ik.cpp
  src/s2/player.cpp src/s2/party_companion.cpp
  src/s2/player_control_state_dc.cpp
  src/s2/player_game_flags_dc.cpp
  src/s2/player_control_enabled_dc.cpp
  src/s2/player_movement_dc.cpp
  src/s2/player_held_air_dc.cpp src/s2/door_state_dc.cpp
  src/s2/scenario_control_dc.cpp
  src/s2/character_definition_dc.cpp src/s2/map_records_dc.cpp
  src/s2/character_control.cpp
  src/s2/character_control_constructor_dc.cpp
  src/s2/character_control_update_dc.cpp
  src/s2/character_control_ground_dc.cpp
  src/s2/player_ground_state_dc.cpp
  src/s2/field_sphere_dc.cpp
  src/s2/field_sphere_grid_dc.cpp
 src/s2/field_sphere_volume_grid_dc.cpp
  src/s2/minigame_random.cpp
  src/s2/scenario_character_query_dc.cpp
  src/s2/character_collision_sort_dc.cpp src/s2/character_collision_pair_dc.cpp
  src/s2/hand_state_dc.cpp
  src/s2/hand_dc.c
  src/s2/reflector_board.cpp src/s2/reflector_board_draw_dc.cpp src/s2/reflector_board_light_dc.cpp
  src/s2/hand_model.cpp
  src/s2/hand_pose.cpp
  src/s2/hand_model_dc.cpp
  src/s2/face_controller_dc.cpp
  src/s2/face_morph_dc.cpp
  src/s2/face_eyelids_dc.cpp
  src/s2/footstep.cpp
  src/s2/game_display.cpp
  src/s2/game_system_dc.cpp
 src/s2/object_light_dc.cpp src/s2/area_jump_geometry_dc.cpp src/s2/area_jump_state_dc.cpp
 src/s2/easy_option_state_dc.cpp
 src/s2/time_hud_gate_dc.cpp src/s2/time_compass_dc.cpp src/s2/time_hud_draw_dc.cpp
  src/s2/author_controller_dc.cpp
 src/s2/conversation_index_dc.cpp src/s2/conversation_stream_dc.cpp src/s2/conversation_callbacks_dc.cpp
 src/s2/character_state_flags_dc.cpp
  src/s2/door_control_dc.cpp
  src/s2/player_flags_dc.cpp
  src/s2/lcdm_dc.cpp src/s2/lcdm.cpp
  src/s2/title.cpp
  src/s2/title_control_dc.cpp
  src/s2/save_load_dc.cpp
  src/s2/title_sequence_dc.cpp
  src/s2/title_sprite_dc.cpp
  src/s2/title_warning_dc.cpp
  src/s2/backup_metadata_dc.cpp
  src/s2/sound_table_dc.cpp
  src/s2/sound_program.cpp
  src/s2/particle_effects.cpp src/s2/effect_fft.cpp src/s2/hiki.cpp
  src/platform/dc/particle_parameters.cpp src/platform/dc/fft_parameters.cpp
  src/s2/event_abi_dc.cpp
  src/s2/event_character_transform_dc.cpp
  src/s2/event_character_state_dc.cpp
  src/s2/event_character_model_dc.cpp
  src/s2/event_package_dc.cpp
  src/s2/event_character_control_dc.cpp
  src/s2/event_matrix_dc.cpp
  src/s2/event_vector_dc.cpp
  src/s2/character_pose_dc.cpp
  src/s2/model_transform_dc.cpp
  src/s2/string_utility.cpp
  src/s2/weather_wind_dc.cpp
  src/s2/weather_noise_dc.cpp
  src/s2/window_dc.cpp
  src/s2/lflt_dc.cpp
  src/s2/lrgb_dc.cpp
  src/s2/weather_execution_dc.cpp src/s2/weather.cpp
  src/platform/dc/fog.cpp
  src/s2/fog.cpp
  src/s2/navigation_map.cpp
  src/s2/help_sprite.cpp
  src/s2/debug_tree.cpp
  src/s2/orientation_arc.cpp
  src/s2/title_save_import.cpp
  src/s2/fight_placement.cpp
  src/s2/collision_primitives.cpp
  src/platform/dc/trigonometry.cpp
  src/s2/lens_flare_dc.cpp
  src/s2/lighting_publication_dc.cpp
  src/s2/lighting_geometry_dc.cpp
  src/platform/dc/mt7_geometry.cpp
  src/s2/lighting_task_dc.cpp
  src/s2/lighting_definitions_dc.cpp
  src/s2/osage.cpp
  src/s2/cloth.cpp
  src/s2/cloth_geometry_dc.cpp
  src/s2/blur_figure_pose.cpp
  src/s2/blur_figure_pose_core.cpp
 src/s2/fight.cpp
  src/s2/gauge.cpp
  src/s2/debug_screen_dc.cpp
  src/s2/legacy_hud_text.cpp
  src/s2/magic_room_generation.cpp
  src/s2/air_state_dc.cpp
  src/s2/weather_air_dc.cpp
  src/s2/weather_light_dc.cpp
  src/s2/weather_timeline_dc.cpp
  src/s2/data_list_dc.cpp
  src/s2/weather_list_dc.cpp
  src/s2/npc_route_state_dc.c
  src/s2/weather_fixc_dc.cpp
  src/s2/weather_clip_dc.cpp
  src/s2/weather_group_dc.cpp
  src/s2/weather_rain_dc.cpp
  src/s2/debug.cpp
  src/s2/texture_cache_dc.cpp
  src/s2/weather_table_dc.cpp
  src/s2/model_render_dc.cpp
  src/platform/dc/mt7_draw.cpp
  src/platform/dc/mt7_modifier.cpp
  src/platform/dc/mt7_display.cpp
  src/platform/dc/mt7_projection.cpp
  src/platform/dc/mt7_materials.cpp
  src/platform/dc/mt7_version.cpp
  src/platform/dc/mt7_settings.cpp
  src/platform/dc/mt7_prepare.cpp
  src/platform/dc/mt7_matrix.S
  src/platform/dc/mt7_packets.S
  src/platform/dc/mt7_float_lights.S
  src/platform/dc/mt7_packed_lights.S
  src/platform/dc/am2_vector.S
  src/platform/dc/am2_color.S
  src/s2/fight_hit_dc.S
  src/s2/fight_contact_dc.S
  src/platform/dc/am2_inflate.S
  src/platform/dc/kmybase.S
  src/platform/dc/graphics_state.S
  src/s2/model_texture_coordinates_dc.cpp
  src/s2/palette_dc.cpp
  src/s2/polygon_dc.cpp
  src/s2/model_vertex_links_dc.cpp
  src/s2/model_vertex_links_dc.S
  src/s2/character_transform_dc.cpp
  src/s2/camera_state_dc.cpp
  src/s2/camera_sequence_dc.cpp
  src/s2/camera_conversation_dc.cpp
  src/s2/camera_fov.cpp
  src/s2/camera_parameters.cpp
  src/s2/math.cpp
  src/s2/object_xforms.cpp
  src/s2/character_draw_dc.cpp
  src/s2/event_character_draw_dc.cpp src/s2/event_reflector_dc.cpp
  src/s2/map_event_character_dc.cpp
 src/s2/player_readiness_dc.cpp
  src/s2/qron_transition_dc.cpp
  src/s2/motion_copy_dc.cpp src/s2/motion_work_dc.cpp src/s2/motion_character_dc.cpp
  src/s2/motion_target_facing_dc.cpp src/s2/motion_layers_dc.cpp src/s2/motion_records_dc.cpp
  src/s2/motion_request_dc.cpp
  src/s2/motion_node_dc.cpp
  src/s2/model_image_component_dc.cpp
  src/s2/model_clone.cpp
  src/s2/model_image_animation_dc.cpp
 src/s2/graphics_dc.cpp src/s2/map_clip_dc.cpp src/s2/face_data_dc.cpp src/s2/shadow_dc.cpp src/s2/shadow_cast_dc.c src/s2/title_save_sprite_dc.c src/s2/shadow_range.cpp src/s2/flag_wind_dc.cpp src/s2/cold_archive.cpp src/s2/map_render_profile.cpp src/s2/player_state_dc.cpp src/s2/player_config_dc.cpp src/s2/ui_state_dc.cpp src/s2/ui_legacy_icons.cpp src/s2/story_state.cpp src/s2/scenario_flags.cpp src/s2/arcade_rankings_dc.cpp src/s2/calendar_dc.cpp
 src/s2/colour_bar_dc.cpp src/s2/scene_assets_dc.cpp src/platform/dc/weather_texture.cpp src/s2/field_collision.cpp src/s2/texture_motion.cpp src/s2/texture_dc.cpp
  src/s2/motion_registry_dc.cpp src/s2/motion_fallback_dc.cpp
  src/s1/motion_file_dc.cpp src/s2/map_chunk.cpp src/s2/npc_data_dc.c src/s2/lighting.cpp src/s2/legacy_sprite.cpp src/s2/load_title_dc.cpp src/s2/load_title_draw_dc.cpp src/s2/legacy_sprite_slot.cpp src/s2/conversation.cpp src/s2/aica_driver_dc.c src/s2/aica_stream_dc.c src/platform/dc/runtime_arithmetic.cpp
  src/s2/load_title.cpp
  src/platform/dc/sdk.cpp src/platform/dc/cache_sh4.S src/platform/dc/matrix.S src/platform/dc/matrix_registers.S
  src/platform/dc/package.cpp src/platform/dc/screen.cpp src/common/matrix_stack.cpp src/common/math.cpp)
target_sources(shenmue2_dc_core PRIVATE src/s2/load_title_data_dc.c)
target_sources(shenmue2_dc_core PRIVATE src/s2/system_module_task_dc.cpp)
if(SHENMUE_DC_GCC2952)
  set_property(SOURCE src/s2/movie_dc.cpp APPEND PROPERTY COMPILE_OPTIONS -fno-data-sections)
  set_property(SOURCE src/s2/system_module_task_dc.cpp src/s2/event_function_table_dc.cpp src/s2/movie_dc.cpp
    APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
endif()
if(NOT SHENMUE_DC_TARGET STREQUAL "S2_EU")
  target_sources(shenmue2_dc_core PRIVATE src/s2/memo_data_dc.c)
endif()
if(NOT SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  target_sources(shenmue2_dc_core PRIVATE src/s2/npc_obstruction_dc.c src/platform/dc/imask.c src/s2/movie_dc.cpp)
else()
  target_sources(shenmue2_dc_core PRIVATE src/s2/bicycle.cpp src/s2/face_morph_dc.S src/s2/face_morph_dc.c)
  set_property(SOURCE src/s2/face_morph_dc.S src/s2/face_morph_dc.c APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
endif()
if(SHENMUE_DC_TARGET MATCHES "^S2_")
  target_sources(shenmue2_dc_core PRIVATE
    src/s2/fight_reaction.cpp
    src/s2/fight_action.cpp
    src/s2/ui_credits.cpp
    src/s2/pause.cpp src/s2/save.cpp src/s2/warning.cpp src/s2/fight_stage.cpp src/s2/dynamic_tracks.cpp src/s2/elevator.cpp src/s2/advice.cpp
    src/s2/tree.cpp
    src/s2/npc_package_streaming.cpp
    src/s2/npc_package_routes.cpp
    src/s2/npc_area_route.cpp
    src/s2/motion_frame.cpp src/s2/motion_rig.cpp)
  if(NOT SHENMUE_DC_GCC2952)
    set_property(SOURCE src/s2/world_render.cpp src/s2/lens_flare_dc.cpp src/s2/math.cpp src/s2/motion_rig.cpp APPEND PROPERTY COMPILE_OPTIONS -fno-math-errno)
  endif()
endif()
target_sources(shenmue2_dc_core PRIVATE
  src/platform/dc/particles.cpp src/platform/dc/particle_simulation.cpp src/platform/dc/model_strips.S
  src/platform/dc/particle_spawn.S src/s2/navi.cpp src/s2/fight_dialogue.cpp
  src/s2/battle_qte_sprites.cpp src/s2/battle_qte.cpp src/s2/extra_telop.cpp src/s2/fight_object_motion.cpp src/s2/fight_main.cpp src/s2/fight_motion.cpp src/s2/fight_collision.cpp src/s2/help.cpp src/s2/player_input.cpp src/s2/maze.cpp
  src/s2/help_labels_dc.c src/s2/help_text_dc.c src/s2/fight_dialogue_data_dc.c src/s2/inventory_items_dc.c src/s2/model_image_tokens_dc.c src/s2/advice_messages_dc.c src/s2/moves_scroll_data_dc.c src/s2/warning_messages_dc.c src/s2/fight_style_names_dc.c src/s2/title_sprite_data_dc.c src/s2/memo_dictionary_dc.c src/s2/easy_option_data_dc.c src/s2/character_tokens_dc.c src/s2/extra_telop_data_dc.c src/s2/shadow_model_tokens_dc.c src/s2/character_control_tokens_dc.c src/s2/character_node_tokens_dc.c src/s2/elevator_sources_dc.c src/s2/hdgm_sprite_files_dc.c src/s2/fight_instructions_dc.c
  src/s2/navi_map_data_dc.c
  src/s2/maze_data_dc.c
  src/s2/item_selector_labels_dc.c
  src/s2/npc_package.cpp src/s2/npc_package_schedule.cpp src/s2/npc_package_simulation.cpp src/s2/npc_package_transition.cpp
  src/s2/player_companions.cpp src/s2/player_movement.cpp src/s2/player_held.cpp src/s2/player_placement.cpp src/s2/player_collision.cpp
  src/s2/title_save_draw_dc.cpp src/s2/date_time.cpp src/s2/memo.cpp src/s2/navigation.cpp src/s2/pawn.cpp src/s2/pawn_shop.cpp
  src/s2/moves_scroll.cpp src/s2/item_wf.cpp src/s2/weather_particles_dc.S
  src/platform/dc/particle_fft.cpp src/platform/dc/fft_radix4.S src/platform/dc/particle_effects.cpp
  src/platform/dc/particle_renderer.cpp src/platform/dc/particle_draw.S)
if(NOT SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  set_property(SOURCE src/s2/map_characters_dc.cpp APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
endif()
set_property(SOURCE src/s2/face_mouth_shapes_dc.cpp APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections)
set_property(SOURCE src/platform/dc/mt7_display.cpp APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
set_property(SOURCE src/platform/dc/mt7_prepare.cpp src/platform/dc/mt7_modifier.cpp APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch -fno-function-sections -Wa,--no-pad-sections)
set_property(SOURCE src/platform/dc/mt7_settings.cpp APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch -fno-function-sections)
set_property(SOURCE src/platform/dc/mt7_version.cpp src/platform/dc/mt7_draw.cpp APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch)
set_property(SOURCE src/s2/aica_driver_dc.c src/platform/dc/imask.c APPEND PROPERTY COMPILE_OPTIONS -O0 -fno-common -fno-function-sections)
set_property(SOURCE src/platform/dc/imask.c APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
set_property(SOURCE src/s2/motion_registry_dc.cpp APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections)
set_property(SOURCE src/s2/motion_character_dc.cpp src/s2/motion_fallback_dc.cpp APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
set_property(SOURCE src/s2/aica_stream_dc.c APPEND PROPERTY COMPILE_OPTIONS -O0 -fno-common)
set_property(SOURCE src/s2/hand_dc.c src/s2/npc_data_dc.c src/s2/npc_route_state_dc.c APPEND PROPERTY COMPILE_OPTIONS -fno-common)
set_property(SOURCE src/s2/model_image_tokens_dc.c src/s2/moves_scroll_data_dc.c src/s2/easy_option_data_dc.c src/s2/fight_instructions_dc.c src/s2/character_tokens_dc.c APPEND PROPERTY COMPILE_OPTIONS -fno-data-sections)

if(SHENMUE_DC_MODS)
  target_sources(shenmue2_dc_core PRIVATE src/enhancements/mods_menu_dc.c src/s2/mods_menu_dc.cpp)
  target_compile_definitions(shenmue2_dc_core PRIVATE SHENMUE_DC_MODS=1)
endif()
target_include_directories(shenmue2_dc_core PUBLIC "${PROJECT_SOURCE_DIR}/src")
target_include_directories(shenmue2_dc_core PRIVATE "${_dc_zlib_dir}")
target_compile_definitions(shenmue2_dc_core PUBLIC ${_shenmue_dc_definition})
if(NOT SHENMUE_DC_GCC2952)
  target_compile_features(shenmue2_dc_core PUBLIC cxx_std_20)
endif()
if(SHENMUE_DC_GCC2952)
  # Let the assembler resolve short conditional branches near the SH-4 range limit.
  set_property(SOURCE src/common/matrix_inverse_dc.cpp src/s2/npc_area_route.cpp src/s2/fight_main.cpp
    APPEND PROPERTY COMPILE_OPTIONS -mrelax)
  target_sources(shenmue2_dc_core PRIVATE src/s2/hlib_heap_dc.S src/s2/character_node_dc.S
    src/s2/hand_matrix_dc.S src/s2/collision_capsule_dc.c src/s2/fixed_angle_dc.S src/s2/model_matrix_dc.S)
endif()
target_compile_options(shenmue2_dc_core PRIVATE -ffunction-sections -fdata-sections -fno-math-errno)
if(SHENMUE_DC_GCC2952)
  target_compile_options(shenmue2_dc_core PRIVATE -Wa,--no-pad-sections)
endif()

add_executable(shenmue2_dc EXCLUDE_FROM_ALL
  src/platform/dc/boot_monitor.S src/platform/dc/start.S src/s2/startup_dc.cpp src/s2/event_function_table_dc.cpp)
if(NOT SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  target_sources(shenmue2_dc_core PRIVATE src/s2/hiki_model.cpp)
  target_sources(shenmue2_dc_core PRIVATE src/platform/dc/terrain_channel.cpp)
  if(SHENMUE_DC_GCC2952)
    target_sources(shenmue2_dc_core PRIVATE src/s2/sample_module_dc.cpp)
    set_property(SOURCE src/s2/sample_module_dc.cpp src/platform/dc/terrain_channel.cpp
      APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
  endif()
endif()

target_compile_options(shenmue2_dc PRIVATE -ffunction-sections -fdata-sections -fno-math-errno)
if(SHENMUE_DC_GCC2952)
  target_compile_options(shenmue2_dc PRIVATE -Wa,--no-pad-sections)
endif()
if(SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  set(_s2_event_function_count 850)
elseif(SHENMUE_DC_TARGET STREQUAL "S2_EU")
  set(_s2_event_function_count 895)
else()
  set(_s2_event_function_count 893)
endif()
target_link_options(shenmue2_dc PRIVATE -nostartfiles -nostdlib
  "-Wl,-EL,--defsym,__dc_segment=${_shenmue_dc_segment},--defsym,__dc_event_function_count=${_s2_event_function_count},-L,${_s2_config_dir},-T,${_shenmue_dc_linker},--gc-sections,-Map,${CMAKE_CURRENT_BINARY_DIR}/shenmue2_dc.map")
target_link_libraries(shenmue2_dc PRIVATE shenmue2_dc_core)
set_target_properties(shenmue2_dc PROPERTIES SUFFIX ".elf"
  LINK_DEPENDS "${_shenmue_dc_linker};${_s2_config_dir}/layout.ld")
if(SHENMUE_DC_MODS)
  set(_s2_mods_linker "${PROJECT_SOURCE_DIR}/src/platform/dc/shenmue2_mods.ld")
  target_link_options(shenmue2_dc BEFORE PRIVATE "-Wl,-T,${_s2_mods_linker}")
  set_property(TARGET shenmue2_dc APPEND PROPERTY LINK_DEPENDS "${_s2_mods_linker}")
endif()
add_custom_command(TARGET shenmue2_dc POST_BUILD
  COMMAND "${CMAKE_OBJCOPY}" -O binary --gap-fill 0
    "$<TARGET_FILE:shenmue2_dc>" "${CMAKE_CURRENT_BINARY_DIR}/1ST_READ.BIN"
  BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/1ST_READ.BIN"
  VERBATIM)

target_sources(shenmue2_dc_core PRIVATE
  src/platform/dc/gd_api.c src/platform/dc/gd_handle.c src/platform/dc/gd_core.c src/platform/dc/gd_driver.c
  src/platform/dc/vmsapi.c src/platform/dc/vmscmd.c src/platform/dc/vmsfile.c src/platform/dc/vmsphys.c src/platform/dc/peripheral.c
  src/platform/dc/vmsrequest.c src/platform/dc/vmsio.c
  src/platform/dc/nj_fog.c src/platform/dc/ceilf.c src/platform/dc/flash.c src/platform/dc/backup.c)
set_property(SOURCE src/platform/dc/vmsfile.c src/platform/dc/vmsphys.c src/platform/dc/peripheral.c
  src/platform/dc/vmsrequest.c src/platform/dc/vmsio.c
  src/platform/dc/gd_api.c src/platform/dc/gd_handle.c src/platform/dc/gd_core.c src/platform/dc/gd_driver.c src/platform/dc/vmsapi.c src/platform/dc/vmscmd.c
  APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch)
set_property(SOURCE src/platform/dc/vmsapi.c src/platform/dc/vmscmd.c APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections)
set_property(SOURCE src/platform/dc/vmsapi.c APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
set_property(SOURCE src/platform/dc/vmsio.c APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
if(NOT SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  target_sources(shenmue2_dc_core PRIVATE src/platform/dc/vmsmedia.c)
  set_property(SOURCE src/platform/dc/vmsmedia.c APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch -fno-function-sections -Wa,--no-pad-sections)
endif()
target_sources(shenmue2_dc_core PRIVATE src/platform/dc/kminitstate.c)
target_sources(shenmue2_dc_core PRIVATE src/platform/dc/kdapi.c src/platform/dc/kdvendor.c src/platform/dc/vms_rw.c src/platform/dc/vmsdev.c)
set_property(SOURCE src/platform/dc/kminitstate.c src/platform/dc/kdapi.c src/platform/dc/kdvendor.c src/platform/dc/vms_rw.c src/platform/dc/vmsdev.c APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch)
target_sources(shenmue2_dc_core PRIVATE src/platform/dc/fm.c src/platform/dc/fmcrc.c src/platform/dc/rfiber.c src/platform/dc/vmsfib.c)
set_property(SOURCE src/platform/dc/fm.c src/platform/dc/fmcrc.c src/platform/dc/rfiber.c src/platform/dc/vmsfib.c APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch)
set_property(SOURCE src/platform/dc/vmscmd.c src/platform/dc/fmcrc.c src/platform/dc/vms_rw.c src/platform/dc/vmsdev.c src/platform/dc/vmsfib.c APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
if(SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  target_sources(shenmue2_dc_core PRIVATE src/platform/dc/vmsexec.c)
  set_property(SOURCE src/platform/dc/vmsexec.c APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch -Wa,--no-pad-sections)
endif()
target_sources(shenmue2_dc_core PRIVATE src/platform/dc/mpgbl.c)
target_sources(shenmue2_dc_core PRIVATE src/platform/dc/pdmain.c src/platform/dc/pdalarm.c src/platform/dc/lcd.c)
target_sources(shenmue2_dc_core PRIVATE
  src/platform/dc/gd_play.c src/platform/dc/gd_dir.c src/platform/dc/gd_dec.c src/platform/dc/pdserver.c src/platform/dc/pdtmr.c)
set_property(SOURCE
  src/platform/dc/gd_play.c src/platform/dc/gd_dir.c src/platform/dc/gd_dec.c src/platform/dc/pdserver.c src/platform/dc/pdtmr.c
  APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch)
set_property(SOURCE src/platform/dc/gd_play.c src/platform/dc/pdtmr.c APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
if(NOT SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  target_sources(shenmue2_dc_core PRIVATE src/platform/dc/pddirect.c)
  set_property(SOURCE src/platform/dc/pddirect.c APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch -fno-function-sections -Wa,--no-pad-sections)
endif()
target_sources(shenmue2_dc_core PRIVATE
  src/platform/dc/rfserver.c src/platform/dc/syintdump.c src/platform/dc/syintscif.c src/platform/dc/vmsread.c src/platform/dc/kmstub.c)
set_property(SOURCE src/platform/dc/rfserver.c src/platform/dc/syintdump.c src/platform/dc/syintscif.c src/platform/dc/vmsread.c src/platform/dc/kmstub.c
  APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch)
set_property(SOURCE src/platform/dc/syintdump.c APPEND PROPERTY COMPILE_OPTIONS -fno-data-sections)
set_property(SOURCE src/platform/dc/syintdump.c src/platform/dc/syintscif.c APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
set_property(SOURCE src/platform/dc/pdmain.c src/platform/dc/pdalarm.c src/platform/dc/lcd.c APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch -fno-function-sections -Wa,--no-pad-sections)
target_sources(shenmue2_dc_core PRIVATE src/platform/dc/mpframe.c src/platform/dc/mpdrv.c src/platform/dc/pdconvert.c src/platform/dc/mpapi.c)
set_property(SOURCE src/platform/dc/mpframe.c src/platform/dc/mpdrv.c src/platform/dc/pdconvert.c APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch)
set_property(SOURCE src/platform/dc/mpapi.c APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch -fno-function-sections -Wa,--no-pad-sections)
set_property(SOURCE src/platform/dc/backup.c APPEND PROPERTY COMPILE_OPTIONS -fno-data-sections)
set_property(SOURCE src/platform/dc/flash.c src/platform/dc/backup.c APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch -fno-function-sections -Wa,--no-pad-sections)
set_property(SOURCE src/platform/dc/gd_api.c src/platform/dc/gd_driver.c APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)

target_sources(shenmue2_dc_core PRIVATE src/platform/dc/gdc_lib.S src/platform/dc/kcfg.S src/platform/dc/sybtfl.S src/platform/dc/kmglobal.c
  src/platform/dc/sh4tmr.c src/platform/dc/sycache.c src/platform/dc/sycache_s.S src/platform/dc/sychain.c src/platform/dc/syg2.c src/platform/dc/syhw.c
  src/platform/dc/syint.c src/platform/dc/sysq.c src/platform/dc/sybrd.c src/platform/dc/sycbl.c
  src/platform/dc/sycfg.c src/platform/dc/sybtcfg.c src/platform/dc/syextchk.c src/platform/dc/symmu.c
  src/platform/dc/cri/adx_fs.S src/platform/dc/cri/adx_inis.S src/platform/dc/cri/adx_stm.S src/platform/dc/cri/adx_tlk2.S src/platform/dc/cri/adx_tsvr.S
  src/platform/dc/cri/mw_rna.S src/platform/dc/cri/mw_sdnm.S
  src/platform/dc/cri/adx_tlk.S src/platform/dc/cri/ahx_dec.S src/platform/dc/cri/ahx_dsp.S)
if(NOT SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  target_sources(shenmue2_dc_core PRIVATE src/platform/dc/syb2.c src/platform/dc/sybt.c)
endif()
target_sources(shenmue2_dc_core PRIVATE src/platform/dc/syrtc.c src/platform/dc/syrtc_clock.c)
target_link_options(shenmue2_dc PRIVATE "-Wl,-u,_sygRtcBuild")
set_property(SOURCE src/platform/dc/sh4tmr.c src/platform/dc/sycache.c src/platform/dc/sychain.c src/platform/dc/syg2.c src/platform/dc/syhw.c
  src/platform/dc/syint.c src/platform/dc/sysq.c src/platform/dc/sybrd.c src/platform/dc/sycbl.c src/platform/dc/syb2.c src/platform/dc/sybt.c
  src/platform/dc/sycfg.c src/platform/dc/sybtcfg.c src/platform/dc/syextchk.c src/platform/dc/syrtc.c src/platform/dc/syrtc_clock.c
  src/platform/dc/symmu.c src/platform/dc/kmglobal.c APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch)
set_property(SOURCE src/s2/weather_wind_dc.cpp APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections)
if(SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  set_property(SOURCE src/s2/weather_wind_dc.cpp APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
endif()
set_property(SOURCE src/platform/dc/sh4tmr.c src/platform/dc/sycache_s.S APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
set_property(SOURCE src/platform/dc/sh4tmr.c APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -fno-data-sections)
set_property(SOURCE src/s2/cold_archive.cpp APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections)
if(NOT SHENMUE_DC_TARGET STREQUAL "S2_EU")
  set_property(SOURCE src/s2/cold_archive.cpp APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
endif()
set_property(SOURCE src/platform/dc/sychain.c APPEND PROPERTY COMPILE_OPTIONS -fno-common -fno-function-sections -Wa,--no-pad-sections)
set_property(SOURCE
  src/platform/dc/fog.cpp src/platform/dc/kmglobal.c src/platform/dc/weather_texture.cpp src/s2/aica_stream_dc.c
  src/s2/camera_fov.cpp src/s2/camera_parameters.cpp src/s2/character_collision_pair_dc.cpp
  src/s2/character_control_constructor_dc.cpp src/s2/character_transparency_dc.cpp src/s2/collision_capsule_dc.c
  src/s2/character_definition_dc.cpp src/s2/dynamic_tracks.cpp
  src/s2/date_time.cpp src/s2/disc_number_dc.cpp src/s2/face_data_dc.cpp src/s2/full_map_menu.cpp
  src/s2/game_display.cpp src/s2/lrgb_dc.cpp src/s2/map_command_cells_dc.cpp src/s2/map_draw_dc.cpp
  src/s2/model_image_animation_dc.cpp src/s2/modifier_volume_dc.cpp src/s2/motion_layers_dc.cpp
  src/s2/motion_records_dc.cpp src/s2/motion_request_dc.cpp src/s2/player_flags_dc.cpp src/s2/player_readiness_dc.cpp
  src/s2/prop_draw_dc.cpp src/s2/reflector_board_draw_dc.cpp src/s2/reflector_board_light_dc.cpp src/s2/shadow_cast_dc.c
  src/s2/title_save_sprite_dc.c
  APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections)
set_property(SOURCE
  src/platform/dc/gd_handle.c src/platform/dc/particles.cpp src/s2/area_jump_geometry_dc.cpp src/s2/area_jump_state_dc.cpp
  src/s2/event_character_draw_dc.cpp src/s2/event_reflector_dc.cpp
  src/s2/character_pose_dc.cpp src/s2/map_records_dc.cpp
  src/s2/character_transform_dc.cpp src/s2/elevator.cpp src/s2/event_character_state_dc.cpp
  src/s2/event_character_transform_dc.cpp src/s2/event_package_dc.cpp src/s2/face_controller_dc.cpp
  src/s2/flag_wind_dc.cpp src/s2/hand_dc.c src/s2/hand_staging_dc.cpp src/s2/hand_state_dc.cpp src/s2/handcuffs.cpp
  src/s2/hand_model_dc.cpp src/s2/hand_pose.cpp src/s2/weather_list_dc.cpp
  src/s2/npc_data_dc.c src/s2/pad_control_dc.cpp src/s2/pre_pad_control_dc.cpp
  src/s2/motion_node_dc.cpp
  src/s2/lflt_dc.cpp src/s2/palette_dc.cpp src/s2/polygon_dc.cpp
  src/s2/weather_noise_dc.cpp src/s2/window_dc.cpp src/s2/warning.cpp src/s2/qron_transition_dc.cpp
  src/s2/lcdm.cpp src/s2/legacy_hud_text.cpp src/s2/lens_flare_dc.cpp src/s2/map_render_profile.cpp
  src/s2/minigame_random.cpp src/s2/model_image_component_dc.cpp src/s2/model_texture_coordinates_dc.cpp
  src/s2/motion_frame.cpp src/s2/motion_target_facing_dc.cpp src/s2/navigation_map.cpp src/s2/npc_package_transition.cpp
  src/s2/object_xforms.cpp src/s2/pause.cpp src/s2/scene_path.cpp src/s2/screen_film.cpp src/s2/startup_dc.cpp
  src/s2/audio_partition_dc.cpp src/s2/button_mediation_dc.cpp src/s2/time_compass_dc.cpp src/s2/tree.cpp src/s2/ui_credits.cpp src/s2/weather_timeline_dc.cpp
  APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
set_property(SOURCE src/s2/character_definition_dc.cpp src/s2/map_records_dc.cpp APPEND PROPERTY COMPILE_OPTIONS -fno-data-sections)
set_property(SOURCE src/s2/weather.cpp APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
if(SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  set_property(SOURCE src/s2/aica_stream_dc.c src/s2/debug_tree.cpp APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
  set_property(SOURCE src/s2/bicycle.cpp src/s2/collision_primitives.cpp src/s2/orientation_arc.cpp
    APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
endif()
set_property(SOURCE src/platform/dc/sycache.c APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
set_property(SOURCE src/platform/dc/syg2.c APPEND PROPERTY COMPILE_OPTIONS -fno-common -Wa,--no-pad-sections)
set_property(SOURCE src/platform/dc/syhw.c src/platform/dc/syint.c src/platform/dc/sysq.c src/platform/dc/sybrd.c src/platform/dc/sycbl.c
  src/platform/dc/syb2.c src/platform/dc/sybt.c src/platform/dc/sycfg.c src/platform/dc/sybtcfg.c src/platform/dc/syextchk.c
  src/platform/dc/syrtc_clock.c src/platform/dc/symmu.c APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -fno-common -Wa,--no-pad-sections)
set_property(SOURCE src/platform/dc/sycfg.c APPEND PROPERTY COMPILE_OPTIONS -fno-builtin)
if(SHENMUE_DC_TARGET STREQUAL "S2_EU")
  target_sources(shenmue2_dc_core PRIVATE src/platform/dc/libc_memset.S)
  target_sources(shenmue2_dc_core PRIVATE src/s2/system_region_dc.cpp)
  if(SHENMUE_DC_GCC2952)
    target_sources(shenmue2_dc_core PRIVATE src/s2/pal_display_dc.cpp)
    set_property(SOURCE src/s2/pal_display_dc.cpp src/s2/system_region_dc.cpp
      APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
  endif()
  set_property(SOURCE src/platform/dc/libc_memset.S APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
endif()
set_property(SOURCE src/platform/dc/syrtc.c APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -fno-common)
set_property(SOURCE src/platform/dc/syrtc.c src/platform/dc/syrtc_clock.c src/platform/dc/symmu.c APPEND PROPERTY COMPILE_OPTIONS -fno-data-sections)
foreach(_s2_shinobi_symbol sygTmrBuild syCacheFinish_P2_ syCacheGetForm_P2_ syCacheSetForm_P2_ syCacheICI_P2_ syCacheOCI_P2_ syCacheOCBI
    syCacheOCBP syCacheOCWB syCachePREF syCachePREF_s syCacheMOVCAL syCacheAllocCacheRAM syCacheFreeCacheRAM sygCacheBuild sygCacheVer
    sygChainBuild sygChainVer sygG2Build syG2AicaFifoIsEmpty syG2AicaFifoWaitEmpty syG2DmaClose syG2DmaEndIntrruptHandler syG2DmaIsBusy
    syG2DmaOpen syG2DmaReset syG2DmaResume syG2DmaResumeAll syG2DmaSetPrm syG2DmaSetProtect syG2DmaStop syG2DmaSuspend syG2DmaSuspendAll
    syG2DmaTrigger syG2FifoIsEmpty syG2FifoWaitEmpty syG2Read syG2SysInit syG2Write sygHwBuild syHwInitIntTmr sygIntBuild sygIntVer
    syIntEnableInt sygSqBuild sygSqVer sySqStart sySqEnd syCblCheck sygCblBuild sygCfgBuild syCfgInit syBtCfggBuild sygExtChkBuild sygMmuBuild)
  target_link_options(shenmue2_dc PRIVATE "-Wl,-u,_${_s2_shinobi_symbol}")
endforeach()
set(SHENMUE_DC_SYSROF_LIBRARIES "$ENV{SHENMUE_DC_SYSROF_LIBRARIES}" CACHE STRING "External Hitachi SYSROF libraries as <name>=<path> entries")
set(_s2_sysrof_archives)
foreach(_s2_sysrof_name cri_adxn593 naomi nlobj)
  set(_s2_sysrof_archive "${CMAKE_CURRENT_BINARY_DIR}/sdk-runtime/sysrof_${_s2_sysrof_name}.a")
  set(_s2_sysrof_source)
  foreach(_s2_sysrof_entry IN LISTS SHENMUE_DC_SYSROF_LIBRARIES)
    if(_s2_sysrof_entry MATCHES "^${_s2_sysrof_name}=(.+)$")
      set(_s2_sysrof_source "${CMAKE_MATCH_1}")
    endif()
  endforeach()
  if(NOT _s2_sysrof_source OR NOT EXISTS "${_s2_sysrof_source}")
    message(FATAL_ERROR "Set SHENMUE_DC_SYSROF_LIBRARIES to include ${_s2_sysrof_name}=<external SYSROF library>")
  endif()
  add_custom_command(OUTPUT "${_s2_sysrof_archive}"
    COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/dc/sysrof_to_elf.py" "${_s2_sysrof_source}" "${_s2_sysrof_archive}"
    COMMAND "${CMAKE_RANLIB}" "${_s2_sysrof_archive}"
    DEPENDS "${_s2_sysrof_source}" "${PROJECT_SOURCE_DIR}/tools/dc/sysrof_to_elf.py"
    VERBATIM)
  list(APPEND _s2_sysrof_archives "${_s2_sysrof_archive}")
endforeach()
if(_s2_sysrof_archives)
  add_custom_target(shenmue2_dc_sysrof DEPENDS ${_s2_sysrof_archives})
  add_dependencies(shenmue2_dc shenmue2_dc_sysrof)
  set_property(TARGET shenmue2_dc APPEND PROPERTY LINK_DEPENDS ${_s2_sysrof_archives})
endif()

include("${CMAKE_CURRENT_LIST_DIR}/EventOverlays.cmake")

if(SHENMUE_DC_TARGET STREQUAL "S2_JP_GAMEJAM")
  set(_s2_region gamejam)
elseif(SHENMUE_DC_TARGET STREQUAL "S2_JP_1001")
  set(_s2_region jp)
elseif(SHENMUE_DC_TARGET STREQUAL "S2_US")
  set(_s2_region us)
else()
  set(_s2_region eu)
endif()
file(GLOB _s2_assembly CONFIGURE_DEPENDS
  "${PROJECT_SOURCE_DIR}/src/platform/dc/generated/shared/*.S"
  "${PROJECT_SOURCE_DIR}/src/platform/dc/generated/${_s2_region}/*.S")
target_sources(shenmue2_dc_core PRIVATE ${_s2_assembly})

set(_s2_kamui_sources
  src/platform/dc/kmsurfac.c src/platform/dc/kmsurfac_reset.c src/platform/dc/kmframe.c src/platform/dc/kmvertex.c
  src/platform/dc/kmtexture.c
  src/platform/dc/fballoc_address.c
  src/platform/dc/dma.c
  src/platform/dc/hwinit_reset.c
  src/platform/dc/hwinit.c
  src/platform/dc/video_framebuffer.c
  src/platform/dc/video.c
  src/platform/dc/interupt.c
  src/platform/dc/interupt_callback.c
  src/platform/dc/kmimem.c
  src/platform/dc/bgplane.c
  src/platform/dc/tactrl.c
  src/platform/dc/tactrl_direct.c
  src/platform/dc/fballoc.c
  src/platform/dc/internal.c
  src/platform/dc/kmtex_mipmap.c
  src/platform/dc/kmutil.c
  src/platform/dc/vmsport.c
  src/platform/dc/kmtex.c
  src/platform/dc/fballoc_init.c
  src/platform/dc/inifile.c
  src/platform/dc/interupt_vblank.c
  src/platform/dc/bgplane_init.c
  src/platform/dc/tactrl_region.c)
target_sources(shenmue2_dc_core PRIVATE ${_s2_kamui_sources})
set_property(SOURCE src/platform/dc/gd_core.c src/platform/dc/gd_play.c src/platform/dc/kdapi.c src/platform/dc/mpapi.c
  src/platform/dc/mpgbl.c src/platform/dc/peripheral.c src/platform/dc/pdmain.c src/platform/dc/pdconvert.c src/platform/dc/pdtmr.c
  src/platform/dc/vmsapi.c src/platform/dc/vmscmd.c src/platform/dc/vmsfib.c src/platform/dc/vmsphys.c src/platform/dc/vms_rw.c
  src/platform/dc/rfserver.c src/platform/dc/syintscif.c src/platform/dc/syintdump.c src/platform/dc/interupt.c
  APPEND PROPERTY COMPILE_OPTIONS -fno-common)
set_property(SOURCE ${_s2_kamui_sources} APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch -fno-common)
set_property(SOURCE src/platform/dc/fballoc.c APPEND PROPERTY COMPILE_OPTIONS -fno-data-sections)
set_property(SOURCE src/platform/dc/internal.c src/platform/dc/kmutil.c APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
set_property(SOURCE src/platform/dc/internal.c APPEND PROPERTY COMPILE_OPTIONS -fno-data-sections)
set_property(SOURCE
  src/platform/dc/kmsurfac_reset.c src/platform/dc/kmframe.c src/platform/dc/kmvertex.c
  src/platform/dc/fballoc_address.c
  src/platform/dc/hwinit.c
  src/platform/dc/video.c
  src/platform/dc/interupt_callback.c
  src/platform/dc/tactrl_direct.c
  src/platform/dc/inifile.c src/platform/dc/bgplane_init.c
  APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
set(_s2_kamui_buffer_sources
  src/platform/dc/kmvtxbuf.c src/platform/dc/kmcalbac.c src/platform/dc/kmvtxlst.c src/platform/dc/kmdevice.c src/platform/dc/kmsrvice.c
  src/platform/dc/internal_driver.c src/platform/dc/kmdata.c)
target_sources(shenmue2_dc_core PRIVATE ${_s2_kamui_buffer_sources})
set_property(SOURCE ${_s2_kamui_buffer_sources} APPEND PROPERTY COMPILE_OPTIONS -fno-delayed-branch -fno-common)
set_property(SOURCE
  src/platform/dc/kmvtxbuf.c src/platform/dc/kmcalbac.c src/platform/dc/kmglobal.c src/platform/dc/kmvtxlst.c src/platform/dc/kmsrvice.c
  src/platform/dc/nj_fog.c
  APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections -Wa,--no-pad-sections)
set_property(SOURCE src/platform/dc/kmdevice.c APPEND PROPERTY COMPILE_OPTIONS -fno-function-sections)
if(SHENMUE_DC_TARGET MATCHES "^S2_JP_")
  set_property(SOURCE src/platform/dc/kmdevice.c APPEND PROPERTY COMPILE_OPTIONS -Wa,--no-pad-sections)
endif()
target_sources(shenmue2_dc_core PRIVATE src/platform/dc/nj_globals.cpp src/platform/dc/adxf_build.c)
