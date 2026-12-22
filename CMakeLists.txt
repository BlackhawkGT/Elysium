cmake_minimum_required(VERSION 3.24)
# Visual C++'s runtime checks are chosen per target (MSVC_RUNTIME_CHECKS) instead of being in the Debug flags
if (POLICY CMP0184)
    cmake_policy(SET CMP0184 NEW)
endif()
project(Elysium LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)

# Debug builds keep the C++ library's range checks but not its record of every iterator, which takes a lock for each
# one made or copied. Every C++ file linked together must agree on this, so it comes before the libraries are fetched.
if (MSVC)
    add_compile_definitions($<$<AND:$<CONFIG:Debug>,$<COMPILE_LANGUAGE:CXX>>:_ITERATOR_DEBUG_LEVEL=1>)
endif()
# The C and C++ runtime goes into the program, so Windows needs no Visual C++ download to run it. The fetched
# libraries take the same, also those written for an older CMake.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)
# On Android the game is a shared library, so every library linked into it, the fetched ones too, needs code that
# works at any address
if (ANDROID)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
    # vk-bootstrap sets it from an option of its own
    set(VK_BOOTSTRAP_POSITION_INDEPENDENT_CODE ON)
endif()
# A multiply followed by an add stays two steps. On ARM, GCC and Clang would merge them into one instruction that
# rounds once, and the results would differ from x86's.
if (NOT MSVC)
    add_compile_options($<$<COMPILE_LANGUAGE:C,CXX>:-ffp-contract=off>)
endif()

include(cmake/deps.cmake)
# The import tool and the release packages are for computers. For phones (iOS, Android) only the game
# itself is built, as a check that it compiles there.
if (IOS OR ANDROID)
    set(ELYSIUM_DESKTOP OFF)
else()
    set(ELYSIUM_DESKTOP ON)
endif()
# The game itself runs on Windows, 64-bit Linux and macOS; iOS and Android build the rest as a check
if (WIN32 OR (CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SIZEOF_VOID_P EQUAL 8) OR (APPLE AND NOT IOS))
    set(ELYSIUM_GAME ON)
else()
    set(ELYSIUM_GAME OFF)
endif()
# How the game's files are compiled: game_prefix.h comes before each of them. The game code was written for the PS1's
# compiler, where plain char is unsigned, signed numbers wrap, pointers of different types may point at the same
# memory, a pointer may count down to 0, a loop may read on past the end of its table and a global without a value may
# be defined in several files. Newer compilers refuse some of what it does with pointers, which older ones only warned
# about. A call to a function without a declaration is an error, since a pointer or a short it returns would come back
# wrong. So is an address kept in a smaller number or made from one, since the 64-bit build would lose its upper half.
# -w would hide those errors too, so GCC turns off the one kind of warning the game code gives it and Clang all others.
if (MSVC)
    set(MML2_GAME_OPTIONS /W1 /we4013 /we4305 /we4311 /we4312 /J
        "/FI${CMAKE_SOURCE_DIR}/src/port/game_platform/game_prefix.h")
else()
    set(MML2_GAME_OPTIONS -funsigned-char -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -fcommon
        $<$<C_COMPILER_ID:GNU>:-Wno-incompatible-pointer-types> $<$<C_COMPILER_ID:Clang,AppleClang>:-Wno-everything>
        -Werror=int-conversion -Werror=pointer-to-int-cast -Werror=int-to-pointer-cast
        -Werror=implicit-function-declaration -Wno-error=implicit-int
        $<$<C_COMPILER_ID:GNU>:-fno-aggressive-loop-optimizations>
        $<$<C_COMPILER_ID:Clang,AppleClang>:-Wno-error=incompatible-function-pointer-types>
        -include "${CMAKE_SOURCE_DIR}/src/port/game_platform/game_prefix.h")
endif()

# The menu font (from the Inter download in cmake/deps.cmake)
set(ELYSIUM_FONT "${inter_font_SOURCE_DIR}/extras/ttf/Inter-SemiBold.ttf")
# The fonts for the game's text in sharp letters, regular and bold (from the BIZ UDPGothic download)
set(ELYSIUM_TEXT_FONT "${biz_ud_gothic_SOURCE_DIR}/BIZUDPGothic-Regular.ttf")
set(ELYSIUM_TEXT_FONT_BOLD "${biz_ud_gothic_SOURCE_DIR}/BIZUDPGothic-Bold.ttf")

# Warnings for the code in src/port
function(elysium_warnings target)
    if (MSVC)
        # The game's headers have zero-length arrays, the form the PS1 compiler takes, and unnamed structs, which MSVC
        # calls extensions (C4200, C4201)
        target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:/W4;/wd4200;/wd4201;/permissive-;/utf-8>)
        # the standard C file and string functions are fine here
        target_compile_definitions(${target} PRIVATE _CRT_SECURE_NO_WARNINGS)
    else()
        # Vulkan's settings structures are filled as {VK_STRUCTURE_TYPE_...} with the rest left zero, on purpose
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wno-missing-field-initializers)
    endif()
