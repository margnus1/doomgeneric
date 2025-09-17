cmake_minimum_required(VERSION 3.28)
project(DoomGeneric LANGUAGES C)
set(CMAKE_C_STANDARD 11)

set(DOOMPORT iar CACHE STRING "Select which backend to use")
set_property(CACHE DOOMPORT PROPERTY STRINGS xlib sdl win iar)

add_executable(doomgeneric
  dummy.c am_map.c doomdef.c doomstat.c dstrings.c d_event.c d_items.c d_iwad.c
  d_loop.c d_main.c d_mode.c d_net.c f_finale.c f_wipe.c g_game.c hu_lib.c
  hu_stuff.c info.c i_cdmus.c i_endoom.c i_joystick.c i_scale.c i_sound.c
  i_system.c i_timer.c memio.c m_argv.c m_bbox.c m_cheat.c m_config.c
  m_controls.c m_fixed.c m_menu.c m_misc.c m_random.c p_ceilng.c p_doors.c
  p_enemy.c p_floor.c p_inter.c p_lights.c p_map.c p_maputl.c p_mobj.c
  p_plats.c p_pspr.c p_saveg.c p_setup.c p_sight.c p_spec.c p_switch.c
  p_telept.c p_tick.c p_user.c r_bsp.c r_data.c r_draw.c r_main.c r_plane.c
  r_segs.c r_sky.c r_things.c sha1.c sounds.c statdump.c st_lib.c st_stuff.c
  s_sound.c tables.c v_video.c wi_stuff.c w_checksum.c w_file.c w_main.c
  w_wad.c z_zone.c w_file_stdc.c i_input.c i_video.c doomgeneric.c)

set(USE_POSIX_MMAP OFF CACHE BOOL "Use MMAP")
if(USE_POSIX_MMAP)
  target_compile_definitions(doomgeneric PUBLIC HAVE_MMAP=1)
  target_sources(doomgeneric PRIVATE w_file_posix.c)
endif()

if (DOOMPORT STREQUAL xlib)
  target_link_libraries(doomgeneric X11)
  target_sources(doomgeneric PRIVATE doomgeneric_xlib.c)
elseif(DOOMPORT STREQUAL sdl)
  find_package(SDL2 REQUIRED)
  target_link_libraries(doomgeneric ${SDL2_LIBRARIES})
  target_sources(doomgeneric PRIVATE doomgeneric_sdl.c)
  # Sound support
  find_package(SDL2_MIXER)
  if(SDL2_MIXER_FOUND)
    target_sources(doomgeneric PRIVATE mus2mid.c i_sdlmusic.c i_sdlsound.c)
    target_link_libraries(doomgeneric SDL2_mixer::SDL2_mixer)
    target_compile_definitions(doomgeneric PRIVATE FEATURE_SOUND)
  endif()
elseif(DOOMPORT STREQUAL win)
  target_sources(doomgeneric PRIVATE doomgeneric_win.c)
elseif(DOOMPORT STREQUAL iar)
  target_sources(doomgeneric PRIVATE doomgeneric_iar.c)
  target_compile_definitions(doomgeneric PRIVATE)
  target_compile_options(doomgeneric PRIVATE --dlib_config=full --language=gnu --diag_warning=Pe513 --diag_warning=Pe167)
else()
  message(FATAL_ERROR "Unknown port selection ${DOOMPORT}")
endif()
