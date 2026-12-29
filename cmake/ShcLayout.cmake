set(_units)
foreach(_source IN LISTS _shc_sources)
  if(IS_ABSOLUTE "${_source}")
    set(_unit save_icon_assets)
    file(REAL_PATH "${_source}" _source)
    file(RELATIVE_PATH _relative "${PROJECT_SOURCE_DIR}" "${_source}")
    if(NOT _relative MATCHES "^[.][.]/")
      set(_source "${_relative}")
    endif()
  else()
    string(REGEX REPLACE "^src/(s1/)?|_dc[.](src|c)$" "" _unit "${_source}")
  endif()
  string(SHA256 _id "${_source}")
  string(SUBSTRING "${_id}" 0 16 _id)
  if(DEFINED _object_${_unit})
    message(FATAL_ERROR "Duplicate SHC unit: ${_unit}")
  endif()
  set(_object_${_unit} "game.u${_id}.o")
  list(APPEND _units "${_unit}")
endforeach()

function(_shc_select output section)
  set(_sections "")
  foreach(_unit IN LISTS ARGN)
    if(NOT DEFINED _object_${_unit})
      message(FATAL_ERROR "Unknown SHC unit: ${_unit}")
    endif()
    if(section STREQUAL "C" AND _unit IN_LIST _table_starts)
      get_filename_component(_name "${_unit}" NAME)
      string(APPEND _sections ". = ABSOLUTE(__s1_${_name}_data);\n")
    endif()
    string(APPEND _sections "${_object_${_unit}}(${section})\n")
  endforeach()
  set(${output} "${${output}}${_sections}" PARENT_SCOPE)
endfunction()

if(EXISTS "${_shc_config_dir}/layout.ld")
  set(_shc_static_layout ON)
  set(_game_sections "INCLUDE layout.ld\n")
endif()
_shc_select(_game_sections "P P8 P16" platform/dc/particle_packets)
if(NOT _shc_static_layout)
  return()
endif()

function(_shc_before anchor)
  list(REMOVE_ITEM _order ${ARGN})
  list(FIND _order "${anchor}" _at)
  if(_at LESS 0)
    message(FATAL_ERROR "Missing SHC unit: ${anchor}")
  endif()
  list(INSERT _order ${_at} ${ARGN})
  set(_order "${_order}" PARENT_SCOPE)
endfunction()

function(_shc_group output begin end)
  list(FIND _units "${begin}" _begin)
  list(FIND _units "${end}" _end)
  if(_begin LESS 0 OR _end LESS_EQUAL _begin)
    message(FATAL_ERROR "Invalid SHC group: ${begin} to ${end}")
  endif()
  math(EXPR _count "${_end} - ${_begin}")
  list(SUBLIST _units ${_begin} ${_count} _group)
  list(REMOVE_ITEM _group ${_order} ${_deferred})
  set(${output} "${_group}" PARENT_SCOPE)
endfunction()

set(_order ${_units})
_shc_before(platform/dc/model_bindings_retail platform/dc/model platform/dc/model_packet_stream)
_shc_before(texture_cells_retail platform/dc/screen)
_shc_before(motion_node_blend motion_node_lookup)
_shc_before(model_ordinary_tree platform/dc/cache)
_shc_before(task/char_space task/char_shared)
_shc_before(task/time_arithmetic motion_tmnm_shared)
list(REMOVE_ITEM _order platform/dc/particle_packets)
_shc_before(task/came_developer task/came_transform)
_shc_before(task/modu_retail task/modu)
_shc_before(task/scen/commands_diagnostics_shared task/scen/dispatch_retail)
_shc_before(collision_query_bounds collision_queries_retail)
_shc_before(ui_qte ui_inventory ui_state_retail)
_shc_before(task/cycle_man_commands task/cycle_man_schedule)
_shc_before(motion_information_retail startup_assets_retail)
_shc_before(task/cach_retail task/ctrl_characters)
_shc_before(motion_raw_head_retail task/char_look_point_retail)
_shc_before(scene_memory model_loader_retail)
_shc_before(screen_space_panels_retail ui_item_popup)
list(REMOVE_ITEM _order platform/dc/particle_fft platform/dc/shc_runtime platform/dc/shc_abi
  platform/dc/runtime_arithmetic platform/dc/runtime platform/dc/weather_packet_stream
  platform/dc/particle_renderer platform/dc/model_packets
  platform/dc/weather_packets platform/dc/audio platform/dc/input input
  platform/dc/model_draw platform/dc/model_vertices platform/dc/disc)