endfunction()

# Platform pieces that need no window: the one-time disc import, the data folder, the PS1 containers
add_library(elysium_platform STATIC
    src/port/platform/built_in_files.cpp
    src/port/platform/built_in_files.h
    src/port/platform/cache_folder.cpp
    src/port/platform/cache_folder.h
    src/port/platform/clocks.cpp
    src/port/platform/clocks.h
    src/port/platform/log_file.cpp
    src/port/platform/log_file.h
    src/port/platform/data_folder.cpp
    src/port/platform/data_folder.h
    src/port/platform/disc_image.cpp
    src/port/platform/disc_image.h
    src/port/platform/disc_import.cpp
    src/port/platform/disc_import.h
    src/port/platform/file_writing.cpp
    src/port/platform/file_writing.h
    src/port/platform/japanese_disc_files.cpp
    src/port/platform/memory_card_image.cpp
    src/port/platform/memory_card_image.h
    src/port/platform/name_value_lines.h
    src/port/platform/processor_name.cpp
    src/port/platform/processor_name.h
    src/port/platform/program_folder.h
    src/port/platform/disc_container.cpp
    src/port/platform/disc_container.h
    src/port/platform/retail_disc_files.h
    src/port/platform/settings.cpp
    src/port/platform/settings.h
    src/port/platform/sha256.cpp
    src/port/platform/sha256.h
    src/port/platform/us_disc_files.cpp
    src/port/platform/utf8_path.h
)
target_include_directories(elysium_platform PUBLIC src/port)
if (WIN32)
    target_link_libraries(elysium_platform PRIVATE pdh gdi32)
endif()
elysium_warnings(elysium_platform)

# The files built into the program (platform/built_in_files.h), so that it needs nothing next to it. Each group is a C++
# source file, written again when one of its files changes. An item is the file's path in the program and its place on
# disk, as "fonts/a.ttf>C:/somewhere/a.ttf".
function(elysium_built_in_files group)
    set(list_file "${CMAKE_BINARY_DIR}/built_in_${group}.txt")
    list(JOIN ARGN "\n" lines)
    file(CONFIGURE OUTPUT ${list_file} CONTENT "${lines}\n" @ONLY)
    set(files "")
    foreach(item IN LISTS ARGN)
        string(FIND "${item}" ">" split)
        math(EXPR after "${split} + 1")
        string(SUBSTRING "${item}" ${after} -1 file)
        list(APPEND files "${file}")
    endforeach()
    set(output "${CMAKE_BINARY_DIR}/built_in_${group}.cpp")
    add_custom_command(OUTPUT ${output}
        COMMAND ${CMAKE_COMMAND} -DGROUP=${group} -DLIST=${list_file} -DOUTPUT=${output}
                -P ${CMAKE_SOURCE_DIR}/cmake/embed_files.cmake
        DEPENDS ${files} ${list_file} ${CMAKE_SOURCE_DIR}/cmake/embed_files.cmake
        COMMENT "Building the ${group} into the program"
        VERBATIM)
    target_sources(elysium_platform PRIVATE ${output})