set(_starts motion_rig_pose motion_secondary_pose map_info_shared osage_oscillation task/came_combat
  telephone_camera telephone_book task/scen/commands_time vending_model task/scen/selection_main
  task/weather_script task/came_developer task/scenario_movement_splines projected_shadow_lighting_retail
  task/sond_config task/time_arithmetic)
if(SHENMUE_DC_TARGET STREQUAL "S1_EU")
  list(APPEND _starts task/scen/transitions)
else()
  list(APPEND _starts scene_memory motion_tmnm motion_tmnm_work)
endif()
_shc_before(dynamic_map_retail task/obje_models)
list(APPEND _starts model_ordinary_tree motion_file motion_node_blend motion_clock motion_curve
  model_clip_records gzip_decode fight_pose task/save_file_retail task/time_retail
  cloth_pins dynamic_map_aux dlst face_startup_retail fight_pose_initialize task/conv_camera_slots
  task/cach_retail character_step)
if(SHENMUE_DC_TARGET STREQUAL "S1_JP")
  _shc_before(screen_space_panels_retail task/wzog_draw)
  _shc_before(gzip_decode task/effe_weather_packets task/effe_draw_packets)
  _shc_before(model_loader_retail startup_assets_retail)
  _shc_before(cloth_lifecycle_retail task/char_task)
  _shc_before(model_commands map_prelight)
  _shc_before(motion_manager_draw motion_manager_update)
endif()
_shc_before(task/compass_retail map_collision_retail)
_shc_before(motion_raw_frame_retail motion_raw_sampling)
_shc_before(motion_secondary_pose motion_pose_retail)
_shc_before(task/cycle_shutter_retail task/cycle_override_retail)
if(NOT SHENMUE_DC_TARGET STREQUAL "S1_JP")
  _shc_before(task/char_light task/char_iterator_retail)
endif()
string(APPEND _game_sections ". = ABSOLUTE(__s1_hlib);\n")
foreach(_unit IN LISTS _order)
  if(_unit IN_LIST _starts)
    get_filename_component(_name "${_unit}" NAME)
    string(APPEND _game_sections ". = ABSOLUTE(__s1_${_name});\n")
  endif()
  if(NOT DEFINED _object_${_unit})
    message(FATAL_ERROR "Unknown SHC text unit: ${_unit}")
  endif()
  string(APPEND _game_sections "${_object_${_unit}}(P P8 P16)\n")
endforeach()
string(APPEND _game_sections ". = ABSOLUTE(__s1_gdfs);\n")

set(_work
  model_character_draw platform/dc/audio motion_file platform/dc/model_draw platform/dc/model_packet_stream
  platform/dc/model_vertices hlib_memory scene_memory task/gull task/hato platform/dc/weather_packets
  task/came_replay_retail sky_texture task/scrl_state_retail task/scrl character_models_retail calendar
  char_visibility task/kuti task/time_retail cloth_lifecycle_retail face_draw task/effe_instances
  face_cache_reset task/effe_particle_instance task/effe_particle_test_motion task/effe_emitters
  task/effe_registry task/scen/vm face_animation task/fog task/conv_retail task/conv_pause
  task/gcpn_retail task/ctrl_retail hand_motion hand_draw arcade_scores ui_help_state ui_item_popup
  ui_item_menu ui_item_camera ui_collection motion_events motion_fcv_retail inventory_retail
  task/atck_lifecycle_retail lighting_shadow_retail task/lght motion_keyframes_shared
  task/weather_interpolation task/ctrl_common map_collision_retail task/ctrl_callbacks render_passes
  object_reflection task/obje collision_queries_retail task/cycle_chair_retail map_prelight ui_cash
  motion_dispatch_retail motion_rig_limb_retail motion_keyframes_retail motion motion_registry task/motf
  motion_information_retail motion_secondary_retail motion_evaluate_retail motion_model event_camera_retail
  event_camera_state modules/modules_retail task/cycle_map_state_retail task/cycle_man_shared
  task/cycle_script_queries task/cycle_initialize_retail task/cycle_file_retail task/cycle_man_umbrella
  task/cycle_man_steering task/cycle_man_vehicle map_state_retail shadow_startup_retail ui_notification
  dynamic_map_retail task/obje_shared task/padc task/paus render_callbacks navigation motion_foot_retail ui
  task/sond_voice_retail task/sond adfs task/came_player_blend task/updb task/ppad_retail ui_qte
  collision_shared collision_sweep character_control_retail task/save_storage_retail task/came_look_retail
  task/effe_geometry spline modules/arcade task/scenario_sequence_retail event_camera_script task/scen/task
  task/scen/flags_retail task/scen/object_state task/scen/state_retail task/scnf_bytecode task/scen/dialogue
  task/dswk_shared task/scnt_retail task/mitk task/metk telephone_book vending_model task/film_retail
  task/srch task/sond_config task/frontend_state_retail task/edtk ui_tasks ui_icon_state task/scen/relations
  task/scen/selection_transform notebook_model time_calendar task/time task/came_combat task/effe_trwv
  task/sond_bank_retail task/trwv task/effe_trwv_assets task/sond_retail task/fbgg task/btpk
  task/warn_state_retail task/moves_state_retail task/weather_owner_retail task/weather_state_retail
  task/effe_task task/weather_tables_init task/weather_clip platform/dc/model_lighting task/effe_simulation
  task/weather_camera task/weather_startup_retail task/weather_schedule_init
  task/weather_schedule_values_retail platform/dc/weather_texture task/wind_weather task/effe_wind
  task/weather_wind_utils task/wind_render_retail task/came_perspective_retail platform/dc/particle_effects
  task/effe_terrain_draw platform/dc/particle_parameters texture_cells_retail platform/dc/texture
  legacy_renderer platform/dc/aica task/sond_stream
)
if(SHENMUE_DC_TARGET STREQUAL "S1_JP")
  list(APPEND _work task/hplg)
elseif(SHENMUE_DC_TARGET STREQUAL "S1_EU")
  list(APPEND _work settings_retail)
endif()
set(_work_sections ".initialized_work : {\n")
foreach(_unit IN LISTS _units)
  if(_unit IN_LIST _work)
    string(APPEND _work_sections "${_object_${_unit}}(D)\n")
  endif()
endforeach()
string(APPEND _work_sections "}\n")

list(FIND _units task/cycle_man_mnrb _cycle)
list(FIND _units dynamic_map_retail _map)
math(EXPR _count "${_map} - ${_cycle}")
list(SUBLIST _units 0 ${_cycle} _early)
list(SUBLIST _units ${_cycle} ${_count} _late)
list(APPEND _early
  ui_state_retail navigation_regions nav_steering task/updb task/esop task/disp_trial modules/arcade
  task/save_task_retail ui_sleep_save task/scenario_sequence_retail task/scen/commands_character_common
  task/scen/character_index_resolve task/scnf_bytecode task/ui_script task/scen/commands_system_shared
  task/scen/commands_system_common task/scen/sleep_retail task/srch_retail task/came_developer chrd_shadow
  task/sond_config task/title_character_retail task/tmlt task/cdtt_retail task/fbgg task/vehicle_rig
  task/vf_setup task/vf_stage_setup task/warn task/ewzo task/wzog_list task/wzog_training task/wzog_help
  task/wzog_preview task/wind cold_storage save_icon_assets
)
set(_motion_tables
  motion_head_target_retail motion_dispatch_retail motion motion_root cuff motion_adjust motion_parse
  motion_model motion_manager_retail task/cycle_man_commands task/cycle_man_talk task/cycle_man_mnrb task/char
)
set(_deferred
  ${_motion_tables} task/cach_retail task/vf_fighting_style_shared task/char_hand_pose task/vf_fighting_style
  hand_models hand_transform arcade_scores modules/harrier_retail inventory_retail task/cycle_man_vehicle
  motion_rigs screen_space_sprites_retail task/scen/flags_retail calendar cloth_lifecycle_retail
)
list(REMOVE_ITEM _early ${_deferred})
list(REMOVE_ITEM _late ${_deferred} ui_state_retail)
set(_order ${_early})
set(_table_starts task/conv task/scen/character_index_resolve
  motion_head_target_retail task/cycle_man_mnrb osage_initialize)