endfunction()
# The shaders' GLSL source, which the program compiles with glslang
file(GLOB ELYSIUM_SHADER_SOURCES CONFIGURE_DEPENDS src/port/renderer/shaders/*.vert src/port/renderer/shaders/*.frag
    src/port/renderer/shaders/*.comp)
set(items "")
foreach(file IN LISTS ELYSIUM_SHADER_SOURCES)
    get_filename_component(name "${file}" NAME)
    list(APPEND items "shaders/${name}>${file}")
endforeach()
elysium_built_in_files(shaders ${items})
# The downloaded fonts, and from the resources repository the images of the controls (Kenney's Input Prompts 1.5),
# the launcher menu's images and sounds and the cutscenes' subtitles
set(items_fonts
    "fonts/Inter-SemiBold.ttf>${ELYSIUM_FONT}"
    "fonts/BIZUDPGothic-Regular.ttf>${ELYSIUM_TEXT_FONT}"
    "fonts/BIZUDPGothic-Bold.ttf>${ELYSIUM_TEXT_FONT_BOLD}")
file(GLOB_RECURSE resource_files CONFIGURE_DEPENDS RELATIVE ${CMAKE_SOURCE_DIR}/resources
    ${CMAKE_SOURCE_DIR}/resources/fonts/*.ttf ${CMAKE_SOURCE_DIR}/resources/menu/*
    ${CMAKE_SOURCE_DIR}/resources/subtitles/*.json)
# The program's icon
if (NOT WIN32)
    file(GLOB_RECURSE icon_files CONFIGURE_DEPENDS RELATIVE ${CMAKE_SOURCE_DIR}/resources
        ${CMAKE_SOURCE_DIR}/resources/icon/*.png)
    list(APPEND resource_files ${icon_files})
endif()
foreach(group fonts icon menu subtitles)
    set(items ${items_${group}})
    foreach(path IN LISTS resource_files)
        if (path MATCHES "^${group}/")
            list(APPEND items "${path}>${CMAKE_SOURCE_DIR}/resources/${path}")
        endif()
    endforeach()
    elysium_built_in_files(${group} ${items})
endforeach()

# The renderer: the Vulkan device, the game's drawing (frames, shapes, textures) and the window
add_library(elysium_renderer STATIC
    src/port/renderer/display.cpp
    src/port/renderer/display.h
    src/port/renderer/drawing_list.cpp
    src/port/renderer/drawing_list.h
    src/port/renderer/drawing_thread.cpp
    src/port/renderer/drawing_thread.h
    src/port/renderer/overlay.cpp
    src/port/renderer/overlay.h
    src/port/renderer/pipeline_parts.cpp
    src/port/renderer/pipeline_parts.h
    src/port/renderer/game_renderer.cpp
    src/port/renderer/game_renderer.h
    src/port/renderer/game_textures.cpp
    src/port/renderer/game_textures.h
    src/port/renderer/shaders.cpp
    src/port/renderer/shaders.h
    src/port/renderer/vulkan_device.cpp
    src/port/renderer/vulkan_device.h
    src/port/renderer/vulkan_renderer.cpp
    src/port/renderer/vulkan_renderer.h
    src/port/renderer/vma_impl.cpp
)
target_include_directories(elysium_renderer PUBLIC src/port)
# Vulkan functions come from volk (loaded at run time), never from linked prototypes
target_compile_definitions(elysium_renderer PUBLIC VK_NO_PROTOTYPES)
target_link_libraries(elysium_renderer PUBLIC
    elysium_platform
    elysium_ui
    SDL3::SDL3-static
    volk
    vk-bootstrap::vk-bootstrap
    GPUOpen::VulkanMemoryAllocator
    Vulkan::Headers
    glslang::glslang
    glslang::glslang-default-resource-limits
)
elysium_warnings(elysium_renderer)
# Optimized in Debug builds too, since it goes through every shape of every frame
set_target_properties(elysium_renderer PROPERTIES MSVC_RUNTIME_CHECKS "")
target_compile_options(elysium_renderer PRIVATE $<$<CONFIG:Debug>:$<IF:$<CXX_COMPILER_ID:MSVC>,/O2;/Ob2,-O2>>)
# This file only compiles the memory allocator library's own code, so its warnings are turned off
set_source_files_properties(src/port/renderer/vma_impl.cpp PROPERTIES COMPILE_OPTIONS "$<IF:$<CXX_COMPILER_ID:MSVC>,/W0,-w>")

set(ELYSIUM_GAME_SOURCES
    src/port/main.cpp
    src/port/app/launcher.cpp
    src/port/app/launcher.h
    src/port/app/progress_screen.cpp
    src/port/app/progress_screen.h
)
if (ANDROID)
    # On Android the game is the library that SDL's Java side loads (libmain.so)
    add_library(Elysium SHARED ${ELYSIUM_GAME_SOURCES})
    set_target_properties(Elysium PROPERTIES OUTPUT_NAME main)
else()
    add_executable(Elysium WIN32 ${ELYSIUM_GAME_SOURCES})
endif()
if (WIN32 AND EXISTS ${CMAKE_SOURCE_DIR}/resources/icon/icon.ico)
    # The program file's icon
    file(CONFIGURE OUTPUT ${CMAKE_BINARY_DIR}/Elysium.rc CONTENT "1 ICON \"${CMAKE_SOURCE_DIR}/resources/icon/icon.ico\"\n"
         @ONLY)
    target_sources(Elysium PRIVATE ${CMAKE_BINARY_DIR}/Elysium.rc)
endif()
if (IOS)
    # An iOS program is an app bundle. The identifier is a placeholder until the app is published somewhere.
    set_target_properties(Elysium PROPERTIES
        MACOSX_BUNDLE ON
        MACOSX_BUNDLE_GUI_IDENTIFIER org.elysium.game
        MACOSX_BUNDLE_BUNDLE_NAME Elysium)
endif()
target_link_libraries(Elysium PRIVATE elysium_platform elysium_audio elysium_input elysium_renderer elysium_ui)
elysium_warnings(Elysium)
if (ELYSIUM_MOLTENVK)
    add_custom_command(TARGET Elysium POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${ELYSIUM_MOLTENVK} $<TARGET_FILE_DIR:Elysium>
        VERBATIM)
endif()

# Sound: the XA decoder for the cutscene voices, the PS1-style mixer and its output through SDL3
add_library(elysium_audio STATIC
    src/port/audio/audio_output.cpp
    src/port/audio/audio_output.h
    src/port/audio/clip_reader.cpp
    src/port/audio/clip_reader.h
    src/port/audio/music.cpp
    src/port/audio/music.h
    src/port/audio/reverb.cpp
    src/port/audio/reverb.h
    src/port/audio/samples.cpp
    src/port/audio/samples.h
    src/port/audio/sound_bank.cpp
    src/port/audio/sound_bank.h
    src/port/audio/sound_requests.cpp
    src/port/audio/sound_requests.h
    src/port/audio/mixer.cpp
    src/port/audio/mixer.h
    src/port/audio/japanese_voice_clips.cpp
    src/port/audio/us_voice_clips.cpp
    src/port/audio/voice_clips.cpp
    src/port/audio/voice_clips.h
    src/port/audio/xa_decoder.cpp
    src/port/audio/xa_decoder.h
)
target_include_directories(elysium_audio PUBLIC src/port)
target_link_libraries(elysium_audio PUBLIC elysium_platform SDL3::SDL3-static)
elysium_warnings(elysium_audio)
# Optimized in Debug builds too: unoptimized, the mixer falls behind the sound device now and then
set_target_properties(elysium_audio PROPERTIES MSVC_RUNTIME_CHECKS "")
target_compile_options(elysium_audio PRIVATE $<$<CONFIG:Debug>:$<IF:$<CXX_COMPILER_ID:MSVC>,/O2;/Ob2,-O2>>)

# Input: the player's gamepad and keyboard as the PS1 controller the game reads
add_library(elysium_input STATIC
    src/port/input/controller.cpp
    src/port/input/controller.h
)
target_include_directories(elysium_input PUBLIC src/port)
target_link_libraries(elysium_input PUBLIC SDL3::SDL3-static)
elysium_warnings(elysium_input)

# The launcher menu's text (the Inter font drawn with stb_truetype), images and sounds, and the game's text font
add_library(elysium_ui STATIC
    src/port/ui/background_import.cpp
    src/port/ui/background_import.h
    src/port/ui/file_choice.cpp
    src/port/ui/file_choice.h
    src/port/ui/font.cpp
    src/port/ui/font.h
    src/port/ui/menu_resources.cpp
    src/port/ui/menu_resources.h
)
target_include_directories(elysium_ui PUBLIC src/port PRIVATE ${stb_truetype_SOURCE_DIR})
target_link_libraries(elysium_ui PUBLIC elysium_platform elysium_audio SDL3::SDL3-static)
elysium_warnings(elysium_ui)
# Letters are made as the game first draws them, so this is optimized in Debug builds too
set_target_properties(elysium_ui PROPERTIES MSVC_RUNTIME_CHECKS "")
target_compile_options(elysium_ui PRIVATE $<$<CONFIG:Debug>:$<IF:$<CXX_COMPILER_ID:MSVC>,/O2;/Ob2,-O2>>)
# Warnings from stb_truetype's own code are turned off
set_source_files_properties(src/port/ui/font.cpp PROPERTIES COMPILE_OPTIONS "$<IF:$<CXX_COMPILER_ID:MSVC>,/wd4244;/wd4245;/wd4456;/wd4701;/wd4189,-Wno-unused-function>")

# The PS1's math as a game's code gets it from the BIOS, the PS1's libraries and the geometry chip. The libraries are
# the PS1 decomp's C for them, which reads the game's headers; the BIOS and the chip are worked out natively.
set(ELYSIUM_PS1_MATH
    src/port/ps1_library/angles.c
    src/port/ps1_library/geometry_settings.c
    src/port/ps1_library/matrices.c
    src/port/ps1_library/square_roots.c
)
add_library(elysium_math STATIC
    ${ELYSIUM_PS1_MATH}
    src/port/ps1_library/geometry_math.c
    src/port/ps1_library/geometry_math.h
    src/port/ps1_library/library_math.c
    src/port/ps1_library/library_math.h
)
target_include_directories(elysium_math PUBLIC src/port PRIVATE src/port/ps1_library include)
set_source_files_properties(${ELYSIUM_PS1_MATH} PROPERTIES COMPILE_OPTIONS "${MML2_GAME_OPTIONS}")
elysium_warnings(elysium_math)
set_target_properties(elysium_math PROPERTIES MSVC_RUNTIME_CHECKS "")
target_compile_options(elysium_math PRIVATE $<$<CONFIG:Debug>:$<IF:$<C_COMPILER_ID:MSVC>,/O2;/Ob2,-O2>>)

# What the game code runs on: the game's frame in the window and what answers its calls to the console's hardware and
# The PS1's library (drawing, files and saves, input, sound, and the task switcher)
if (ELYSIUM_GAME)
    add_library(elysium_game_platform STATIC
        src/port/game_platform/debug/crash_report.cpp
        src/port/game_platform/debug/crash_report.h
        src/port/game_platform/debug/debug_window.cpp
        src/port/game_platform/debug/debug_window.h
        src/port/game_platform/debug/drawing_report.cpp
        src/port/game_platform/debug/drawing_report.h
        src/port/game_platform/screens/list_menu.cpp
        src/port/game_platform/screens/list_menu.h
        src/port/game_platform/debug/spawn_menu.cpp
        src/port/game_platform/debug/spawn_menu.h
        src/port/game_platform/generated/stage_areas.c
        src/port/game_platform/generated/stage_areas.h
        src/port/game_platform/generated/story_visits.c
        src/port/game_platform/generated/story_visits.h
        src/port/game_platform/text/subtitles.cpp
        src/port/game_platform/text/subtitles.h
        src/port/game_platform/screens/sub_screen_ui.cpp
        src/port/game_platform/screens/title_ui.cpp
        src/port/game_platform/screens/ui_screens.cpp
        src/port/game_platform/screens/ui_screens.h
        src/port/game_platform/debug/warp_menu.cpp
        src/port/game_platform/debug/warp_menu.h
        src/port/game_platform/text/text_tables.cpp
        src/port/game_platform/text/text_tables.h
        src/port/game_platform/files/game_data.cpp
        src/port/game_platform/files/game_data.h
        src/port/game_platform/files/memory_card.cpp
        src/port/game_platform/files/disc_requests.cpp
        src/port/ps1_library/graphics_library.cpp
        src/port/ps1_library/sound_library.cpp
        src/port/ps1_library/sound_library.h
        src/port/game_platform/sound/sound_loading.c
        src/port/game_platform/sound/sound_loading.h
        src/port/game_platform/text/disc_text.c
        src/port/game_platform/text/disc_text.h
        src/port/game_platform/drawing/display_report.cpp
        src/port/game_platform/drawing/frame_drawing.h
        src/port/game_platform/drawing/frame_hooks.cpp
        src/port/game_platform/drawing/frame_hooks.h
        src/port/game_platform/drawing/game_display.cpp
        src/port/game_platform/drawing/game_display.h
        src/port/game_platform/drawing/packet_memory.cpp
        src/port/game_platform/drawing/packet_memory.h
        src/port/game_platform/drawing/ps1_gpu.h
        src/port/game_platform/drawing/ui_drawing.cpp
        src/port/game_platform/drawing/view_edges.cpp
        src/port/game_platform/game_frame.c
        src/port/game_platform/game_library.c
        src/port/game_platform/original_stack.c
        src/port/game_platform/stale_values.c
        src/port/game_platform/drawing/view_distance.c
        src/port/game_platform/objects.c
        src/port/game_platform/objects.h
        src/port/game_platform/debug/warps.c
        src/port/game_platform/debug/warps.h
        src/port/game_platform/debug/spawning.c
        src/port/game_platform/debug/spawning.h
        src/port/game_platform/debug/tour.h
        src/port/game_platform/prefix/data_views.h
        src/port/game_platform/prefix/drawing_hooks.h
        src/port/game_platform/prefix/declarations.h
        src/port/game_platform/prefix/stale_values.h
        src/port/game_platform/prefix/map_view.h
        src/port/game_platform/prefix/game_library.h
        src/port/game_platform/prefix/original_stack.h
        src/port/game_platform/prefix/text_hooks.h
        src/port/game_platform/prefix/save_list.h
        src/port/game_platform/prefix/ui.h
        src/port/game_platform/prefix/widescreen.h
        src/port/game_platform/trace/trace.cpp
        src/port/game_platform/trace/trace.h
        src/port/game_platform/trace/trace_state.c
        src/port/game_platform/trace/watches.cpp
        src/port/game_platform/trace/watches.h
        src/port/game_platform/game_memory.c
        src/port/game_platform/game_frame.h
        src/port/game_platform/files/game_import.cpp
        src/port/game_platform/files/game_import.h
        src/port/game_platform/files/save_cards.cpp
        src/port/game_platform/files/save_cards.h
        src/port/game_platform/game_input.cpp
        src/port/game_platform/game_input.h
        src/port/game_platform/mouse_look.cpp
        src/port/game_platform/mouse_look.h
        src/port/game_platform/game_loop.cpp
        src/port/game_platform/game_loop.h
        src/port/game_platform/sound/game_music.cpp
        src/port/game_platform/sound/game_music.h
        src/port/game_platform/game_prefix.h
        src/port/game_platform/sound/game_sound.cpp
        src/port/game_platform/sound/game_sound.h
        src/port/game_platform/text/game_text.cpp
        src/port/game_platform/text/game_text.h
        src/port/game_platform/text/japanese_letters.cpp
        src/port/game_platform/text/japanese_letters.h
        src/port/game_platform/screens/message_box_ui.cpp
        src/port/game_platform/text/message_text.cpp
        src/port/game_platform/text/message_text.h
        src/port/game_platform/screens/options_page.cpp
        src/port/game_platform/screens/controls_screen.cpp
        src/port/game_platform/screens/control_images.cpp
        src/port/game_platform/screens/control_images.h
        src/port/game_platform/screens/menu_look.cpp
        src/port/game_platform/screens/menu_words.cpp
        src/port/game_platform/screens/options_page.h
        src/port/game_platform/screens/saves_screen.cpp
        src/port/game_platform/screens/saves_screen.h
        src/port/game_platform/screens/list_ui.cpp
        src/port/game_platform/screens/hud_ui.cpp
        src/port/game_platform/screens/screen_effects_ui.cpp
        src/port/game_platform/screens/weapon_development_ui.cpp
        src/port/game_platform/screens/scroll_bar.cpp
        src/port/game_platform/screens/scroll_bar.h
        src/port/game_platform/frame_interpolation/frame_interpolation.h
        src/port/game_platform/frame_interpolation/spinning_parts.cpp
        src/port/game_platform/frame_interpolation/boss_effects.cpp
        src/port/game_platform/frame_interpolation/cameras.cpp
        src/port/game_platform/frame_interpolation/effects.cpp
        src/port/game_platform/frame_interpolation/frame.cpp
        src/port/game_platform/frame_interpolation/map.cpp
        src/port/game_platform/frame_interpolation/models.cpp
        src/port/game_platform/frame_interpolation/part_meshes.h
        src/port/game_platform/drawing/map_tile.c
        src/port/game_platform/drawing/map_tile.h
        src/port/game_platform/frame_interpolation/internal.h
        src/port/game_platform/frame_interpolation/pickups.cpp
        src/port/game_platform/frame_interpolation/report.cpp
        src/port/game_platform/frame_interpolation/screen.cpp
        src/port/game_platform/frame_interpolation/shadows.cpp
        src/port/game_platform/frame_interpolation/shared_planes.cpp
        src/port/game_platform/frame_interpolation/shapes.cpp
        src/port/game_platform/frame_interpolation/sky.cpp
        src/port/game_platform/frame_interpolation/stage_effects.cpp
        src/port/game_platform/frame_interpolation/textures.cpp
        src/port/game_platform/frame_interpolation/turns.cpp
        src/port/game_platform/frame_interpolation/weapon_effects.cpp
        src/port/game_platform/frame_interpolation/world_map.cpp
        src/port/ps1_library/tasks.c
        src/port/game_platform/debug/tour.c
        src/port/game_platform/drawing/map_view.c
        src/port/game_platform/drawing/widescreen.c
        src/port/game_platform/files/file_tables.c
        src/port/game_platform/generated/file_table_lists.c
        src/port/game_platform/main_program_variables.c
        src/port/ps1_library/memory_copy_and_fill.c
        src/port/game_platform/drawing/vram_staging_commit.c
        src/port/game_platform/screens/save_list.c
        src/port/game_platform/drawing/screen_ripple.c
        src/port/game_platform/sound/spare_voices.c
        src/port/game_platform/sound/sound_range.c
        src/port/psp/psp_options.c
        src/port/psp/psp_options.h
    )
    # Where the stale values lie in each layout, for the 64-bit build, whose records with addresses lay out differently
    if (CMAKE_SIZEOF_VOID_P EQUAL 8)
        target_sources(elysium_game_platform PRIVATE src/port/game_platform/generated/stale_value_layouts_x64.c)
    endif()
    # The game's headers, its version and the PS1 library's INLINE_C.H, which the game's files include
    target_include_directories(elysium_game_platform PUBLIC src/port src/port/ps1_library include)
    target_compile_definitions(elysium_game_platform PUBLIC MML2_REGION_US=1 MML2_REGION_JP=0)
    target_link_libraries(elysium_game_platform PUBLIC elysium_platform elysium_audio elysium_input elysium_renderer elysium_ui
        elysium_math $<$<PLATFORM_ID:Windows>:dbghelp>)
    # The frame and the PSP version's changes are game code: they read the game's headers as the game's own files do
    set_source_files_properties(src/port/game_platform/game_frame.c src/port/game_platform/game_memory.c
        src/port/game_platform/game_library.c
        src/port/game_platform/original_stack.c src/port/game_platform/stale_values.c src/port/game_platform/drawing/view_distance.c
        src/port/game_platform/objects.c src/port/game_platform/debug/warps.c
        src/port/game_platform/debug/spawning.c
        src/port/game_platform/trace/trace_state.c
        src/port/game_platform/drawing/map_view.c src/port/game_platform/drawing/widescreen.c src/port/game_platform/screens/save_list.c
        src/port/game_platform/files/file_tables.c src/port/game_platform/generated/file_table_lists.c
        src/port/game_platform/main_program_variables.c src/port/ps1_library/memory_copy_and_fill.c
        src/port/game_platform/drawing/vram_staging_commit.c src/port/game_platform/drawing/screen_ripple.c
        src/port/game_platform/sound/spare_voices.c
        src/port/game_platform/sound/sound_range.c
        src/port/game_platform/debug/tour.c src/port/ps1_library/tasks.c
        src/port/game_platform/sound/sound_loading.c
        src/port/psp/psp_options.c PROPERTIES
        COMPILE_OPTIONS "${MML2_GAME_OPTIONS}")
    elysium_warnings(elysium_game_platform)
    # The game's headers declare named records inside unnamed ones, which g++ refuses without this
    target_compile_options(elysium_game_platform PRIVATE $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:GNU>>:-fpermissive>)
    # The drawing reads the game's packets and tables as plain words, which the game code writes through its own
    # types, so this is built without strict aliasing as the game code is. MSVC never assumes it.
    target_compile_options(elysium_game_platform PRIVATE
        $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:GNU,Clang,AppleClang>>:-fno-strict-aliasing>)
    # Optimized in Debug builds too, since it goes through every shape of every frame and unpacks whole files
    set_target_properties(elysium_game_platform PROPERTIES MSVC_RUNTIME_CHECKS "")
    target_compile_options(elysium_game_platform PRIVATE
        $<$<AND:$<CONFIG:Debug>,$<COMPILE_LANGUAGE:C,CXX>>:$<IF:$<C_COMPILER_ID:MSVC>,/O2;/Ob2,-O2>>)
endif()

# The game code: the PS1 decomp's source in src/ and include/, copied from the decomp next door
if (ELYSIUM_GAME)
    file(GLOB_RECURSE game_code CONFIGURE_DEPENDS src/*.c)
    list(FILTER game_code EXCLUDE REGEX "^${CMAKE_SOURCE_DIR}/src/port/")
    # The music below StartMusic and its timer, which game_music.cpp answers with the music player.
    # The PS1's CD layer under the game's disc requests, which src/port/game_platform/files/disc_requests.cpp answers
    # (the queue, the drive's steps, its sector unpacking and the song stream's request and reads). The memory card,
    # which memory_card.cpp answers from the save files. The main loop, whose frame game_frame.c runs. The BIOS's
    # exception screen, its thread records and the loading of task programs from a PC, which tasks.c answers. And the
    # code of PL00R01.BIN, which the game never loads.
    set(game_code_left_out
        src/audio/audio_note_events.c
        src/audio/audio_sequence_apply.c
        src/audio/audio_sequence_apply_data.c
        src/audio/audio_sequence_commands.c
        src/audio/audio_sequence_events.c
        src/audio/audio_sequence_levels.c
        src/audio/audio_sequence_lookup.c
        src/audio/audio_sequence_meta.c
        src/audio/audio_sequence_meta_data.c
        src/audio/audio_stream_start.c
        src/audio/audio_timer.c
        src/main/audio_stream_requests.c
        src/main/audio_stream_sector_reads.c
        src/main/disc_buffered_sectors.c
        src/main/disc_callbacks.c
        src/main/disc_command_wrappers.c
        src/main/disc_control_wait.c
        src/main/disc_decode_sectors.c
        src/main/disc_fade_callback.c
        src/main/disc_file_requests.c
        src/main/disc_files.c
        src/main/disc_flags.c
        src/main/disc_image_blocks.c
        src/main/disc_image_sectors.c
        src/main/disc_initialization.c
        src/main/disc_job_completion.c
        src/main/disc_music_copy.c
        src/main/disc_music_job_sectors.c
        src/main/disc_music_jobs.c
        src/main/disc_music_sectors.c
        src/main/disc_payload_copy.c
        src/main/disc_position.c
        src/main/disc_position_callback.c
        src/main/disc_queue.c
        src/main/disc_queue_dispatch.c
        src/main/disc_queue_maintenance.c
        src/main/disc_queue_state.c
        src/main/disc_read_callback.c
        src/main/disc_read_error.c
        src/main/disc_read_state.c
        src/main/disc_request_queue_shift.c
        src/main/disc_request_resume.c
        src/main/disc_requests.c
        src/main/disc_restart_loop.c
        src/main/disc_restart_loop_data.c
        src/main/disc_restart_state.c
        src/main/disc_restart_task.c
        src/main/disc_sector_callbacks.c
        src/main/disc_sector_copy.c
        src/main/disc_sector_destinations.c
        src/main/disc_sector_memory.c
        src/main/disc_sector_ring.c
        src/main/disc_sector_ring_data.c
        src/main/disc_set_location.c
        src/main/disc_sound_jobs.c
        src/main/disc_sound_sectors.c
        src/main/disc_state_dispatch.c
        src/main/disc_state_dispatch_data.c
        src/main/disc_stream_callbacks.c
        src/main/disc_stream_copy.c
        src/main/disc_stream_state.c
        src/main/disc_voice_requests.c
        src/main/disc_voice_requests_data.c
        src/main/disc_voice_state.c
        src/main/disc_volume.c
        src/main/disc_volume_rise.c
        src/main/exception_events.c
        src/main/game_loop.c
        src/main/memory_card.c
        src/main/memory_card_directory.c
        src/main/memory_card_events.c
        src/main/memory_card_file_list.c
        src/main/memory_card_file_transfer.c
        src/main/memory_card_io.c
        src/main/memory_card_operation.c
        src/main/memory_card_status.c
        src/main/runtime_helpers.c
        src/main/state_words.c
        src/main/task_executable_loading.c
        src/main/thread_images.c
        src/system/main_thread_initialization.c
        src/entity/effects/pl00r01_projectiles.c
        src/entity/effects/pl00r01_projectiles_data.c
    )
    list(TRANSFORM game_code_left_out PREPEND "${CMAKE_SOURCE_DIR}/")
    list(REMOVE_ITEM game_code ${game_code_left_out})
    add_library(mml2_game STATIC ${game_code})
    target_include_directories(mml2_game PRIVATE src)
    target_link_libraries(mml2_game PUBLIC elysium_game_platform)
    target_compile_options(mml2_game PRIVATE ${MML2_GAME_OPTIONS} $<$<C_COMPILER_ID:MSVC>:/W0;/utf-8;/MP>)
    # No Debug runtime checks in the game code: it reads a few variables before writing them, as the original did
    set_target_properties(mml2_game PROPERTIES C_STANDARD 90 C_EXTENSIONS ON MSVC_RUNTIME_CHECKS "")

    target_link_libraries(Elysium PRIVATE mml2_game elysium_game_platform)
    target_compile_definitions(Elysium PRIVATE ELYSIUM_WITH_GAME=1)
    if (MSVC)
        target_link_libraries(Elysium PRIVATE legacy_stdio_definitions)
        # Every object of the game's two libraries, which call each other, and a link map for naming addresses
        target_link_options(Elysium PRIVATE "/WHOLEARCHIVE:$<TARGET_FILE:mml2_game>"
            "/WHOLEARCHIVE:$<TARGET_FILE:elysium_game_platform>" /INCREMENTAL:NO /MAP)
    elseif (APPLE)
        # Every object of the game's two libraries, which call each other, and a link map for naming addresses
        target_link_options(Elysium PRIVATE "LINKER:-force_load,$<TARGET_FILE:mml2_game>"
            "LINKER:-force_load,$<TARGET_FILE:elysium_game_platform>" "LINKER:-map,$<TARGET_FILE_DIR:Elysium>/Elysium.map")
    else()
        # Every object of the game's two libraries, which call each other
        target_link_options(Elysium PRIVATE "LINKER:--whole-archive" "$<TARGET_FILE:mml2_game>"
            "$<TARGET_FILE:elysium_game_platform>" "LINKER:--no-whole-archive")
        # With every function's name exported, the crash report can name them
        set_target_properties(Elysium PROPERTIES ENABLE_EXPORTS ON)
        target_link_libraries(Elysium PRIVATE ${CMAKE_DL_LIBS})
        target_link_options(Elysium PRIVATE "LINKER:-Map,$<TARGET_FILE_DIR:Elysium>/Elysium.map")
    endif()
endif()

if (ELYSIUM_DESKTOP)
# A command-line tool for working on the port, outside the packages. It imports a disc for scripts, writes the tables
# for adding a disc and the launcher menu's pieces for the resources repository, and plays music and voice clips into
# WAV files, the music at the pitch the game's code works out.
if (ELYSIUM_GAME)
    add_executable(mml2-import tools/mml2_import.cpp)
    target_link_libraries(mml2-import PRIVATE elysium_platform elysium_ui mml2_game)
    elysium_warnings(mml2-import)
endif()

# A release package holds the program, the readme and the license. On macOS MoltenVK goes next to the program, as the
# system has no Vulkan of its own; Windows and Linux use the graphics driver's.
install(TARGETS Elysium RUNTIME DESTINATION .)
install(FILES README.md LICENSE.md DESTINATION .)
if (ELYSIUM_MOLTENVK)
    install(FILES ${ELYSIUM_MOLTENVK} DESTINATION .)
endif()
endif()  # ELYSIUM_DESKTOP