set(_shared task/scen/transitions task/scrl)
if(SHENMUE_DC_TARGET STREQUAL "S1_JP")
  list(APPEND _table_starts task/disp_retail notebook_text)
  _shc_before(ui_sleep_save notebook_text notebook_state_retail ui_state_retail)
  _shc_before(ui_item_menu item_catalog)
  _shc_before(task/fbgg task/disp_trial task/ctrl_bootstrap_retail)
  set(_model_tables platform/dc/model_packet_stream platform/dc/model_vertices)
  _shc_before(nav_steering player_control)
  list(APPEND _shared task/pack_retail task/paus ui face_cache task/scen/runtime_retail task/scen/dialogue
    task/trwv_shared task/scen/commands_motion_shared patrol_states task/fog_script task/staf_retail
    task/mitk_enqueue task/edtk initialization_assets_retail task/scen/selection_input time_calendar
    task/vf_presentation task/btpk walk3d)
else()
  _shc_before(task/title_character_retail ui_state_retail)
  list(PREPEND _shared platform/dc/aica_stream)
  list(APPEND _shared fight_pose cloth_geometry)
  list(APPEND _table_starts ui_help notebook_state_retail task/srch_retail task/warn)
  if(SHENMUE_DC_TARGET STREQUAL "S1_EU")
    _shc_before(ui_help modules/harrier_retail)
    _shc_before(nav_steering model_lifetime ui_cash motion_update_retail player_control)
    _shc_before(task/tmlt task/disp_trial)
    _shc_before(notebook_state_retail item_catalog)
    list(APPEND _table_starts item_catalog)
    _shc_group(_display task/disp_retail task/warn)
    _shc_group(_script task/scen/task task/srch_retail)
    _shc_before(item_catalog ${_display} ${_script} inventory_retail)
  else()
    list(REMOVE_ITEM _order item_catalog task/save_task_retail modules/hangon_retail)
    _shc_before(task/vf_fighting_transform task/vf_fighting_style)
    _shc_before(task/char_hand task/char_shared)
    _shc_before(task/save_file_retail task/save_game_counter)
    list(APPEND _table_starts task/vf_fighting_style task/updb task/char_hand_pose)
    _shc_before(map_collision map_info map_frustum)
    _shc_before(ui_item_menu ui_help_state)
    _shc_before(task/disp_trial task/hplg_storage_retail)
    _shc_before(notebook_state_retail inventory_retail)
    list(FIND _late task/cycle_man _begin)
    list(FIND _late map_state_retail _end)
    math(EXPR _count "${_end} - ${_begin} + 1")
    list(SUBLIST _late ${_begin} ${_count} _cycle_tables)
    _shc_before(nav_steering model_lifetime ui_cash motion_update_retail ${_cycle_tables})
    _shc_before(nav_steering ui task/pack_retail task/paus face_cache)
    _shc_before(task/scen/commands_character_common task/ctrl_retail)
    _shc_before(task/scen/character_index_resolve task/scen/runtime_retail)
    _shc_before(task/srch_retail task/scen/dialogue task/trwv_shared task/scen/commands_motion_shared
      patrol_states task/fog_script task/scen/selection_input)
    _shc_before(task/warn task/vf_presentation)
  endif()
endif()
if(NOT SHENMUE_DC_TARGET STREQUAL "S1_EU")
  list(APPEND _shared platform/dc/model platform/dc/model_draw platform/dc/model_packet_stream
    platform/dc/model_packets platform/dc/model_vertices platform/dc/particle_packets)
endif()
_shc_before(nav_steering task/cycle_man_vehicle map_info_shared)
_shc_before(task/scen/character_index_resolve task/scen/commands_system_shared)
list(REMOVE_ITEM _order ${_shared})
list(APPEND _order ${_shared})
list(REMOVE_ITEM _late ${_order})
if(_model_tables)
  list(REMOVE_ITEM _order ${_model_tables})
endif()
if(SHENMUE_DC_TARGET STREQUAL "S1_JP")
  set(_player_tables task/cycle_man_vehicle player_control nav_steering task/save_task_retail)
  list(REMOVE_ITEM _order ${_player_tables})
endif()
_shc_select(_tables C ${_order})
string(APPEND _tables ". = ABSOLUTE(__s1_calendar);\n")
_shc_select(_tables C calendar)
string(APPEND _tables ". = ABSOLUTE(__s1_cloth);\n")
_shc_select(_tables C cloth_lifecycle_retail)
string(APPEND _tables ". = ABSOLUTE(__s1_screen_space_sprites);\n")
_shc_select(_tables C screen_space_sprites_retail ${_model_tables})
string(APPEND _tables ". = ABSOLUTE(__s1_builtin_models);\n")
_shc_select(_tables D builtin_models)
set(_hands task/cach_retail task/vf_fighting_style_shared task/char_hand_pose task/vf_fighting_style)
set(_arcade hand_models hand_transform arcade_scores)
if(SHENMUE_DC_TARGET STREQUAL "S1_US")
  set(_hands task/cach_retail task/char_hand_pose task/vf_fighting_style_shared hand_models)
  set(_arcade hand_transform arcade_scores modules/hangon_retail modules/harrier_retail)
elseif(SHENMUE_DC_TARGET STREQUAL "S1_JP")
  list(APPEND _arcade modules/harrier_retail)
endif()
_shc_select(_tables C ${_hands})
if(SHENMUE_DC_TARGET STREQUAL "S1_US")
  string(APPEND _tables ". = ABSOLUTE(__s1_hand_motions);\n")
endif()
_shc_select(_tables D hand_motion_catalogue_retail)
_shc_select(_tables C ${_arcade})
if(NOT SHENMUE_DC_TARGET STREQUAL "S1_JP")
  string(APPEND _tables ". = ABSOLUTE(__s1_item_records);\n")
endif()
_shc_select(_tables D item_catalog)
if(SHENMUE_DC_TARGET STREQUAL "S1_US")
  _shc_select(_tables C item_catalog)
elseif(SHENMUE_DC_TARGET STREQUAL "S1_JP")
  _shc_select(_tables C inventory_retail)
endif()
_shc_select(_tables D task/disp_load_retail chrd)
if(SHENMUE_DC_TARGET STREQUAL "S1_JP")
  _shc_select(_tables D notebook_text)
  _shc_select(_tables C task/scen/flags_retail)
endif()
if(NOT SHENMUE_DC_TARGET STREQUAL "S1_US")
  _shc_select(_tables D notebook_state_retail)
endif()
_shc_select(_tables C ${_late})
string(APPEND _tables ". = ABSOLUTE(__s1_motion_rigs);\n")
_shc_group(_maps dynamic_map_retail osage_hair)
_shc_select(_tables C motion_rigs ${_motion_tables} ${_maps})
if(NOT SHENMUE_DC_TARGET STREQUAL "S1_EU")
  list(FIND _units task/weather_tables_init _weather)
  list(SUBLIST _units 0 ${_weather} _order_tail)
  list(REMOVE_ITEM _order_tail ${_order} ${_late} calendar cloth_lifecycle_retail
    screen_space_sprites_retail ${_model_tables} motion_rigs ${_hands} ${_arcade} inventory_retail item_catalog
    ${_motion_tables} ${_maps})
  if(SHENMUE_DC_TARGET STREQUAL "S1_JP")
    list(REMOVE_ITEM _order_tail task/scen/flags_retail ${_player_tables})
  else()
    set(_order ${_order_tail})
    _shc_before(player_stats_retail task/save_task_retail task/save_draw_retail)
    set(_order_tail ${_order})
  endif()
  _shc_select(_tables C ${_order_tail})
  string(APPEND _tables ". = ABSOLUTE(__s1_weather_tables);\n")
  _shc_select(_tables C task/weather_tables_init)
endif()
if(SHENMUE_DC_TARGET STREQUAL "S1_JP")
  _shc_select(_tables C ${_player_tables})
endif()
